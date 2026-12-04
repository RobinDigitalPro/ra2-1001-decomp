"""Choose public providers in the private link objects and preserve per-TU copies."""
from bisect import bisect_left
from collections import defaultdict
from dataclasses import dataclass
from pathlib import PurePosixPath
import re
import struct

from coffgen import read_symbols


@dataclass(frozen=True)
class Definition:
    obj: str
    symbol_index: int
    section: int
    value: int


class ProviderPlanner:
    def __init__(self, image_base, symbols):
        self.image_base = image_base
        self.symbols = symbols
        self.groups = defaultdict(list)
        self.expected_providers = {}
        self.tus = {}
        self.anchors = {}
        self.ranges = {}
        self.claims = defaultdict(list)

    def index_unit(self, obj, tu, data, claims):
        self.tus[obj] = tu
        anchors = []
        for claim in claims:
            if claim.get('section') and claim.get('link_symbol') and not claim.get('reason'):
                rva = int(claim['rva'], 16)
                anchors.append((claim['section'], rva))
                self.claims[(obj, claim['link_symbol'])].append(claim)
        self.anchors[obj] = sorted(anchors)
        addresses = [rva for sec, rva in anchors]
        self.ranges[obj] = (min(addresses), max(addresses)) if addresses else None
        for idx, name, value, section, storage, aux in read_symbols(data):
            if storage == 2 and (section > 0 or section == -1 or (section == 0 and value)):
                self.groups[name].append(Definition(obj, idx, section, value))

    def estimate(self, item):
        anchors = self.anchors[item.obj]
        if anchors:
            i = bisect_left(anchors, (item.section, -1))
            neighbors = anchors[max(0, i - 1):i + 1]
            return min(neighbors, key=lambda a: (abs(a[0] - item.section), a[1]))[1]
        match = re.fullmatch(r'TU_([0-9a-fA-F]+)', PurePosixPath(self.tus[item.obj]).stem, re.I)
        return int(match[1], 16) - self.image_base if match else None

    def rank(self, item, name, target):
        rows = self.claims[item.obj, name]
        rvas = [int(row['rva'], 16) for row in rows]
        extent = self.ranges[item.obj]
        estimate = self.estimate(item)
        unknown = 1 << 48
        if rows:
            return (0, target not in rvas, min(rvas), item.obj, item.symbol_index)
        if target is None:
            span_distance = 0
            order_distance = estimate if estimate is not None else unknown
        else:
            span_distance = max(0, extent[0] - target, target - extent[1]) if extent else unknown
            order_distance = abs(estimate - target) if estimate is not None else unknown
        # Strong definitions take priority over tentative COMMON declarations.
        # Among COMMON-only definitions, retain the largest required allocation.
        return (1, item.section == 0, -item.value if item.section == 0 else 0,
                span_distance, order_distance, item.obj, item.symbol_index)

    def decisions(self):
        edits = defaultdict(dict)
        retired, pins = [], []
        for name, group in sorted(self.groups.items()):
            if len(group) == 1:
                self.expected_providers[name] = group[0].obj
                continue
            entry = self.symbols.get(name)
            target = int(entry['address'], 16) - self.image_base if entry else None
            winner = min(group, key=lambda item: self.rank(item, name, target))
            self.expected_providers[name] = winner.obj
            winclaims = self.claims[winner.obj, name]
            winrvas = sorted({row['rva'] for row in winclaims}, key=lambda a: int(a, 16))
            owner_range = self.ranges[winner.obj]
            estimate = self.estimate(winner)
            if winclaims:
                reason = 'retained the emitting object with the claim'
            elif target is not None:
                reason = 'mapped address, nearest TU claim range and nearest section-order anchor'
            else:
                reason = 'no mapped address; earliest inferred original address from TU section neighbors or TU filename'
            for item in group:
                rows = self.claims[item.obj, name]
                if item == winner:
                    continue
                if rows:
                    if item.obj == winner.obj:
                        raise ValueError(f'multiple public records for {name} in {item.obj}')
                    # Changing the external name on this definition preserves references
                    # by COFF symbol index within the defining translation unit.
                    key = f'_p9_pin_{item.obj[1:6]}_{item.section}_{item.symbol_index}'
                    if key in self.groups:
                        raise ValueError(f'pin collides with existing public {key}')
                    for row in rows:
                        row['link_symbol'] = key
                    edits[item.obj][item.symbol_index] = ('pin', key)
                    self.expected_providers[key] = item.obj
                    pins.append(dict(name=name, object=item.obj, tu=self.tus[item.obj],
                                     rvas=[r['rva'] for r in rows], link_symbol=key,
                                     canonical_object=winner.obj, canonical_rvas=winrvas))
                else:
                    row = dict(name=name, object=item.obj, tu=self.tus[item.obj], section=item.section,
                               reason=reason, kept_object=winner.obj, kept_tu=self.tus[winner.obj],
                               claimed_rvas=winrvas, mapped_rva=hex(target) if target is not None else None,
                               kept_tu_claim_range=[hex(r) for r in owner_range] if owner_range else None,
                               kept_section_anchor_rva=hex(estimate) if estimate is not None else None)
                    if not winclaims and estimate is None and owner_range is None:
                        row['reason'] += '; no winning TU anchor available; deterministic manifest order'
                    edits[item.obj][item.symbol_index] = ('retire', row)
                    retired.append(row)
        return edits, retired, pins


def rewrite(data, edits):
    """Remove safe standalone COMDATs, localize other real definitions, merge COMMONs.

    All symbol table indices remain fixed. A removed COMDAT's public references
    become ordinary references to the canonical provider. A contribution with a
    live interior reference or an associative dependency keeps its local body.
    """
    out = bytearray(data)
    symoff, count = struct.unpack_from('<II', data, 8)
    strings = symoff + 18 * count
    symbols = read_symbols(data)
    by_id = {s[0]: s for s in symbols}
    section_records = {}
    publics = defaultdict(set)
    associative = set()
    for idx, name, value, section, storage, aux in symbols:
        if section > 0 and storage == 2:
            publics[section].add(idx)
        if section > 0 and storage == 3 and aux and not value:
            at = symoff + (idx + 1) * 18
            if struct.unpack_from('<H', data, symoff + idx * 18 + 14)[0] == 0:
                section_records[section] = at
                if data[at + 14] == 5:
                    parent = struct.unpack_from('<H', data, at + 12)[0]
                    associative.update((section, parent))
    lose = {idx for idx, (action, _) in edits.items() if action == 'retire'}
    removable = set()
    for section, defs in publics.items():
        flags = struct.unpack_from('<I', data, 20 + (section - 1) * 40 + 36)[0]
        if defs <= lose and flags & 0x1000 and section not in associative:
            removable.add(section)
    # A reference by section symbol or private label cannot be forwarded as a
    # reference to the external definition at offset zero in all cases.
    for source in range(1, struct.unpack_from('<H', data, 2)[0] + 1):
        at = 20 + 40 * (source - 1)
        relptr = struct.unpack_from('<I', data, at + 24)[0]
        nrel = struct.unpack_from('<H', data, at + 32)[0]
        for i in range(nrel):
            idx = struct.unpack_from('<I', data, relptr + 10 * i + 4)[0]
            dest = by_id[idx][3]
            if dest != source and dest in removable and idx not in lose:
                removable.remove(dest)
    for section in removable:
        at = 20 + 40 * (section - 1)
        # Give all excluded, zero-size headers the same name and flags.
        # LINK 6 diagnoses a discarded .text or .data with LNK4078 when its
        # exclusion flag differs from another contribution of the same name.
        out[at:at + 8] = b'.p9drop\0'
        struct.pack_into('<IIIIHHI', out, at + 16, 0, 0, 0, 0, 0, 0, 0x40100840)
        if section in section_records:
            aux = section_records[section]
            out[aux - 18:aux - 10] = b'.p9drop\0'
            out[aux:aux + 18] = bytes(18)
    pinned = {}
    for idx, (action, change) in edits.items():
        at = symoff + idx * 18
        _, name, value, section, _, _ = by_id[idx]
        if action == 'pin':
            pinned[name] = change
            struct.pack_into('<II', out, at, 0, len(out) - strings)
            out.extend(change.encode('ascii') + b'\0')
        elif section in removable or section == 0:
            struct.pack_into('<Ih', out, at + 8, 0, 0)
            change['action'] = 'drop COMDAT and forward public references' if section else 'resolve tentative COMMON to chosen provider'
        else:
            out[at + 16] = 3
            change['action'] = 'localize definition in private object'
    if pinned:
        for idx, name, value, section, storage, aux in symbols:
            if name in pinned and section == 0 and not value and storage == 2:
                at = symoff + idx * 18
                struct.pack_into('<II', out, at, 0, len(out) - strings)
                out.extend(pinned[name].encode('ascii') + b'\0')
    struct.pack_into('<I', out, strings, len(out) - strings)
    return out
