"""level2_apply_batch.py - apply a Claude agent's batch_all to P (end-phase integration route, 2026-12-01).

usage: python -I level2_apply_batch.py apply <agent>     e.g. apply names2 (reads W/analysis/level2/claude_agents/<agent>/result/batch_all)
       python -I level2_apply_batch.py restore <agent>   restore P from W/analysis/level2/backups/<agent>_batch_all

batch_all format: per changed file (src/... or, since repack2 2026-12-01, metadata/... other than level2_functions/symbols) a folder <flattened P path>/ with edits.json ([[old, new], ...]) + the agent's full file;
files.txt (P-relative or absolute paths); optional new_files/ + new_files.txt; deleted_files.txt; claim_moves.json
({rva: {old_tu, old_symbol, new_tu, new_symbol}}); symbol_additions.json; symbol_removals_proposed.json.
Computes everything first, writes at the end. CRLF-aware; each old text must occur exactly once; the result must equal the agent's
full file. Full backup; refuses to run twice for one agent. Symbol removals only where another key stays at the address, or when the entry has "force_unused": true and "gate_report": <the agent gate report run with the key removed> (the full check afterwards is the proof).
ALWAYS run the full check afterwards (python -I W/tools/level2_check.py); a not_matched claim after a removal means a removed
symbol key is still used: restore that key from the backup (names1: ?SourceName@@3QBQBDB).
Derived from the per-agent scratch scripts apply_link6 / link7 / names1.
"""
import json, os, shutil, sys
P = r'D:/OneDrive - RDI/Coding/RedAlert2'
W = r'D:/CodexTemp/RedAlert2Temp'
AGENT = sys.argv[2]
R = W + r'/analysis/level2/claude_agents/' + AGENT + r'/result/batch_all'
B = W + r'/analysis/level2/backups/' + AGENT + r'_batch_all'
SYM = 'metadata/level2_symbols.json'; FUN = 'metadata/level2_functions.json'
GEN = {}
if sys.argv[1] == 'restore':
    for root, _, files in os.walk(os.path.join(B, 'P')):
        for f in files:
            src = os.path.join(root, f); shutil.copy2(src, os.path.join(P, os.path.relpath(src, os.path.join(B, 'P'))))
    for root, _, files in os.walk(os.path.join(B, 'W')):
        for f in files:
            src = os.path.join(root, f); shutil.copy2(src, os.path.join(W, os.path.relpath(src, os.path.join(B, 'W'))))
    cf = os.path.join(B, 'created.txt')
    if os.path.exists(cf):
        for rel in open(cf, encoding='utf-8').read().split():
            if os.path.exists(os.path.join(P, rel)): os.remove(os.path.join(P, rel))
    print('restored'); sys.exit()
assert not os.path.exists(B), 'backup exists: refuse to run twice'
rd = lambda p: open(p, 'rb').read().decode('latin-1')
def apply_edits(t, eds, want, label):
    crlf = '\r\n' in t
    for o, n in eds:
        if crlf and '\r\n' not in o: o, n = o.replace('\n', '\r\n'), n.replace('\n', '\r\n')
        c = t.count(o)
        if c != 1: raise SystemExit('refused: %s old text occurs %d times: %r' % (label, c, o[:80]))
        t = t.replace(o, n, 1)
    if t.replace('\r', '') != want.replace('\r', ''): raise SystemExit('refused: %s differs from the agent file' % label)
    return t
files = [l.strip().replace(chr(92), '/') for l in open(os.path.join(R, 'files.txt'), encoding='utf-8') if l.strip()]
def norm(f):
    f = f.replace(chr(92), '/')
    return f[len(P) + 1:] if f.lower().startswith(P.lower() + '/') else f
files = [norm(f) for f in files]
by_folder = {f.replace('/', '_'): f for f in files}
plan = []
for d in sorted(os.listdir(R)):
    if not d.startswith(('src_', 'metadata_')) or not os.path.isdir(os.path.join(R, d)): continue
    rel = by_folder[d]
    assert rel not in (FUN, SYM), 'level2_functions/symbols change only through claim_moves / symbol_additions: ' + rel   # repack2 2026-12-01
    fp = os.path.join(P, rel); assert os.path.isfile(fp), rel
    full = [f for f in os.listdir(os.path.join(R, d)) if f not in ('edits.json', 'claims_renamed.json')][0]
    plan.append((rel, fp, apply_edits(rd(fp), json.load(open(os.path.join(R, d, 'edits.json'), encoding='utf-8')), rd(os.path.join(R, d, full)), rel)))
assert len(plan) == len(files), (len(plan), len(files))
deleted = [norm(l.strip()) for l in open(os.path.join(R, 'deleted_files.txt'), encoding='utf-8') if l.strip()] if os.path.exists(os.path.join(R, 'deleted_files.txt')) else []
for rel in deleted: assert os.path.isfile(os.path.join(P, rel)), rel
gplan = []
for tgt, (src, mode) in GEN.items():
    fp = os.path.join(W, tgt); assert os.path.isfile(fp), tgt
    if mode == 'full': gplan.append((tgt, fp, rd(os.path.join(R, 'generators', src))))
    else:
        g = os.path.join(R, 'generators', src); full = [f for f in os.listdir(g) if f != 'edits.json'][0]
        gplan.append((tgt, fp, apply_edits(rd(fp), json.load(open(os.path.join(g, 'edits.json'), encoding='utf-8')), rd(os.path.join(g, full)), tgt)))
F = json.load(open(os.path.join(P, FUN), encoding='utf-8'))
moves = json.load(open(os.path.join(R, 'claim_moves.json'), encoding='utf-8'))
idx = {}
for f in F: idx.setdefault((f['rva'], f['tu'], f['symbol']), []).append(f)
n = 0
for rva, m in moves.items():
    hits = idx.get((rva, m['old_tu'], m['old_symbol']), []); assert len(hits) == 1, (rva, m)
    h = hits[0]
    if m.get('new_name'): h['name'] = m['new_name']
    elif h.get('name') == h['symbol']: h['name'] = m['new_symbol']
    h['tu'] = m['new_tu']; h['symbol'] = m['new_symbol']; n += 1
left = [f for f in F if f['tu'] in deleted]; assert not left, ('claims left in deleted files', len(left))
S = json.load(open(os.path.join(P, SYM), encoding='utf-8')); dr = 0
for k, v in json.load(open(os.path.join(R, 'symbol_additions.json'), encoding='utf-8')).items():
    if k in S: assert S[k]['address'] == v['address'], k
    else: S[k] = v; dr += 1
rm = 0
byaddr = {}
for k, v in S.items(): byaddr.setdefault(v.get('address'), set()).add(k)
prop = json.load(open(os.path.join(R, 'symbol_removals_proposed.json'), encoding='utf-8'))
for k, v in prop.items():
    if k in S and S[k]['address'] == v['address'] and ((byaddr.get(v['address'], set()) - set(prop)) or (v.get('force_unused') and v.get('gate_report'))): del S[k]; rm += 1   # 2026-12-01 wonline1 P2: force_unused needs the agent's gate report run with the key removed
print('symbol removals', rm, 'of', len(prop))
NEW = [norm(l.strip()) for l in open(os.path.join(R, 'new_files.txt'), encoding='utf-8') if l.strip()] if os.path.exists(os.path.join(R, 'new_files.txt')) else []
for rel in NEW:
    assert os.path.isfile(os.path.join(R, 'new_files', rel)), rel
    assert not os.path.exists(os.path.join(P, rel)), 'exists: ' + rel
# write phase
for rel in [p[0] for p in plan] + deleted + [FUN, SYM]:
    dst = os.path.join(B, 'P', rel); os.makedirs(os.path.dirname(dst), exist_ok=True); shutil.copy2(os.path.join(P, rel), dst)
for tgt, fp, t in gplan:
    dst = os.path.join(B, 'W', tgt); os.makedirs(os.path.dirname(dst), exist_ok=True); shutil.copy2(fp, dst)
json.dump(F, open(os.path.join(P, FUN), 'w', encoding='utf-8'), indent=1)
json.dump(S, open(os.path.join(P, SYM), 'w', encoding='utf-8'), indent=1)
for rel, fp, t in plan: open(fp, 'wb').write(t.encode('latin-1'))
for tgt, fp, t in gplan: open(fp, 'wb').write(t.encode('latin-1'))
for rel in deleted: os.remove(os.path.join(P, rel))
os.makedirs(B, exist_ok=True)
open(os.path.join(B, 'created.txt'), 'w', encoding='utf-8').write(chr(10).join(NEW))
for rel in NEW:
    os.makedirs(os.path.dirname(os.path.join(P, rel)), exist_ok=True); shutil.copy2(os.path.join(R, 'new_files', rel), os.path.join(P, rel))
print('created', len(NEW))
print('applied', len(plan), 'files; deleted', len(deleted), '; claims moved', n, '; symbols added', dr, '; generators', len(gplan))
