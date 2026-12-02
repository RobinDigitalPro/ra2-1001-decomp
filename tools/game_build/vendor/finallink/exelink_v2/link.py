# Native layout driver using tools/exelink/coffgen.py, gibbo101/ra2-decomp 308c005.
# MIT License, Copyright (c) 2026 ra2-decomp contributors.
"""Link every object in the compilation manifest into a diagnostic, non-runnable image."""

import argparse
from collections import defaultdict
import hashlib
import json
import os
from pathlib import Path
import re
import struct
import subprocess
import sys

sys.dont_write_bytecode = True
from coffgen import ObjectWriter, read_symbols
from providers import ProviderPlanner, rewrite


ORIGINAL_SHA256 = '7fe00ee313b38b22e68d6c05aede041018206e29b71f5db9cc1afacc61588c6e'
DEFAULT = Path('D:/CodexTemp/RedAlert2Temp')
BASE = 0x400000
CODE = 0x20
COMDAT = 0x1000


def read_json(path):
    return json.loads(path.read_text(encoding='utf-8-sig'))


def write_json(path, value):
    path.write_text(json.dumps(value, indent=1) + '\n', encoding='utf-8')


def original_text(path):
    data = path.read_bytes()
    if hashlib.sha256(data).hexdigest() != ORIGINAL_SHA256:
        raise ValueError('GAME.EXE SHA-256 differs from the project baseline')
    pe = struct.unpack_from('<I', data, 60)[0]
    if data[pe:pe + 4] != b'PE\0\0' or struct.unpack_from('<I', data, pe + 52)[0] != BASE:
        raise ValueError('unexpected PE or image base')
    offset = pe + 24 + struct.unpack_from('<H', data, pe + 20)[0]
    for i in range(struct.unpack_from('<H', data, pe + 6)[0]):
        at = offset + 40 * i
        if data[at:at + 8].rstrip(b'\0') == b'.text':
            size, rva, rawsize, raw = struct.unpack_from('<IIII', data, at + 8)
            if rawsize < size:
                raise ValueError('unexpected unmapped original text bytes')
            return rva, data[raw:raw + size]
    raise ValueError('missing .text')


def section_info(data):
    if struct.unpack_from('<H', data)[0] != 0x14c or struct.unpack_from('<H', data, 16)[0]:
        raise ValueError('input must be a regular i386 COFF object')
    result = {}
    for section in range(1, struct.unpack_from('<H', data, 2)[0] + 1):
        at = 20 + 40 * (section - 1)
        size, raw = struct.unpack_from('<II', data, at + 16)
        flags = struct.unpack_from('<I', data, at + 36)[0]
        result[section] = (at, size, raw, flags)
    return result


def compare_extent(data, header, source, original):
    """Check occupancy without guessing relocation values. Never modify the linked code."""
    if len(source) != len(original):
        return False
    relptr = struct.unpack_from('<I', data, header + 24)[0]
    nrel = struct.unpack_from('<H', data, header + 32)[0]
    sample = bytearray(original)
    for n in range(nrel):
        offset, _, kind = struct.unpack_from('<IIH', data, relptr + 10 * n)
        if kind not in (6, 0x14) or offset + 4 > len(sample):
            return False
        sample[offset:offset + 4] = source[offset:offset + 4]
    return source == sample


def prepare_unit(unit, unit_index, data, claims, text_start, text):
    """Only change section groups, static order keys and public label names for statics."""
    out = bytearray(data)
    headers = section_info(data)
    symbols = read_symbols(data)
    symoff, count = struct.unpack_from('<II', data, 8)
    strings = symoff + 18 * count
    if strings + struct.unpack_from('<I', data, strings)[0] != len(data):
        raise ValueError('unexpected bytes after string table in ' + unit['tu'])
    by_name = defaultdict(list)
    selection = {}
    keys = {}
    defined, undefined, external_functions = set(), set(), set()
    extern_by_index = {}
    for idx, name, value, sec, storage, aux in symbols:
        if sec > 0 and headers[sec][3] & CODE:
            if storage == 3 and aux and not value:
                selection[sec] = data[symoff + 18 * (idx + 1) + 14]
            elif storage in (2, 3) and not value:
                by_name[name].append((idx, sec, storage))
                keys.setdefault(sec, (idx, name, storage))
        if storage == 2:
            if sec > 0 or sec == -1 or (sec == 0 and value):
                defined.add(name)
            elif sec == 0:
                undefined.add(name)
                extern_by_index[idx] = name
                if struct.unpack_from('<H', data, symoff + 18 * idx + 14)[0] & 0x20:
                    external_functions.add(name)
    for at, size, raw, flags in headers.values():
        if not flags & CODE or not raw:
            continue
        relptr = struct.unpack_from('<I', data, at + 24)[0]
        nrel = struct.unpack_from('<H', data, at + 32)[0]
        for n in range(nrel):
            site, idx, kind = struct.unpack_from('<IIH', data, relptr + 10 * n)
            if kind == 0x14 and 0 < site < size and data[raw + site - 1] in (0xe8, 0xe9) and idx in extern_by_index:
                external_functions.add(extern_by_index[idx])
    selected = set()
    for claim in claims:
        matches = by_name.get(claim['symbol'], [])
        if len(matches) != 1:
            claim['reason'] = 'no unique code section starting at the symbol'
            continue
        idx, sec, storage = matches[0]
        at, size, raw, flags = headers[sec]
        claim.update(section=sec, size=size, selection=selection.get(sec), storage=storage)
        if not flags & COMDAT or not size or not raw:
            claim['reason'] = 'definition lacks a nonempty orderable code COMDAT'
            continue
        if keys[sec][0] != idx:
            claim['reason'] = 'definition is not the section COMDAT key'
            continue
        start = int(claim['rva'], 16) - text_start
        claim['extent_matches_nonrelocation_bytes'] = start >= 0 and compare_extent(
            data, at, data[raw:raw + size], text[start:start + size])
        if storage == 3:
            key = f'_p9_local_{unit_index}_{sec}'
            off = symoff + 18 * idx
            struct.pack_into('<II', out, off, 0, len(out) - strings)
            out.extend(key.encode('ascii') + b'\0')
            out[off + 16] = 2
            defined.add(key)
        else:
            key = claim['symbol']
        selected.add(sec)
        claim['link_symbol'] = key
        claim['alignment'] = 1 << max(0, ((flags >> 20) & 15) - 1)
    for sec, (at, size, raw, flags) in headers.items():
        if flags & CODE:
            out[at:at + 8] = b'.text\0\0\0' if sec in selected else b'.text$zz'
    struct.pack_into('<I', out, strings, len(out) - strings)
    return out, defined, undefined, external_functions


def choose_repeat_sites(claims, evidence):
    """Assign each physical section one site, retaining every competing claim for mapcheck."""
    by_emission = defaultdict(list)
    for row in claims:
        if row['link_symbol'] and row['object'] and not row['reason']:
            by_emission[row['object'], row['section'], row['link_symbol']].append(row)
    observed = {(item['claimed_tu'], item['symbol']): item['sites'] for item in evidence}
    decisions = []
    for (obj, section, key), rows in by_emission.items():
        rvas = {int(row['rva'], 16) for row in rows}
        if len(rvas) < 2:
            continue
        tu, symbol = rows[0]['tu'], rows[0]['symbol']
        sites = observed.get((tu, symbol), [])
        if sites and {int(site['rva'], 16) for site in sites} != rvas:
            raise ValueError(f'repeat evidence site mismatch for {tu}, {symbol}')
        counts = {int(site['rva'], 16): sum(c['tu'] == tu for c in site['observed_direct_callers'])
                  for site in sites}
        favored = [rva for rva, count in counts.items() if count]
        if len(favored) == 1:
            chosen = favored[0]
            reason = 'only repeated site with a direct reference from a separately claimed function in the same TU'
        else:
            chosen = min(rvas)
            reason = 'earliest RVA fallback; same-TU direct references do not select a unique site'
        decisions.append(dict(tu=tu, symbol=symbol, object=obj, section=section,
                              selected_rva=hex(chosen), reason=reason,
                              same_tu_direct_references={hex(r): counts.get(r, 0) for r in sorted(rvas)}))
        for row in rows:
            row['selected_repeat'] = int(row['rva'], 16) == chosen
            if not row['selected_repeat']:
                row['order_note'] = f'same object section reserved for {hex(chosen)}: {reason}'
    return decisions


def target_slots(claims, indexed, text_start, text, external_symbols):
    """Partition original .text independently of source sizes; LINK receives actual COFF sizes."""
    end = text_start + len(text)
    at_rva = defaultdict(list)
    for claim in claims:
        addr = int(claim['rva'], 16)
        if text_start <= addr < end:
            at_rva[addr].append(claim)
        else:
            claim['reason'] = 'target outside original .text'
    bound = defaultdict(list)
    for symbol, entry in external_symbols.items():
        addr = int(entry['address'], 16) - BASE
        if text_start <= addr < end and entry['evidence'] in ('function_start', 'aligned_start', 'import_thunk', 'crt'):
            bound[addr].append(symbol)
    addresses = sorted(
        addr for addr in {text_start, *at_rva, *indexed, *bound} if text_start <= addr < end)
    # Compiler COMDATs include padding, switch tables and secondary entry points.
    # A separately indexed non-claim in a byte-verified claimed contribution
    # cannot occupy a second run of bytes. Distinct claims stay visible even
    # when they overlap. Record skipped boundaries in the plan for inspection.
    covered_end = text_start
    omitted = []
    kept = []
    for addr in addresses:
        if addr < covered_end and addr not in at_rva:
            omitted.append(addr)
            continue
        kept.append(addr)
        extents = [row['size'] for row in at_rva.get(addr, []) if row.get('extent_matches_nonrelocation_bytes')]
        if addr in at_rva:
            covered_end = addr + max(extents, default=0)
    addresses = kept
    slots = []
    used = set()
    for pos, addr in enumerate(addresses):
        limit = addresses[pos + 1] if pos + 1 < len(addresses) else end
        slot_claims = sorted(at_rva[addr], key=lambda r: (r.get('unit_order', 1 << 30), r['index']))
        offered = [r for r in slot_claims if r['link_symbol'] and not r['reason'] and r.get('selected_repeat', True)]
        owner = next((r for r in offered if r['link_symbol'] not in used), None)
        for r in offered:
            if r is not owner:
                r['order_note'] = ('shared target RVA; earlier object owns its order slot' if owner else
                                   'same native COMDAT already ordered at a different target RVA')
        # The last independently indexed byte in this slot determines its extent.
        # CFG holes do not imply extra independently orderable objects. Where no CFG
        # extent is available, split the trailing run of original NOP/INT3 bytes.
        original = text[addr - text_start:limit - text_start]
        ranges = indexed.get(addr, {}).get('ranges') or []
        ends = [min(limit, int(b, 16)) for a, b in ranges if addr <= int(a, 16) < limit]
        expected = max(ends) - addr if ends else len(original.rstrip(b'\x90\xCC'))
        expected = max(1, expected)
        confirmed = [r['size'] for r in slot_claims if r.get('extent_matches_nonrelocation_bytes')]
        if confirmed:
            # A complete verified section is an occupied original interval,
            # including its own fill. It supersedes the CFG's instruction extent.
            expected = min(max(confirmed), limit - addr)
        if owner:
            key = owner['link_symbol']
            used.add(key)
            slots.append(dict(rva=addr, expected_size=expected, size=owner['size'], kind='source',
                              link_symbol=key, index=owner['index'], object=owner['object']))
        else:
            name = f'_p9_stub_{addr:08x}'
            slots.append(dict(rva=addr, expected_size=expected, size=expected, kind='stub',
                              link_symbol=name, index=None, object=None,
                              candidate_aliases=sorted(bound.get(addr, ()))))
        if expected < limit - addr:
            gap = limit - addr - expected
            slots.append(dict(rva=addr + expected, expected_size=gap, size=gap, kind='gap',
                              link_symbol=f'_p9_gap_{addr + expected:08x}', index=None, object=None))
    return slots, omitted


def order_name(symbol):
    return symbol[1:] if symbol.startswith('_') else symbol


def audit_publics(build, inputs, expected):
    """Catch silent ANY folding as well as strong duplicates before native LINK."""
    owners = {}
    for path in inputs:
        for idx, name, value, section, storage, aux in read_symbols((build / path).read_bytes()):
            if storage != 2 or not (section > 0 or section == -1 or (section == 0 and value)):
                continue
            if name in owners:
                raise ValueError(f'duplicate post-retirement public {name}: {owners[name]} and {path}')
            owners[name] = Path(path).name
    for name, obj in expected.items():
        if owners.get(name) != obj:
            raise ValueError(f'wrong post-retirement owner for {name}: expected {obj}, got {owners.get(name)}')
    return len(owners)


def link_project(args):
    build = args.build.resolve()
    build.mkdir(parents=True, exist_ok=True)
    work = build / 'objects'
    work.mkdir(exist_ok=True)
    units = read_json(args.objects)['units']
    text_start, text = original_text(args.original)
    claims = []
    by_tu = defaultdict(list)
    for i, source in enumerate(read_json(args.claims)):
        row = dict(index=i, rva=source['rva'], tu=source['tu'], symbol=source['symbol'],
                   object=None, section=None, selection=None, size=None, reason=None, link_symbol=None)
        claims.append(row)
        by_tu[row['tu']].append(row)
    original_symbols = read_json(args.symbols)
    providers = ProviderPlanner(BASE, original_symbols)
    defined, undefined, external_functions = set(), set(), set()
    inputs = []
    for iu, unit in enumerate(units):
        rows = by_tu.pop(unit['tu'], [])
        if not unit.get('object') or unit['returncode'] != 0:
            for row in rows:
                row['reason'] = 'compilation failed'
            continue
        name = f'u{iu:05d}.obj'
        for row in rows:
            row.update(object=name, unit_order=iu)
        data, defs, refs, functions = prepare_unit(unit, iu, (args.objects.parent / unit['object']).read_bytes(),
                                                   rows, text_start, text)
        providers.index_unit(name, unit['tu'], data, rows)
        (work / name).write_bytes(data)
        inputs.append('objects/' + name)
        defined.update(defs)
        undefined.update(refs)
        external_functions.update(functions)
    edits, retired, pins = providers.decisions()
    for name, symbols in edits.items():
        path = work / name
        path.write_bytes(rewrite(path.read_bytes(), symbols))
    write_json(build / 'retired_copies.json', retired)
    write_json(build / 'per_object_pins.json', pins)
    for rows in by_tu.values():
        for row in rows:
            row['reason'] = 'translation unit absent from compilation manifest'
    indexed = {int(row['rva'], 16): row for row in read_json(args.function_map)['map']}
    evidence = read_json(args.repeat_evidence) if args.repeat_evidence else []
    repeat_choices = choose_repeat_sites(claims, evidence)
    slots, omitted = target_slots(claims, indexed, text_start, text, original_symbols)
    remaining = undefined - defined
    for start in range(0, len(slots), 8000):
        writer = ObjectWriter()
        name = f'stubs{start // 8000:02d}.obj'
        for item in slots[start:start + 8000]:
            if item['kind'] != 'source':
                aliases = [sym for sym in item.pop('candidate_aliases', []) if sym in remaining]
                remaining.difference_update(aliases)
                writer.add_code_comdat([item['link_symbol'], *aliases], item['size'], align=1)
                item['object'] = name
        (work / name).write_bytes(writer.build())
        inputs.append('objects/' + name)
    extras = ObjectWriter()
    extras.add_code_comdat(['_p9_diagnostic_entry'], 1, align=1, section='.text$zz')
    unknown_code = remaining & external_functions
    for name in sorted(unknown_code):
        extras.add_code_comdat([name], 1, align=1, section='.text$zz')
    for name in sorted(remaining - unknown_code):
        extras.add_common(name, 4)
    (work / 'externs.obj').write_bytes(extras.build())
    inputs.append('objects/externs.obj')
    (build / 'order.txt').write_text('\n'.join(order_name(s['link_symbol']) for s in slots) + '\n', encoding='latin1')
    options = ['/NOLOGO', '/MACHINE:IX86', '/SUBSYSTEM:WINDOWS', '/ENTRY:p9_diagnostic_entry',
               '/NODEFAULTLIB', '/INCREMENTAL:NO', '/BASE:0x400000', '/FIXED', '/OPT:NOREF',
               '/OPT:NOICF', '/ORDER:@order.txt', '/MAP:stub.map', '/OUT:stub.exe']
    distinct_publics = audit_publics(build, inputs, providers.expected_providers)
    plan = dict(image_base=BASE, audited_public_definitions=distinct_publics, claims=claims, slots=slots, units=len(units), linked_units=len(inputs) - 1 - (len(slots)+7999)//8000,
                unresolved_common_placeholders=len(remaining - unknown_code), unresolved_tail_code_placeholders=len(unknown_code),
                same_object_repeat_choices=repeat_choices,
                repeat_evidence_sha256=hashlib.sha256(args.repeat_evidence.read_bytes()).hexdigest() if args.repeat_evidence else None,
                retired_copies=len(retired), additional_per_object_pins=len(pins),
                text_start=text_start, text_end=text_start + len(text),
                interior_index_or_map_addresses=omitted)
    write_json(build / 'plan.json', plan)
    env = os.environ.copy()
    env['PATH'] = os.pathsep.join((str(args.link.parent), str(args.vc_common), env.get('PATH', '')))
    temp = build / 'temp'
    temp.mkdir(exist_ok=True)
    env.update(TMP=str(temp), TEMP=str(temp))
    def run(flags, logname):
        (build / 'link.rsp').write_text('\n'.join(flags + inputs) + '\n', encoding='latin1')
        for name in ('stub.exe', 'stub.map'):
            (build / name).unlink(missing_ok=True)
        with (build / logname).open('wb') as stream:
            process = subprocess.run([str(args.link.resolve()), '@link.rsp'], cwd=build, env=env,
                                     stdout=stream, stderr=subprocess.STDOUT, timeout=900)
        return process.returncode
    rc = run(options, 'link.log')
    log = (build / 'link.log').read_text(encoding='latin1')
    outcome = dict(returncode=rc, audited_public_definitions=distinct_publics, options=options, inputs=len(inputs), units=len(units), linked_units=plan['linked_units'],
                   diagnostics={code:len(re.findall(r'\b'+code+r'\b', log)) for code in sorted(set(re.findall(r'LNK\d+',log)))},
                   map_written=(build / 'stub.map').is_file(), image_written=(build / 'stub.exe').is_file())
    write_json(build / 'link_result.json', outcome)
    print(json.dumps(outcome))
    return rc or (0 if outcome['map_written'] and outcome['image_written'] else 1)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--project', type=Path, required=True, help='project containing metadata and RA2Original')
    parser.add_argument('--objects', type=Path, default=DEFAULT/'build/P9/compile/objects.json')
    parser.add_argument('--build', type=Path, default=DEFAULT/'build/P9/link')
    parser.add_argument('--repeat-evidence', type=Path, help='optional output of repeated_claims.py for the same build')
    parser.add_argument('--claims', type=Path)
    parser.add_argument('--symbols', type=Path)
    parser.add_argument('--original', type=Path)
    parser.add_argument('--function-map', type=Path)
    parser.add_argument('--link', type=Path, default=DEFAULT/'tools/portable/vc6/VC98/Bin/LINK.EXE')
    parser.add_argument('--vc-common', type=Path, default=DEFAULT/'tools/portable/vc6/COMMON/MSDEV98/BIN')
    args = parser.parse_args()
    args.claims = args.claims or args.project/'metadata/level2_functions.json'
    args.symbols = args.symbols or args.project/'metadata/level2_symbols.json'
    args.original = args.original or args.project/'RA2Original/GAME.EXE'
    args.function_map = args.function_map or args.project/'metadata/function_map.json'
    raise SystemExit(link_project(args))


if __name__ == '__main__':
    main()
