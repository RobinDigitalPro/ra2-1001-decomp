"""level2_datatwin_audit.py - standalone data-twin audit of the level-2 tree (end phase, AGENTS rule 22).

Claude agent linkdefs1, 2026-12-01.  Adapted from datatwin1's scripts/audit.py (which needed an agent build tree); the
classification rules are datatwin1's, extended by type-sized extents and overlap sub-kinds (see OVERLAP_CHECK below).

Question answered: does every claim relocation to a .data / .rdata / .bss address of GAME.EXE reach ONE linked object, as
retail did?  A claim set can be byte-exact under relocation masking while two linked copies of one retail object exist
(one written, another read): that executes differently (GUIDE W41 / W43).

Usage (always `python -I`; one run at a time, compiles are sequential):
  python -I W/tools/level2_datatwin_audit.py [--report CHECK_JSON] [--root TREE] [--symbols JSON] [--build DIR]
                                             [--out JSON] [--exclude JSON] [--aliases JSON] [--no-mtime-trust]
                                             [--recompile] [-v]
  --report   full check report (default: newest W/analysis/level2/reports/check_*.json).  Its claim bindings are the input;
             its objects (W/build/level2) are reused where provably current.
  --root     tree holding src/ (and metadata/ unless --symbols is given); default P.  A scratch copy works the same way.
  --symbols  level2_symbols.json (default <root>/metadata/level2_symbols.json).
  --build    the tool's own object cache (default W/build/level2_datatwin_audit).  Nothing else is written there.
  --out      result JSON (default W/analysis/level2/datatwin_audit/audit_<report utc>.json).
  --exclude  link_exclude.json (default W/tools/level2_link/link_exclude.json): TUs that leave the link (GUIDE W33).
  --aliases  link_aliases.json (default W/tools/level2_link/link_aliases.json): referenced name -> defined name.
  --no-mtime-trust  never reuse a check object on the mtime fallback (see below); compile instead.
  --recompile       ignore every cached / check object and compile the whole tree into --build (slow: ~560 TUs).

Object selection per tree TU (src/m85/src/*.cpp|c, src/ra2/*.cpp|c, src/ra2/unnamed, src/ra2/templates, src/m85/src/asm/*.asm;
the same set as W/tools/level2_link/manifest.py):
  key = sha256 over the compile flags and every file of the TU's project include closure (#include "..." / <...> resolved in
        the includer's folder, the TU's folder and the -I folders; toolchain headers are fixed and not hashed).
  1. cache  : <build>/cache.json holds an object for this exact key            -> reuse (always exact).
  2. check  : the report compiled this TU, its source_sha256 matches, the W/build/level2 object still has the report's
              object_sha256, and the include closure is unchanged since the report: by the report's per-unit
              'include_closure_sha256' when present (proposed checker field), otherwise by the mtime fallback (every
              closure file older than the report).  The object is copied into the cache under the key.
              mtime caveat: a restore with shutil.copy2 brings back OLD mtimes with different content; use
              --no-mtime-trust after a restore, or rerun the full check first.
  3. compile: CL.EXE with the level2_check flags (asm: UASM + the checker's PROC split) into the cache.
Header edits therefore recompile every includer (names1 lesson, GUIDE W38) without trusting the TU's own .cpp hash.

Classes (one row per retail data address bound by at least one claim):
  DATA_TWIN     two linked copies of one retail object, at least one mutable.  risk high = written through one copy and
                used through another (claimed or unclaimed code); medium = written or address-taken; low = read only.
  SPLIT_STATIC  the same static name defined in two objects (link7 split statics: OpenNode, EncodeBuffer, ...).
  CONST_COPY    every copy const / .rdata / a header constant / identical initialised content never written.
  NAME_PAIR     an undefined extern (LNK2001 / alias) beside one definition: a link-name item, not a twin.
  OVERLAP_CHECK the address lies inside another claim-bound entity's linked extent.  Extent = the decoration's scalar size
                when the name has one (no padding false positives), else the COFF symbol spacing, and never more than the
                smallest spacing of any definition of the same exact decorated name (header constants).  Sub-kinds:
                  field      the covering entity is a by-value class / struct object: the covered name may be a member of it
                             in 1.001 (W35 field twin: a separate definition links, but a write no longer reaches the
                             object) - check by hand;
                  oversized  the covering entity is an array / pointer-typed definition whose extent passes into another
                             retail object (W34: cut it to its proven size);
                  tail       at most 4 bytes of the coverer's spacing remain after the address: most likely alignment
                             padding after an object of exactly that size (a Wstring, ArrayList, RGBClass, timer ...);
                             listed, not a finding by itself;
                  other      anything else.
                A coverer whose every access (all linked code: claimed, unclaimed, initializers) is a direct
                [name+disp] of known width ending at or before the covered offset never reaches it (alignment padding,
                unused tail): that address counts as OK (OK.beyond_use).  Indexed accesses and escaped addresses
                (push / mov offset / lea) keep the overlap.
  OK            one linked object (counted, not listed).
Uses (w write / r read / a address taken / i initializer) come from capstone over every linked code section that relocates
to the name.

Output: one summary line (counts, object origins, runtime) and the JSON file (rows + per-TU object origins).
Writes only --build and --out.  Never links, never runs an image.  Exit 1 when a TU failed to compile (listed in problems).
Runtime (2026-12-01, 561 tree TUs): first run ~30 s (compiles the ~50 TUs the report lacks), then 21-31 s from the cache.
Field-twin follow-up: an offsetof probe of the suspected member (see linkdefs1 LESSONS 4) turns a 'field' row into proof.
"""
import argparse, bisect, collections, datetime, hashlib, json, os, re, shutil, struct, subprocess, sys, time

sys.dont_write_bytecode = True
P = r'D:\OneDrive - RDI\Coding\RedAlert2'
W = r'D:\CodexTemp\RedAlert2Temp'
sys.path.insert(0, os.path.join(W, 'analysis', 'level2'))
sys.path.insert(0, os.path.join(W, 'tools', 'portable', 'capstone-5.0.6'))
from coffmatch import Obj          # noqa: E402
import capstone                    # noqa: E402

VC6 = os.path.join(W, 'tools', 'portable', 'vc6')
FLAGS = ['-nologo', '-c', '-O2', '-Ob2', '-Gr', '-GR', '-DNDEBUG', '-Gy']          # = level2_check.FLAGS
UASM = os.path.join(W, 'tools', 'portable', 'uasm-2.57r', 'uasm64.exe')
UASM_FLAGS = ['-q', '-coff', '-Zg', '-X']
CHECKOBJ = os.path.join(W, 'build', 'level2')
REPORTS = os.path.join(W, 'analysis', 'level2', 'reports')
EXE = os.path.join(P, 'RA2Original', 'GAME.EXE')
DIRS = [('src/m85/src', ('.cpp', '.c')), ('src/ra2', ('.cpp', '.c')), ('src/ra2/unnamed', ('.cpp', '.c')),
        ('src/ra2/templates', ('.cpp', '.c')), ('src/m85/src/asm', ('.asm',))]
INC_RE = re.compile(r'^[ \t]*#[ \t]*include[ \t]*([<"])([^">\r\n]+)[">]', re.M)
TOOL_VERSION = 'linkdefs1-1'


def sha(b):
    return hashlib.sha256(b).hexdigest()


def obj_name(tu):
    base = os.path.splitext(os.path.basename(tu))[0]
    if tu.endswith('.asm'):
        return 'asm_' + base + '.obj'
    return ('m85_' if tu.startswith('src/m85/') else '') + base + '.obj'


def tree_tus(root):
    out = []
    for d, ext in DIRS:
        p = os.path.join(root, d)
        for f in sorted(os.listdir(p)):
            if f.lower().endswith(ext) and os.path.isfile(os.path.join(p, f)):
                out.append(d + '/' + f)
    return out


def inc_dirs(root, tu):
    if tu.endswith('.asm'):
        return [os.path.dirname(os.path.join(root, tu))]
    if tu.startswith('src/m85/'):
        return [os.path.join(root, 'src', 'm85', 'src'), os.path.join(root, 'src', 'm85', 'include')]
    return [os.path.join(root, 'src', 'ra2')]


# ------------------------------------------------------------------ include closure
class Closure:
    def __init__(self, root):
        self.root = os.path.normcase(os.path.abspath(root))
        self.text = {}      # path -> bytes
        self.incs = {}      # path -> [(kind, name)]

    def read(self, p):
        if p not in self.text:
            b = open(p, 'rb').read()
            self.text[p] = b
            s = b.decode('latin-1')
            if p.lower().endswith('.asm') or p.lower().endswith('.inc'):
                self.incs[p] = [('"', m.group(1).strip()) for m in re.finditer(r'^[ \t]*include[ \t]+([^\s;]+)', s, re.M | re.I)]
            else:
                self.incs[p] = [(m.group(1), m.group(2).strip()) for m in INC_RE.finditer(s)]
        return self.text[p]

    def files(self, tu_path, dirs):
        """Project files of the include closure (over-approximation: every #include line, conditional or not)."""
        seen, stack = [], [os.path.normcase(os.path.abspath(tu_path))]
        tudir = os.path.dirname(stack[0])
        done = set()
        while stack:
            p = stack.pop()
            if p in done:
                continue
            done.add(p)
            seen.append(p)
            self.read(p)
            for kind, name in self.incs[p]:
                cands = ([os.path.dirname(p), tudir] if kind == '"' else []) + dirs
                for d in cands:
                    q = os.path.normcase(os.path.abspath(os.path.join(d, name)))
                    if os.path.isfile(q):
                        if q.startswith(self.root):
                            stack.append(q)
                        break
        return seen

    def key(self, tu, dirs, files):
        rel = sorted((os.path.relpath(f, self.root).replace('\\', '/').lower(), sha(self.text[f])) for f in files)
        return sha(json.dumps([TOOL_VERSION, FLAGS, tu, [os.path.relpath(d, self.root).lower() for d in dirs], rel]).encode())


def compile_tu(root, tu, outpath):
    src = os.path.join(root, tu)
    if tu.endswith('.asm'):
        sys.path.insert(0, os.path.join(W, 'tools'))
        import level2_check as C      # the checker's PROC split, unchanged
        raw = outpath + '.uasm.obj'
        for x in (outpath, raw):
            if os.path.exists(x):
                os.remove(x)
        r = subprocess.run([UASM] + UASM_FLAGS + ['-I' + os.path.dirname(src), '-Fo' + raw, src],
                           capture_output=True, text=True, timeout=300)
        if r.returncode or not os.path.exists(raw):
            return r.returncode or 1, (r.stdout + r.stderr)[-800:]
        open(outpath, 'wb').write(C.split_asm_procs(open(raw, 'rb').read()))
        os.remove(raw)
        return 0, ''
    env = dict(os.environ)
    env.pop('CL', None)
    env['PATH'] = os.pathsep.join([os.path.join(VC6, 'VC98', 'BIN'), os.path.join(VC6, 'COMMON', 'MSDEV98', 'BIN'), env['PATH']])
    env['INCLUDE'] = os.path.join(VC6, 'VC98', 'INCLUDE') + os.pathsep + os.path.join(VC6, 'VC98', 'ATL', 'INCLUDE')
    env['LIB'] = os.path.join(VC6, 'VC98', 'LIB')
    inc = (['-DWIN32', '-W0'] if tu.startswith('src/m85/') else []) + ['-I' + d for d in inc_dirs(root, tu)]
    if os.path.exists(outpath):
        os.remove(outpath)
    r = subprocess.run([os.path.join(VC6, 'VC98', 'BIN', 'CL.EXE')] + FLAGS + inc + ['-Fo' + outpath, src],
                       env=env, capture_output=True, text=True, timeout=600)
    return r.returncode, (r.stdout + r.stderr)[-800:]


def report_time(rep):
    return datetime.datetime.strptime(rep['utc'][:19], '%Y-%m-%dT%H:%M:%S').replace(tzinfo=datetime.timezone.utc).timestamp()


def gather_objects(a, rep, log):
    """Returns {tu: Obj}, origins {tu: origin}, problems."""
    root = os.path.abspath(a.root)
    os.makedirs(os.path.join(a.build, 'objects'), exist_ok=True)
    cpath = os.path.join(a.build, 'cache.json')
    cache = json.load(open(cpath, encoding='utf-8')) if os.path.exists(cpath) and not a.recompile else {}
    excl = json.load(open(a.exclude, encoding='utf-8')) if a.exclude and os.path.exists(a.exclude) else {}
    clo = Closure(root)
    rtime = report_time(rep)
    objs, origin, problems = {}, {}, []
    for tu in tree_tus(root):
        if tu in excl:
            origin[tu] = 'excluded'
            continue
        dirs = inc_dirs(root, tu)
        files = clo.files(os.path.join(root, tu), dirs)
        key = clo.key(tu, dirs, files)
        ent = cache.get(tu)
        data = None
        if ent and ent.get('key') == key:
            p = os.path.join(a.build, 'objects', ent['object'])
            if os.path.exists(p):
                d = open(p, 'rb').read()
                if sha(d) == ent['object_sha256']:
                    data, origin[tu] = d, 'cache'
        if data is None and not a.recompile:
            u = rep['units'].get(tu)
            cp = os.path.join(CHECKOBJ, obj_name(tu))
            if u and u.get('returncode') == 0 and u.get('source_sha256') == sha(clo.text[files[0]]) and os.path.exists(cp):
                if u.get('include_closure_sha256'):
                    ok, how = u['include_closure_sha256'] == key, 'check(closure)'
                else:
                    ok, how = (not a.no_mtime_trust and all(os.path.getmtime(f) < rtime for f in files)), 'check(mtime)'
                if ok:
                    d = open(cp, 'rb').read()
                    if sha(d) == u.get('object_sha256'):
                        data, origin[tu] = d, how
        if data is None:
            tmp = os.path.join(a.build, 'objects', '_compile_' + obj_name(tu))
            t0 = time.time()
            rc, out = compile_tu(root, tu, tmp)
            if rc or not os.path.exists(tmp):
                problems.append(dict(tu=tu, problem='compile failed', output=out))
                origin[tu] = 'failed'
                continue
            data = open(tmp, 'rb').read()
            os.remove(tmp)
            origin[tu] = 'compiled'
            log('  compiled %s (%.1f s)' % (tu, time.time() - t0))
        if origin[tu] != 'cache':
            name = key[:16] + '_' + obj_name(tu)
            open(os.path.join(a.build, 'objects', name), 'wb').write(data)
            old = cache.get(tu)
            if old and old.get('object') != name:
                op = os.path.join(a.build, 'objects', old['object'])
                if os.path.exists(op):
                    os.remove(op)
            cache[tu] = dict(key=key, object=name, object_sha256=sha(data), origin=origin[tu], closure_files=len(files))
        try:
            objs[tu] = Obj(data)
        except Exception as e:      # noqa: BLE001
            problems.append(dict(tu=tu, problem='unreadable object: %s' % e))
    for tu in [t for t in cache if t not in origin]:
        cache.pop(tu)
    json.dump(cache, open(cpath, 'w', encoding='utf-8'), indent=0, sort_keys=True)
    return objs, origin, problems


# ------------------------------------------------------------------ GAME.EXE
def exe_sections():
    raw = open(EXE, 'rb').read()
    pe = struct.unpack_from('<I', raw, 0x3c)[0]
    nsec = struct.unpack_from('<H', raw, pe + 6)[0]
    opt = struct.unpack_from('<H', raw, pe + 20)[0]
    secs = []
    for i in range(nsec):
        o = pe + 24 + opt + 40 * i
        nm = raw[o:o + 8].rstrip(b'\0').decode()
        vsz, va, rsz, rp = struct.unpack_from('<IIII', raw, o + 8)
        secs.append((nm, 0x400000 + va, vsz, rsz, rp))
    return secs


SKIP = ('??_C@', '__real@', '??_R', '??_7', '__imp_', '$L', '_$E', '??_G', '??_E', '__except_list')
SCALAR = {'C': 1, 'D': 1, 'E': 1, '_N': 1, 'F': 2, 'G': 2, '_W': 2, 'H': 4, 'I': 4, 'J': 4, 'K': 4, 'M': 4, 'N': 8, 'O': 8,
          '_J': 8, '_K': 8}


def skip(n):
    return n.startswith(SKIP)


def is_const_name(n):
    return n.startswith('?') and bool(re.search(r'@@[0-9][^@]*B$', n)) if '@@' in n else False


def plain(n):
    if n.startswith('?'):
        return n[1:].split('@')[0]
    if n.startswith('_?'):
        return n[2:].split('@')[0]
    return n[1:] if n.startswith('_') else n


def data_type(n):
    """The type part of a decorated data name ('H', 'PAD', 'VCell@@', ...) or None (C names, unparsed).
    Globals / class statics: ?name@scope@@<0-4><type><cv>; function-local statics: ?name@?N??func...Z@4<type><cv>."""
    s = n[1:] if n.startswith('_?') else n
    if not s.startswith('?'):
        return None
    k = s.rfind('Z@4')
    if k >= 0 and '??' in s:
        t = s[k + 3:]
    else:
        m = re.search(r'@@([0-4])', s)
        if not m:
            return None
        t = s[m.end():]
    return t[:-1] if len(t) > 1 and t[-1] in 'AB' else t


def scalar_size(n):
    t = data_type(n)
    if t is None:
        return None
    if t in SCALAR:
        return SCALAR[t]
    if t.startswith('W4'):
        return 4
    return None


def type_kind(n, d):
    t = data_type(n) or ''
    if t.startswith(('V', 'U')) or (d and d.get('stub')):
        return 'object'
    if t.startswith(('PA', 'PB', 'QA', 'QB', 'Y')):
        return 'pointer_or_array'
    if not t:
        return 'unknown'
    return 'scalar'


# ------------------------------------------------------------------ audit
def audit(a, rep, objs, syms, aliases):
    secs = exe_sections()

    def sec_of(addr):
        for nm, va, vsz, rsz, rp in secs:
            if va <= addr < va + max(vsz, rsz):
                return nm + ('(bss)' if addr - va >= rsz else '')
        return None

    defs = collections.defaultdict(list)
    odefs = {}
    for tu, ob in objs.items():
        out = {}
        bysec = collections.defaultdict(list)
        for i, s in ob.by_index.items():
            if s['section'] > 0:
                bysec[s['section']].append(s['value'])
        for i, s in ob.by_index.items():
            n = s['name']
            if s['storage'] not in (2, 3) or skip(n) or n.startswith(('.', '$')):
                continue
            if s['section'] > 0:
                sec = ob.sections[s['section'] - 1]
                if sec['chars'] & 0x20 or sec['name'].startswith('.debug') or sec['name'].startswith('.text'):
                    continue
                later = sorted(v for v in bysec[s['section']] if v > s['value'])
                end = later[0] if later else sec['size']
                content = None if sec['chars'] & 0x80 else bytes(sec['raw'][s['value']:end])
                spacing = end - s['value']
                ss = scalar_size(n)
                out[n] = dict(tu=tu, storage=s['storage'], sec=sec['name'], size=spacing,
                              extent=min(spacing, ss) if ss else spacing, content=content,
                              const=is_const_name(n) or sec['name'].startswith('.rdata'))
            elif s['storage'] == 2 and s['value'] > 0:
                out[n] = dict(tu=tu, storage=2, sec='COMMON', size=s['value'], extent=s['value'], content=None, const=False)
        odefs[tu] = out
        for n, d in out.items():
            defs[n].append(d)

    byaddr = collections.defaultdict(list)
    for k, v in syms.items():
        try:
            byaddr[int(v.get('address', '0'), 16)].append(k)
        except Exception:        # noqa: BLE001
            continue

    ents = collections.defaultdict(lambda: dict(claims=set(), tus=set()))
    addr_ents = collections.defaultdict(set)
    for f in rep['functions']:
        tu = f.get('tu')
        for b in f.get('bindings', []):
            n = b['symbol']
            ad = int(b['address'], 16)
            if skip(n):
                continue
            s = sec_of(ad)
            if not s or s.startswith('.text') or s.startswith('.rsrc'):
                continue
            d = odefs.get(tu, {}).get(n)
            e = ('S', tu, n) if d and d['storage'] == 3 else ('G', n)
            ents[e]['claims'].add((f['rva'], tu))
            ents[e]['tus'].add(tu)
            addr_ents[ad].add(e)

    def ent_def(e):
        if e[0] == 'S':
            return odefs.get(e[1], {}).get(e[2])
        ext = [d for d in defs.get(e[1], []) if d['storage'] == 2]
        return ext[0] if ext else None

    # the true size of a name defined in several objects (header constants such as _CELL_NONE, cellfix copies) is at
    # most the smallest spacing of any of its definitions (exact decorated name: static locals of different functions
    # never share one)
    for n, dl in defs.items():
        if len(dl) > 1:
            m = min(d['extent'] for d in dl)
            for d in dl:
                d['extent'] = m

    ext = []
    for ad in sorted(addr_ents):
        for e in addr_ents[ad]:
            d = ent_def(e)
            if d and d['extent'] > 1:
                ext.append((ad, ad + min(d['extent'], 0x10000), e))
    ext.sort()
    starts = [x[0] for x in ext]
    rows = []
    for ad in sorted(addr_ents):
        es = set(addr_ents[ad])
        for k in byaddr.get(ad, []):
            if any(e[-1] == k for e in es):
                continue
            if [d for d in defs.get(k, []) if d['storage'] == 2]:
                es.add(('G', k))
        covered = []
        i = bisect.bisect_right(starts, ad) - 1
        j = i
        while j >= 0 and j > i - 200:
            s0, e0, en = ext[j]
            if s0 < ad < e0 and en not in es:
                covered.append((s0, en))
            j -= 1
        rows.append(dict(a=ad, es=es, covered=covered))

    CS = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    CS.detail = True

    def alias_of(n):
        v = aliases.get(n)
        return (v.get('target') if isinstance(v, dict) else v) if v else None

    ndefs = collections.Counter()
    for tu, dd in odefs.items():
        for n in dd:
            ndefs[plain(n)] += 1
    HDR = {p for p, c in ndefs.items() if c >= 5} | {'GeoZero', 'RECT_NONE', 'ZeroRectA', 'IonBridgeLeptonHeight', 'QueueCellNone'}
    LINK7 = ('OpenNode', 'ClosedNode', 'AINode', 'EncodeBuffer', 'EncodedBuffer', 'Voxs', 'CycleList', 'MegaMissionQueue',
             'ArtPopupBack')
    claimsym = {(f['tu'], f['symbol']) for f in rep['functions']}
    refidx = collections.defaultdict(list)       # name -> [tu] that reference it from code
    for tu, ob in objs.items():
        for i, s in ob.by_index.items():
            if not s['name'].startswith('.'):
                refidx[s['name']].append(tu)
    use_cache = {}

    def uses_of(e):
        if e in use_cache:
            return use_cache[e]
        n = e[-1]
        tus = [e[1]] if e[0] == 'S' else sorted(set(refidx.get(n, [])))
        res, where = collections.Counter(), collections.defaultdict(set)
        used, escaped = 0, False          # used extent: max(addend + width) of direct accesses; escaped = indexed / address
        for tu in tus:
            ob = objs.get(tu)
            if ob is None:
                continue
            idx = {i for i, s in ob.by_index.items() if s['name'] == n}
            if not idx or (e[0] == 'G' and odefs[tu].get(n, {}).get('storage') == 3):
                continue
            owner = {}
            for i, s in ob.by_index.items():
                if s['section'] > 0 and s['value'] == 0 and s['storage'] in (2, 3) and (s['type'] >> 4) == 2:
                    owner.setdefault(s['section'], s['name'])
            for si, sec in enumerate(ob.sections, 1):
                if not sec['chars'] & 0x20:
                    continue
                offs = [r[0] for r in sec['relocs'] if r[1] in idx]
                if not offs:
                    continue
                fn = owner.get(si, sec['name'])
                init = fn.startswith(('_$E', '?$E')) or '$E' in fn[:4]
                claimed = (tu, fn) in claimsym
                for ins in CS.disasm(sec['raw'], 0):
                    if not any(ins.address <= o < ins.address + ins.size for o in offs):
                        continue
                    k = 'r'
                    mem = [op for op in ins.operands if op.type == capstone.x86.X86_OP_MEM]
                    if ins.mnemonic in ('lea', 'push') or (not mem and ins.mnemonic == 'mov'):
                        k = 'a'
                    elif mem and any(op.access & 2 for op in mem):
                        k = 'i' if init else 'w'
                    elif ins.mnemonic.startswith(('rep', 'stos', 'movs')):
                        k = 'w'
                    res[k] += 1
                    where[k].add('%s%s:%s' % ('*' if claimed else '', tu.split('/')[-1], fn[:60]))
                    dpos = ins.address + ins.disp_offset if mem and ins.disp_offset else None
                    if dpos is not None and any(o == dpos for o in offs):
                        op = mem[0]
                        if op.mem.base or op.mem.index:
                            escaped = True
                        else:
                            used = max(used, op.mem.disp + max(op.size, 1))
                    else:
                        escaped = True       # immediate address (push / mov reg, offset / lea): the object escapes
        use_cache[e] = (dict(res), {k: sorted(v)[:6] for k, v in where.items()}, None if escaped else used)
        return use_cache[e]

    def describe(e):
        d = ent_def(e)
        r = dict(kind='static' if e[0] == 'S' else 'external', name=e[-1], tu=e[1] if e[0] == 'S' else (d['tu'] if d else None),
                 defined=bool(d), const=bool(d and d['const']) or (e[-1].startswith('?') and e[-1].endswith('B')),
                 sec=d['sec'] if d else None, size=d['size'] if d else None, extent=d['extent'] if d else None,
                 header_static=plain(e[-1]) in HDR,
                 n_claims=len(ents[e]['claims']) if e in ents else 0,
                 claims=sorted(ents[e]['claims'])[:8] if e in ents else [], claim_tus=sorted(ents[e]['tus']) if e in ents else [])
        if e[0] == 'G':
            r['definitions'] = sorted({x['tu'] for x in defs.get(e[1], [])})
            if alias_of(e[1]):
                r['alias_to'] = alias_of(e[1])
        return r, d

    out, cnt = [], collections.Counter()
    for r in rows:
        ad = r['a']
        es = set()
        for e in r['es']:
            es.add(('G', alias_of(e[1])) if e[0] == 'G' and ent_def(e) is None and alias_of(e[1]) else e)
        linked = [e for e in es if e[0] == 'S' or ent_def(e) is not None]
        undef = [e for e in es if e not in linked]
        if len(r['es']) <= 1 and not r['covered']:
            cnt['OK'] += 1
            continue
        desc, dd = [], []
        for e in sorted(set(r['es']) | es, key=str):
            x, d = describe(e)
            x['linked'] = e in linked
            if e in linked:
                x['uses'], x['use_sites'], x['used_extent'] = uses_of(e)
            desc.append(x)
            dd.append(d)
        names = {plain(e[-1]) for e in linked}
        risk = None
        sub = None
        if len(linked) <= 1:
            if undef or len(r['es']) > 1:
                cls = 'NAME_PAIR' if undef else 'OK'
            else:
                # keep only coverers that may really reach the address: a coverer whose every access is direct and ends
                # at or before the covered offset never touches it (padding, unused tail): beyond_use, counted as OK.
                real = []
                for s0, cov in r['covered']:
                    ue = uses_of(cov)[2]
                    if ue is None or ue > ad - s0:
                        real.append((s0, cov))
                if not real:
                    cnt['OK'] += 1
                    cnt['OK.beyond_use'] += 1
                    continue
                r['covered'] = real
                cls = 'OVERLAP_CHECK'
                s0, cov = real[0]
                kind = type_kind(cov[-1], ent_def(cov))
                left = (ent_def(cov) or {}).get('extent', 0) - (ad - s0)
                sub = ('tail' if left <= 4 else 'field' if kind == 'object' else
                       'oversized' if kind in ('pointer_or_array', 'unknown') else 'other')
        else:
            lx = [x for x in desc if x['linked']]
            writes = [x for x in lx if x.get('uses', {}).get('w')]
            addr = [x for x in lx if x.get('uses', {}).get('a')]
            cont = {d['content'] for d, x in zip(dd, desc) if x['linked'] and d is not None}
            if all(x['header_static'] for x in lx) or all(x['const'] for x in lx):
                cls = 'CONST_COPY'
            elif all(any(x['name'].startswith(p) for p in ('_CLSID_', '_IID_', '__GUID_')) for x in lx) and len(cont) == 1:
                cls = 'CONST_COPY'
            elif not writes and len(cont) == 1 and None not in cont:
                cls = 'CONST_COPY'
            elif any(any(k in nm for k in LINK7) for nm in names) or (len(names) == 1 and all(e[0] == 'S' for e in linked)):
                cls = 'SPLIT_STATIC'
            else:
                cls = 'DATA_TWIN'
            if cls in ('DATA_TWIN', 'SPLIT_STATIC'):
                used = [x for x in lx if x.get('uses')]
                risk = 'high' if writes and len(used) >= 2 else 'medium' if (writes or addr) else 'low'
            else:
                risk = 'none'
        if cls == 'OK':
            cnt['OK'] += 1
            continue
        cnt[cls] += 1
        row = dict(address=hex(ad), section=sec_of(ad), cls=cls, entities=desc, symbol_keys=byaddr.get(ad, []),
                   covered_by=[dict(start=hex(c[0]), offset=ad - c[0], entity=list(c[1]), extent=(ent_def(c[1]) or {}).get('extent'),
                                    used_extent=uses_of(c[1])[2]) for c in r['covered']][:4])
        if risk:
            row['risk'] = risk
        if sub:
            row['overlap_kind'] = sub
            cnt['OVERLAP_CHECK.' + sub] += 1
        out.append(row)
    return cnt, out, len(rows)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--report')
    ap.add_argument('--root', default=P)
    ap.add_argument('--symbols')
    ap.add_argument('--build', default=os.path.join(W, 'build', 'level2_datatwin_audit'))
    ap.add_argument('--out')
    ap.add_argument('--exclude', default=os.path.join(W, 'tools', 'level2_link', 'link_exclude.json'))
    ap.add_argument('--aliases', default=os.path.join(W, 'tools', 'level2_link', 'link_aliases.json'))
    ap.add_argument('--no-mtime-trust', action='store_true')
    ap.add_argument('--recompile', action='store_true')
    ap.add_argument('-v', action='store_true')
    a = ap.parse_args()
    t0 = time.time()
    if not a.report:
        a.report = os.path.join(REPORTS, sorted(f for f in os.listdir(REPORTS) if f.startswith('check_') and f.endswith('.json'))[-1])
    rep = json.load(open(a.report, encoding='utf-8'))
    syms = json.load(open(a.symbols or os.path.join(a.root, 'metadata', 'level2_symbols.json'), encoding='utf-8'))
    aliases = json.load(open(a.aliases, encoding='utf-8')) if a.aliases and os.path.exists(a.aliases) else {}
    log = (lambda m: print(m, flush=True)) if a.v else (lambda m: None)
    objs, origin, problems = gather_objects(a, rep, log)
    t1 = time.time()
    cnt, rows, total = audit(a, rep, objs, syms, aliases)
    t2 = time.time()
    oc = collections.Counter(origin.values())
    risk = collections.Counter('%s.%s' % (r['cls'], r['risk']) for r in rows if r.get('risk') and r['risk'] != 'none')
    res = dict(schema='level2_datatwin_audit_v1', tool=TOOL_VERSION, utc=datetime.datetime.utcnow().strftime('%Y-%m-%dT%H:%M:%SZ'),
               report=os.path.basename(a.report), root=os.path.abspath(a.root), counts=dict(cnt), risk=dict(risk),
               total_data_addresses=total, objects=dict(oc), object_origin=origin, problems=problems,
               seconds=dict(objects=round(t1 - t0, 1), audit=round(t2 - t1, 1)), rows=rows)
    outp = a.out or os.path.join(W, 'analysis', 'level2', 'datatwin_audit',
                                 'audit_%s.json' % rep['utc'].replace(':', '').replace('-', '')[:15])
    os.makedirs(os.path.dirname(os.path.abspath(outp)), exist_ok=True)
    json.dump(res, open(outp, 'w', encoding='utf-8'), indent=1, default=list)
    main_cls = ['DATA_TWIN', 'SPLIT_STATIC', 'CONST_COPY', 'NAME_PAIR', 'OVERLAP_CHECK', 'OK']
    print('datatwin audit: ' + ' '.join('%s %d' % (c, cnt.get(c, 0)) for c in main_cls)
          + ' | high %d (twin %d, split %d)' % (risk.get('DATA_TWIN.high', 0) + risk.get('SPLIT_STATIC.high', 0),
                                                 risk.get('DATA_TWIN.high', 0), risk.get('SPLIT_STATIC.high', 0))
          + ' | overlap field %d oversized %d tail %d other %d' % (cnt.get('OVERLAP_CHECK.field', 0), cnt.get('OVERLAP_CHECK.oversized', 0),
                                                                  cnt.get('OVERLAP_CHECK.tail', 0), cnt.get('OVERLAP_CHECK.other', 0))
          + ' (beyond_use %d -> OK)' % cnt.get('OK.beyond_use', 0)
          + ' | objects ' + ', '.join('%s %d' % kv for kv in sorted(oc.items()))
          + (' | PROBLEMS %d' % len(problems) if problems else '')
          + ' | %.0f s | %s' % (t2 - t0, outp))
    return 1 if problems else 0


if __name__ == '__main__':
    sys.exit(main())
