"""Independently audit reported placements against LINK segment offsets and the PE."""

import argparse
from collections import Counter, defaultdict
import hashlib
import json
from pathlib import Path
import struct


def load(path):
    return json.loads(path.read_text(encoding='utf-8-sig'))


def sections(image):
    data = image.read_bytes()
    pe = struct.unpack_from('<I', data, 60)[0]
    if data[pe:pe + 4] != b'PE\0\0':
        raise ValueError('invalid PE signature')
    count = struct.unpack_from('<H', data, pe + 6)[0]
    start = pe + 24 + struct.unpack_from('<H', data, pe + 20)[0]
    base = struct.unpack_from('<I', data, pe + 52)[0]
    result = {}
    for index in range(count):
        cursor = start + 40 * index
        size, rva = struct.unpack_from('<II', data, cursor + 8)
        flags = struct.unpack_from('<I', data, cursor + 36)[0]
        result[index + 1] = (rva, size, flags)
    return base, result


def audit(claims_path, rows_path, map_path, image_path):
    base, layout = sections(image_path)
    entries = defaultdict(set)
    for line in map_path.read_text(encoding='latin1').splitlines():
        fields = line.split()
        if len(fields) < 4 or len(fields[0]) != 13 or fields[0][4] != ':':
            continue
        if len(fields[2]) != 8:
            continue
        try:
            segment, offset = (int(part, 16) for part in fields[0].split(':'))
            printed = int(fields[2], 16)
        except ValueError:
            continue
        if segment not in layout:
            continue
        start, size, flags = layout[segment]
        if not flags & 0x20 or offset >= size:
            continue
        rva = start + offset
        if base + rva != printed:
            raise ValueError(f'MAP and PE addresses disagree for {fields[1]}')
        provider = Path(fields[-1]).stem.lower()
        entries[(provider, fields[1])].add(rva)
    claims = load(claims_path)
    rows = load(rows_path)
    if len(rows) != len(claims):
        raise ValueError('claim count changed')
    tally = Counter()
    placed = set()
    for i, (claim, row) in enumerate(zip(claims, rows)):
        target = int(claim['rva'], 16)
        if (i, claim['tu'], claim['symbol'], target) != (
                row['index'], row['tu'], row['symbol'], int(row['rva'], 16)):
            raise ValueError(f'claim identity mismatch at {i}')
        tally[row['status']] += 1
        if row['status'] == 'unplaceable':
            continue
        key = (Path(row['object']).stem.lower(), row['link_symbol'])
        actual = entries.get(key, set())
        reported = int(row['linked_rva'], 16)
        expected_status = 'at_address' if reported == target else 'drifted'
        if actual != {reported} or row['delta'] != reported - target or row['status'] != expected_status:
            raise ValueError(f'placement mismatch at {i}')
        if key in placed:
            raise ValueError(f'duplicate placement credit at {i}')
        placed.add(key)
    return {'claims': len(rows), 'placed_verified': len(placed), 'statuses': dict(tally),
            'sha256': {p.name: hashlib.sha256(p.read_bytes()).hexdigest()
                       for p in (claims_path, rows_path, map_path, image_path)}}


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ('claims', 'rows', 'map', 'image'):
        parser.add_argument('--' + name, type=Path, required=True)
    args = parser.parse_args()
    print(json.dumps(audit(args.claims, args.rows, args.map, args.image), indent=2))
