"""Explain ordered LINK placements and find local, testable stub replacements."""
import argparse
from bisect import bisect_left
from collections import Counter, defaultdict
from dataclasses import dataclass
from pathlib import Path
import struct
import sys

sys.dont_write_bytecode = True
from coffgen import read_symbols
from link import original_text, section_info
from mapcheck import load_json, number, object_name, owned, read_map


def code_label(value):
    # HTML code elements also accommodate backticks and pipes in VC6 symbols.
    from html import escape
    return "<code>" + escape(str(value)).replace("|", "&#124;") + "</code>"


def observed(slot, entries, base):
    candidates = entries.get(slot["link_symbol"], ())
    expected = owned(candidates, slot["object"])
    seen = expected if expected else list(candidates)
    if len(seen) == 1:
        return seen[0].va - base, seen[0].provider
    return None, None


def transitions(plan, entries, base):
    claims = {c["index"]: c for c in plan["claims"]}
    changes, unknown = [], []
    previous = None
    for slot in plan["slots"]:
        rva = number(slot["rva"])
        linked, provider = observed(slot, entries, base)
        if linked is None:
            unknown.append((rva, slot["link_symbol"]))
            previous = None
            continue
        delta = linked - rva
        if previous:
            before, prev_rva, prev_linked, prev_provider = previous
            old = prev_linked - prev_rva
            if old != delta:
                desc = f'{before["kind"]} {code_label(hex(prev_rva))} {code_label(before["link_symbol"])}'
                actual = linked - prev_linked
                planned = rva - prev_rva
                size = before["size"]
                align = claims[slot["index"]].get("alignment", 1) if slot["kind"] == "source" else 1
                align = align or 1
                padding = (-(prev_linked + size)) % align
                residual = actual - size - padding
                if object_name(prev_provider) != object_name(before["object"]):
                    cause = f'LINK selected {code_label(prev_provider)} in place of {code_label(before["object"])} for the preceding slot.'
                elif object_name(provider) != object_name(slot["object"]):
                    cause = f'LINK selected {code_label(provider)} in place of {code_label(slot["object"])} for this slot.'
                elif actual < 0:
                    cause = "The two mapped starts appear in reverse order."
                elif residual:
                    cause = f"The two mapped starts leave {residual:+d} B beyond the preceding COFF extent and required alignment. The map alone does not identify an intervening body or its TU."
                elif size != planned:
                    cause = f"The preceding contribution occupies {size} B against a {planned} B target interval."
                    if padding:
                        cause += f" The next start also requires {padding} B of alignment."
                else:
                    cause = f"LINK inserted {padding} B to align the next {align}-byte-aligned contribution."
                changes.append((rva, linked, old, delta, desc, f"Target span {planned} B, measured span {actual} B. {cause}"))
        elif delta:
            changes.append((rva, linked, None, delta, "No adjacent measurement",
                            "First measured start has a nonzero delta. An earlier adjacent start is unavailable."))
        previous = slot, rva, linked, provider
    return changes, unknown


@dataclass
class Body:
    name: str
    section: int
    data: bytes
    relocations: tuple

    def differences(self, original):
        if len(original) != len(self.data):
            return None
        offsets = []
        start = 0
        for stop in (*self.relocations, len(self.data)):
            for offset in range(start, stop):
                if self.data[offset] != original[offset]:
                    offsets.append(offset)
                    if len(offsets) > 8:
                        return offsets
            start = stop + 4
        return offsets


def original_bodies(data):
    """Read named COMDAT contributions from the compiler output before retirement."""
    headers = section_info(data)
    names = {}
    for _, name, value, section, storage, aux in read_symbols(data):
        # A function may carry an auxiliary function-definition record.
        if section in headers and storage in (2, 3) and value == 0 and not (storage == 3 and aux):
            names.setdefault(section, name)
    result = []
    for section, name in names.items():
        at, size, raw, flags = headers[section]
        if not (flags & 0x20 and flags & 0x1000 and raw and size):
            continue
        relptr = struct.unpack_from("<I", data, at + 24)[0]
        count = struct.unpack_from("<H", data, at + 32)[0]
        offsets = []
        for i in range(count):
            offset, _, kind = struct.unpack_from("<IIH", data, relptr + 10 * i)
            if kind not in (6, 0x14) or offset + 4 > size:
                break
            offsets.append(offset)
        else:
            result.append(Body(name, section, data[raw:raw + size], tuple(sorted(set(offsets)))))
    return result


def gap_candidates(plan, rows, symbols, index, objects, original):
    slots = plan["slots"]
    claims = {c["index"]: c for c in plan["claims"]}
    rows_by_index = {row["index"]: row for row in rows}
    start, text = original_text(original)
    anchors = [i for i, s in enumerate(slots) if s["kind"] == "source"
               and rows_by_index[s["index"]]["status"] in ("at_address", "drifted")]
    claimed_rvas = {number(row["rva"]) for row in rows}
    names = defaultdict(list)
    for name, item in symbols.items():
        if item["evidence"] in {"function_start", "aligned_start", "crt", "import_thunk"}:
            names[number(item["address"]) - number(plan["image_base"])].append(name)
    indexed = {number(e["rva"]): e for e in index["map"]}
    units = {u["tu"]: u for u in load_json(objects)["units"] if u.get("object") and u["returncode"] == 0}
    occupied = {(c["tu"], c.get("section")) for c in claims.values()}
    inspected = {}
    leads = []
    stats = Counter()
    for i, slot in enumerate(slots):
        if slot["kind"] != "stub":
            continue
        rva = number(slot["rva"])
        stats["stub"] += 1
        if rva in claimed_rvas:
            continue
        stats["unclaimed"] += 1
        pos = bisect_left(anchors, i)
        if pos == 0 or pos == len(anchors):
            continue
        left = claims[slots[anchors[pos - 1]]["index"]]
        right = claims[slots[anchors[pos]]["index"]]
        tu = left["tu"]
        if tu != right["tu"] or tu not in units:
            continue
        stats["bracketed"] += 1
        if tu not in inspected:
            raw = (objects.parent / units[tu]["object"]).read_bytes()
            inspected[tu] = original_bodies(raw)
        stub = slot["size"]
        limit = rva + stub
        if i + 1 < len(slots) and slots[i+1]["kind"] == "gap":
            limit += slots[i+1]["size"]
        labels = names[rva]
        exact, near, structural = [], [], []
        intervening = []
        for candidate in inspected[tu]:
            if (tu, candidate.section) in occupied:
                continue
            in_order = left["section"] < candidate.section < right["section"]
            if in_order:
                intervening.append(candidate)
            named = candidate.name in labels
            if not (in_order or named):
                continue
            size = len(candidate.data)
            fits = stub <= size <= limit-rva
            diff = candidate.differences(text[rva-start:rva-start+size]) if fits else None
            if diff == [] and (named or rva in indexed):
                exact.append((candidate, in_order, named))
            elif diff and len(diff) <= 8 and (named or (in_order and rva in indexed)):
                near.append((candidate, diff))
            elif named and in_order:
                structural.append(candidate)
        addresses = f'{left["rva"]} / {right["rva"]}'
        low, high = left["section"], right["section"]
        if exact:
            details = []
            for candidate, in_order, named in sorted(exact, key=lambda x:x[0].section):
                evidence = [f"{len(candidate.data)} B match outside {len(candidate.relocations)} relocation field(s)"]
                if named:
                    evidence.append("same mapped label")
                if in_order:
                    evidence.append(f"COFF section {low} < {candidate.section} < {high}")
                details.append(f"{code_label(candidate.name)} ({', '.join(evidence)})")
            leads.append((0, rva, stub, tu, addresses, " / ".join(details)))
        elif near:
            for c, diff in near:
                label = "mapped name" if c.name in labels else "indexed function start"
                locations = ", ".join(f"+{hex(offs)}" for offs in diff)
                detail = (f"{code_label(c.name)} ({label}, section {c.section}). {len(diff)} differing byte(s) "
                          f"({locations}) across {len(c.data)} B after masking {len(c.relocations)} relocation field(s). "
                          f"Available slot with fill {limit-rva} B.")
                leads.append((1, rva, stub, tu, addresses, detail))
        elif structural:
            for c in structural:
                detail = (f"{code_label(c.name)} has the mapped label and COFF section {low} < {c.section} < {high}. "
                          f"Compiled extent {len(c.data)} B, slot with fill {limit-rva} B. Check the implementation and relocations.")
                leads.append((3, rva, stub, tu, addresses, detail))
        elif stub <= 256 and rva in indexed:
            present = {c.name for c in inspected[tu]}
            absent = [n for n in labels if n not in present]
            if absent:
                detail = ", ".join(map(code_label, sorted(absent))) + " has an indexed start and a mapped name absent from this TU's named COMDATs."
                leads.append((2, rva, stub, tu, addresses, detail))
            elif not labels and not intervening and low < high:
                bracket = slots[anchors[pos - 1] + 1:anchors[pos]]
                if sum(item["kind"] == "stub" for item in bracket) == 1:
                    evidence = indexed[rva]["evidence"]
                    detail = (f"One indexed stub ({evidence}) lies between sections {low} and {high}. "
                              "No unclaimed named code COMDAT occurs between those sections in this TU. Function identity is open.")
                    leads.append((2, rva, stub, tu, addresses, detail))
    return sorted(leads), stats


def render(plan, rows, changes, unknown, leads, stats):
    totals = Counter(row["status"] for row in rows)
    lines = ["## Measured transitions", "",
             f"Across {len(plan['slots']):,} ordered source, stub and fill starts, {len(changes):,} adjacent delta changes or nonzero run starts were measured. "
             f"{len(unknown):,} starts lack a unique code-map entry. All addresses below are RVAs.", ""]
    if changes:
        lines += ["| Target | Linked | Old delta | New delta | Preceding slot | Measured cause |",
                  "|---:|---:|---:|---:|---|---|"]
        for rva, linked, old, delta, desc, cause in changes:
            old_text = "unavailable" if old is None else f"{old:+d}"
            lines.append(f"| {hex(rva)} | {hex(linked)} | {old_text} | {delta:+d} | {desc} | {cause} |")
        lines.append("")
    elif not unknown:
        lines += ["Every ordered start has the same zero displacement. Synthetic stubs reserve the known target intervals and can hide missing implementations from this metric.", ""]
    if unknown:
        lines += ["| Unmeasured ordered RVA | Order key |", "|---:|---|"]
        lines += [f"| {hex(rva)} | {code_label(key)} |" for rva,key in unknown]
        lines.append("")
    inconsistent = [c for c in plan["claims"] if c.get("extent_matches_nonrelocation_bytes") is False]
    lines += ["## What the link establishes about claims", "",
              f"{totals['at_address']:,} claims mapped at the target, {totals['drifted']:,} mapped elsewhere and "
              f"{totals['unplaceable']:,} lacked independent placement under mapcheck's object-and-name test. "
              f"The planner recorded {len(inconsistent):,} explicit nonrelocation extent check failures.", ""]
    if inconsistent:
        lines += ["| Claim | TU | Symbol |", "|---|---|---|"]
        lines += [f"| {r['rva']} | {code_label(r['tu'])} | {code_label(r['symbol'])} |" for r in inconsistent]
        lines.append("")
        lines += ["These rows need a byte/relocation or build-configuration check before changing a claim.", ""]
    lines += ["The order file supplies target order. A correct map placement corroborates occupancy and selected provider. It cannot establish retail source order, distinguish identical bodies or certify the targets of masked relocations.", "",
              "## Cheap gap candidates", "",
              f"Of {stats['stub']:,} synthetic function slots, {stats['unclaimed']:,} have no claim. "
              f"{stats['bracketed']:,} unclaimed slots lie between two independently mapped claims from the same source TU. "
              "The two anchor RVAs in each row identify that interval. An intervening retail TU or an inline copy can make the inferred TU ambiguous.", ""]
    headings = [
        ("Unclaimed compiled bodies matching retail", "Each body fits the indexed/stub extent including optional fill. All bytes outside four-byte DIR32/REL32 fields match retail. Recheck the relocation targets before filing a claim."),
        ("Near matches fitting the reserved interval", "These compiled bodies fit the target extent including optional fill, and differ in at most eight bytes outside relocation fields. Offsets are relative to the stub RVA. Check the masked relocation targets separately."),
        ("Small indexed gaps in the bracketed TU", "Each stub is at most 256 bytes. Either its mapped name is absent from the bracketed TU's code COMDATs, or a single unnamed stub lies between increasing anchor sections with no unused named code COMDAT between them."),
        ("Broader leads from mapped names and matching section order", "Each unclaimed object section lies between the two anchor sections and matches the retail symbol-map label. An interior index can split a function across stub slots. These entries establish a search location; repair cost is unknown. Shortest stubs appear first.")
    ]
    for level, (heading, explanation) in enumerate(headings):
        items = sorted((item for item in leads if item[0] == level), key=lambda item:(item[2], item[1]))
        lines += [f"### {heading} ({len(items)})", "", explanation, ""]
        if items:
            lines += ["| Stub RVA | Stub bytes | Inferred TU | Flanking source RVAs | Evidence |", "|---:|---:|---|---|---|"]
            for _, rva, size, tu, neighbors, detail in items:
                lines.append(f"| {hex(rva)} | {size} | {code_label(tu)} | {neighbors} | {detail} |")
            lines.append("")
    return "\n".join(lines) + "\n"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for option in ("plan", "map", "mapcheck", "symbols", "function-map", "objects", "original", "report"):
        parser.add_argument("--" + option, required=True, type=Path)
    args = parser.parse_args()
    plan, rows = load_json(args.plan), load_json(args.mapcheck)
    base, entries = read_map(args.map)
    if base != number(plan["image_base"]) or len(rows) != len(plan["claims"]):
        parser.error("map base or mapcheck claim count differs from plan")
    changes, unknown = transitions(plan, entries, base)
    leads, counts = gap_candidates(plan, rows, load_json(args.symbols), load_json(args.function_map), args.objects, args.original)
    args.report.write_text(render(plan, rows, changes, unknown, leads, counts), encoding="utf-8")
    print(f"{len(changes)} transitions, {len(unknown)} unmeasured starts, {len(leads)} leads")


if __name__ == "__main__":
    main()

