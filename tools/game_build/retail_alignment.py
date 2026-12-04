"""Lay out adjacent named COFF string and RTTI contributions using COFF alignment."""
from bisect import bisect_right
from collections import defaultdict


class Contributions:
    def __init__(self):
        self.starts = defaultdict(set)
        self.ends = defaultdict(set)

    def add(self, obj, row):
        number, name, offset, base = row[:4]
        section = obj.obj.sections[number - 1]
        alignment_code = (section['chars'] >> 20) & 15
        if not 1 <= alignment_code <= 14:
            return
        alignment = 1 << (alignment_code - 1)
        if offset == 0:
            self.starts[base].add((alignment, name))
        if not name.startswith(('??_C@', '??_R')) or offset:
            return
        # These compiler-generated data contributions start with their COMDAT
        # label. Their full initialized section extent determines the next gap.
        self.ends[base].add((section['size'], name))

    def apply(self, emit):
        starts = sorted(self.starts)
        for start, records in self.ends.items():
            index = bisect_right(starts, start)
            if index == len(starts):
                continue
            following = starts[index]
            for size, name in records:
                end = start + size
                if end >= following or (name.startswith('??_C@') and following - end >= 4):
                    continue
                if any((end + align - 1) & -align == following for align, _ in self.starts[following]):
                    category = 'data.linker_padding' if end >= 0x3b4000 else 'rdata.linker_padding'
                    emit(end, bytes(following - end), category)
                    break


def import_alignment(recipes, emit):
    """The PE hint/name table aligns each name and hint pair to a WORD."""
    for row in recipes:
        for name, hint_rva in row['imports']:
            if hint_rva is None:
                continue
            end = hint_rva + 2 + len(name.encode('ascii')) + 1
            if end & 1:
                emit(end, bytes(1), 'rdata.linker_padding')
