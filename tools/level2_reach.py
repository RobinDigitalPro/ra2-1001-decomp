"""level2_reach.py - reachability of unproven linked code in a level-2 GAME.EXE link (Claude agent reach1, 2026-12-01).

Question: which linked functions that are NOT byte-proven (near_equal, retail-named but unclaimed, no 1.001 address) can execute?

Graph (symbolic, from the linked inputs themselves, not from image heuristics):
  * nodes  = symbol regions of every linked input: each game object of link.rsp (the patched copies under <build>/objects),
             the link-step objects (<build>/../linkstep) and every library member that the map names as a provider
             (LIBCMT:crt0.obj etc., read from the VC6 .LIB archives).  A section is cut at each defined symbol (external or
             static, `$L` labels excluded); the bytes before the first symbol belong to the first region (vtable COL slot).
             Import-library providers (short import members, binkw32) are leaves `import:<name>`.
  * edges  = COFF relocations (DIR32, DIR32NB, REL32, SECTION/SECREL ignored): the region holding the relocation site ->
             the region holding the target.  Externals resolve to the definition the linker chose (map provider), weak
             externals (aliases.obj, OLDNAMES) to their default when the name itself is not linked; section-symbol targets
             use the stored addend.
  * roots  = the entry point (map "entry point at") and every region of a .CRT$X* section (static initialiser / terminator
             tables walked by _initterm).
Classification of the unproven .text publics (same split as level2_build_exe.unclaimed_code: map distance sizes):
  REACHED_FROM_CLAIM        reachable from the entry, the CRT tables or any claimed function through claim / data / library
                            regions only (no other unproven function on the path): proven code can transfer control to it.
  REACHED_ONLY_VIA_UNPROVEN reachable only through another unproven function.
  UNREACHED                 no path from the entry, the CRT tables or a claim: dead in this link.
Each row also says whether it is reachable from the ENTRY at all (full graph), the shortest path, and its direct referrers with
the reference kind (call = REL32 from code, address = DIR32 from code, vtable = from a ??_7 region, table = other data,
crt_table, library).

Usage:  python -I level2_reach.py <build/<tag> link dir> [--out DIR] [--libdir DIR] [--linkstep DIR] [--top N]
        writes <out>/reach.json and <out>/REACH.md (default out = the link dir).  Read-only on every input; never runs anything.
"""
import argparse
import bisect
import collections
import json
import os
import re
import struct
import sys
from pathlib import Path

sys.dont_write_bytecode = True
P = Path(r'D:\OneDrive - RDI\Coding\RedAlert2')
W = Path(r'D:\CodexTemp\RedAlert2Temp')
META = Path(os.environ['FL_META']) if os.environ.get('FL_META') else P / 'metadata'
LIBDIR = W / 'tools' / 'portable' / 'vc6' / 'VC98' / 'LIB'
GAME = P / 'RA2Original' / 'GAME.EXE'
GAME_SHA = '7fe00ee313b38b22e68d6c05aede041018206e29b71f5db9cc1afacc61588c6e'
BASE = 0x400000
PUB = re.compile(r'^\s*([\da-f]{4}):([\da-f]{8})\s+(\S+)\s+([\da-f]{8})\s+(.*?)\s*$', re.I)
REL_DIR32, REL_DIR32NB, REL_REL32 = 0x06, 0x07, 0x14
SCN_CODE, SCN_COMDAT, SCN_REMOVE = 0x20, 0x1000, 0x800


def rj(p):
    return json.loads(Path(p).read_text(encoding='utf-8-sig'))


# ---------------------------------------------------------------------------------------------------------------- COFF
class Coff:
    """i386 COFF object: sections (raw, relocs, chars), symbols by table index (with weak-external tags and COMDAT aux)."""

    def __init__(self, data, label):
        self.label = label
        machine, nsec, _, symptr, nsym, optsz, _ = struct.unpack_from('<HHIIIHH', data, 0)
        if machine != 0x14c:
            raise ValueError('not i386 COFF: %s' % label)
        strtab = symptr + 18 * nsym

        def sname(raw):
            if raw[:4] == b'\0\0\0\0':
                o = strtab + struct.unpack_from('<I', raw, 4)[0]
                return data[o:data.index(b'\0', o)].decode('latin1')
            return raw.rstrip(b'\0').decode('latin1')
        self.sections = []
        for i in range(nsec):
            o = 20 + optsz + 40 * i
            name = data[o:o + 8].rstrip(b'\0').decode('latin1')
            if name.startswith('/'):
                so = strtab + int(name[1:])
                name = data[so:data.index(b'\0', so)].decode('latin1')
            size, ptr, relptr, _, nrel, _, chars = struct.unpack_from('<IIIIHHI', data, o + 16)
            rels = [struct.unpack_from('<IIH', data, relptr + 10 * k) for k in range(nrel)]
            self.sections.append(dict(name=name, size=size, raw=data[ptr:ptr + size] if ptr else b'\0' * size, relocs=rels,
                                      chars=chars, selection=None, assoc=None))
        self.syms = {}
        i = 0
        while i < nsym:
            o = symptr + 18 * i
            name = sname(data[o:o + 8])
            value, secnum, typ, cls, aux = struct.unpack_from('<IhHBB', data, o + 8)
            s = dict(name=name, value=value, section=secnum, type=typ, storage=cls, index=i)
            if aux and cls == 105:                      # weak external: TagIndex
                s['weak_tag'] = struct.unpack_from('<I', data, o + 18)[0]
            if aux and cls == 3 and value == 0 and 0 < secnum <= nsec and name == self.sections[secnum - 1]['name']:
                s['section_symbol'] = True
                num, sel = struct.unpack_from('<HB', data, o + 18 + 12)
                if self.sections[secnum - 1]['chars'] & SCN_COMDAT:
                    self.sections[secnum - 1]['selection'] = sel
                    self.sections[secnum - 1]['assoc'] = num if sel == 5 else None
            self.syms[i] = s
            i += 1 + aux
        # regions: section cut at each defined, non-section, non-label symbol
        self.cuts = collections.defaultdict(set)
        self.by_name = {}
        for s in self.syms.values():
            if s['section'] <= 0 or s.get('section_symbol') or s['storage'] not in (2, 3):
                continue
            if s['name'].startswith('$L') or s['name'].startswith('.'):
                continue
            self.cuts[s['section']].add(s['value'])
            self.by_name.setdefault((s['name'], s['storage'] == 3), s)
        self.cutlist = {k: sorted(v) for k, v in self.cuts.items()}

    def region(self, sec, off):
        """Region start (section-relative) holding offset `off` of section `sec` (1-based)."""
        cl = self.cutlist.get(sec)
        if not cl:
            return 0
        i = bisect.bisect_right(cl, off) - 1
        return cl[i] if i > 0 else 0                    # bytes before the first symbol belong to the first region

    def region_end(self, sec, start):
        cl = self.cutlist.get(sec, [])
        i = bisect.bisect_right(cl, start if start or not cl else cl[0])
        return cl[i] if i < len(cl) else self.sections[sec - 1]['size']


def archive_members(path):
    """[(member name, bytes)] of a COFF archive (skips the linker members and the longnames member)."""
    data = Path(path).read_bytes()
    if data[:8] != b'!<arch>\n':
        return []
    p, longn, out = 8, b'', []
    while p + 60 <= len(data):
        h = data[p:p + 60]
        name = h[:16].decode('latin1').rstrip()
        size = int(h[48:58].decode().strip())
        body = data[p + 60:p + 60 + size]
        if name == '//':
            longn = body
        elif name != '/':
            if name.startswith('/') and name[1:].isdigit():
                o = int(name[1:])
                e = longn.find(b'\0', o)
                e = e if e >= 0 else longn.find(b'\n', o)
                name = longn[o:e].decode('latin1')
            out.append((name.rstrip('/'), body))
        p += 60 + size + (size & 1)
    return out


# ---------------------------------------------------------------------------------------------------------------- map
def read_map(path):
    rows, entry, static = [], None, False
    for line in Path(path).read_text(encoding='latin1').splitlines():
        if 'entry point at' in line:
            sec, off = line.split()[-1].split(':')
            entry = (int(sec, 16), int(off, 16))
        static = static or 'Static symbols' in line
        m = PUB.match(line)
        if m and int(m[4], 16) >= BASE:
            prov = re.sub(r'^(?:(?:f|i)\s+)+', '', m[5], flags=re.I)
            rows.append(dict(sec=int(m[1], 16), off=int(m[2], 16), name=m[3], rva=int(m[4], 16) - BASE, prov=prov,
                             static=static, func=' f ' in ' %s ' % m[5]))
    return rows, entry


# ---------------------------------------------------------------------------------------------------------------- graph
class Link:
    def __init__(self, build, libdir, linkstep):
        self.build = Path(build)
        self.plan = rj(self.build / 'plan.json')
        self.maprows, self.entry = read_map(self.build / 'game.map')
        self.inputs = {}                      # provider key (lower) -> Coff or None (import leaf)
        self.unresolved = collections.Counter()
        rsp = [l.strip() for l in (self.build / 'link.rsp').read_text(encoding='latin1').splitlines()]
        for l in rsp:
            if l.lower().startswith('objects/') and l.lower().endswith('.obj'):
                p = self.build / l
                self.inputs[p.name.lower()] = Coff(p.read_bytes(), p.name)
        ls = Path(linkstep) if linkstep else self.build.parent / 'linkstep'
        for l in rsp:
            if l.lower().endswith('.obj') and not l.lower().startswith('objects/') and Path(l).is_file():
                self.inputs[Path(l).name.lower()] = Coff(Path(l).read_bytes(), Path(l).name)
        if ls.is_dir():
            for p in ls.glob('*.obj'):
                self.inputs.setdefault(p.name.lower(), Coff(p.read_bytes(), p.name))
        # libraries: members named by the map
        libs = {}
        for l in self.plan.get('libs', []):
            p = Path(l) if os.path.isabs(l) else (self.build / l if (self.build / l).is_file() else Path(libdir) / l)
            if p.suffix.lower() == '.lib' and p.is_file():
                libs[p.stem.lower()] = p
        self.libs = libs
        members = {}
        need = collections.defaultdict(set)
        for r in self.maprows:
            if ':' in r['prov']:
                lib, mem = r['prov'].split(':', 1)
                need[lib.lower()].add(mem.lower())
        self.prov = collections.defaultdict(list)     # provider key (lower) -> [input keys] (several members can share a basename)
        for k in list(self.inputs):
            self.prov[k].append(k)
        for lib, mems in need.items():
            if lib not in libs:
                for m in mems:
                    self.prov['%s:%s' % (lib, m)]
                continue
            for name, body in archive_members(libs[lib]):
                base = re.split(r'[\\/]', name)[-1].lower()
                if base in mems:
                    members.setdefault((lib, base), []).append((name, body))
            for m in mems:
                key = '%s:%s' % (lib, m)
                for j, (name, body) in enumerate(members.get((lib, m), [])):
                    if len(body) > 4 and struct.unpack_from('<HH', body, 0) != (0, 0xffff):
                        try:
                            o = Coff(body, key)
                        except ValueError:
                            continue
                        ik = '%s#%d' % (key, j)
                        self.inputs[ik] = o
                        self.prov[key].append(ik)
                self.prov[key]
        # OLDNAMES-style alias members are linked without a public of their own: read their weak externals too
        for lib, path in libs.items():
            if lib == 'oldnames':
                for name, body in archive_members(path):
                    if len(body) > 4 and struct.unpack_from('<HH', body, 0) != (0, 0xffff):
                        try:
                            o = Coff(body, 'oldnames')
                        except ValueError:
                            continue
                        for s in o.syms.values():
                            if s['storage'] == 105 and 'weak_tag' in s:
                                self.oldnames_alias = getattr(self, 'oldnames_alias', {})
                                self.oldnames_alias.setdefault(s['name'], o.syms[s['weak_tag']]['name'])
        # map: name -> [(rva, provider key, static)]
        self.pub = collections.defaultdict(list)
        self.at_rva = collections.defaultdict(list)
        for r in self.maprows:
            self.pub[r['name']].append(r)
            self.at_rva[r['rva']].append(r)
        # global weak-external defaults (aliases.obj, OLDNAMES members)
        self.alias = dict(getattr(self, 'oldnames_alias', {}))
        for k, o in self.inputs.items():
            if o is None:
                continue
            for s in o.syms.values():
                if s['storage'] == 105 and 'weak_tag' in s:
                    self.alias.setdefault(s['name'], o.syms[s['weak_tag']]['name'])
        self._build_edges()

    # node key: (provider key, section, region start) | ('import', name)
    def node_of_symbol(self, key, s):
        o = self.inputs[key]
        return (key, s['section'], o.region(s['section'], s['value']))

    def find_def(self, prov, name, static=False):
        """Defined symbol `name` in one of the inputs of map provider `prov` -> node, else None."""
        for ik in self.prov.get(prov.lower(), ()):
            o = self.inputs.get(ik)
            if o is None:
                continue
            sy = o.by_name.get((name, static)) or o.by_name.get((name, not static))
            if sy:
                return self.node_of_symbol(ik, sy)
        return None

    def node_of_map_row(self, r, seen=None):
        """Node of a map public: its definition in its provider; else (weak alias / OLDNAMES / ??_E -> ??_G) the definition of
        its alias default, or a defined map sibling at the same address; import-library providers give an import leaf."""
        n = self.find_def(r['prov'], r['name'], r['static'])
        if n:
            return n
        seen = (seen or set()) | {r['name']}
        a = self.alias.get(r['name'])
        if a and a not in seen:
            for r2 in self.pub.get(a, []):
                n = self.node_of_map_row(r2, seen)
                if n:
                    return n
        for r2 in self.at_rva.get(r['rva'], ()):
            if r2['name'] not in seen and r2['prov'] == r['prov']:
                n = self.find_def(r2['prov'], r2['name'], r2['static'])
                if n:
                    return n
        mem = r['prov'].split(':', 1)[-1].lower()
        if ':' in r['prov'] and (mem.endswith('.dll') or r['prov'].lower().startswith('binkw32')):
            return ('import', r['name'])
        if r['prov'].lower().startswith('binkw32'):
            return ('import', r['name'])
        return None

    def resolve_external(self, name):
        cands = [r for r in self.pub.get(name, []) if not r['static']]
        if cands:
            return self.node_of_map_row(cands[0])
        a = self.alias.get(name)
        if a and a != name:
            cands = [r for r in self.pub.get(a, []) if not r['static']]
            if cands:
                return self.node_of_map_row(cands[0])
        return None

    def _build_edges(self):
        self.edges = collections.defaultdict(list)        # src -> [(dst, kind, site offset)]
        self.code_nodes = set()
        self.all_nodes = set()
        self.roots = []
        ext_cache = {}
        for key, o in self.inputs.items():
            if o is None:
                continue
            for si, sec in enumerate(o.sections, 1):
                if sec['chars'] & SCN_REMOVE or sec['name'].startswith('.debug'):
                    continue
                starts = [0] + [c for c in o.cutlist.get(si, []) if c > 0]
                for st in starts:
                    self.all_nodes.add((key, si, st))
                    if sec['chars'] & SCN_CODE:
                        self.code_nodes.add((key, si, st))
                if sec['name'].upper().startswith('.CRT$X'):
                    self.roots += [((key, si, st), 'crt_table') for st in starts]
                is_code = bool(sec['chars'] & SCN_CODE)
                for off, idx, typ in sec['relocs']:
                    if typ not in (REL_DIR32, REL_DIR32NB, REL_REL32):
                        continue
                    t = o.syms.get(idx)
                    if t is None:
                        continue
                    src = (key, si, o.region(si, off))
                    if t['section'] > 0:
                        add = struct.unpack_from('<i', sec['raw'], off)[0] if off + 4 <= len(sec['raw']) else 0
                        tsec = t['section']
                        if t.get('section_symbol'):
                            toff = max(0, min(add, o.sections[tsec - 1]['size'] - 1))
                        else:
                            toff = t['value']
                            if typ != REL_REL32 and 0 < add < o.region_end(tsec, o.region(tsec, t['value'])) - t['value']:
                                pass
                        dst = (key, tsec, o.region(tsec, toff))
                    elif t['section'] == 0 and t['storage'] in (2, 105):
                        nm = t['name']
                        if nm not in ext_cache:
                            ext_cache[nm] = self.resolve_external(nm)
                        dst = ext_cache[nm]
                        if dst is None and t['storage'] == 105 and 'weak_tag' in t:
                            dst = self.resolve_external(o.syms[t['weak_tag']]['name'])
                        if dst is None:
                            self.unresolved[nm] += 1
                            continue
                    else:
                        continue
                    if not is_code:
                        kind = 'data'
                    else:
                        kind = 'call' if typ == REL_REL32 else 'address'
                    self.edges[src].append((dst, kind, off, None if t.get('section_symbol') else t['name']))
        # entry
        ent = None
        if self.entry:
            for r in self.maprows:
                if (r['sec'], r['off']) == self.entry and not r['static']:
                    ent = r
                    break
        self.entry_row = ent
        if ent:
            n = self.node_of_map_row(ent)
            if n:
                self.roots.insert(0, (n, 'entry'))

    def node_name(self, n):
        """First symbol of the region (an external preferred at equal offsets), with its input."""
        if n[0] == 'import':
            return 'import:' + n[1]
        key, sec, st = n
        o = self.inputs[key]
        end = o.region_end(sec, st)
        best = None
        for s in o.syms.values():
            if s['section'] == sec and not s.get('section_symbol') and s['storage'] in (2, 3) and st <= s['value'] < max(end, st + 1)                     and not s['name'].startswith(('$L', '.')):
                if best is None or (s['value'], s['storage'] != 2) < (best['value'], best['storage'] != 2):
                    best = s
        sname = o.sections[sec - 1]['name']
        return '%s|%s' % (best['name'] if best else '%s+%#x' % (sname, st), key)


# ---------------------------------------------------------------------------------------------------------------- classify
RANK = ('library_or_import', 'claim', 'near_equal', 'retail_named_unclaimed', 'no_retail_address', 'no_retail_address_static',
        'static_name_of_other_claim')


def classify_text(link):
    """Every linked .text address by proof status.  Rows of the map that share one address (weak aliases: ??_E -> ??_G,
    aliases.obj names, OLDNAMES) are ONE body: the body takes the best class of its names (claim > near_equal >
    retail_named_unclaimed > no_retail_address), and `legacy_proof` keeps the class level2_build_exe.unclaimed_code gives it
    (that function sorts by offset only, so the last name at an address carries the size).  A static body counts as a claim only
    in the claim's own object: unclaimed_code matches names only, so a module-local `_$E2` or pickfix copy in another object
    would inherit a claim (class static_name_of_other_claim here; unproven).  Sizes = distance to the next address."""
    plan = link.plan
    claims = {c.get('link_symbol') or c['symbol'] for c in plan['claims']} | {c['symbol'] for c in plan['claims']}
    claim_obj = {(n, (c.get('object') or '').lower()) for c in plan['claims'] for n in (c.get('link_symbol') or c['symbol'], c['symbol'])}
    extra = {e['symbol'] for e in plan.get('extra', [])}
    syms = rj(META / 'level2_symbols.json')
    lib = set()
    for f in rj(META / 'level2_library.json')['functions']:
        lib.update(f.get('symbols', []))

    def one(r):
        p = r['prov']
        if ':' in p or p.lower().startswith(('binkw32', 'aliases')):
            return 'library_or_import'
        if r['static'] and r['name'] in claims and (r['name'], p.lower()) not in claim_obj:
            return 'static_name_of_other_claim'      # a module-local body (_$E initialiser, pickfix copy) whose NAME is claimed elsewhere
        if r['name'] in claims:
            return 'claim'
        if r['name'] in extra:
            return 'near_equal'
        if r['name'] in syms or r['name'] in lib:
            return 'retail_named_unclaimed'
        return 'no_retail_address' + ('_static' if r['static'] else '')
    rows = sorted((r for r in link.maprows if r['sec'] == 1), key=lambda r: r['off'])
    groups = collections.OrderedDict()
    for r in rows:
        groups.setdefault(r['off'], []).append(r)
    offs = list(groups)
    out = []
    for i, off in enumerate(offs):
        size = (offs[i + 1] - off) if i + 1 < len(offs) else 0
        if not size:
            continue
        g = groups[off]
        ks = [one(r) for r in g]
        best = min(range(len(g)), key=lambda j: RANK.index(ks[j]))
        r = g[best]
        out.append(dict(r, size=size, proof=ks[best], legacy_proof=ks[-1],
                        aliases=[x['name'] for j, x in enumerate(g) if j != best]))
    return out


def claim_library_audit(link, text):
    """Every claim relocation that reaches LIBRARY code (a CRT / COMSUPP function or an import thunk; IAT slots excluded) is checked
    BY NAME against the retail level2_library / import-thunk row that starts at the retail operand's target (decoded from GAME.EXE
    at the claim's retail address).  imgcheck accepts such a site through 'consistent pairing' when the linked library symbol has no
    retail address of its own, which also accepts a call to a DIFFERENT library function.  Image-free: map + objects + GAME.EXE."""
    import hashlib
    g = GAME.read_bytes()
    if hashlib.sha256(g).hexdigest() != GAME_SHA:
        return dict(error='GAME.EXE sha256 differs')
    pe = struct.unpack_from('<I', g, 60)[0]
    nsec = struct.unpack_from('<H', g, pe + 6)[0]
    so = pe + 24 + struct.unpack_from('<H', g, pe + 20)[0]
    secs = [struct.unpack_from('<IIII', g, so + 40 * i + 8) for i in range(nsec)]

    def dword(rva):
        for vs, va, rs, ra in secs:
            if va <= rva < va + min(vs, rs) - 3:
                return struct.unpack_from('<I', g, ra + rva - va)[0]
        return None
    rows_ = rj(META / 'level2_library.json')['functions']
    try:
        th = rj(META / 'level2_import_thunks.json')
        rows_ = rows_ + list((th.get('functions') if isinstance(th, dict) else th) or [])
    except Exception:
        pass
    by_rva = collections.defaultdict(set)
    for f in rows_:
        by_rva[int(f['rva'], 16)].update(f.get('symbols', []))
    claim_rva = {}
    for c in link.plan['claims']:
        for n in (c.get('link_symbol') or c['symbol'], c['symbol']):
            claim_rva[(n, (c.get('object') or '').lower())] = int(c['rva'], 16)
            claim_rva.setdefault((n, None), int(c['rva'], 16))
    cnt, out = collections.Counter(), []
    for r in text:
        if r['proof'] != 'claim' or not r.get('node') or r['node'][0] == 'import':
            continue
        n = r['node']
        names = [r['name']] + r['aliases']
        base = next((claim_rva[(x, r['prov'].lower())] for x in names if (x, r['prov'].lower()) in claim_rva), None)
        if base is None:
            base = next((claim_rva[(x, None)] for x in names if (x, None) in claim_rva), None)
        if base is None:
            continue
        for d, k, off, tname in link.edges.get(n, ()):
            if k not in ('call', 'address') or not tname or tname.startswith('__imp_'):
                continue
            lib_target = d[0] == 'import' or (':' in d[0] and d in link.code_nodes)   # code only (IIDs etc. are data)
            if not lib_target:
                continue
            cnt['references'] += 1
            site = base + off - n[2]
            v = dword(site)
            if v is None:
                cnt['retail operand unreadable'] += 1
                continue
            to = (site + 4 + v) & 0xffffffff if k == 'call' else (v - BASE) & 0xffffffff
            here = {tname} | {x['name'] for x in link.at_rva.get(next((m['rva'] for m in link.pub.get(tname, []) if not m['static']), -1), [])}
            names_r = by_rva.get(to)
            if names_r is None:
                cnt['retail target is not a library / thunk row start'] += 1
                out.append(dict(claim=r['name'], claim_rva=hex(base), tu=r.get('prov'), site=hex(site + BASE), linked_target=sorted(here),
                                retail_target=hex(to + BASE), retail_row=None, kind='no retail library row at the target'))
            elif names_r & here:
                cnt['same library symbol'] += 1
            else:
                cnt['DIFFERENT library symbol'] += 1
                out.append(dict(claim=r['name'], claim_rva=hex(base), obj=r.get('prov'), site=hex(site + BASE), linked_target=sorted(here),
                                retail_target=hex(to + BASE), retail_row=sorted(names_r), kind='different library function'))
    out.sort(key=lambda f: f['kind'] != 'different library function')
    return dict(counts=dict(cnt), findings=out)


def bfs(link, starts, expand):
    """Multi-source BFS. starts: [(node, label)]; expand(node) -> bool (False = reach the node but do not leave it)."""
    parent, kind = {}, {}
    q = collections.deque()
    for n, lab in starts:
        if n not in parent:
            parent[n] = None
            kind[n] = lab
            q.append(n)
    while q:
        n = q.popleft()
        if not expand(n):
            continue
        for d, k, _, _ in link.edges.get(n, ()):
            if d not in parent:
                parent[d] = n
                kind[d] = k
                q.append(d)
    return parent, kind


def path_of(link, parent, kind, n, limit=14):
    out = []
    while n is not None and len(out) < limit:
        out.append('%s [%s]' % (link.node_name(n), kind.get(n)))
        n = parent.get(n)
    return list(reversed(out))


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('build')
    ap.add_argument('--out')
    ap.add_argument('--libdir', default=str(LIBDIR))
    ap.add_argument('--linkstep')
    ap.add_argument('--top', type=int, default=60)
    a = ap.parse_args()
    link = Link(a.build, a.libdir, a.linkstep)
    out = Path(a.out) if a.out else Path(a.build)
    out.mkdir(parents=True, exist_ok=True)
    text = classify_text(link)
    unproven_kinds = ('near_equal', 'retail_named_unclaimed', 'no_retail_address', 'no_retail_address_static',
                      'static_name_of_other_claim')
    node_cls = {}
    for r in text:
        n = link.node_of_map_row(r)
        r['node'] = n
        if n is not None:
            node_cls.setdefault(n, r['proof'])
    # code regions without a map public of their own (inside a mapped public's region they share its node)
    def cls(n):
        c = node_cls.get(n)
        if c:
            return c
        if n[0] == 'import':
            return 'library_or_import'
        if ':' in n[0] or n[0].startswith(('binkw32', 'aliases')):
            return 'library_or_import'
        return 'code_unmapped' if n in link.code_nodes else 'data'
    unproven = lambda n: cls(n) in unproven_kinds or cls(n) == 'code_unmapped'
    claim_starts = [(r['node'], 'claim') for r in text if r['proof'] == 'claim' and r['node'] is not None]
    # 1. full graph from the entry + CRT tables (true execution reachability, unproven code expanded)
    pe_, ke_ = bfs(link, link.roots, lambda n: True)
    # 2. restricted: entry + CRT + every claim, never leaving an unproven node
    pr_, kr_ = bfs(link, link.roots + claim_starts, lambda n: not unproven(n))
    # 3. full graph from entry + CRT + claims (anything reachable at all)
    pa_, ka_ = bfs(link, link.roots + claim_starts, lambda n: True)
    # reverse edges for direct referrers
    rev = collections.defaultdict(list)
    for s, L in link.edges.items():
        for d, k, off, _ in L:
            rev[d].append((s, k, off))
    obj_tu = {o['object'].lower(): o['tu'] for o in link.plan.get('object_order', [])}
    rows = []
    for r in text:
        if r['proof'] not in unproven_kinds:
            continue
        n = r['node']
        row = dict(name=r['name'], proof=r['proof'], va=hex(r['rva'] + BASE), size=r['size'], obj=r['prov'],
                   tu=obj_tu.get(r['prov'].lower()), aliases=r['aliases'], legacy_proof=r['legacy_proof'])
        if n is None:
            row.update(reach='UNKNOWN_NODE')
            rows.append(row)
            continue
        if n in pr_:
            row['reach'] = 'REACHED_FROM_CLAIM'
            row['path'] = path_of(link, pr_, kr_, n)
        elif n in pa_:
            row['reach'] = 'REACHED_ONLY_VIA_UNPROVEN'
            row['path'] = path_of(link, pa_, ka_, n)
        else:
            row['reach'] = 'UNREACHED'
        row['from_entry'] = n in pe_
        if row['reach'] != 'UNREACHED':
            o = link.inputs.get(n[0])
            row['coff_size'] = o.region_end(n[1], n[2]) - n[2] if o else None
        refs = []
        for s, k, off in rev.get(n, ()):
            if s == n:
                continue                                # own switch tables / recursion
            sc = cls(s)
            sn = link.node_name(s)
            if k == 'data':
                k = 'vtable' if sn.startswith('??_7') else ('crt_table' if link.inputs[s[0]] and
                                                             link.inputs[s[0]].sections[s[1] - 1]['name'].upper().startswith('.CRT$')
                                                             else 'table')
            refs.append(dict(ref=sn, kind=k, ref_class=sc, ref_reached_from_claim=s in pr_, ref_from_entry=s in pe_))
        row['referrers'] = len(refs)
        row['referrers_by_kind'] = dict(collections.Counter(x['kind'] for x in refs))
        row['referrers_by_class'] = dict(collections.Counter(x['ref_class'] for x in refs))
        # how proven code reaches it: the kinds of the direct references from reached-from-claim, non-unproven regions
        row['proven_reference_kinds'] = sorted({x['kind'] for x in refs if x['ref_reached_from_claim'] and
                                                x['ref_class'] not in unproven_kinds + ('code_unmapped',)})
        row['referrer_sample'] = refs[:8]
        rows.append(row)
    # counts
    by = collections.defaultdict(lambda: collections.Counter())
    byb = collections.defaultdict(lambda: collections.Counter())
    for r in rows:
        by[r['proof']][r['reach']] += 1
        byb[r['proof']][r['reach']] += r['size']
    tot, totb = collections.Counter(), collections.Counter()
    for r in rows:
        tot[r['reach']] += 1
        totb[r['reach']] += r['size']
    ent_cnt = sum(1 for r in rows if r.get('from_entry'))
    legacy = collections.Counter('%s -> %s' % (r['legacy_proof'], r['proof']) for r in text if r['legacy_proof'] != r['proof'])
    legacy_b = collections.Counter()
    for r in text:
        if r['legacy_proof'] != r['proof']:
            legacy_b['%s -> %s' % (r['legacy_proof'], r['proof'])] += r['size']
    proof_cnt, proof_b = collections.Counter(r['proof'] for r in text), collections.Counter()
    for r in text:
        proof_b[r['proof']] += r['size']
    # library reachability (informative)
    lib_rows = [r for r in text if r['proof'] == 'library_or_import']
    lib_reach = collections.Counter('from_entry' if r['node'] in pe_ else ('from_claim' if r['node'] in pa_ else 'unreached')
                                    for r in lib_rows)
    claim_rows = [r for r in text if r['proof'] == 'claim']
    claim_entry = sum(1 for r in claim_rows if r['node'] in pe_)
    order = {'REACHED_FROM_CLAIM': 0, 'REACHED_ONLY_VIA_UNPROVEN': 1, 'UNREACHED': 2, 'UNKNOWN_NODE': 3}
    kind_rank = lambda r: (0 if 'call' in r.get('proven_reference_kinds', []) else
                           1 if 'address' in r.get('proven_reference_kinds', []) else
                           2 if 'vtable' in r.get('proven_reference_kinds', []) else 3)
    rows.sort(key=lambda r: (order[r['reach']], -r['size'], r['name']))
    ranked = [r for r in rows if r['reach'] == 'REACHED_FROM_CLAIM']
    ranked_by_how = sorted(ranked, key=lambda r: (kind_rank(r), -r['size']))
    audit = claim_library_audit(link, text)
    res = dict(schema='level2_reach_v1', build=str(Path(a.build).resolve()), entry=link.entry_row and link.entry_row['name'],
               roots=dict(collections.Counter(l for _, l in link.roots)),
               graph=dict(inputs=sum(1 for v in link.inputs.values() if v is not None),
                          import_leaves=sum(1 for k, v in link.prov.items() if not v),
                          nodes=len(link.all_nodes), edges=sum(len(v) for v in link.edges.values()),
                          unresolved_externals=len(link.unresolved), unresolved_sample=link.unresolved.most_common(20)),
               claims=dict(total=len(claim_rows), reachable_from_entry=claim_entry),
               text_by_proof=dict(bodies=dict(proof_cnt), bytes=dict(proof_b),
                                  reclassified_from_unclaimed_code={k: dict(bodies=v, bytes=legacy_b[k]) for k, v in legacy.items()}),
               library=dict(total=len(lib_rows), reach=dict(lib_reach)),
               counts=dict(total=dict(tot), total_bytes=dict(totb), by_proof={k: dict(v) for k, v in by.items()},
                           bytes_by_proof={k: dict(v) for k, v in byb.items()}, from_entry=ent_cnt),
               ranked_by_size=[dict(name=r['name'], proof=r['proof'], size=r['size'], how=r['proven_reference_kinds'],
                                    from_entry=r['from_entry']) for r in ranked[:a.top]],
               ranked_by_how=[dict(name=r['name'], proof=r['proof'], size=r['size'], how=r['proven_reference_kinds'],
                                   from_entry=r['from_entry']) for r in ranked_by_how[:a.top]],
               claim_library_refs=audit,
               rows=rows)
    (out / 'reach.json').write_text(json.dumps(res, indent=1) + '\n', encoding='utf-8')
    (out / 'REACH.md').write_text(markdown(res, a.top), encoding='utf-8')
    print(json.dumps(dict(graph=res['graph'], claims=res['claims'], counts=res['counts'], library=res['library'],
                          claim_library_refs=audit.get('counts')), indent=1))


def markdown(res, top):
    L = ['# Reachability of unproven linked code (level2_reach.py)', '',
         'Build: `%s`; entry `%s`; roots %s.' % (res['build'], res['entry'], res['roots']),
         'Graph: %(inputs)d linked inputs, %(import_leaves)d import providers, %(nodes)d regions, %(edges)d relocation edges, '
         '%(unresolved_externals)d unresolved external names.' % res['graph'],
         'Claims reachable from the entry: %d of %d.' % (res['claims']['reachable_from_entry'], res['claims']['total']), '',
         '| proof class | REACHED_FROM_CLAIM | REACHED_ONLY_VIA_UNPROVEN | UNREACHED |', '|---|---:|---:|---:|']
    c = res['counts']
    for k in sorted(c['by_proof']):
        v, b = c['by_proof'][k], c['bytes_by_proof'][k]
        L.append('| %s | %s | %s | %s |' % (k, *('%d (%d B)' % (v.get(x, 0), b.get(x, 0)) for x in
                                                 ('REACHED_FROM_CLAIM', 'REACHED_ONLY_VIA_UNPROVEN', 'UNREACHED'))))
    t, tb = c['total'], c['total_bytes']
    L.append('| **total** | %s | %s | %s |' % tuple('%d (%d B)' % (t.get(x, 0), tb.get(x, 0)) for x in
                                                   ('REACHED_FROM_CLAIM', 'REACHED_ONLY_VIA_UNPROVEN', 'UNREACHED')))
    tb_ = res['text_by_proof']
    L += ['', 'Linked .text bodies by proof (names at one address = one body): ' +
          ', '.join('%s %d (%d B)' % (k, v, tb_['bytes'][k]) for k, v in sorted(tb_['bodies'].items())) + '.',
          'Reclassified against level2_build_exe.unclaimed_code (it gives the size to the last name at an address): ' +
          (', '.join('%s: %d (%d B)' % (k, v['bodies'], v['bytes']) for k, v in tb_['reclassified_from_unclaimed_code'].items()) or 'none') + '.']
    au = res.get('claim_library_refs') or {}
    L += ['', 'Claim -> library references checked by name against the retail library / thunk row at the retail target: %s.'
          % (au.get('counts') or au.get('error'))]
    for f in (au.get('findings') or [])[:20]:
        L.append('- `%s` (%s) site %s: linked `%s`, retail target %s = %s' % (f['claim'], f['claim_rva'], f['site'],
                 ', '.join(f['linked_target']), f['retail_target'], ', '.join(f['retail_row'] or ['(no row)'])))
    L += ['', 'Reachable from the entry point itself (full graph): %d unproven functions.' % c['from_entry'], '',
          '## Top %d REACHED_FROM_CLAIM by size' % top, '', '| function | proof | bytes | proven reference kinds | from entry |',
          '|---|---|---:|---|---|']
    for r in res['ranked_by_size']:
        L.append('| `%s` | %s | %d | %s | %s |' % (r['name'], r['proof'], r['size'], ', '.join(r['how']) or '-', r['from_entry']))
    L += ['', '## Top %d REACHED_FROM_CLAIM by how they are reached (call, then address, then vtable, then table; size within)' % top,
          '', '| function | proof | bytes | proven reference kinds |', '|---|---|---:|---|']
    for r in res['ranked_by_how']:
        L.append('| `%s` | %s | %d | %s |' % (r['name'], r['proof'], r['size'], ', '.join(r['how']) or '-'))
    return '\n'.join(L) + '\n'


if __name__ == '__main__':
    main()
