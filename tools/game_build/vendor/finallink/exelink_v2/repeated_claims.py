"""Find independent source candidates for repeated claims using the original compiled objects."""
import argparse
from bisect import bisect_left
from collections import defaultdict
import json
from pathlib import Path
import struct

from coffgen import read_symbols
from link import BASE, CODE, compare_extent, original_text, read_json, section_info


def operand_evidence(data, header, raw, original, site_rva, names, bindings):
    relptr = struct.unpack_from('<I', data, header + 24)[0]
    count = struct.unpack_from('<H', data, header + 32)[0]
    checked = 0
    conflicts = []
    for j in range(count):
        offset, index, kind = struct.unpack_from('<IIH', data, relptr + 10 * j)
        symbol = names.get(index)
        targets = bindings.get(symbol)
        if not targets or kind not in (6, 0x14):
            continue
        addend = struct.unpack_from('<i', data, raw + offset)[0]
        operand = struct.unpack_from('<I', original, offset)[0]
        target = (operand - addend) & 0xffffffff
        if kind == 0x14:
            target = (target + BASE + site_rva + offset + 4) & 0xffffffff
        checked += 1
        if target not in targets:
            conflicts.append({'offset': offset, 'symbol': symbol, 'retail_target': hex(target),
                              'known_targets': [hex(a) for a in sorted(targets)]})
    return checked, conflicts, count


def observe_callers(data, tu, sections, records, groups, wanted, start, text, callers):
    names = {idx: name for idx, name, _, _, storage, _ in records if storage == 2 and name in wanted}
    if not names:
        return
    for _, name, value, sec, storage, aux in records:
        sites = groups.get((tu, name), ())
        if value or aux or sec <= 0 or storage not in (2, 3) or len(sites) != 1:
            continue
        header, size, raw, flags = sections[sec]
        if not flags & CODE or not size or not raw:
            continue
        rva = sites[0]
        relptr = struct.unpack_from('<I', data, header + 24)[0]
        count = struct.unpack_from('<H', data, header + 32)[0]
        refs = []
        for n in range(count):
            off, index, kind = struct.unpack_from('<IIH', data, relptr + n * 10)
            if index in names and kind == 0x14 and 0 < off <= size-4 and data[raw+off-1] in (0xe8, 0xe9):
                refs.append((off, names[index]))
        if not refs:
            continue
        body = text[rva-start:rva-start+size]
        if not compare_extent(data, header, data[raw:raw+size], body):
            continue
        for off, symbol in refs:
            disp = struct.unpack_from('<i', body, off)[0]
            addend = struct.unpack_from('<i', data, raw+off)[0]
            target = (rva + off + 4 + disp - addend) & 0xffffffff
            callers[symbol, target].append({'tu': tu, 'claim_rva': hex(rva),
                                            'operand_rva': hex(rva+off), 'symbol': name})


def evaluate(project, manifest, original):
    rows = read_json(project / 'metadata/level2_functions.json')
    symbols = read_json(project / 'metadata/level2_symbols.json')
    bindings = defaultdict(set)
    for symbol, value in symbols.items():
        bindings[symbol].add(int(value['address'], 16))
    groups = defaultdict(list)
    tu_rvas = defaultdict(list)
    for row in rows:
        rva = int(row['rva'], 16)
        groups[row['tu'], row['symbol']].append(rva)
        bindings[row['symbol']].add(BASE + rva)
        tu_rvas[row['tu']].append(rva)
    repeated = {key: sites for key, sites in groups.items() if len(set(sites)) > 1}
    wanted = {symbol for tu, symbol in repeated}
    sites_by_name = defaultdict(set)
    for (_, symbol), sites in repeated.items():
        sites_by_name[symbol].update(sites)
    start, text = original_text(original)
    candidates = defaultdict(list)
    callers = defaultdict(list)
    for unit in read_json(manifest)['units']:
        if not unit.get('object') or unit['returncode']:
            continue
        data = (manifest.parent / unit['object']).read_bytes()
        records = read_symbols(data)
        sections = section_info(data)
        observe_callers(data, unit['tu'], sections, records, groups, wanted, start, text, callers)
        hits = [(name, sec) for _, name, value, sec, storage, aux in records
                if name in wanted and value == 0 and sec > 0 and storage in (2, 3) and not aux]
        if not hits:
            continue
        names = {index: name for index, name, _, _, _, _ in records}
        for name, sec in hits:
            header, size, raw, flags = sections[sec]
            if not flags & CODE or not size or not raw:
                continue
            for site in sorted(sites_by_name[name]):
                excerpt = text[site-start:site-start+size]
                if not compare_extent(data, header, data[raw:raw+size], excerpt):
                    continue
                checked, conflicts, total = operand_evidence(data, header, raw, excerpt, site, names, bindings)
                neighbors = sorted(r for r in tu_rvas[unit['tu']] if r not in sites_by_name[name])
                pos = bisect_left(neighbors, site)
                candidates[name, site].append({
                    'tu': unit['tu'], 'section': sec, 'bytes': size, 'relocations': total,
                    'checked_named_operands': checked, 'conflicts_with_known_targets': conflicts,
                    'preceding_independent_claim': hex(neighbors[pos-1]) if pos else None,
                    'following_independent_claim': hex(neighbors[pos]) if pos < len(neighbors) else None})
    return [{'claimed_tu': tu, 'symbol': name, 'sites': [
        {'rva': hex(site), 'matching_emissions': candidates[name, site],
         'observed_direct_callers': callers[name, site]} for site in sorted(sites)]}
        for (tu, name), sites in repeated.items()]


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    for key in ('project', 'objects', 'original', 'output'):
        parser.add_argument('--' + key, type=Path, required=True)
    args = parser.parse_args()
    result = evaluate(args.project, args.objects, args.original)
    args.output.write_text(json.dumps(result, indent=1) + '\n', encoding='utf-8')
    print(f'{len(result)} repeated TU/symbol groups examined')
