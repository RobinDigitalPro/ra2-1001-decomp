"""level2_community_leads.py - find community rows that are EXACT for our open (near-equal) functions.

Run after every level2_refs_update.py (AGENTS rule 10, standing port routine; port1 proposal 3, 2026-12-01).

usage: python -I level2_community_leads.py [--all-open FILE] [--out P/docs/level2/community_leads_<utc>.md]
  Reads (read only, nothing inside the checkouts is executed):
    P/metadata/level2_near_equal.json                          our open functions (rva, symbol)
    <refs>/meastes_redalert2-decomp/manifests/provenance.csv   RA2 rows: class a = exact (note says whether calibration was used)
    <refs>/gibbo101_ra2-decomp/data/manifest.csv               YR 1.001 rows: every row is a matched function
  --all-open FILE   optional extra JSON list [{"rva", "symbol"}] of other open functions to look up
  Matching key: the mangled symbol; for a demangled "Class::Name" entry the prefix "?Name@Class@@" is used.
  Output: one line per open function with the community hits (unit / entry / class / calibration / judgment / source),
  written to --out (default P/docs/level2/community_leads_<utc>.md) and printed.
A hit is a LEAD, not a match: a port agent must still compile it under our headers and gate the whole TU (YR / 1.006 bodies
often differ from 1.001; meastes count_calibrated or judgment rows are kind-2 / end phase only).
"""
import argparse, csv, datetime, json, os, re

P = r'D:\OneDrive - RDI\Coding\RedAlert2'
REFS = r'D:\CodexTemp\RedAlert2Temp\analysis\references_gpl_20261118'


def key_of(sym):
    if sym.startswith('?'):
        return sym
    m = re.match(r'^(\w+)::(\w+)$', sym)
    return '?%s@%s@@' % (m.group(2), m.group(1)) if m else sym


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--all-open')
    ap.add_argument('--out')
    a = ap.parse_args()
    ne = json.load(open(os.path.join(P, 'metadata', 'level2_near_equal.json'), encoding='utf-8'))['functions']
    items = [(r['rva'], r['symbol']) for r in ne]
    if a.all_open:
        items += [(r['rva'], r['symbol']) for r in json.load(open(a.all_open, encoding='utf-8'))]
    mrows = list(csv.DictReader(open(os.path.join(REFS, 'meastes_redalert2-decomp', 'manifests', 'provenance.csv'),
                                     encoding='utf-8', errors='replace')))
    grows = list(csv.DictReader(open(os.path.join(REFS, 'gibbo101_ra2-decomp', 'data', 'manifest.csv'),
                                     encoding='utf-8', errors='replace')))
    lines = ['# Community leads %s' % datetime.datetime.utcnow().strftime('%Y-%m-%dT%H%MZ'), '',
             'Open functions (level2_near_equal.json%s) against meastes provenance.csv (class a = exact) and gibbo manifest.csv.'
             % (' + ' + a.all_open if a.all_open else ''), '']
    for rva, sym in items:
        k = key_of(sym)
        mh = [r for r in mrows if r['symbol'].startswith(k)]
        gh = [r for r in grows if r['symbol'].startswith(k)]
        lines.append('- %s %s' % (rva, sym))
        for r in mh:
            cal = re.search(r'Calibration used: (\w+)', r.get('note', ''))
            lines.append('  - meastes %s %s class %s, calibration %s%s; source: %s' % (
                r['unit'], r['entry'], r['class'], cal.group(1) if cal else '?',
                ', JUDGMENT ' + r['judgment'][:120] if r.get('judgment') else '', r.get('text_source', '')[:160]))
        for r in gh:
            lines.append('  - gibbo (YR 1.001) %s size %s %s' % (r['address'], r['size'], r['source']))
        if not mh and not gh:
            lines.append('  - no community row')
    out = a.out or os.path.join(P, 'docs', 'level2', 'community_leads_%s.md' % datetime.datetime.utcnow().strftime('%Y-%m-%dT%H%MZ'))
    open(out, 'w', encoding='utf-8').write('\n'.join(lines) + '\n')
    print('\n'.join(lines))
    print('written', out)


if __name__ == '__main__':
    main()
