"""res_verify.py - verify our own .res against retail (GAME.EXE) or against the neutral manifest, leaf by leaf.

GPL-3.0-or-later, part of the RA2 1.001 reconstruction build tools.  build_game.py runs the same checks on every build
(manifest) and in its verification (against GAME.EXE); this script checks a .res by hand.

Checks per leaf (type, id, language):
  present      the leaf exists in both and no extra leaf exists
  size         byte size equal
  structure    (retail mode) the content spans are at the same offsets and every byte outside them is identical; and
               the functional skeleton is equal (res_lib.structure: dialog header / font / every control's id, class, style,
               extended style, help id, geometry, text LENGTH; group entries; bitmap headers + hotspot; menu ids / flags / text
               lengths; version tree with fixed info, keys, value lengths, translation)
  differs      (only with GAME.EXE or a retail .res) every text / pixel payload of ours differs from the retail payload in
               the same slot, and no non-empty text of ours equals any retail text anywhere (nothing copied)

Usage
  python -I res_verify.py --res OWN.res --manifest manifest.json [--game GAME.EXE | --retail-res RETAIL.res] [--md OUT.md]
      [--json OUT.json]
      without --game / --retail-res: type / id / lang / size / structure hash against the manifest (no retail content needed)
  python -I res_verify.py --write-manifest manifest.json (--game GAME.EXE | --retail-res RETAIL.res)
      writes the neutral manifest: per leaf type, id, lang, size and the sha256 of the skeleton (no text, no pixels)
Exit status 0 = every check passed.  The tool only reads its inputs and writes --md / --json / --write-manifest.
"""
import argparse
import json
import os
import sys
from pathlib import Path

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import res_lib as R  # noqa: E402


def load_retail(a):
    if a.game:
        return R.pe_resources(Path(a.game).read_bytes())
    if a.retail_res:
        return R.parse_res(Path(a.retail_res).read_bytes())
    return None


def kstr(k):
    return '%s/%s/%s' % (R.TYPE_NAMES.get(k[0], k[0]), k[1], hex(k[2]))


def manifest_rows(leaves):
    rows = []
    for lf in leaves:
        sk, _ = R.structure(lf)
        rows.append(dict(type=lf['type'], type_name=R.TYPE_NAMES.get(lf['type'], str(lf['type'])), id=lf['name'],
                         lang=lf['lang'], size=len(lf['data']), structure_sha256=R.skeleton_hash(sk)))
    rows.sort(key=lambda r: (str(r['type']), str(r['id']), r['lang']))
    return rows


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--res')
    ap.add_argument('--manifest')
    ap.add_argument('--game')
    ap.add_argument('--retail-res')
    ap.add_argument('--write-manifest')
    ap.add_argument('--md')
    ap.add_argument('--json')
    a = ap.parse_args()
    retail = load_retail(a)
    if a.write_manifest:
        if retail is None:
            raise SystemExit('--write-manifest needs --game or --retail-res')
        rows = manifest_rows(retail)
        m = dict(schema='ra2_1001_res_manifest_v1',
                 note='Neutral manifest of the retail GAME.EXE 1.001 resource leaves: type, id, language, byte size and the sha256 '
                      'of the functional skeleton (res_lib.structure).  Contains no retail text, pixel or resource bytes.',
                 leaves=len(rows), total_bytes=sum(r['size'] for r in rows), rows=rows)
        Path(a.write_manifest).write_text(json.dumps(m, indent=1) + '\n', 'ascii', newline='\n')
        print('manifest: %d leaves, %d bytes' % (m['leaves'], m['total_bytes']))
        return
    if not a.res:
        raise SystemExit('--res is required')
    own = R.parse_res(Path(a.res).read_bytes())
    ok_all = True
    om = {R.leaf_key(x): x for x in own}
    res = dict(own_res=str(a.res), mode='retail' if retail is not None else 'manifest', rows=[])
    if retail is not None:
        rm = {R.leaf_key(x): x for x in retail}
        retail_texts = set()
        for x in retail:
            _, pay = R.structure(x)
            retail_texts |= {p for p in pay if isinstance(p, str) and p}
        keys = sorted(set(rm) | set(om), key=lambda k: (str(k[0]), str(k[1]), k[2]))
        for k in keys:
            row = dict(leaf=kstr(k), present=k in rm and k in om)
            if row['present']:
                ro, rr = om[k], rm[k]
                sko, payo = R.structure(ro)
                skr, payr = R.structure(rr)
                sp_o, sp_r = R.payload_spans(ro), R.payload_spans(rr)
                row.update(size=len(ro['data']), size_equal=len(ro['data']) == len(rr['data']),
                           structure_equal=sko == skr and sp_o == sp_r and R.outside_spans_equal(ro['data'], rr['data'], sp_r))
                same_slot = [i for i, (p, q) in enumerate(zip(payo, payr)) if p == q]
                copied = [p for p in payo if isinstance(p, str) and p in retail_texts]
                row.update(payloads=len(payo), content_differs=not same_slot and not copied and len(payo) == len(payr),
                           same_slot=len(same_slot), copied_texts=len(copied))
                if k[0] in (14, 12):                    # group directories hold only ids / sizes: no creative payload
                    row['content_differs'] = None
                    row['note'] = 'directory only (no content)'
            ok = row['present'] and row.get('size_equal') and row.get('structure_equal') and row.get('content_differs') in (True, None)
            row['ok'] = bool(ok)
            ok_all &= bool(ok)
            res['rows'].append(row)
    else:
        if not a.manifest:
            raise SystemExit('need --manifest (or --game / --retail-res)')
        man = json.loads(Path(a.manifest).read_text('ascii'))
        mm = {(r['type'], r['id'], r['lang']): r for r in man['rows']}
        keys = sorted(set(mm) | set(om), key=lambda k: (str(k[0]), str(k[1]), k[2]))
        for k in keys:
            row = dict(leaf=kstr(k), present=k in mm and k in om)
            if row['present']:
                sk, _ = R.structure(om[k])
                row.update(size=len(om[k]['data']), size_equal=len(om[k]['data']) == mm[k]['size'],
                           structure_equal=R.skeleton_hash(sk) == mm[k]['structure_sha256'], content_differs='n/a (no GAME.EXE)')
            row['ok'] = bool(row['present'] and row.get('size_equal') and row.get('structure_equal'))
            ok_all &= row['ok']
            res['rows'].append(row)
    res['leaves'] = len(res['rows'])
    res['passed'] = sum(r['ok'] for r in res['rows'])
    res['ok'] = bool(ok_all)
    res['own_total_bytes'] = sum(len(x['data']) for x in own)
    if a.json:
        Path(a.json).write_text(json.dumps(res, indent=1) + '\n', 'ascii', newline='\n')
    if a.md:
        L = ['| leaf (type/id/lang) | size | size equal | structure equal | content differs | ok |', '|---|---:|---|---|---|---|']
        for r in res['rows']:
            cd = r.get('content_differs')
            cd = 'n/a (directory)' if cd is None and r.get('note') else cd
            L.append('| %s | %s | %s | %s | %s | %s |' % (r['leaf'], r.get('size', '-'), r.get('size_equal', '-'),
                                                         r.get('structure_equal', '-'), cd, 'PASS' if r['ok'] else 'FAIL'))
        Path(a.md).write_text('\n'.join(L) + '\n', 'ascii', newline='\n')
    print('%s mode: %d/%d leaves pass, own total %d bytes -> %s' % (res['mode'], res['passed'], res['leaves'],
                                                                    res['own_total_bytes'], 'OK' if ok_all else 'FAIL'))
    for r in res['rows']:
        if not r['ok']:
            print('  FAIL', json.dumps(r))
    sys.exit(0 if ok_all else 1)


if __name__ == '__main__':
    main()
