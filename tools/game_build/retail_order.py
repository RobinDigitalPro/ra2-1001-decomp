"""Prepare the standard build's strict-link objects for VC6 LINK /ORDER."""
import collections
import hashlib
import json
from pathlib import Path
import re
import struct

import finallink as F


DEFERRED = {'??1GenericNode@@UAE@XZ', '??_G?$rc_ptr@VTerritory@WorldDominationTour@@@@UAEPAXI@Z'}
GENERATED_KEY = re.compile(rb'_Y[0-9A-F]{6}')


def comdat_keys(symbols, sections):
    """LINK orders the first symbol after each code COMDAT section definition/aux pair."""
    expected = {(sec, idx + 2) for idx, name, val, sec, storage, aux in symbols
                if sec > 0 and not val and (storage, aux) == (3, 1)
                and sections[sec][1] and sections[sec][3] & F.CODE and sections[sec][3] & F.COMDAT}
    return {sec: (idx, name, storage, sections[sec][1]) for idx, name, val, sec, storage, aux in symbols
            if (sec, idx) in expected and not val and storage in (2, 3) and not aux}


def rename_section(raw, sections, symbols, section, old, target):
    """Keep the COFF header and the section definition in the symbol table in sync."""
    header = sections[section][0]
    symtab = struct.unpack_from('<I', raw, 8)[0]
    matching = [symtab + 18 * i for i, n, v, s, sto, aux in symbols
                if (n, v, s, sto, aux) == (old, 0, section, 3, 1)]
    if len(matching) != 1:
        raise ValueError(f'no unique {old} section definition in section {section}')
    symbol = matching[0]
    before, after = [name.encode('ascii').ljust(8, b'\0') for name in (old, target)]
    if len(after) != 8 or raw[header:header + 8] != before or raw[symbol:symbol + 8] != before:
        raise ValueError(f'unexpected COFF section name for {section}: {old} -> {target}')
    raw[header:header + 8] = after
    raw[symbol:symbol + 8] = after
    return dict(section=section, header=header, symbol=symbol, size=sections[section][1])


def place_assembly(objdir, slots, assemblies, edits):
    sizes = {s['rva']: s['size'] for s in slots}
    starts = sorted(sizes)
    previous = dict(zip(starts[1:], starts))
    for obj, tu, entries in assemblies:
        path = objdir / obj
        raw = bytearray(path.read_bytes())
        sections, symbols = F.section_info(raw), list(F.read_symbols(raw))
        for rva, key, sec in entries:
            off, length, _, flags = sections[sec]
            prior = previous.get(rva)
            if prior is None:
                raise ValueError(f'{tu}: missing preceding claim at {rva:#x}')
            end = prior + sizes[prior]
            tail = tu.lower().endswith('/winasm.asm')
            if tail:
                rename_section(raw, sections, symbols, sec, '.text', '.text$yy')
            choices = [1 << n for n in range(13) if ((end + (1 << n) - 1) & -(1 << n)) == rva]
            old = 1 << (((flags >> 20) & 15) - 1)
            if choices:
                alignment = min(choices, key=lambda a: abs(a.bit_length() - old.bit_length()))
            elif tail and end < rva - 65536:
                alignment = 64
            else:
                raise ValueError(f'{tu}: no aligned boundary {end:#x} -> {rva:#x}')
            if tail or old != alignment:
                struct.pack_into('<I', raw, off + 36, (flags & ~0x00F00000) | (alignment.bit_length() << 20))
                edits.append(dict(tu=tu, object=obj, section=sec, key=key, rva=rva, old=old,
                                  alignment=alignment, tail_group=tail))
        path.write_bytes(raw)


def prepare(build, units, objects, claims, libraries, receipt):
    """Edit only the private linker input copies. Return slots for the strict linker's order file."""
    objdir = build / 'objects'
    groups = json.loads((F.META / 'link/retail_crt_groups.json').read_text(encoding='utf-8'))
    by_object = collections.defaultdict(list)
    first = {}
    for claim in sorted(claims, key=lambda r: int(r['rva'], 16)):
        by_object[claim['object']].append(claim)
        first.setdefault(claim['symbol'], claim['rva'])
    existing = set()
    for path in libraries:
        existing.update(GENERATED_KEY.findall(Path(path).read_bytes()))
    # Include the alias/fold support objects in the collision check as well.
    for path in objdir.glob('*.obj'):
        existing.update(GENERATED_KEY.findall(path.read_bytes()))
    generated, slots, assemblies = set(), [], []
    kinds = ('private', 'crt', 'common_cpp', 'duplicate_public', 'deferred_unclaimed', 'asm', 'asm_placement')
    edits = {kind: [] for kind in kinds}
    for obj, unit in zip(objects, units):
        tu = unit['tu']
        assembly = tu.lower().endswith('.asm')
        native = build.parent / unit['object']
        if assembly:
            native = native.with_suffix('.uasm.obj')
        before = (objdir / obj).read_bytes()
        raw = bytearray(before)
        symbols, sections = list(F.read_symbols(raw)), F.section_info(raw)
        keys = comdat_keys(symbols, sections)
        raw_digest = hashlib.sha256(native.read_bytes()).hexdigest()
        prepared_digest = hashlib.sha256(before).hexdigest()
        if raw_digest != prepared_digest:
            edit = dict(tu=tu, object=obj, raw_sha256=raw_digest, prepared_sha256=prepared_digest)
            if assembly:
                edit.update(claims=len(by_object[obj]), code_comdats=len(keys),
                            sections=[dict(section=s, key=k, size=n) for s, (_, k, _, n) in keys.items()])
            edits['asm' if assembly else 'common_cpp'].append(edit)
        for sec, (_, key, _, length) in keys.items():
            if key in DEFERRED:
                if key in first:
                    raise ValueError(f'claimed code cannot be deferred: {key}')
                rename_section(raw, sections, symbols, sec, '.text', '.text$zz')
                edits['deferred_unclaimed'].append(dict(tu=tu, object=obj, section=sec, key=key, size=length))
        group = groups.get(tu)
        if group and group != '.CRT$XCU':
            changes = [rename_section(raw, sections, symbols, sec, '.CRT$XCU', group)
                       for sec, (off, length, _, _) in sections.items()
                       if length and raw[off:off + 8] == b'.CRT$XCU']
            if changes:
                edits['crt'].append(dict(tu=tu, object=obj, subsection=group, sections=changes))

        symtab = struct.unpack_from('<I', raw, 8)[0]
        by_name = collections.defaultdict(list)
        for _, name, value, sec, storage, aux in symbols:
            if value == 0 and sec in keys and storage in (2, 3) and not aux:
                by_name[name].append(sec)
        asm_entries = []
        for claim in by_object[obj]:
            name = claim['symbol']
            hits = by_name[name]
            if len(hits) != 1:
                raise ValueError(f'{tu}: expected one orderable COMDAT for {claim["rva"]} {name}, found {len(hits)}')
            sec = hits[0]
            idx, key, storage, length = keys[sec]
            duplicate = storage == 2 and claim['rva'] != first[name]
            rva = int(claim['rva'], 16)
            if duplicate or storage == 3:
                new = f'_Y{rva:06X}'.encode('ascii')
                pos = symtab + 18 * idx
                if len(new) != 8 or raw[pos + 16] != storage or new in generated or new in existing:
                    raise ValueError(f'{tu}: invalid or colliding generated key {new!r}')
                if duplicate and raw[symtab + 18 * (idx - 1) + 14] != 2:
                    raise ValueError(f'{tu}: duplicate public {key} is not pick-any')
                generated.add(new)
                raw[pos:pos + 8] = new
                raw[pos + 16] = 2
                renamed = new.decode('ascii')
                edits['duplicate_public' if duplicate else 'private'].append(
                    dict(tu=tu, object=obj, section=sec, index=idx, claim=claim['rva'], old=key, key=renamed, size=length))
                key = renamed
            slots.append(dict(rva=rva, kind='claim', link_symbol=key, object=obj, size=length, index=claim['index']))
            claim['link_symbol'] = key
            if assembly:
                asm_entries.append((rva, key, sec))
        if asm_entries:
            assemblies.append((obj, tu, asm_entries))
        if tu == 'src/m85/src/infantry.cpp':
            from retail_infantry_extent import native_infantry_extent
            native_infantry_extent(raw)
        (objdir / obj).write_bytes(raw)
    if len({s['link_symbol'] for s in slots}) != len(claims) or len({s['rva'] for s in slots}) != len(claims):
        raise ValueError('each claim must have a distinct orderable symbol and RVA')
    place_assembly(objdir, slots, assemblies, edits['asm_placement'])
    receipt['object_order'] = dict(argument='/ORDER:@order.txt', order_lines=len(slots),
                                   counts={k: len(v) for k, v in edits.items()}, edits=edits)
    return sorted(slots, key=lambda s: s['rva'])


def placements(build, plan):
    publics = F.map_publics(build / 'game.map')
    rows = []
    counts = collections.Counter()
    for claim in plan['claims']:
        key = claim['link_symbol']
        hit = F.lookup(publics, key, claim['object'])
        rva = int(claim['rva'], 16)
        actual = hit[0] if hit else None
        counts['at' if actual == rva else 'absent' if actual is None else 'shifted'] += 1
        rows.append(dict(rva=rva, linked=actual, tu=claim['tu'], symbol=claim['symbol'], key=key,
                         provider=hit[1] if hit else None))
    (build / 'placements.json').write_text(json.dumps(rows, separators=(',', ':')), encoding='utf-8')
    return dict(counts)
