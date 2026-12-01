"""level2_datacheck.py - initialised-data CONTENT check of the level-2 tree against GAME.EXE (end phase, AGENTS rule 22).

Claude agent data5, 2026-12-01.  Code claims are byte-exact, but the data they read decides behaviour too: a wrong table value
is a gameplay difference that level2_check does not see when the defining TU has no claim that references the object
(EventLength, PlayerColorTable, _AUD_system_master were found this way by repack1).

Question answered: for every initialised .data / .rdata object that a tree object DEFINES and that maps to a retail address,
are its bytes the bytes of GAME.EXE?  Relocated pointer fields are not compared as bytes: each is resolved to its target
(symbol + addend -> retail address) and the retail dword must point there.

Usage (always `python -I`; one run at a time, compiles are sequential):
  python -I W/tools/level2_datacheck.py [--report CHECK_JSON] [--root TREE] [--build DIR] [--out JSON] [--md MD]
                                        [--exclude JSON] [--skip JSON] [--link DIR] [--recompile] [--no-mtime-trust] [-v]
  --report  full check report (default: newest W/analysis/level2/reports/check_*.json).  Its claim bindings give the retail
            addresses (per TU for statics / COMDAT copies, global otherwise); its objects are reused where provably current.
  --root    tree holding src/ and metadata/ (default P).  A scratch copy works the same way: unchanged TUs come from the cache,
            changed ones are compiled.
  --build   object cache (default W/build/level2_datacheck).  Object selection is level2_datatwin_audit.gather_objects
            (cache key = flags + the TU's whole project include closure; then the check object; then CL.EXE / UASM).
            Nothing else is written there.
  --out     result JSON (default W/analysis/level2/datacheck/datacheck_<report utc>.json); --md a readable report next to it.
  --exclude link_exclude.json (default W/tools/level2_link/link_exclude.json): TUs that leave the link.
  --skip    extra skip regions [{rva, length, class, what}] (class 'repack' or 'build_stamp').  Built in: every entry of
            <root>/metadata/level2_repack_patches.json, the repack literal 0x3bd334 (repack1 REPACK_DIFF entry 8) and the
            Westwood post-link build stamp (BuildNumber 0x3c39a0, BuildDate 0x3c39e0, 8 bytes each).
  --link    a finallink build dir (plan.json + game.map): names the object whose copy of a multiply defined object the link
            kept, so a wrong copy is reported as LIVE (reloc_mismatch / value_error) or as comdat_variant (not linked).

Address of a definition (tu, name):
  1. a verified claim binding of the same TU (statics, COMDAT copies, literals, per-TU header constants);
  2. for an external: level2_symbols.json, else a unique verified binding of any TU, else a unique claim (functions).
  3. anchored: in a non-COMDAT data section of one object (one contiguous contribution) with >= 2 mapped symbols that all give
     the same base, an unmapped symbol lies at base + its offset (repack1's anchored compare).  Weaker evidence: a difference
     of an anchored definition is a value_error only when anchors bracket it or one of its own pointers verifies; otherwise
     'layout' (VC6 can interleave literals / other contributions; version.cpp AbilityName is the known case).
  Definitions without such an address are counted as 'unmapped' and not compared (they are not proven to be a retail object).
  Uninitialised definitions (.bss / COMMON) with an address of type 1-2 are checked too: the retail file bytes of their extent
  must be zero (otherwise value_error: the retail object has an initialiser our source lacks).

Extent: from the symbol to the next symbol of its section (as level2_check), cut to the decoration's scalar size, and cut
at the next KNOWN retail data address (another mapped object / symbol key); bytes past that cut are compared too but only
as 'layout' evidence.

Relocations in data: DIR32 / DIR32NB to a named symbol or to a section symbol (resolved through its addend to the symbol at
that offset).  Target address from the same lookup plus claims, level2_library.json and the verified import thunks.

Classes (one per definition, the worst found; rows are grouped by retail address + name + content):
  exact            every byte equal, every relocation resolved to the retail target.
  padding          the only differences are trailing zero bytes of ours past the last non-zero word (<= 15 bytes, the
                   level2_check rule) - alignment padding the retail layout does not have.  Neutral.
  equivalent_copy  a pointer reaches another claimed copy of the same COMDAT function, or a claimed function whose retail bytes
                   equal those of our target (identical code folded by the linker): same behaviour.  Neutral.
  reloc_unmapped   bytes equal; a relocation target has no known retail address (cannot be verified; the JSON counts the
                   targets by kind).  A pointer to a ??_C@ / __real@ literal is verified by content instead (counted).
  comdat_variant   a wrong copy (reloc_mismatch / value_error / layout) of an object that other TUs define correctly; with
                   --link the link keeps another copy (comdat_variant_unlinked: no --link, the kept copy is unknown).
  layout           differences only past the extent cut (our object is longer than the retail spacing), or the retail address
                   lies outside .data/.rdata (other section / unmapped): a size or placement item, reported, not fixed here.
  reloc_mismatch   a relocation target resolves to a known address that is not the retail pointer.
  value_error      a non-relocated byte inside the extent differs: a source value error (fix it in source).
  repack           every difference lies in a repack region (REPACK_DIFF / level2_repack_patches.json): skipped.
  build_stamp      every difference lies in Westwood's post-link build stamp: skipped.

Output: JSON (counts per class, every non-exact row with the differing offsets / bytes and the TUs that define it) and an
optional markdown report.  Read-only on GAME.EXE, never links, never runs an image.  Exit 1 when value_error or
reloc_mismatch rows exist (or a TU failed to compile).

GPL-3.0-or-later (level-2 tree tool); uses level2_check / level2_datatwin_audit helpers unchanged.
"""
import argparse, collections, datetime, hashlib, json, os, sys, time

sys.dont_write_bytecode = True
P = r'D:\OneDrive - RDI\Coding\RedAlert2'
W = r'D:\CodexTemp\RedAlert2Temp'
sys.path.insert(0, os.path.join(W, 'tools'))
import level2_check as C                     # noqa: E402  image(), read(), section_of(), import_map(), import_thunks()
import level2_datatwin_audit as DT           # noqa: E402  gather_objects(), scalar_size()

TOOL_VERSION = 'data5-1'
REPORTS = os.path.join(W, 'analysis', 'level2', 'reports')
BUILTIN_SKIP = [
    dict(rva='0x3bd334', length=4, cls='repack', what='repack literal ".\\\\" over 1.001 "%c:\\\\" (repack1 REPACK_DIFF entry 8)'),
    dict(rva='0x3c39a0', length=8, cls='build_stamp', what='Westwood post-link stamp: BuildNumber (repack1 REPACK_DIFF (c))'),
    dict(rva='0x3c39e0', length=8, cls='build_stamp', what='Westwood post-link stamp: BuildDate FILETIME (repack1 REPACK_DIFF (c))'),
]
RANK = ['exact', 'padding', 'equivalent_copy', 'reloc_unmapped', 'comdat_variant', 'comdat_variant_unlinked', 'build_stamp', 'repack', 'layout', 'reloc_mismatch', 'value_error']
DIR32, DIR32NB = 6, 7


def load_skip(root, extra):
    regs = []
    tab = os.path.join(root, 'metadata', 'level2_repack_patches.json')
    if os.path.exists(tab):
        for e in json.load(open(tab, encoding='utf-8')).get('entries', []):
            regs.append((int(e['rva'], 16) + 0x400000, int(e['length']), 'repack', e.get('function', '')))
    for e in BUILTIN_SKIP + (json.load(open(extra, encoding='utf-8')) if extra else []):
        regs.append((int(e['rva'], 16) + 0x400000, int(e['length']), e.get('cls') or e.get('class'), e.get('what', '')))
    return regs


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--report')
    ap.add_argument('--root', default=P)
    ap.add_argument('--build', default=os.path.join(W, 'build', 'level2_datacheck'))
    ap.add_argument('--out')
    ap.add_argument('--md')
    ap.add_argument('--exclude', default=os.path.join(W, 'tools', 'level2_link', 'link_exclude.json'))
    ap.add_argument('--skip')
    ap.add_argument('--link')
    ap.add_argument('--no-mtime-trust', action='store_true')
    ap.add_argument('--recompile', action='store_true')
    ap.add_argument('-v', action='store_true')
    a = ap.parse_args()
    t0 = time.time()
    if not a.report:
        a.report = os.path.join(REPORTS, sorted(f for f in os.listdir(REPORTS) if f.startswith('check_') and f.endswith('.json'))[-1])
    rep = json.load(open(a.report, encoding='utf-8'))
    log = (lambda m: print(m, flush=True)) if a.v else (lambda m: None)
    objs, origin, problems = DT.gather_objects(a, rep, log)
    t1 = time.time()

    B, secs = C.image()
    rd = lambda va, n: C.read(B, secs, va, n)
    secof = lambda va: C.section_of(secs, va)
    raw_end = {nm: 0x400000 + sva + rs for nm, sva, vs, rs, ra in secs}
    skip = load_skip(a.root, a.skip)

    # ------------------------------------------------------------------ retail addresses
    root = a.root
    symmap = json.load(open(os.path.join(root, 'metadata', 'level2_symbols.json'), encoding='utf-8'))
    funcs = json.load(open(os.path.join(root, 'metadata', 'level2_functions.json'), encoding='utf-8'))
    bind_tu, bind_g = {}, collections.defaultdict(set)
    for f in rep['functions']:
        for b in f.get('bindings', []):
            if b.get('verified'):
                ad = int(b['address'], 16)
                bind_tu.setdefault((f.get('tu'), b['symbol']), ad)
                bind_g[b['symbol']].add(ad)
    claim_tu, claim_g = {}, collections.defaultdict(set)
    for f in funcs:
        ad = int(f['rva'], 16) + 0x400000
        claim_tu[(f['tu'], f['symbol'])] = ad
        claim_g[f['symbol']].add(ad)
    csize = {int(f['rva'], 16) + 0x400000: f.get('size') for f in rep['functions'] if f.get('size')}
    claimed_va = set(claim_tu.values())
    other = {}
    lib = os.path.join(root, 'metadata', 'level2_library.json')
    if os.path.exists(lib):
        for x in json.load(open(lib, encoding='utf-8'))['functions']:
            for s in x.get('symbols', []):
                other.setdefault(s, int(x['rva'], 16) + 0x400000)
    imports = C.import_map(B, secs)
    for x in C.import_thunks(B, secs, imports)[0]:
        for s in x['symbols']:
            other.setdefault(s, int(x['rva'], 16) + 0x400000)
    iat_by_name = {}
    for iat, (dll, fn) in imports.items():
        iat_by_name.setdefault(fn, iat)

    def lookup(tu, name, storage):
        if (tu, name) in bind_tu:
            return bind_tu[(tu, name)], 'binding(tu)'
        if (tu, name) in claim_tu:
            return claim_tu[(tu, name)], 'claim(tu)'
        if storage == 3:
            return None, None
        if name in symmap and symmap[name].get('address'):
            return int(symmap[name]['address'], 16), 'symbol key'
        if len(bind_g.get(name, ())) == 1:
            return next(iter(bind_g[name])), 'binding'
        if len(claim_g.get(name, ())) == 1:
            return next(iter(claim_g[name])), 'claim'
        if name in other:
            return other[name], 'library/thunk'
        if name.startswith('__imp_'):
            want = name[6:].lstrip('_').split('@')[0]
            if want in iat_by_name:
                return iat_by_name[want], 'IAT'
        return None, None

    # ------------------------------------------------------------------ definitions
    defs = []      # (tu, obj, secno, name, storage, start, end)
    for tu, ob in sorted(objs.items()):
        bysec = collections.defaultdict(list)
        for s in ob.by_index.values():
            if s['section'] > 0:
                bysec[s['section']].append(s['value'])
        for s in ob.by_index.values():
            n = s['name']
            if s['section'] <= 0 or s['storage'] not in (2, 3) or n.startswith(('.', '$L')):
                continue
            sec = ob.sections[s['section'] - 1]
            ch = sec['chars']
            if ch & 0x20 or ch & 0x80 or not ch & 0x40 or ch & 0xa00 or sec['name'].startswith(('.debug', '.drectve', '.text')):
                continue
            later = sorted(v for v in bysec[s['section']] if v > s['value'])
            end = later[0] if later else sec['size']
            if end > s['value']:
                defs.append((tu, ob, s['section'], n, s['storage'], s['value'], end))
    mapped = []
    unmapped = collections.Counter()
    rest = []
    for d in defs:
        ad, how = lookup(d[0], d[3], d[4])
        if ad is None:
            rest.append(d)
            continue
        mapped.append((d, ad, how))
    # anchored: a non-COMDAT data section of one object is one contiguous contribution in the image, so an unmapped symbol
    # of it lies at (anchor address - anchor offset + its offset) when every mapped symbol of the section gives the same
    # base (repack1's anchored section compare; sections with disagreeing anchors are not used)
    bases = collections.defaultdict(set)
    aoffs = collections.defaultdict(list)
    nanch = collections.Counter()
    for d, ad, how in mapped:
        if not d[1].sections[d[2] - 1]['chars'] & 0x1000:
            bases[(d[0], d[2])].add(ad - d[5])
            nanch[(d[0], d[2])] += 1
            aoffs[(d[0], d[2])].append(d[5])
    sec_state = collections.Counter()
    for k, b in bases.items():
        sec_state['consistent' if len(b) == 1 else 'inconsistent'] += 1
    for d in rest:
        b = bases.get((d[0], d[2]))
        if b and len(b) == 1 and nanch[(d[0], d[2])] >= 2 and not d[1].sections[d[2] - 1]['chars'] & 0x1000:
            ao = aoffs[(d[0], d[2])]
            br = min(ao) < d[5] < max(ao)
            mapped.append((d, next(iter(b)) + d[5], 'anchored(%d%s)' % (nanch[(d[0], d[2])], ', bracketed' if br else '')))
        else:
            unmapped[('static' if d[4] == 3 else 'external') + (' (inconsistent section)' if b and len(b) > 1 else ' (one anchor)' if b else '')] += 1
    # every known retail data address (for the extent cut)
    known = set(ad for _, ad, _ in mapped)
    for k, v in symmap.items():
        if v.get('evidence') in ('data', 'guid') and v.get('address'):
            known.add(int(v['address'], 16))
    for (tu, n), ad in bind_tu.items():
        if secof(ad) in ('.data', '.rdata'):
            known.add(ad)
    known = sorted(known)
    import bisect

    def next_known(ad):
        i = bisect.bisect_right(known, ad)
        return known[i] if i < len(known) else None

    secsyms = {}

    def sym_at(ob, secno, off):
        k = (id(ob), secno)
        if k not in secsyms:
            secsyms[k] = sorted(((s['value'], s['name']), s) for s in ob.by_index.values() if s['section'] == secno
                                and s['storage'] in (2, 3) and not s['name'].startswith(('.', '$')))
        lst = secsyms[k]
        i = bisect.bisect_right([x[0][0] for x in lst], off) - 1
        return lst[i][1] if i >= 0 else None

    def in_skip(va):
        for s, n, cls, what in skip:
            if s <= va < s + n:
                return cls
        return None

    # ------------------------------------------------------------------ compare
    rows = {}
    counts = collections.Counter()
    lit_ok = [0]
    unm_kind = collections.Counter()   # unverifiable relocation targets: (target kind, retail section of the pointer)
    for (tu, ob, secno, name, storage, start, end), ad, how in mapped:
        sec = ob.sections[secno - 1]
        data = bytes(sec['raw'][start:end])
        ext = len(data)
        ss = DT.scalar_size(name)
        if ss and ss < ext:
            ext = ss
        nk = next_known(ad)
        cut = min(ext, nk - ad) if nk is not None else ext
        rsec = secof(ad)
        org = rd(ad, len(data)) if rsec else None
        notes, worst = [], 'exact'
        nver = [0]

        def worse(c):
            nonlocal worst
            if RANK.index(c) > RANK.index(worst):
                worst = c
        if rsec not in ('.data', '.rdata') or org is None:
            worse('layout')
            notes.append('retail address in %s' % rsec)
        else:
            if ad + len(data) > raw_end.get(rsec, 0) and any(data[raw_end[rsec] - ad:]):
                notes.append('reaches the zero-filled tail of retail %s' % rsec)
            masked = set()
            for off, si, typ in sec['relocs']:
                if not (start <= off < end):
                    continue
                o = off - start
                for k in range(4):
                    masked.add(o + k)
                if typ not in (DIR32, DIR32NB) or o + 4 > len(data):
                    worse('reloc_unmapped'); notes.append('+0x%x relocation type %d' % (o, typ)); continue
                addend = int.from_bytes(data[o:o + 4], 'little')
                ts = ob.by_index[si]
                tname, delta = ts['name'], addend
                if ts['name'].startswith('.') and ts['storage'] == 3 and ts['section'] > 0:   # section symbol + addend
                    t2 = sym_at(ob, ts['section'], addend)
                    if t2 is not None:
                        tname, delta, ts = t2['name'], addend - t2['value'], t2
                tad, _ = lookup(tu, tname, ts['storage'])
                got = int.from_bytes(org[o:o + 4], 'little')
                if typ == DIR32NB:
                    got += 0x400000
                if in_skip(ad + o):
                    worse(in_skip(ad + o)); continue
                if tad is None and ts['section'] > 0 and tname.startswith(('??_C@', '__real@')):
                    lit = bytes(ob.sections[ts['section'] - 1]['raw'][ts['value']:])
                    if ts['value'] == 0 and rd(got - delta, len(lit)) == lit and secof(got - delta) in ('.data', '.rdata'):
                        lit_ok[0] += 1   # the retail pointer addresses our literal's exact content
                        continue
                if tad is None:
                    worse('reloc_unmapped')
                    unm_kind['%s -> %s' % ('compiler-generated ??_E/??_G' if tname.startswith(('??_E', '??_G')) else
                                           'literal' if tname.startswith(('??_C@', '__real@')) else 'named symbol', secof(got))] += 1
                    notes.append('+0x%x -> %s+0x%x unmapped (retail 0x%x in %s)' % (o, tname[:60], delta, got, secof(got)))
                elif (tad + delta) & 0xffffffff != got and ((got - delta) in claim_g.get(tname, ()) or (
                        delta == 0 and tad in claimed_va and got in claimed_va and csize.get(tad) and csize.get(tad) == csize.get(got)
                        and rd(tad, csize[tad]) == rd(got, csize[got]))):
                    worse('equivalent_copy')   # the retail slot addresses another claimed copy of the same COMDAT function
                    notes.append('+0x%x -> %s: retail 0x%x is another claimed copy (ours resolves to 0x%x)' % (o, tname[:60], got, tad + delta))
                elif (tad + delta) & 0xffffffff != got:
                    worse('reloc_mismatch' if o < cut else 'layout')
                    notes.append('+0x%x -> %s+0x%x = 0x%x, retail 0x%x' % (o, tname[:60], delta, tad + delta, got))
                else:
                    nver[0] += 1
            diff = [i for i in range(len(data)) if i not in masked and data[i] != org[i]]
            if diff:
                nz = [i for i in range(len(data)) if data[i] or i in masked]
                core = ((nz[-1] + 1 if nz else 0) + 3) & ~3
                if all(i >= core for i in diff) and len(data) - core <= 15 and not any(data[core:]):
                    worse('padding')
                elif all(i >= cut and not data[i] for i in diff):
                    worse('padding')   # zero bytes of ours past the next known retail object: alignment padding
                else:
                    sk = [in_skip(ad + i) for i in diff]
                    for i, c in zip(diff, sk):
                        if c:
                            worse(c)
                        elif i < cut and how.startswith('anchored') and 'bracketed' not in how and not nver[0]:
                            worse('layout')   # an anchored address outside its anchors: the order may differ
                        elif i < cut:
                            worse('value_error')
                        else:
                            worse('layout')
                    if how.startswith('anchored') and nver[0]:
                        notes.append('placement confirmed by %d verified pointer(s)' % nver[0])
                    notes.append('%d byte(s) differ, first +0x%x (extent %d, cut %d): ours %s retail %s'
                                 % (len(diff), diff[0], len(data), cut, data[diff[0]:diff[0] + 16].hex(), org[diff[0]:diff[0] + 16].hex()))
        counts[worst] += 1
        if worst == 'exact':
            continue
        key = (ad, name, hashlib.sha1(data).hexdigest(), worst)
        r = rows.get(key)
        if r is None:
            r = rows[key] = dict(address=hex(ad), name=name, cls=worst, size=len(data), extent_cut=cut, section=sec['name'],
                                 retail_section=rsec, how=how, notes=notes, tus=[])
        r['tus'].append(tu)
    # uninitialised definitions (.bss / COMMON) bound to a retail address whose file bytes are not zero: the retail object has an
    # initialiser that our source lacks (a value error of the zero-initialised kind)
    useen = set()
    nbss = 0
    for tu, ob in sorted(objs.items()):
        bysec = collections.defaultdict(list)
        for s in ob.by_index.values():
            if s['section'] > 0:
                bysec[s['section']].append(s['value'])
        for s in ob.by_index.values():
            n = s['name']
            if s['storage'] not in (2, 3) or n.startswith(('.', '$')):
                continue
            if s['section'] > 0:
                sec = ob.sections[s['section'] - 1]
                if not sec['chars'] & 0x80:
                    continue
                later = sorted(v for v in bysec[s['section']] if v > s['value'])
                size = (later[0] if later else sec['size']) - s['value']
            elif s['section'] == 0 and s['storage'] == 2 and s['value'] > 0:
                size = s['value']
            else:
                continue
            ad, how = lookup(tu, n, s['storage'])
            if ad is None or (ad, n) in useen:
                continue
            useen.add((ad, n))
            nbss += 1
            ss = DT.scalar_size(n)
            ext = min(size, ss) if ss else size
            nk = next_known(ad)
            if nk is not None:
                ext = min(ext, nk - ad)
            rsec = secof(ad)
            if rsec not in ('.data', '.rdata') or ad >= raw_end[rsec]:
                continue
            org = rd(ad, max(ext, 0))
            nzb = [i for i in range(len(org or b'')) if org[i] and ad + i < raw_end[rsec]]
            if nzb:
                c = in_skip(ad + nzb[0]) or 'value_error'
                counts[c] += 1
                rows[(ad, n, 'bss', c)] = dict(address=hex(ad), name=n, cls=c, size=size, extent_cut=ext, section='.bss/COMMON',
                                              retail_section=rsec, how=how, tus=[tu],
                                              notes=['uninitialised in our source; retail has %d non-zero byte(s), first +0x%x: %s'
                                                     % (len(nzb), nzb[0], org[nzb[0]:nzb[0] + 16].hex())])
    # a non-retail copy of an object that other definitions supply correctly (COMDAT pick-any / per-TU stub declarations):
    # its effect depends on the copy the link keeps.  --link <finallink build dir> names the object the map took.
    bad_cls = ('reloc_mismatch', 'value_error', 'layout')
    defcls = collections.defaultdict(dict)   # (address, name) -> {tu: class}
    for key, r in rows.items():
        for tu in r['tus']:
            defcls[(r['address'], r['name'])][tu] = r['cls']
    ndefs = collections.Counter((hex(ad), d[3]) for d, ad, how in mapped)
    linked = {}
    if a.link:
        plan = json.load(open(os.path.join(a.link, 'plan.json'), encoding='utf-8'))
        o2tu = {x['object']: x['tu'] for x in plan.get('object_order', [])}
        for line in open(os.path.join(a.link, 'game.map'), encoding='latin-1'):
            f = line.split()
            if len(f) >= 4 and f[0].startswith('0') and ':' in f[0] and f[-1] in o2tu:
                linked.setdefault(f[1], o2tu[f[-1]])
    for key, r in rows.items():
        if r['cls'] not in bad_cls:
            continue
        k = (r['address'], r['name'])
        nbad = sum(1 for c in defcls[k].values() if c in bad_cls)
        if ndefs[k] > nbad:     # at least one definition of the same object is not bad
            lt = linked.get(r['name'])
            r['linked_tu'] = lt
            if lt is None or lt not in r['tus']:
                r['notes'].append('other definitions of this object are correct%s' % (
                    '; the link takes %s' % lt if lt else ' (no --link: the kept copy is unknown)'))
                r['cls_before'] = r['cls']
                r['cls'] = 'comdat_variant' if lt else 'comdat_variant_unlinked'
            else:
                r['notes'].append('LIVE: the link takes this copy (%s)' % lt)
    counts = collections.Counter()
    for r in rows.values():
        counts[r['cls']] += len(r['tus'])
    counts['exact'] = len(mapped) + nbss - sum(counts.values())
    t2 = time.time()
    rowlist = sorted(rows.values(), key=lambda r: (RANK.index(r['cls']) * -1, int(r['address'], 16)))
    ucounts = collections.Counter(r['cls'] for r in rowlist)
    addrs = collections.defaultdict(set)
    for (d, ad, how) in mapped:
        addrs['all'].add(ad)
    res = dict(schema='level2_datacheck_v1', tool=TOOL_VERSION, utc=datetime.datetime.utcnow().strftime('%Y-%m-%dT%H:%M:%SZ'),
               report=os.path.basename(a.report), root=os.path.abspath(a.root),
               definitions=dict(uninitialised_bound=nbss, initialised=len(defs), mapped=len(mapped), anchored=sum(1 for x in mapped if x[2].startswith('anchored')), unmapped=dict(unmapped), anchor_sections=dict(sec_state),
                                retail_addresses=len(addrs['all'])),
               counts_definitions=dict(counts), counts_rows=dict(ucounts), objects=dict(collections.Counter(origin.values())),
               literal_pointers_verified_by_content=lit_ok[0], unmapped_relocation_targets=dict(unm_kind), problems=problems, skip_regions=[dict(rva=hex(s - 0x400000), length=n, cls=c, what=w) for s, n, c, w in skip],
               seconds=dict(objects=round(t1 - t0, 1), compare=round(t2 - t1, 1)), rows=rowlist)
    outp = a.out or os.path.join(W, 'analysis', 'level2', 'datacheck', 'datacheck_%s.json' % rep['utc'].replace(':', '').replace('-', '')[:15])
    os.makedirs(os.path.dirname(os.path.abspath(outp)), exist_ok=True)
    json.dump(res, open(outp, 'w', encoding='utf-8'), indent=1)
    if a.md:
        L = ['# level2_datacheck %s' % res['utc'], '', 'report %s, root %s' % (res['report'], res['root']), '',
             'initialised data definitions %d, mapped to a retail address %d (%d addresses), unmapped %s' % (
                 len(defs), len(mapped), len(addrs['all']), dict(unmapped)), '',
             '| class | definitions | rows (address+name+content) |', '|---|---:|---:|']
        for c in RANK:
            L.append('| %s | %d | %s |' % (c, counts.get(c, 0), '-' if c == 'exact' else ucounts.get(c, 0)))
        L += ['', 'literal pointers verified by content: %d' % lit_ok[0], '', 'unverifiable relocation targets (reloc_unmapped):', '']
        L += ['- %s: %d' % kv for kv in sorted(unm_kind.items(), key=lambda kv: -kv[1])]
        for c in reversed(RANK[1:]):
            rs = [r for r in rowlist if r['cls'] == c]
            if not rs:
                continue
            L += ['', '## %s (%d)' % (c, len(rs)), '']
            for r in rs:
                L.append('- %s `%s` %s %d bytes (%s) [%s]: %s' % (r['address'], r['name'], r['section'], r['size'], r['how'],
                                                               ', '.join(sorted(set(r['tus'])))[:200], '; '.join(r['notes'])[:600]))
        open(a.md, 'w', encoding='utf-8').write('\n'.join(L) + '\n')
    print('datacheck: ' + ' '.join('%s %d' % (c, counts.get(c, 0)) for c in RANK)
          + ' | rows ' + ' '.join('%s %d' % (c, ucounts.get(c, 0)) for c in RANK[1:] if ucounts.get(c))
          + ' | defs %d mapped %d unmapped %d' % (len(defs), len(mapped), sum(unmapped.values()))
          + (' | PROBLEMS %d' % len(problems) if problems else '') + ' | %.0f s | %s' % (t2 - t0, outp))
    return 1 if problems or counts.get('value_error') or counts.get('reloc_mismatch') else 0


if __name__ == '__main__':
    sys.exit(main())
