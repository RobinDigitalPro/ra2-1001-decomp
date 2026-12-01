"""level2_codetwin_audit.py - executed code-twin audit of the level-2 tree (end phase, AGENTS rule 22; GUIDE W39-W47).

Claude agent twins6, 2026-12-01 (twins5 proposal 4).  The code counterpart of W/tools/level2_datatwin_audit.py.

Question answered: when the tree is linked, does every CLAIMED caller reach the CLAIMED body at the retail address it is
bound to?  The claim check masks relocations and verifies that each operand symbol is bound to the retail address, but it
does not know which linked object DEFINES that symbol.  When a claimed caller calls / takes the address of a decoration
whose only linked definition is an UNCLAIMED body (a 1.006 / ra2-side twin) while that decoration is bound to a CLAIMED
RVA (whose claim has another decoration or lives in another TU), the claim is byte-exact yet the linked exe executes the
unclaimed body.  That is an "executed twin", the same execution risk as a data twin.

Usage (always `python -I`; compiles are sequential; nothing is linked or run):
  python -I W/tools/level2_codetwin_audit.py [--report CHECK_JSON] [--root TREE] [--symbols JSON] [--build DIR]
                                             [--out JSON] [--exclude JSON] [--aliases JSON] [--twins JSON]
                                             [--no-mtime-trust] [--recompile] [--unclaimed] [-v]
  --report   full check report (default: newest W/analysis/level2/reports/check_*.json).  Its claims (tu, symbol, rva) and
             their verified bindings (symbol -> retail address) are the input.
  --root     tree holding src/ (default P).  A scratch copy works the same way.
  --symbols  level2_symbols.json (default <root>/metadata/level2_symbols.json); fallback binding for a relocation target
             that the report did not bind (address of a data slot, ...).
  --build    object cache (default W/build/level2_codetwin_audit).  Object selection = level2_datatwin_audit.py
             (cache by include-closure key, else the check object when provably current, else a compile).
  --out      result JSON (default W/analysis/level2/codetwin_audit/audit_<report utc>.json).
  --exclude  link_exclude.json (default W/tools/level2_link/link_exclude.json): TUs that leave the link (GUIDE W33).
  --aliases  link_aliases.json (default W/tools/level2_link/link_aliases.json): undefined name -> defined name.
  --twins    optional remaining_twins.json (rows with 'twin' / 'claim' / 'rva'); rows are cross-referenced (in_list).
  --unclaimed  also list unclaimed callers that reach a twin (info only; class VIA_UNCLAIMED, not counted as risk).

Method (relocation scan over the link manifest = every tree TU minus link_exclude.json, link order = manifest order):
  * every external code definition (COFF storage 2 in a code section) is indexed; the linker's pick is the first object in
    manifest order (COMDAT pick-any); a static (storage 3) resolves inside its own object; an undefined name goes through
    the alias table.
  * caller = the function symbol owning the relocation (code sections, /Gy COMDATs).  A caller is claimed when (tu, symbol)
    is a claim of the report.  Data references: a data symbol bound by a claim (vtables ??_7, dispatch / dialog-proc
    tables) is a caller too; the retail slot target is read from GAME.EXE at its bound address + relocation offset.
  * bound address of a code target: the caller claim's report binding, else level2_symbols.json (data slots: GAME.EXE).
  * the target is OK when the linked definition (tu, symbol) is a claim at that retail rva.  Otherwise:
      EXEC_TWIN       linked definition is an UNCLAIMED body (another decoration) at a claimed rva            -> fix
      EXEC_XTU        same decoration as the claim, but the linker takes another TU's (unclaimed) copy          -> fix
                      unless sub 'same' (bytes + relocation targets identical: a COMDAT copy, benign)
      EXEC_ALIAS      undefined name resolved by the alias table to something other than the claim             -> fix
      UNRESOLVED      no linked definition and no alias (LNK2001; counted, not an execution twin)
    each EXEC row carries 'same' (twin bytes == claim bytes after relocation masking, and the same targets) or 'differs';
    'differs' is risk high, 'same' risk low (identical code executed, only the owner differs).
  * VIA_UNCLAIMED rows (with --unclaimed): an unclaimed caller reaching a twin at a claimed rva (info).
  * caller kinds: 'call' (REL32), 'addr' (DIR32 in code: function pointers, dialog procs), 'data' (a slot of a claim-bound table).
    A 'data' row means: the linker's pick of that table (first object in manifest order, e.g. the m85 copy of ??_7MPCooperative)
    holds an unclaimed method at a slot whose retail entry is a claimed rva.  It assumes the compiled table has the retail slot
    layout; a table with a different layout gives false rows (e.g. __purecall pairs) - confirm with link8's whole-vtable check.
  * COFF weak externals (storage 105: ??_E -> ??_G alternate names in vtables) are resolved through their default symbol.
  * PICKFIX (exec2, decision 2026-12-01): the final link runs `finallink.py --pickfix`, which retires every pick-any copy of a
    claimed public code COMDAT (selection 2 in the claim TU's object) whose SIZE differs from the claimed copy, so LINK keeps
    the claimed copy (split-TU `??_G` / header-inline picks that differ only by inlining).  The audit models that rule (off
    with --no-pickfix): resolution skips retired copies.  A row that is an execution twin without the rule and OK with it is
    class PICKFIX, risk 'resolved' (base_cls = the class without the rule); it is reported separately and never counted as
    high.  A row whose pick the rule changes but does not resolve is classified on the fixed pick ('pickfix_changed').
  * --compare PREV.json (exec2; vtpick2 proposal 6, coop2 proposal 5): groups only in this run are split into
      RECLASS     same retail address, another class (EXEC_TWIN -> EXEC_XTU, EXEC_XTU -> PICKFIX, ...), callers a subset
                  of PREV's callers at that address;
      MOVED_PICK  same class, twin decoration and retail, another defining object (a template COMDAT whose picked copy moved
                  to another object), callers a subset of PREV's;
      NEW         everything else (a real new group: a batch may add none).
    plus NEW_CALLER (a claimed caller at a retail address that PREV did not list there) and GONE groups.
  * stale aliases (exec2; twins7 proposal 4): every alias entry is checked against the linked objects:
      stale_target  the target decoration is defined by no linked object (a stale default after a rename: adds LNK2001);
      redundant     the alias name itself is now defined by a linked object (the entry is never used);
      unreferenced  no linked object references the alias name any more (the entry can be pruned).
  * tools2 (2026-12-01, link10 proposal 1 / port3 proposal 2): LINK ORDER.  The pick model (first definition wins, vtable
    picks) now follows the real strict link: --order finallink (default) sorts the TUs by finallink.py's key (min claimed rva
    of the TU incl. near-equal rows, tu; claimless TUs last at 1 << 40); --plan PLAN.json takes the exact object_order of a
    finallink link; --order manifest is the old tree order.  PICKFIX follows the tools2 finallink rule: a pick-any copy is
    retired when its size differs OR (same size) its relocation-masked bytes / relocation targets differ
    (comdat_signature); --pickfix-size-only models the old rule.  Side-by-side test: tools2 result/tools/test_codetwin_order.txt.
Output: one summary line and the JSON file (rows grouped by twin decoration with every caller).  Writes only --build, --out.
Runtime (2026-12-01, 560 TUs): 22-25 s with a warm cache; a fresh copy of the tree compiles every TU once (~3 min).
Baseline on P (report check_2026-12-01T113854Z): EXEC_TWIN 434, EXEC_XTU 349, EXEC_ALIAS 1, UNRESOLVED 4, high 122.
"""
import argparse, collections, datetime, json, os, struct, sys, time

sys.dont_write_bytecode = True
HERE = os.path.dirname(os.path.abspath(__file__))
P = r'D:\OneDrive - RDI\Coding\RedAlert2'
W = r'D:\CodexTemp\RedAlert2Temp'
for _p in (HERE, os.path.join(W, 'tools'), os.path.join(W, 'analysis', 'level2')):
    if _p not in sys.path:
        sys.path.insert(0, _p)
import level2_datatwin_audit as D   # noqa: E402  (object selection, GAME.EXE sections, tree TU order)
from coffmatch import Obj           # noqa: E402,F401

REL_DIR32, REL_DIR32NB, REL_REL32 = 0x06, 0x07, 0x14
SCN_COMDAT = 0x1000
TOOL_VERSION = 'exec2-1'
IMAGE = 0x400000


def is_code(ob, s):
    return s['section'] > 0 and bool(ob.sections[s['section'] - 1]['chars'] & 0x20)


def body(ob, s):
    """bytes of the function symbol s (its COMDAT section, or up to the next symbol), relocation-masked, + reloc targets."""
    sec = ob.sections[s['section'] - 1]
    later = sorted(x['value'] for x in ob.by_index.values() if x['section'] == s['section'] and x['value'] > s['value']
                   and x['storage'] in (2, 3) and not x['name'].startswith(('$', '.')))
    end = later[0] if later else sec['size']
    raw = bytearray(sec['raw'][s['value']:end])
    tg = []
    for off, idx, typ in sec['relocs']:
        if s['value'] <= off < end:
            for k in range(4):
                if off - s['value'] + k < len(raw):
                    raw[off - s['value'] + k] = 0
            tg.append((off - s['value'], ob.by_index[idx]['name']))
    return bytes(raw), tg


def code_comdats(ob):
    """{public name: (section, size, selection)} of the code COMDAT keys of one object (finallink.code_comdats on Obj)."""
    symptr = struct.unpack_from('<I', ob.data, 8)[0]
    sel, out = {}, {}
    for i, s in ob.by_index.items():
        if s['storage'] == 3 and s['value'] == 0 and s['section'] > 0 and ob.data[symptr + 18 * i + 17]:
            sel.setdefault(s['section'], ob.data[symptr + 18 * (i + 1) + 14])
    for i, s in ob.by_index.items():
        if s['storage'] == 2 and s['section'] > 0 and s['value'] == 0:
            sec = ob.sections[s['section'] - 1]
            if sec['chars'] & 0x20 and sec['chars'] & SCN_COMDAT:
                out.setdefault(s['name'], (s['section'], sec['size'], sel.get(s['section'])))
    return out


class Image:
    def __init__(self):
        self.raw = open(D.EXE, 'rb').read()
        self.secs = D.exe_sections()

    def sec(self, va):
        for nm, sva, vsz, rsz, rp in self.secs:
            if sva <= va < sva + max(vsz, rsz):
                return nm, sva, rsz, rp
        return None

    def dword(self, va):
        s = self.sec(va)
        if not s or va + 4 > s[1] + s[2]:
            return None
        return struct.unpack_from('<I', self.raw, s[3] + va - s[1])[0]

    def is_text(self, va):
        s = self.sec(va)
        return bool(s) and s[0].startswith('.text')


def comdat_signature(ob, sec_index):
    """tools2: (relocation-masked bytes, relocation targets) of one code COMDAT section; mirrors finallink.comdat_signature
    (externals by name; a static / section-symbol target is ('local', off, type, name), never equal across objects)."""
    sec = ob.sections[sec_index - 1]
    body = bytearray(sec['raw'][:sec['size']]) if sec['raw'] else bytearray(sec['size'])
    tg = []
    for off, idx, typ in sec['relocs']:
        body[off:off + 4] = b'\0\0\0\0'
        t = ob.by_index[idx]
        tg.append((off, typ, t['name']) if t['storage'] in (2, 105) else ('local', off, typ, t['name']))
    return bytes(body), tuple(tg)


def link_order(a, rep, objs):
    """tools2 (link10 proposal 1, port3 proposal 2): the object order of the real strict link.
      plan     : object_order of a finallink plan.json (--plan; exact);
      finallink: finallink.py's units.sort key (min claimed rva of the TU, tu), claimless TUs last (1 << 40); the claimed rvas
                 are the report's functions plus the near-equal rows (<root>/metadata/level2_near_equal.json, TU resolved by
                 basename as finallink.near_equal_rows does);
      manifest : the old order (tree order, D.tree_tus)."""
    tree = [tu for tu in D.tree_tus(os.path.abspath(a.root)) if tu in objs]
    if a.plan:
        plan = json.load(open(a.plan, encoding='utf-8'))
        order = [o['tu'] for o in plan['object_order'] if o['tu'] in objs]
        return order + [tu for tu in tree if tu not in set(order)]
    if a.order == 'manifest':
        return tree
    first = collections.defaultdict(lambda: 1 << 40)
    for f in rep['functions']:
        first[f['tu']] = min(first[f['tu']], int(f['rva'], 16))
    ne = os.path.join(a.root, 'metadata', 'level2_near_equal.json')
    if os.path.exists(ne):
        by_base = collections.defaultdict(list)
        for tu in tree:
            by_base[os.path.basename(tu).lower()].append(tu)
        for f in json.load(open(ne, encoding='utf-8'))['functions']:
            c = by_base.get(os.path.basename(f['tu']).lower(), [])
            if len(c) == 1:
                first[c[0]] = min(first[c[0]], int(f['rva'], 16))
    return sorted(tree, key=lambda tu: (first[tu], tu))


def audit(a, rep, objs, syms, aliases, twins):
    img = Image()
    stats = collections.Counter()
    order = link_order(a, rep, objs)
    stats['order_' + ('plan' if a.plan else a.order)] = 1
    claims = {(f['tu'], f['symbol']): int(f['rva'], 16) for f in rep['functions']}
    at_rva = collections.defaultdict(set)
    for (tu, s), r in claims.items():
        at_rva[r].add((tu, s))
    claim_names = collections.defaultdict(set)
    for (tu, s), r in claims.items():
        claim_names[s].add(r)
    bind = {}
    for f in rep['functions']:
        bind[(f['tu'], f['symbol'])] = {b['symbol']: int(b['address'], 16) for b in f.get('bindings', [])}
    data_bound = collections.defaultdict(set)       # data name -> {(retail va, claim tu, claim symbol)}
    for f in rep['functions']:
        for b in f.get('bindings', []):
            ad = int(b['address'], 16)
            if not img.is_text(ad):
                data_bound[b['symbol']].add((ad, f['tu'], f['symbol']))

    # linked definitions (manifest order, first wins)
    codedef, anydef = {}, {}
    for tu in order:
        ob = objs[tu]
        for s in ob.by_index.values():
            if s['storage'] == 2 and s['section'] > 0 and not s['name'].startswith(('.', '$')):
                anydef.setdefault(s['name'], (tu, s))
                if is_code(ob, s):
                    codedef.setdefault(s['name'], (tu, s))

    # PICKFIX model (finallink.pick_any_fix): claimed pick-any code COMDATs keep the claimed copy; other copies of another
    # size are retired.  anydef_fix = the linker's pick under that rule.
    comdats = {tu: code_comdats(objs[tu]) for tu in order}
    want = {}
    if a.pickfix:
        for f in rep['functions']:
            t = comdats.get(f['tu'], {}).get(f['symbol'])
            if t and t[2] == 2:
                want.setdefault(f['symbol'], (f['tu'], t[1], t[0]))
    sigs = {}

    def sig(tu, sec):
        if (tu, sec) not in sigs:
            sigs[(tu, sec)] = comdat_signature(objs[tu], sec)
        return sigs[(tu, sec)]

    def retire(tu, n):
        """tools2: finallink.pick_any_fix rule - another size, or (unless --pickfix-size-only) the same size with other
        relocation-masked bytes or relocation targets."""
        w = want.get(n)
        if not w or w[0] == tu or n not in comdats[tu]:
            return False
        if comdats[tu][n][1] != w[1]:
            return True
        return not a.pickfix_size_only and sig(tu, comdats[tu][n][0]) != sig(w[0], w[2])
    anydef_fix, retired = {}, collections.defaultdict(list)
    for tu in order:
        ob = objs[tu]
        for s in ob.by_index.values():
            if s['storage'] == 2 and s['section'] > 0 and not s['name'].startswith(('.', '$')):
                n = s['name']
                if retire(tu, n):
                    if tu not in retired[n]:
                        retired[n].append(tu)
                    continue
                anydef_fix.setdefault(n, (tu, s))
    stats['pickfix_want'] = len(want)
    stats['pickfix_retired_names'] = len(retired)

    def alias_of(n):
        v = aliases.get(n)
        return (v.get('target') if isinstance(v, dict) else v) if v else None

    weak = {}

    def weak_default(ob, s):
        """default symbol of a COFF weak external (storage 105, e.g. ??_E -> ??_G alternate names) or None"""
        k = id(ob)
        if k not in weak:
            symptr, nsym = struct.unpack_from('<II', ob.data, 8)
            m = {}
            for i, x in ob.by_index.items():
                if x['storage'] == 105:
                    tag = struct.unpack_from('<I', ob.data, symptr + 18 * (i + 1))[0]
                    m[i] = ob.by_index.get(tag)
            weak[k] = {id(x): m[i] for i, x in ob.by_index.items() if i in m}
        return weak[k].get(id(s))

    def resolve(tu, ob, s, depth=0, fix=False):
        """-> (def tu, def name, def symbol, via) or None; fix = with the PICKFIX rule"""
        defs = anydef_fix if fix else anydef
        if s['storage'] == 3 and s['section'] > 0:
            return tu, s['name'], s, 'static'
        n = s['name']
        if n in defs:
            dt, ds = defs[n]
            return dt, n, ds, 'extern'
        t = alias_of(n)
        if t and t in defs:
            dt, ds = defs[t]
            return dt, t, ds, 'alias'
        if s['storage'] == 105 and depth < 4:
            dflt = weak_default(ob, s)
            if dflt is not None:
                r = resolve(tu, ob, dflt, depth + 1, fix)
                if r:
                    return r[0], r[1], r[2], 'weak' if r[3] != 'alias' else 'alias'
        return None

    twin_rows = {}
    if twins:
        for r in twins:
            twin_rows.setdefault(r.get('twin'), r)

    cache_body = {}

    def bod(tu, s):
        k = (tu, s['name'], s['section'], s['value'])
        if k not in cache_body:
            cache_body[k] = body(objs[tu], s)
        return cache_body[k]

    def claim_sym(tu, name):
        ob = objs.get(tu)
        if not ob:
            return None
        for s in ob.by_index.values():
            if s['name'] == name and s['section'] > 0 and s['storage'] in (2, 3) and is_code(ob, s):
                return s
        return None

    rows = []
    for tu in order:
        ob = objs[tu]
        for si, sec in enumerate(ob.sections):
            if not sec['relocs']:
                continue
            code = bool(sec['chars'] & 0x20)
            owners = sorted([s for s in ob.by_index.values() if s['section'] == si + 1 and s['storage'] in (2, 3)
                             and not s['name'].startswith(('$', '.'))], key=lambda s: s['value'])
            if not owners:
                continue
            for off, idx, typ in sec['relocs']:
                ow = None
                for s in owners:
                    if s['value'] <= off:
                        ow = s
                    else:
                        break
                if ow is None:
                    continue
                tgt = ob.by_index[idx]
                tn = tgt['name']
                if tn.startswith(('.', '$', '??_C@', '__real@', '__imp_')):
                    continue
                kind, callers = None, []
                if code:
                    if (tu, ow['name']) in claims:
                        ad = bind[(tu, ow['name'])].get(tn)
                        if ad is None:
                            v = syms.get(tn)
                            try:
                                ad = int(v.get('address', ''), 16) if v else None
                            except ValueError:
                                ad = None
                        kind = 'call' if typ == REL_REL32 else 'addr'
                        callers = [('claim', tu, ow['name'], ad)]
                    elif a.unclaimed:
                        v = syms.get(tn)
                        try:
                            ad = int(v.get('address', ''), 16) if v else None
                        except ValueError:
                            ad = None
                        kind = 'call' if typ == REL_REL32 else 'addr'
                        callers = [('unclaimed', tu, ow['name'], ad)]
                else:
                    if ow['name'] in data_bound and typ in (REL_DIR32, REL_DIR32NB):
                        kind = 'data'
                        if ow['storage'] == 2 and anydef.get(ow['name'], (None,))[0] != tu:
                            continue           # the linker takes another object's copy of this data name
                        for (dva, ctu, cs) in sorted(data_bound[ow['name']]):
                            if ow['storage'] == 3 and ctu != tu:
                                continue       # a static of another object with the same name
                            rv = img.dword(dva + off - ow['value'])
                            callers.append(('data', ctu, '%s via %s' % (cs, ow['name']), rv))
                            break
                if not callers:
                    continue
                for (ck, ctu, cname, ad) in callers:
                    if ad is None or not img.is_text(ad):
                        continue
                    stats['refs_checked'] += 1
                    rva = ad - IMAGE
                    if rva not in at_rva:
                        stats['to_unclaimed_rva'] += 1
                        continue
                    here = at_rva[rva]
                    res0 = resolve(tu, ob, tgt)
                    res = resolve(tu, ob, tgt, fix=True) if a.pickfix else res0
                    if res and (res[0], res[1]) in here:
                        if res0 and (res0[0], res0[1]) in here:
                            stats['ok' if res[3] != 'alias' else 'ok_alias'] += 1
                            continue
                        # executed twin without the rule, the claimed copy with it: PICKFIX (resolved by the link step)
                        stats['pickfix_resolved_refs'] += 1
                        row = dict(caller_kind=ck, caller_tu=ctu, caller=cname, kind=kind, target=tn, retail=hex(ad),
                                   claims=sorted('%s|%s' % c for c in here), cls='PICKFIX', risk='resolved',
                                   def_tu=res[0], def_name=res[1], via=res[3], same=True,
                                   base_cls=('EXEC_XTU' if any(res0[1] == c[1] for c in here) else 'EXEC_TWIN')
                                   if res0 else 'UNRESOLVED',
                                   picked_without_rule=res0[0] if res0 else None,
                                   retired=list(retired.get(res[1], [])))
                        if ck == 'unclaimed':
                            row['cls'] = 'VIA_UNCLAIMED.PICKFIX'
                            row['risk'] = 'info'
                        row['in_list'] = bool(twin_rows.get(res[1]) or twin_rows.get(tn))
                        rows.append(row)
                        continue
                    row = dict(caller_kind=ck, caller_tu=ctu, caller=cname, kind=kind, target=tn, retail=hex(ad),
                               claims=sorted('%s|%s' % c for c in here))
                    if a.pickfix and res != res0:
                        row['pickfix_changed'] = dict(without_rule=res0[0] if res0 else None, with_rule=res[0] if res else None)
                    if not res:
                        row['cls'] = 'UNRESOLVED'
                    else:
                        dtu, dname, ds, via = res
                        row.update(def_tu=dtu, def_name=dname, via=via)
                        if via == 'alias':
                            row['cls'] = 'EXEC_ALIAS'
                        elif any(dname == c[1] for c in here):
                            row['cls'] = 'EXEC_XTU'
                        else:
                            row['cls'] = 'EXEC_TWIN'
                        if dname in claim_names and rva not in claim_names[dname]:
                            row['def_claimed_at'] = sorted(hex(r) for r in claim_names[dname])
                        # compare the executed body with the claimed body
                        same = None
                        if is_code(objs[dtu], ds):
                            for (cct, ccs) in sorted(here):
                                cs_ = claim_sym(cct, ccs)
                                if cs_ is not None:
                                    same = bod(dtu, ds) == bod(cct, cs_)
                                    if not same:
                                        b1, b2 = bod(dtu, ds), bod(cct, cs_)
                                        row['bytes_equal'] = b1[0] == b2[0]
                                    break
                        row['same'] = same
                    if ck == 'unclaimed':
                        row['cls'] = 'VIA_UNCLAIMED.' + row['cls']
                        row['risk'] = 'info'
                    elif row['cls'] == 'UNRESOLVED':
                        row['risk'] = 'link'
                    else:
                        row['risk'] = 'low' if row.get('same') else 'high'
                    tw = twin_rows.get(row.get('def_name')) or twin_rows.get(tn)
                    row['in_list'] = bool(tw)
                    rows.append(row)
    # group by executed definition
    groups = collections.OrderedDict()
    for r in sorted(rows, key=lambda r: (r['risk'] != 'high', r['cls'], r['retail'], r.get('def_name', r['target']))):
        k = (r['cls'], r.get('def_tu'), r.get('def_name', r['target']), r['retail'])
        g = groups.get(k)
        if not g:
            g = groups[k] = dict(cls=r['cls'], risk=r['risk'], retail=r['retail'], twin=r.get('def_name', r['target']),
                                 twin_tu=r.get('def_tu'), via=r.get('via'), claims=r['claims'], same=r.get('same'),
                                 in_list=r['in_list'], callers=[])
            for x in ('base_cls', 'picked_without_rule', 'retired', 'pickfix_changed'):
                if x in r:
                    g[x] = r[x]
        c = '%s %s:%s' % (r['kind'], r['caller_tu'], r['caller'])
        if c not in g['callers']:
            g['callers'].append(c)
        if r['risk'] == 'high' and g['risk'] != 'high':
            g['risk'] = 'high'
    # stale aliases (twins7 proposal 4)
    undef = set()
    for tu in order:
        for s in objs[tu].by_index.values():
            if s['storage'] in (2, 105) and s['section'] == 0:
                undef.add(s['name'])
    defs = anydef_fix if a.pickfix else anydef
    al = []
    for k in sorted(aliases):
        t = alias_of(k)
        flags = []
        if not t or t not in defs:
            flags.append('stale_target')
        if k in defs:
            flags.append('redundant')
        if k not in undef:
            flags.append('unreferenced')
        if flags:
            al.append(dict(alias=k, target=t, flags=flags))
    return list(groups.values()), rows, stats, al


def compare(groups, prev):
    """--compare: split the groups only in this run into RECLASS / MOVED_PICK / NEW; NEW_CALLER and GONE (exec2)."""
    key = lambda g: (g['cls'], g['twin_tu'], g['twin'], g['retail'])
    pk = {key(g): g for g in prev['twins']}
    by_rva = collections.defaultdict(list)
    for g in prev['twins']:
        by_rva[g['retail']].append(g)
    nk = {key(g): g for g in groups}
    out = dict(prev_utc=prev.get('utc'), prev_report=prev.get('report'), new=[], reclass=[], moved_pick=[], gone=[],
               new_caller=[], risk_change=[])
    for k, g in nk.items():
        pcall = {c for p in by_rva.get(g['retail'], []) for c in p['callers']}
        newc = sorted(set(g['callers']) - pcall)
        if newc and not g['cls'].startswith('VIA_'):
            out['new_caller'].append(dict(cls=g['cls'], twin=g['twin'], retail=g['retail'], callers=newc))
        if k in pk:
            if pk[k]['risk'] != g['risk']:
                out['risk_change'].append(dict(key=list(k), old=pk[k]['risk'], new=g['risk']))
            continue
        e = dict(cls=g['cls'], risk=g['risk'], twin=g['twin'], twin_tu=g['twin_tu'], retail=g['retail'])
        sub = not newc
        moved = [p for p in by_rva.get(g['retail'], []) if p['cls'] == g['cls'] and p['twin'] == g['twin']
                 and p['twin_tu'] != g['twin_tu'] and key(p) not in nk]
        other = [p for p in by_rva.get(g['retail'], []) if p['cls'] != g['cls'] and key(p) not in nk]
        if moved and sub:
            e['from_tu'] = moved[0]['twin_tu']
            out['moved_pick'].append(e)
        elif other and sub:
            e['from_cls'] = sorted({p['cls'] for p in other})
            out['reclass'].append(e)
        else:
            out['new'].append(e)
    for k, g in pk.items():
        if k not in nk:
            out['gone'].append(dict(cls=g['cls'], risk=g['risk'], twin=g['twin'], twin_tu=g['twin_tu'], retail=g['retail']))
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--report')
    ap.add_argument('--root', default=P)
    ap.add_argument('--symbols')
    ap.add_argument('--build', default=os.path.join(W, 'build', 'level2_codetwin_audit'))
    ap.add_argument('--out')
    ap.add_argument('--exclude', default=os.path.join(W, 'tools', 'level2_link', 'link_exclude.json'))
    ap.add_argument('--aliases', default=os.path.join(W, 'tools', 'level2_link', 'link_aliases.json'))
    ap.add_argument('--twins')
    ap.add_argument('--unclaimed', action='store_true')
    ap.add_argument('--no-pickfix', dest='pickfix', action='store_false',
                    help='do not model finallink --pickfix (pre-2026-12-01 classification)')
    ap.add_argument('--compare', help='previous audit JSON: report RECLASS / MOVED_PICK / NEW groups and NEW_CALLER')
    ap.add_argument('--order', choices=('finallink', 'manifest'), default='finallink',
                    help='tools2: object order of the pick model (default finallink = the real strict link; manifest = old)')
    ap.add_argument('--plan', help='tools2: finallink plan.json whose object_order is used (exact link order)')
    ap.add_argument('--pickfix-size-only', action='store_true',
                    help='tools2: model the old --pickfix rule (retire only copies of another size)')
    ap.add_argument('--no-mtime-trust', action='store_true')
    ap.add_argument('--recompile', action='store_true')
    ap.add_argument('-v', action='store_true')
    a = ap.parse_args()
    t0 = time.time()
    if not a.report:
        a.report = os.path.join(D.REPORTS, sorted(f for f in os.listdir(D.REPORTS) if f.startswith('check_') and f.endswith('.json'))[-1])
    rep = json.load(open(a.report, encoding='utf-8'))
    syms = json.load(open(a.symbols or os.path.join(a.root, 'metadata', 'level2_symbols.json'), encoding='utf-8'))
    aliases = json.load(open(a.aliases, encoding='utf-8')) if a.aliases and os.path.exists(a.aliases) else {}
    twins = json.load(open(a.twins, encoding='utf-8')) if a.twins else None
    log = (lambda m: print(m, flush=True)) if a.v else (lambda m: None)
    objs, origin, problems = D.gather_objects(a, rep, log)
    t1 = time.time()
    groups, rows, stats, stale = audit(a, rep, objs, syms, aliases, twins)
    t2 = time.time()
    cnt = collections.Counter(g['cls'] for g in groups)
    risk = collections.Counter('%s.%s' % (g['cls'], g['risk']) for g in groups)
    oc = collections.Counter(origin.values())
    res = dict(schema='level2_codetwin_audit_v1', tool=TOOL_VERSION, utc=datetime.datetime.utcnow().strftime('%Y-%m-%dT%H:%M:%SZ'),
               report=os.path.basename(a.report), root=os.path.abspath(a.root), counts=dict(cnt), risk=dict(risk),
               refs=dict(stats), objects=dict(oc), problems=problems,
               seconds=dict(objects=round(t1 - t0, 1), audit=round(t2 - t1, 1)), pickfix=bool(a.pickfix),
               aliases=dict(entries=len(aliases), flagged=stale), twins=groups, rows=rows)
    cmp_ = None
    if a.compare:
        cmp_ = res['compare'] = compare(groups, json.load(open(a.compare, encoding='utf-8')))
    outp = a.out or os.path.join(W, 'analysis', 'level2', 'codetwin_audit',
                                 'audit_%s.json' % rep['utc'].replace(':', '').replace('-', '')[:15])
    os.makedirs(os.path.dirname(os.path.abspath(outp)), exist_ok=True)
    json.dump(res, open(outp, 'w', encoding='utf-8'), indent=1, default=list)
    hi = sum(1 for g in groups if g['risk'] == 'high')
    claimed_callers = len({c for g in groups if not g['cls'].startswith('VIA_') and g['cls'] != 'PICKFIX' for c in g['callers']})
    sa = collections.Counter(f for x in stale for f in x['flags'])
    print('codetwin audit: ' + ' '.join('%s %d' % (c, cnt.get(c, 0)) for c in ('EXEC_TWIN', 'EXEC_XTU', 'EXEC_ALIAS', 'UNRESOLVED'))
          + (' PICKFIX %d (resolved by finallink --pickfix)' % cnt.get('PICKFIX', 0) if a.pickfix else ' (pickfix not modelled)')
          + (' VIA_UNCLAIMED %d' % sum(v for k, v in cnt.items() if k.startswith('VIA_')) if a.unclaimed else '')
          + ' | high %d (bodies differ), low %d (same bytes) | claimed callers %d' % (
              hi, sum(1 for g in groups if g['risk'] == 'low'), claimed_callers)
          + ' | refs checked %d ok %d ok_alias %d to unclaimed rva %d' % (
              stats['refs_checked'], stats['ok'], stats['ok_alias'], stats['to_unclaimed_rva'])
          + ' | objects ' + ', '.join('%s %d' % kv for kv in sorted(oc.items()))
          + ' | aliases %d: stale_target %d redundant %d unreferenced %d' % (
              len(aliases), sa['stale_target'], sa['redundant'], sa['unreferenced'])
          + (' | vs %s: NEW %d RECLASS %d MOVED_PICK %d NEW_CALLER %d GONE %d' % (
              os.path.basename(a.compare), len(cmp_['new']), len(cmp_['reclass']), len(cmp_['moved_pick']),
              len(cmp_['new_caller']), len(cmp_['gone'])) if cmp_ else '')
          + (' | PROBLEMS %d' % len(problems) if problems else '')
          + ' | %.0f s | %s' % (t2 - t0, outp))
    if a.v:
        for g in groups:
            if g['risk'] in ('high', 'low', 'resolved'):
                print('  %-10s %-4s %s %s [%s] <- %d: %s' % (g['cls'], g['risk'], g['retail'], g['twin'][:70], g['twin_tu'],
                                                          len(g['callers']), '; '.join(g['callers'][:3])[:200]))
        for x in stale:
            print('  ALIAS %-30s %s -> %s' % (','.join(x['flags']), x['alias'][:70], (x['target'] or '')[:70]))
        if cmp_:
            for kind in ('new', 'reclass', 'moved_pick', 'new_caller'):
                for e in cmp_[kind]:
                    print('  %-10s %s %s %s' % (kind.upper(), e.get('cls'), e['retail'], e['twin'][:80]))
    return 1 if problems else 0


if __name__ == '__main__':
    sys.exit(main())
