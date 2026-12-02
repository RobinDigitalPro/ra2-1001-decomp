#!/usr/bin/env python3
# Adapted from gibbo101/ra2-decomp tools/exelink/mapcheck.py, commit 308c005.
# Copyright (c) 2026 ra2-decomp contributors. SPDX-License-Identifier: MIT
"""Compare each input claim to the native LINK 6 map and the emitting object."""

import argparse
from collections import Counter, defaultdict
from dataclasses import dataclass
import hashlib
import json
from pathlib import Path
import re


SECTION = re.compile(r"^\s*([\da-f]{4}):([\da-f]{8})\s+([\da-f]{8})H\s+(\S+)\s+(\S+)", re.I)
PUBLIC = re.compile(r"^\s*([\da-f]{4}):([\da-f]{8})\s+(\S+)\s+([\da-f]{8})\s+(.+?)\s*$", re.I)
PREFERRED = re.compile(r"Preferred load address is\s+([\da-f]+)", re.I)


def load_json(path):
    return json.loads(path.read_text(encoding="utf-8-sig"))


def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def number(value):
    return int(value, 0) if isinstance(value, str) else value


def basename(name):
    return str(name or "").replace("\\", "/").rsplit("/", 1)[-1].casefold()


def object_name(name):
    return basename(name).removesuffix(".obj")


@dataclass(frozen=True)
class Entry:
    va: int
    provider: str


def read_map(path):
    text = path.read_text(encoding="latin-1")
    base = PREFERRED.search(text)
    if not base:
        raise ValueError("map lacks a preferred load address")
    code_ranges = defaultdict(list)
    entries = defaultdict(set)
    found_publics = False
    for line in text.splitlines():
        if "Publics by Value" in line:
            found_publics = True
            continue
        if not found_publics:
            section = SECTION.match(line)
            if section and section[5].upper() == "CODE":
                segment, start, size = (int(section[i], 16) for i in (1, 2, 3))
                code_ranges[segment].append((start, start + size))
            continue
        match = PUBLIC.match(line)
        if not match:
            continue
        segment, offset = (int(match[i], 16) for i in (1, 2))
        if any(start <= offset < end for start, end in code_ranges[segment]):
            # VC6 prints optional f/i flags before the Lib:Object field.
            provider = re.sub(r"^(?:(?:f|i)\s+)+", "", match[5], flags=re.I)
            entries[match[3]].add(Entry(int(match[4], 16), provider))
    if not entries:
        raise ValueError("no code symbols found in the LINK map")
    return int(base[1], 16), entries


def owned(candidates, obj):
    key = object_name(obj)
    return [c for c in candidates if key and object_name(c.provider) == key]


def claim_rows(manifest, plan, entries, image_base):
    planned = plan["claims"]
    if len(planned) != len(manifest):
        raise ValueError("plan and manifest have different claim counts")
    by_index = {p["index"]: p for p in planned}
    in_order = {s["index"] for s in plan["slots"] if s["kind"] == "source"}
    source_by_object = {object_name(p["object"]): p["tu"] for p in planned if p.get("object")}
    rows = []
    for index, f in enumerate(manifest):
        p = by_index.get(index)
        claimed = number(f["rva"])
        if p is None or number(p["rva"]) != claimed or any(p[k] != f[k] for k in ("tu", "symbol")):
            raise ValueError(f"claim {index} disagrees with its link plan")
        name = p.get("link_symbol")
        candidates = entries.get(name, set()) if name else set()
        own = owned(candidates, p.get("object"))
        r = {"index": index, "tu": f["tu"], "symbol": f["symbol"], "rva": hex(claimed),
             "link_symbol": name, "object": p.get("object"), "ordered": index in in_order,
             "plan_reason": p.get("reason"), "order_note": p.get("order_note"), "linked_rva": None, "delta": None,
             "provider": None, "status": "unplaceable", "reason": None}
        if len(own) == 1:
            entry = own[0]
            rva = entry.va - image_base
            r.update(linked_rva=hex(rva), delta=rva - claimed, provider=entry.provider,
                     status="at_address" if rva == claimed else "drifted")
        elif not p.get("object") or not name:
            r["reason"] = p.get("reason") or "no source definition in plan"
        elif not candidates:
            r["reason"] = "source symbol absent from code map"
        elif not own:
            r["reason"] = "LINK selected a different object"
        else:
            r["reason"] = "multiple addresses under this object and name"
        if candidates and len(own) != 1:
            r["map_candidates"] = [{"provider": e.provider, "rva": hex(e.va - image_base),
                                    "tu": source_by_object.get(object_name(e.provider))}
                                   for e in sorted(candidates, key=lambda x: (x.va, x.provider))]
        rows.append(r)
    # An unordered repeat of the very same input contribution cannot prove
    # independent placement of two claimed bodies. Preserve its observed address.
    contributions = defaultdict(list)
    for r in rows:
        if r["linked_rva"] is not None:
            contributions[(object_name(r["object"]), r["link_symbol"], r["linked_rva"])].append(r)
    for group in contributions.values():
        ordered = [r for r in group if r["ordered"]]
        if len({r["rva"] for r in group}) > 1:
            for r in group:
                if len(ordered) == 1 and r is ordered[0]:
                    continue
                r.update(status="unplaceable", reason="same source contribution claimed at multiple RVAs")
    native_names = defaultdict(list)
    for r in rows:
        if r["link_symbol"]:
            native_names[r["link_symbol"]].append(r)
    for group in native_names.values():
        if len({r["rva"] for r in group}) > 1:
            for r in group:
                r["other_claim_indices_for_link_name"] = [
                    other["index"] for other in group if other["rva"] != r["rva"]]
    return rows


def mark_regions(rows):
    """Start a new drift run after an exact/unplaced row or a delta change."""
    starts = []
    previous_delta = None
    for r in sorted(rows, key=lambda row: (number(row["rva"]), row["index"])):
        if r["status"] != "drifted":
            previous_delta = None
            continue
        if r["delta"] != previous_delta:
            starts.append(r)
            r["first_drift_in_region"] = True
        r["drift_region"] = len(starts)
        previous_delta = r["delta"]
    return starts


def layout_changes(slots, entries, base):
    """Compare adjacent measured /ORDER placements, including INT3 contributions."""
    changes = []
    previous = None
    missing = 0
    last_rva = -1
    for s in slots:
        rva = number(s["rva"])
        if rva < last_rva:
            raise ValueError("slot plan is out of RVA order")
        last_rva = rva
        candidates = entries.get(s["link_symbol"], set())
        # COMDAT selection can move the source to a different provider.
        # For layout, record the symbol chosen by LINK; claim credit still
        # requires the original provider in claim_rows.
        same = owned(candidates, s.get("object"))
        seen = same if same else list(candidates)
        if len(seen) != 1:
            missing += 1
            previous = None
            continue
        observed = seen[0].va - base
        delta = observed - rva
        if previous is None or delta != previous["delta"]:
            changes.append({"target_rva": hex(rva), "linked_rva": hex(observed),
                            "kind": s["kind"], "symbol": s["link_symbol"],
                            "delta": delta, "previous": previous})
        previous = {"target_rva": hex(rva), "kind": s["kind"], "symbol": s["link_symbol"],
                    "delta": delta, "size": s.get("size")}
    return changes, missing


def markdown(rows, starts, changes, missing_slots, inputs):
    tally = Counter(r["status"] for r in rows)
    placed = tally["at_address"] + tally["drifted"]
    lines = ["# Stub-link address check", "",
             f"The manifest contains **{len(rows):,} claims**. The LINK map places **{placed:,}** "
             f"in the claimed source object. Exact address matches account for **{tally['at_address']:,}**, "
             f"**{tally['drifted']:,}** have a different RVA, and **{tally['unplaceable']:,}** "
             "have no independently attributable placement.", "",
             "Each JSON row retains the input index, TU, symbol, claimed RVA and resulting map "
             "address when observed. Placement requires a code contribution with the expected public "
             "name and object. A selected copy in another object appears under `map_candidates`. "
             "A surviving unordered body can have a measured address.", "",
             "## First drift points", "",
             f"There are {len(starts):,} runs of drifted claims. In ascending (RVA, input index) "
             "order a run ends at an exact or unplaceable row or when the signed byte delta changes. "
             "All starts carry `first_drift_in_region: true` and a `drift_region` number in "
             "`mapcheck.json`.", ""]
    if starts:
        lines += [f"The first {min(12, len(starts))} runs begin here.", "",
                  "| Run | Claimed RVA | Linked RVA | Delta (bytes) | TU and symbol |",
                  "|---:|---:|---:|---:|---|"]
        for r in starts[:12]:
            lines.append(f"| {r['drift_region']} | {r['rva']} | {r['linked_rva']} | "
                         f"{r['delta']:+,} | {r['tu']} · `{r['symbol']}` |")
        lines.append("")
    transitions = [c for c in changes if c["delta"] != 0 or c["previous"] is not None]
    lines += [f"The ordered layout has {len(transitions):,} observed delta transitions or nonzero "
              f"run starts across source, stub and gap entries. {missing_slots:,} ordered entries "
              "could not be resolved uniquely in the code map.", ""]
    if transitions:
        lines += ["Changes in the ordered layout follow in original address order.", "",
                  "| Target RVA | Linked RVA | Delta | Preceding measured entry |",
                  "|---:|---:|---:|---|"]
        for c in transitions:
            p = c["previous"]
            label = f"{p['kind']} at {p['target_rva']} (`{p['symbol']}`)" if p else "No adjacent measurement"
            lines.append(f"| {c['target_rva']} | {c['linked_rva']} | {c['delta']:+,} | {label} |")
        lines.append("")
    unplaced = [r for r in rows if r["status"] == "unplaceable"]
    if unplaced:
        lines += ["## Claims without independent placement", ""]
        for reason, n in Counter(r["reason"] for r in unplaced).most_common():
            lines.append(f"- {n:,} — {reason}")
        lines += ["", "Filter `mapcheck.json` on `status == \"unplaceable\"` for every TU, "
                  "symbol and address, and on `plan_reason` and `order_note` for preparation conflicts.", ""]
    conflicts = defaultdict(list)
    for r in rows:
        if "other_claim_indices_for_link_name" in r:
            conflicts[r["link_symbol"]].append(r)
    if conflicts:
        lines += ["## Conflicting native symbol placements", "",
                  f"{sum(map(len, conflicts.values())):,} claims assign {len(conflicts):,} native "
                  "public names to multiple RVAs. Each group below competes for one public binding "
                  "in this link. Repeated inline copies or different linkage in the retail build "
                  "can also explain a conflict. The implicated input indices, objects, selected "
                  "providers and measured addresses are recorded per claim in `mapcheck.json`.", "",
                  "| Native public name | Claimed RVAs |", "|---|---|"]
        for symbol, group in conflicts.items():
            rvas = sorted({number(r["rva"]) for r in group})
            lines.append(f"| `{symbol}` | " + ", ".join(map(hex, rvas)) + " |")
        lines.append("")
    lines += ["## Reproduction fingerprints", "", "| Input | SHA-256 |", "|---|---|"]
    lines += [f"| {name} | `{value}` |" for name, value in inputs.items()]
    return "\n".join(lines) + "\n"


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--claims", type=Path, required=True, help="metadata/level2_functions.json")
    ap.add_argument("--plan", type=Path, required=True, help="stub-link plan.json")
    ap.add_argument("--map", type=Path, required=True, help="native LINK /MAP output")
    ap.add_argument("--json", type=Path, required=True, help="output, one row per manifest claim")
    ap.add_argument("--report", type=Path, help="write measurement tables as Markdown")
    args = ap.parse_args()
    plan = load_json(args.plan)
    base, entries = read_map(args.map)
    if base != number(plan["image_base"]):
        ap.error("image base in MAP and link plan disagree")
    rows = claim_rows(load_json(args.claims), plan, entries, base)
    starts = mark_regions(rows)
    changes, missing = layout_changes(plan["slots"], entries, base)
    args.json.write_text("[\n" + ",\n".join(json.dumps(r, ensure_ascii=False) for r in rows) +
                         "\n]\n", encoding="utf-8")
    if args.report:
        inputs = {p.name: sha(p) for p in (args.claims, args.plan, args.map)}
        args.report.write_text(markdown(rows, starts, changes, missing, inputs), encoding="utf-8")
    print(json.dumps({"claims": len(rows), "drift_regions": len(starts),
                      "statuses": dict(Counter(r["status"] for r in rows))}))


if __name__ == "__main__":
    main()
