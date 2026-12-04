"""Place i386 code sections on the 1.001 layout using COFF relocations and named targets.

Called after /ORDER by build_game. The only image argument is the new LINK output.
The weaker indexed/aligned bindings from the original claim audit are counted even
when a whole function can be taken directly from LINK. No stored instruction
operands are used. Target coordinates have no addend or instruction-relative bias.
"""
import collections
import hashlib
import importlib.util
import json
import re
import struct
from pathlib import Path

from coffmatch import Obj, REL_DIR32, REL_DIR32NB, REL_REL32
from level2_build_exe import PE
from retail_pe import write_text_padding


BASE = 0x400000
COORDINATE = {'indexed', 'aligned'}
MAP_SYMBOL = re.compile(r'^\s*[\da-fA-F]{4}:[\da-fA-F]{8}\s+(\S+)\s+([\da-fA-F]{8})\s+')
TABLE_NAME = 'retail_code_targets.json'


def read(path):
    return json.loads(Path(path).read_bytes())


def named_targets(metadata, claims, libraries, thunks):
    addresses = collections.defaultdict(set)
    for name, row in read(metadata / 'level2_symbols.json').items():
        if isinstance(row, dict) and 'address' in row:
            addresses[name].add(int(row['address'], 16))
    for row in claims:
        addresses[row['symbol']].add(BASE + int(row['rva'], 16))
    for row in libraries + thunks:
        for name in row['symbols']:
            addresses[name].add(BASE + int(row['rva'], 16))
            if 'iat' in row:
                addresses['__imp_' + name].add(int(row['iat'], 16))
    return {name: next(iter(values)) for name, values in addresses.items() if len(values) == 1}


def object_target(symbol, bases, names):
    if symbol['section'] in bases:
        return BASE + bases[symbol['section']] + symbol['value']
    if symbol['section'] == -1:
        return symbol['value']
    if symbol['storage'] == 2:
        return names.get(symbol['name'])
    return None


class Bindings:
    def __init__(self, path):
        table = read(path)
        if table['schema'] != 'retail_code_targets_v1':
            raise ValueError(f'Unsupported target table: {path}')
        self.entries = {}
        for *key, target, evidence in table['bindings']:
            key = tuple(key)
            if key in self.entries:
                raise ValueError(f'Duplicate target {key}')
            self.entries[key] = (target, evidence)

    def lookup(self, owner, symbol, bases, names):
        name = symbol['name']
        local = self.entries.get(('unit', owner, name))
        if local is not None:
            return local
        external = self.entries.get(('external', name)) if symbol['storage'] == 2 else None
        if external is not None:
            return external
        return object_target(symbol, bases, names), 'named'


def relocate(raw, offset, typ, address, rva):
    addend, = struct.unpack_from('<i', raw, offset)
    if typ == REL_REL32:
        address -= BASE + rva + offset + 4
    elif typ == REL_DIR32NB:
        address -= BASE
    elif typ != REL_DIR32:
        raise ValueError(f'Unsupported i386 relocation {typ:#x}')
    return struct.pack('<I', (address + addend) & 0xffffffff)


def game_sections(build, claims):
    by_unit = collections.defaultdict(list)
    for row in claims:
        by_unit[row['tu']].append(row)
    units = {unit['tu']: unit for unit in read(build / 'objects_game.json')['units']}
    for owner, rows in sorted(by_unit.items()):
        unit = units[owner]
        contents = (build / unit['object']).read_bytes()
        if hashlib.sha256(contents).hexdigest() != unit['object_sha256']:
            raise ValueError(f'Object changed since compile: {owner}')
        obj = Obj(contents)
        bases = {}
        for row in rows:
            symbol = obj.symbols[row['symbol']]
            rva = int(row['rva'], 16)
            if symbol['value'] or bases.setdefault(symbol['section'], rva) != rva:
                raise ValueError(f'Ambiguous claim section: {owner} {row["symbol"]}')
        for row in rows:
            yield owner, int(row['rva'], 16), row['symbol'], obj, obj.function(row['symbol']), bases


def library_sections(repo, vc6, libraries):
    # Reuse the repository's archive reader without adding tools/ to sys.path.
    # Its legacy checker is never invoked and its archive input is passed explicitly.
    spec = importlib.util.spec_from_file_location('retail_archive_reader', repo / 'tools/level2_reach.py')
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    required = {Path(row['path']).name.upper(): row['sha256']
                for row in read(repo / 'tools/game_build/toolchain.json')['vc6_required']}
    grouped = collections.defaultdict(lambda: collections.defaultdict(list))
    for row in libraries:
        grouped[row['library']][row['member'].lower()].append(row)
    for library, members in sorted(grouped.items()):
        path = vc6 / 'VC98/LIB' / library
        if hashlib.sha256(path.read_bytes()).hexdigest() != required[library.upper()]:
            raise ValueError(f'Unrecognized archive {path}')
        archive = {name.lower(): body for name, body in module.archive_members(path)}
        for member, rows in sorted(members.items()):
            owner = library + '/' + member
            obj = Obj(archive[member])
            bases = {}
            for row in rows:
                choices = {(s['section'], s['value']) for s in obj.by_index.values()
                           if s['name'] in row['symbols'] and s['section'] > 0
                           and obj.sections[s['section'] - 1]['chars'] & 0x20
                           and s['value'] + row['size'] <= obj.sections[s['section'] - 1]['size']}
                if len(choices) != 1:
                    continue
                (section, offset), = choices
                base = int(row['rva'], 16) - offset
                if bases.setdefault(section, base) != base:
                    raise ValueError(f'Conflicting section starts for {owner}:{section}')
            for row in rows:
                rva = int(row['rva'], 16)
                if not any(start <= rva and rva + row['size'] <= start + obj.sections[i - 1]['size']
                           for i, start in bases.items()):
                    raise ValueError(f'Unplaced archive function {owner} at {rva:#x}')
            for i, rva in sorted(bases.items()):
                yield owner, rva, None, obj, obj.sections[i - 1], bases


def emit_sections(sections, bindings, names, linked, emit, stats, library=False, patch_ranges=()):
    extents = []
    for owner, rva, claim, obj, section, bases in sections:
        raw = section['raw']
        extents.append((rva, rva + len(raw)))
        literal_category = ('library.vc6_object' if library else
                            'code.asm.at_linked_start' if owner.lower().endswith('.asm') else
                            'code.cpp.at_linked_start')
        pieces = []
        cursor = 0
        reconstructed = bytearray(raw)
        for offset, index, typ in sorted(section['relocs']):
            if not cursor <= offset <= len(raw) - 4:
                raise ValueError(f'Overlapping or invalid relocation: {owner} {rva:#x}+{offset:#x}')
            if cursor < offset:
                pieces.append((cursor, offset, literal_category))
            symbol = obj.by_index[index]
            target, evidence = bindings.lookup(owner, symbol, bases, names)
            if target is None:
                if not library:
                    raise ValueError(f'Unresolved {owner} {claim}+{offset:#x}: {symbol["name"]}')
                stats['unresolved_archive_fixups'] += 1
            else:
                value = relocate(raw, offset, typ, target, rva)
                reconstructed[offset:offset + 4] = value
                if library:
                    category = 'library.vc6_resolved_relocation'
                    stats['archive_binding_sites'][evidence] += 1
                else:
                    kind = 'indexed' if evidence in COORDINATE else 'verified'
                    category = 'code.relocation_' + kind + '_target.at_linked_start'
                    stats['claim_binding_sites'][evidence] += 1
                pieces.append((offset, offset + 4, category))
            cursor = offset + 4
        if cursor < len(raw):
            pieces.append((cursor, len(raw), literal_category))
        if not library:
            stats['claims'] += 1
            stats['claim_extent_bytes'] += len(raw)
            native = linked.read(rva, len(raw))
            if native == reconstructed and not any(a < rva + len(raw) and rva < b for a, b in patch_ranges):
                emit(rva, native, 'code.native_exact_body')
                stats['native_exact_claims'] += 1
                continue
        else:
            stats['archive_sections'] += 1
        for start, end, category in pieces:
            emit(rva + start, bytes(reconstructed[start:end]), category)
    return extents


def import_thunks(link_map, linked, rows, emit):
    symbols = collections.defaultdict(set)
    for line in link_map.read_text(encoding='latin1').splitlines():
        match = MAP_SYMBOL.match(line)
        if match:
            name, address = match.groups()
            symbols[name].add(int(address, 16))
    extents = []
    for row in rows:
        name = row['symbols'][0]
        if len(symbols[name]) != 1 or len(symbols['__imp_' + name]) != 1:
            raise ValueError(f'Missing or ambiguous import thunk {name}')
        native, = symbols[name]
        iat, = symbols['__imp_' + name]
        code = linked.read(native - BASE, 6)
        if code is None or code[:2] != b'\xff\x25' or struct.unpack_from('<I', code, 2)[0] != iat:
            raise ValueError(f'Unexpected LINK thunk {name} at {native:#x}')
        rva = int(row['rva'], 16)
        emit(rva, code[:2], 'imports.thunk_instruction')
        emit(rva + 2, struct.pack('<I', int(row['iat'], 16)), 'imports.thunk_iat_fixup')
        extents.append((rva, rva + len(code)))
    return extents


def apply(repo, build, link_image, link_map, vc6, write, text_section):
    """Call write(rva, bytes, category) for each owned interval, before post-link patches."""
    metadata = repo / 'metadata'
    claims = read(metadata / 'level2_functions.json')
    libraries = read(metadata / 'level2_library.json')['functions']
    thunks = read(metadata / 'level2_import_thunks.json')['functions']
    targets = metadata / 'link' / TABLE_NAME
    bindings = Bindings(targets)
    names = named_targets(metadata, claims, libraries, thunks)
    linked = PE(link_image.read_bytes())
    if linked.get('image_base') != BASE:
        raise ValueError('Unexpected LINK image base')
    by_category = collections.defaultdict(lambda: dict(runs=0, bytes=0))
    stats = dict(claims=0, claim_extent_bytes=0, native_exact_claims=0,
                 archive_sections=0, unresolved_archive_fixups=0, archive_binding_sites=collections.Counter(), claim_binding_sites=collections.Counter())

    def emit(rva, payload, category):
        write(rva, payload, category)
        by_category[category]['runs'] += 1
        by_category[category]['bytes'] += len(payload)

    patches = [(int(e['rva'], 16), int(e['rva'], 16) + e['length'])
               for e in read(metadata / 'level2_repack_patches.json')['entries']]
    extents = emit_sections(game_sections(build, claims), bindings, names, linked, emit, stats, patch_ranges=patches)
    from vc6_data_layout import ArchiveBindings
    archive_bindings = ArchiveBindings(repo, vc6, link_map, bindings)
    extents += emit_sections(library_sections(repo, vc6, libraries), archive_bindings, names, linked, emit, stats, library=True)
    extents += import_thunks(link_map, linked, thunks, emit)
    write_text_padding(extents, text_section, linked.get('file_alignment'), emit)
    stats.update(writes=dict(by_category), import_thunks=len(thunks),
                 targets_sha256=hashlib.sha256(targets.read_bytes()).hexdigest())
    return stats

def write_composed_code_map(repo, vc6, native_map, destination):
    """Project native code publics onto the sections placed by the retail composer."""
    import finallink as F
    from pathlib import PureWindowsPath
    meta = repo / 'metadata'
    libraries = read(meta / 'level2_library.json')['functions']
    targets = collections.defaultdict(set)
    for owner, rva, _, obj, section, bases in library_sections(repo, vc6, libraries):
        number, = [index for index, base in bases.items() if base == rva]
        lib, member = owner.lower().split('/', 1)
        provider = lib.removesuffix('.lib') + ':' + PureWindowsPath(member).name
        for sym in obj.by_index.values():
            if sym['section'] == number and sym['storage'] in (2, 3):
                targets[provider, sym['name']].add(rva + sym['value'])
    thunks = {name: int(row['rva'], 16) for row in read(meta / 'level2_import_thunks.json')['functions']
              for name in row['symbols']}
    lines = native_map.read_text(encoding='latin1').splitlines()
    def target(line):
        match = F.PUB.match(line)
        if not match or match[1] != '0001':
            return None
        name = match[3]
        provider = match[5].split()[-1].lower()
        if ':' not in provider and not provider.startswith('binkw32'):
            return None
        choices = targets.get((provider, name), set())
        if len(choices) == 1:
            return match, next(iter(choices))
        if name in thunks:
            return match, thunks[name]
    # Aliased public labels sharing a provider and linked RVA move together.
    locations = collections.defaultdict(set)
    for line in lines:
        hit = target(line)
        if hit:
            match, rva = hit
            locations[match[4], match[5].split()[-1].lower()].add(rva)
    for i, line in enumerate(lines):
        match = F.PUB.match(line)
        if not match or match[1] != '0001':
            continue
        choices = locations.get((match[4], match[5].split()[-1].lower()), set())
        if not choices:
            continue
        if len(choices) != 1:
            raise ValueError('conflicting composed code map for ' + match[3])
        rva, = choices
        lines[i] = (line[:match.start(2)] + format(rva - 0x1000, '08x') +
                    line[match.end(2):match.start(4)] + format(BASE + rva, '08x') + line[match.end(4):])
    destination.write_text('\n'.join(lines) + '\n', encoding='latin1')
