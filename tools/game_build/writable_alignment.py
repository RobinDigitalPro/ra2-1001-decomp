"""Reconstruct alignment between named data symbols from their compiled COFF sections."""
import bisect
import json
from collections import defaultdict

from coffmatch import Obj


def apply(repo, paths, emit):
    pairs = []
    for filename in ('writable_alignment.jsonl', 'mapgen_alignment.jsonl'):
        recipe = repo / 'metadata/link' / filename
        pairs.extend(json.loads(line) for line in recipe.read_text(encoding='ascii').splitlines())
    requested = defaultdict(set)
    for left, right in pairs:
        for unit, number, name, offset, _ in (left, right):
            requested[unit].add((number, name, offset))

    details = {}
    for unit, required in requested.items():
        obj = Obj(paths[unit].read_bytes())
        labels = defaultdict(dict)
        for symbol in obj.by_index.values():
            number = symbol['section']
            if number <= 0 or symbol['storage'] not in (2, 3):
                continue
            if symbol['name'] != obj.sections[number - 1]['name']:
                labels[number][symbol['name'], symbol['value']] = symbol['value']

        for number, name, offset in required:
            section = obj.sections[number - 1]
            if (name, offset) not in labels[number]:
                raise ValueError(f'changed alignment anchor in {unit}: {name}')
            offsets = sorted(set(labels[number].values()) | {section['size']})
            boundary = offsets[bisect.bisect_right(offsets, offset)]
            alignment_code = (section['chars'] >> 20) & 15
            if not 1 <= alignment_code <= 14:
                raise ValueError(f'missing COFF section alignment in {unit}: {name}')
            alignment = 1 << (alignment_code - 1)
            if offset:
                alignment = min(alignment, offset & -offset)
            details[unit, number, name, offset] = boundary - offset, alignment

    for left, right in pairs:
        length, _ = details[tuple(left[:4])]
        _, alignment = details[tuple(right[:4])]
        end = left[4] + length
        following = right[4]
        readonly = 0x385000 <= left[4] < end < following < 0x3b4000
        writable = 0x3b4000 <= left[4] < end < following <= 0x419000
        if not ((readonly or writable) and (end + alignment - 1) & -alignment == following):
            raise ValueError(f'changed COFF gap between {left[2]} and {right[2]}')
        category = 'rdata.linker_padding' if readonly else 'data.linker_padding'
        emit(end, bytes(following - end), category)

