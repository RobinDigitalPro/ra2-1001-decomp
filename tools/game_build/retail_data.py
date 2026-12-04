"""Place COFF data, LINK imports and source-built resources on the 1.001 layout.

The JSONL recipe contains source symbol identities, offsets, lengths and target
RVAs. It contains no executable payload. The caller supplies the H1 linked PE,
a destination in retail file layout, and a writer for receipt accounting.
"""
import bisect
import collections
import json
import struct
import sys
from pathlib import Path

import retail_crt_alignment
import writable_alignment
import retail_alignment
import retail_rtti
from coffmatch import Obj


# The pinned PE has identity file-offset/RVA mapping for initialized .rdata
# and .data. BSS precedes .rsrc in virtual memory and has no bytes on disk.
READONLY_START = 0x385000
DATA_START = 0x3B4000
RESOURCE_OFFSET = 0x419000
RESOURCE_RVA = 0x712000
IMAGE_BASE = 0x400000


def section(pe, name):
    return next(s for s in pe.secs if s['name'] == name)


def dword(value):
    return struct.pack('<I', value & 0xFFFFFFFF)


def import_layout(pe, recipes, emit):
    """Retain the linker's imported names, hints and ordinals at the named slots."""
    imports = pe.imports()
    source = {}
    for i, (name, entry) in enumerate(imports.items()):
        offset = pe.dir(1)[0] + i * 20
        source[name.lower()] = (name, entry, pe.read(offset, 20))
    if set(source) != {r['dll'] for r in recipes}:
        raise ValueError('retail layout requires the catalogued set of imported DLLs')
    rva_fields = 0
    for row in recipes:
        name, entry, record = source[row['dll']]
        desc = bytearray(record)
        ilt, iat = row['ilt'], row['iat']
        struct.pack_into('<I', desc, 0, ilt)
        struct.pack_into('<II', desc, 12, row['name'], iat)
        rva_fields += 3
        emit(row['descriptor'], desc, 'rdata.imports')
        emit(row['name'], name.encode('latin1') + b'\0', 'rdata.imports')
        if set(entry['names']) != {fn for fn, _ in row['imports']} or len(entry['names']) != len(row['imports']):
            raise ValueError(f'import identities changed for {name}')
        by_name = {fn: i for i, fn in enumerate(entry['names'])}
        for i, (fn, hint_name) in enumerate(row['imports']):
            at = entry['ilt'] + 4 * by_name[fn]
            source_rva, = struct.unpack('<I', pe.read(at, 4))
            if hint_name is None:
                if not source_rva & 0x80000000:
                    raise ValueError(f'expected ordinal import for {name}!{fn}')
                pointer = source_rva
            else:
                if source_rva & 0x80000000 or pe.cstr(source_rva + 2) != fn:
                    raise ValueError(f'inconsistent hint/name record for {name}!{fn}')
                record_size = 3 + len(fn.encode('latin1'))
                record = pe.read(source_rva, record_size)
                # IMAGE_IMPORT_BY_NAME.Hint is a WORD indexing the DLL export name table.
                # The bundled DDRAW import library supplies 7. The 1.001 import table
                # records 8 for this named function; the loader also checks its name.
                if row['dll'] == 'ddraw.dll' and fn == 'DirectDrawCreate':
                    emit(hint_name, struct.pack('<H', 8), 'rdata.ddraw_export_hint')
                    emit(hint_name + 2, record[2:], 'rdata.imports')
                else:
                    emit(hint_name, record, 'rdata.imports')
                pointer = hint_name
                rva_fields += 2
            emit(ilt + 4 * i, dword(pointer), 'rdata.imports')
            emit(iat + 4 * i, dword(pointer), 'rdata.imports')
        size = len(entry['names']) * 4
        for to, old in [(ilt, entry['ilt']), (iat, entry['iat'])]:
            emit(to + size, pe.read(old + size, 4), 'rdata.imports')
    end = max(row['descriptor'] for row in recipes) + 20
    emit(end, pe.read(pe.dir(1)[0] + 20 * len(source), 20), 'rdata.imports')
    return rva_fields


def source_resources(pe, emit):
    """Move the entire own resource section, rebasing each IMAGE_RESOURCE_DATA_ENTRY."""
    resources, start = pe.resources()
    if start is None:
        return 0
    src = section(pe, '.rsrc')
    if start != src['rva']:
        raise ValueError('resource directory does not begin its section')
    data = bytearray(pe.d[src['raw']:src['raw'] + src['rsize']])
    leaves = []
    end_of_tree = 0
    for identity, address, size, _, entry in resources:
        pos = address - start
        if entry + 16 > len(data) or pos < 0 or pos + size > len(data):
            raise ValueError(f'resource leaf outside section: {identity}')
        struct.pack_into('<I', data, entry, RESOURCE_RVA + pos)
        end_of_tree = max(end_of_tree, entry + 16)
        leaves.append((pos, size))
    emit(RESOURCE_OFFSET, data[:end_of_tree], 'rsrc.linker_directory')
    end = end_of_tree
    for pos, size in sorted(leaves):
        if pos < end:
            raise ValueError('overlapping resource directory or leaves')
        if pos > end:
            emit(RESOURCE_OFFSET + end, data[end:pos], 'rsrc.linker_padding')
        emit(RESOURCE_OFFSET + pos, data[pos:pos + size], 'rsrc.source_leaf')
        end = pos + size
    if end < len(data):
        emit(RESOURCE_OFFSET + end, data[end:], 'rsrc.linker_padding')
    return len(leaves)


def archive_objects(repo, vc6, providers):
    """Open the selected VC6 library members by archive and member name."""
    tools = str(repo / 'tools')
    if tools not in sys.path:
        sys.path.insert(0, tools)
    from level2_reach import archive_members

    wanted = {name.lower() for name in providers if ':' in name}
    by_archive = {name.split(':', 1)[0] for name in wanted}
    result = {}
    toolchain = json.loads((repo / 'tools/game_build/toolchain.json').read_text(encoding='utf-8-sig'))
    for item in toolchain['vc6_required']:
        path = vc6 / item['path']
        if path.suffix.lower() != '.lib' or path.stem.lower() not in by_archive:
            continue
        for name, body in archive_members(path):
            label = f'{path.stem}:{Path(name).name}'.lower()
            if label in wanted:
                if label in result:
                    raise ValueError(f'non-unique VC6 archive provider {label}')
                result[label] = body
    if result.keys() != wanted:
        raise ValueError(f'missing VC6 archive members: {sorted(wanted - result.keys())}')
    return result


class ObjectData:
    def __init__(self, data, provider):
        self.obj = Obj(data)
        self.provider = provider
        self.labels = {(s['section'], s['name'], s['value']) for s in self.obj.by_index.values()
                       if s['section'] > 0 and s['storage'] in (2, 3)}
        self.fixups = {}
        self.sites = {}

    def relocations(self, number):
        if number not in self.fixups:
            relocations = self.obj.sections[number - 1]['relocs']
            self.fixups[number] = {p: (self.obj.by_index[i]['name'], typ) for p, i, typ in relocations}
            self.sites[number] = sorted(self.fixups[number])
        return self.fixups[number]

    def operand(self, number, offset, target, target_rva, field_rva):
        name, kind = self.relocations(number)[offset]
        if name != target or kind not in (6, 7, 0x14):
            raise ValueError(f'COFF relocation changed: {self.provider}, section {number}+{offset:#x}, {target}')
        raw = self.obj.sections[number - 1]['raw']
        addend, = struct.unpack_from('<i', raw, offset)
        address = target_rva + addend
        if kind == 6:                    # IMAGE_REL_I386_DIR32
            address += IMAGE_BASE
        elif kind == 0x14:               # IMAGE_REL_I386_REL32
            address -= field_rva + 4
        return dword(address)

    def place_symbol(self, row, emit):
        number, name, start, base, category, intervals, fixes = row
        if (number, name, start) not in self.labels:
            raise ValueError(f'COFF label changed: {self.provider} section {number} {name}')
        self.relocations(number)
        sites = self.sites[number]
        raw = self.obj.sections[number - 1]['raw']
        for pos, length in intervals:
            i = bisect.bisect_left(sites, pos - 3)
            if pos < 0 or length <= 0 or pos + length > len(raw) or i < len(sites) and sites[i] < pos + length:
                raise ValueError(f'invalid raw interval in {self.provider} {name} at {pos:#x}')
            emit(base + pos, raw[pos:pos + length], category)
        for pos, target, target_rva, *prefix in fixes:
            data = self.operand(number, pos, target, target_rva, base + pos)
            # One COL field shares a byte with another placed contribution.
            if prefix:
                data = data[:prefix[0]]
            emit(base + pos, data, category, relocation=True)

    def align_neighbors(self, row, emit):
        """Check two named, consecutive contributions and align the second section."""
        left, right = row
        for number, name, offset, _ in (left, right):
            if (number, name, offset) not in self.labels:
                raise ValueError(f'COFF boundary label changed: {self.provider} {name}')
        first, following = (self.obj.sections[item[0] - 1] for item in row)
        alignment_code = (following['chars'] >> 20) & 15
        if not 1 <= alignment_code <= 14 or right[2] != 0:
            raise ValueError(f'invalid following section alignment: {self.provider} {right[1]}')
        alignment = 1 << (alignment_code - 1)
        end = left[3] + first['size']
        if (end + alignment - 1) & -alignment != right[3]:
            raise ValueError(f'COFF sections no longer adjacent: {self.provider} {left[1]}, {right[1]}')
        emit(end, bytes(right[3] - end), 'data.linker_padding')

    def place_crt(self, row, emit):
        number, pos, dst, name, target_rva = row
        if not self.obj.sections[number - 1]['name'].startswith('.CRT$X'):
            raise ValueError(f'CRT subsection changed in {self.provider}')
        emit(dst, self.operand(number, pos, name, target_rva, dst), 'data.crt_initializers', relocation=True)


def place_residual_data(recipe, paths, emit):
    """Place the labelled UASM runs without consuming gaps between their retail RVAs."""
    unit = recipe['provider']
    obj = ObjectData(paths[unit].read_bytes(), unit)
    number, = [i for i, sec in enumerate(obj.obj.sections, 1) if sec['name'] == '.data']
    offset = 0
    previous_end = READONLY_START
    for row in recipe['records']:
        name = f"_RetailResidual{row['id']}"
        rva, size = int(row['rva'], 16), row['size']
        end = rva + size
        limit = DATA_START if rva < DATA_START else RESOURCE_OFFSET
        if size <= 0 or rva < previous_end or end > limit:
            raise ValueError(f'invalid residual data range for {name} at {rva:#x}')
        section = 'rdata' if rva < DATA_START else 'data'
        obj.place_symbol((number, name, offset, rva - offset, section + '.matched_asm_fallback',
                          [(offset, size)], []), emit)
        offset += size
        previous_end = end
    if offset != obj.obj.sections[number - 1]['size']:
        raise ValueError(f'unlisted assembled data in {unit}')


def apply(repo, build, linked, image, write, vc6):
    """Use raw compiled TUs and selected library members; report all write categories."""
    path = repo / 'metadata/link/retail_data.jsonl'
    with path.open(encoding='utf8') as stream:
        header = json.loads(next(stream))
        if header['schema'] != 1:
            raise ValueError('unsupported retail data metadata schema')
        records = [json.loads(line) for line in stream]
    for filename in ('data_extra.jsonl', 'retail_guid_members.jsonl', 'writable_names.jsonl', 'writable_descriptors.jsonl', 'writable_join_names.jsonl', 'mapgen_limits.jsonl'):
        with (repo / 'metadata/link' / filename).open(encoding='utf-8-sig') as stream:
            records.extend(json.loads(line) for line in stream if line.strip())
    manifest = json.loads((build / 'objects_game.json').read_text(encoding='utf-8-sig'))
    paths = {r['tu']: build / r['object'] for r in manifest['units'] + manifest.get('layout_units', [])}
    providers = [r['provider'] for r in records if 'provider' in r]
    libraries = archive_objects(repo, vc6, providers + retail_crt_alignment.ALIGNMENT_MEMBERS)
    counts = collections.defaultdict(collections.Counter)

    def emit(offset, payload, category, relocation=False):
        if not payload:
            return
        if offset < READONLY_START or offset + len(payload) > len(image):
            raise ValueError(f'{category} write outside destination image at {offset:#x}')
        write(offset, payload, category)
        counts[category]['writes'] += 1
        counts[category]['bytes'] += len(payload)
        if relocation:
            counts[category]['coff_operands'] += 1
            counts[category]['coff_operand_bytes'] += len(payload)

    imported_rvas = import_layout(linked, [r for r in records if 'dll' in r], emit)
    counts['rdata.imports']['import_rva_fields'] = imported_rvas
    resource_rvas = source_resources(linked, emit)
    if resource_rvas:
        counts['rsrc.linker_directory']['resource_data_entry_rvas'] = resource_rvas
    ro = section(linked, '.rdata')
    # The target's last 1138 bytes and the corresponding native suffix are linker alignment.
    length = min(1138, ro['rsize'] - ro['vsize'])
    if length:
        end = ro['raw'] + ro['rsize']
        emit(DATA_START - length, linked.d[end - length:end], 'rdata.linker_padding')
    contributions = retail_alignment.Contributions()
    obj = None
    for record in records:
        if 'provider' in record:
            provider = record['provider']
            data = libraries[provider.lower()] if ':' in provider else paths[provider].read_bytes()
            obj = ObjectData(data, provider)
        elif 'symbol' in record:
            obj.place_symbol(record['symbol'], emit)
            contributions.add(obj, record['symbol'])
        elif 'adjacent_sections' in record:
            obj.align_neighbors(record['adjacent_sections'], emit)
        elif 'crt' in record:
            obj.place_crt(record['crt'], emit)
    contributions.apply(emit)
    retail_crt_alignment.apply(paths, libraries, emit)
    writable_alignment.apply(repo, paths, emit)
    retail_alignment.import_alignment([row for row in records if 'dll' in row], emit)
    retail_rtti.apply(repo, emit)
    fallback = json.loads((repo / 'metadata/link/retail_residual_data.json').read_text(encoding='ascii'))
    place_residual_data(fallback, paths, emit)
    return {'recipe': 'metadata/link/retail_data.jsonl', 'providers': len(providers) + 1,
            'categories': {k: dict(v) for k, v in sorted(counts.items())}}
