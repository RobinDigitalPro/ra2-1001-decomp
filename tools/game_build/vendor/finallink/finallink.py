"""finallink.py - link the whole level-2 tree into one GAME.EXE 1.001 image with VC6 LINK and measure its distance.

Agent final1, 2026-11-30 (end phase, AGENTS rule 22). Adapted reuse of level2_exelink v2 (job 300560ea),
itself adapted from gibbo101/ra2-decomp tools/exelink @308c005 (MIT; see exelink_v2/LICENSE). coffgen.py, providers.py,
asm_procs.py and mapcheck.read_map are imported unchanged from ./exelink_v2 (sha256 in exelink_v2/SHA256SUMS).

Usage (always `python -I`, one run at a time; every output stays below <final1>/build):
  python -I finallink.py snapshot [--report CHECK_JSON]
      Copy the objects of the newest full level2_check (W/build/level2) into build/objects/uNNNNN.obj after checking
      each sha256 against the check report.  .asm units are re-split from their *.uasm.obj with exelink_v2/asm_procs
      (the checker's split is verified to be identical, then every PROC section gets an orderable COMDAT key).
      Writes build/objects.json.
  python -I finallink.py link --mode strict|natural|reserved [--cellfix] [--tag NAME]
      strict   : every object as compiled, no provider retirement, no placeholders, LIBCMT/LIBCPMT/COMSUPP/OLDNAMES
                 and the import libraries; /ORDER from the claimed RVAs.  Reports LNK errors (no /FORCE).
      natural  : diagnostic.  As strict, plus: claimed statics get public order keys, near-equal and named
                 unclaimed bodies are ordered at their retail RVA, CELL_NONE/COORD_NONE get the cell fix, undefined
                 externals become weak aliases (retail address claimed under another name), absolute symbols at the
                 retail VA (other retail data/code) or 1-byte tail placeholders.  Unclaimed retail intervals stay
                 EMPTY, so missing functions, size differences and alignment show up as delta transitions.
      reserved : as natural, but each unclaimed interval of the game region [0x1000, 0x36ceb2) is reserved by a
                 stub holding the retail bytes (private W build only).
      --cellfix: (strict) one external owner of CELL_NONE / COORD_NONE (wolstart.cpp, the RA2_GEOCONST_OWNER),
                 every other strong definition made static in the private copy.  Always on in natural/reserved.
      --pickfix: retire pick-any copies of claimed COMDATs whose size differs from the claimed copy (exelink v2
                 providers.rewrite), so LINK keeps the claimed body.  tools2 (2026-12-01): also same-size copies whose
                 relocation-masked bytes or relocation targets differ; works in strict mode (was a no-op there); references
                 that a localised copy kept in its own object are redirected to the claimed public copy.
                 --pickfix-size-only: the old rule.
      --labels JSON: tools2: link-step public labels {label: {base, offset, reason}} inside the base's object
                 (link_labels.json: ?Online_Session_State@@3HA = Session + 0x0C).
      --r3fix  : tools2: after the link, patch every ??_R3 attribute dword that differs from GAME.EXE's CHD of the same type
                 (rtti_check.py; non-game RTTI data; rows in plan.json 'r3fix').
      --optref : /OPT:REF instead of /OPT:NOREF.
      --fold TABLE: tools6 (2026-12-02, dead2 PROPOSALS 2 / virt1 PROPOSALS 4): link-step folding of twin bodies (twinfold.py).
                 TABLE = level2_twinfold.py output ({"rows": {twin: {target: claim symbol, ...}}}).  After --cellfix / --labels /
                 --pickfix every row is RE-PROVED on the objects of this link (every definition of the twin: relocation-masked bytes
                 and relocation targets equal to the claimed body, target names canonical under the surviving rows and the --aliases
                 table, greatest fixpoint; the claim name must hold one retail RVA).  Proven rows: each twin definition is retired
                 (drop and forward, or localise + redirect + drop when dead) and objects/folds.obj holds the weak external
                 twin -> claim, so every reference reaches the claimed body and the twin leaves the image.  Refused rows are recorded
                 with the reason (plan.json 'fold', link_result.json 'fold') and change nothing.  No byte of a kept body changes.
      --pickfix-drop: tools6 (dead2 PROPOSALS 3): with --pickfix, a localised copy that nothing in its object references any more
                 (captured_refs 0, or every captured reference redirected) is dropped together with its associative children
                 (.debug$F) instead of staying in .text (pickfix rows gain dropped_sections; link_result.json pickfix_dropped).
  Helpers: transitions.py <tag> (delta causes), layout.py <tag> (tail code, library order, section-relative data),
           gaps.py (unclaimed retail intervals).
  python -I finallink.py measure --tag NAME
      Map check of every claim (exact RVA / displaced / absent), the first delta transitions with causes, data symbol
      placement (.rdata/.data/.bss) against level2_symbols.json, section table and per-section byte compare with
      GAME.EXE (reserved mode).  Writes build/<tag>/measure.json.

Never run the linked image.  It contains retail bytes in reserved mode and must not leave the final1 folder.
GPL/MIT credit: gibbo101/ra2-decomp tools/exelink @308c005 (MIT), our level2_exelink v2.
"""
import argparse
import bisect
import collections
import contextlib
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import struct
import subprocess
import sys

sys.dont_write_bytecode = True
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE / 'exelink_v2'))
from coffgen import ObjectWriter, read_symbols          # noqa: E402
from providers import rewrite                          # noqa: E402
from asm_procs import split_asm_procs, _split_like_checker  # noqa: E402
from mapcheck import read_map                          # noqa: E402
sys.path.insert(0, str(HERE))
import twinfold as TF                                  # noqa: E402  tools6: --fold / --pickfix-drop

P = Path(r'D:\OneDrive - RDI\Coding\RedAlert2')
W = Path(r'D:\CodexTemp\RedAlert2Temp')
FINAL = HERE.parent   # extra1 copy: builds go to extra1/build
BUILD = FINAL / 'build'
META = Path(os.environ['FL_META']) if os.environ.get('FL_META') else FINAL / 'meta'   # extra2: alternate metadata (claim-move plans)
VC6 = W / 'tools' / 'portable' / 'vc6'
LINK = VC6 / 'VC98' / 'BIN' / 'LINK.EXE'
LIBEXE = VC6 / 'VC98' / 'BIN' / 'LIB.EXE'
CHECKOBJ = W / 'build' / 'level2'
REPORTS = W / 'analysis' / 'level2' / 'reports'
ORIGINAL = P / 'RA2Original' / 'GAME.EXE'
SHA = '7fe00ee313b38b22e68d6c05aede041018206e29b71f5db9cc1afacc61588c6e'
BASE = 0x400000
CODE, COMDAT = 0x20, 0x1000
GAME_END = 0x36ceb2          # first import thunk; game code region is [0x1000, GAME_END)
TAIL_ASM = 'src/m85/src/asm/winasm.asm'   # retail places it after the CRT (0x382d40..)
IMPORT_LIBS = ['KERNEL32.LIB', 'USER32.LIB', 'GDI32.LIB', 'ADVAPI32.LIB', 'SHELL32.LIB', 'OLE32.LIB', 'OLEAUT32.LIB',
               'WINMM.LIB', 'WSOCK32.LIB', 'DDRAW.LIB', 'DSOUND.LIB', 'VERSION.LIB', 'COMCTL32.LIB', 'IMM32.LIB']
CRT_LIBS = ['LIBCMT.LIB', 'LIBCPMT.LIB', 'COMSUPP.LIB', 'OLDNAMES.LIB']
CELL_DUPS = ('?CELL_NONE@@3VCell@@B', '?COORD_NONE@@3VCoord@@B')


def rj(path):
    return json.loads(Path(path).read_text(encoding='utf-8-sig'))


def wj(path, value):
    Path(path).write_text(json.dumps(value, indent=1) + '\n', encoding='utf-8')


def sha(data):
    return hashlib.sha256(data).hexdigest()


# ---------------------------------------------------------------- PE helpers
def pe_sections(data):
    pe = struct.unpack_from('<I', data, 60)[0]
    n = struct.unpack_from('<H', data, pe + 6)[0]
    opt = pe + 24
    so = struct.unpack_from('<H', data, pe + 20)[0]
    out = []
    for i in range(n):
        o = opt + so + 40 * i
        vs, va, rs, ra = struct.unpack_from('<IIII', data, o + 8)
        out.append(dict(name=data[o:o + 8].rstrip(b'\0').decode('latin1'), rva=va, vsize=vs, rsize=rs, raw=ra,
                        flags=struct.unpack_from('<I', data, o + 36)[0]))
    head = dict(entry=struct.unpack_from('<I', data, opt + 16)[0], base=struct.unpack_from('<I', data, opt + 28)[0],
                chars=struct.unpack_from('<H', data, pe + 22)[0],
                dirs=[struct.unpack_from('<II', data, opt + 96 + 8 * i) for i in range(16)])
    return head, out


def original():
    data = ORIGINAL.read_bytes()
    if sha(data) != SHA:
        raise SystemExit('GAME.EXE identity mismatch')
    return data


def text_of(data):
    head, secs = pe_sections(data)
    t = next(s for s in secs if s['name'] == '.text')
    return t['rva'], data[t['raw']:t['raw'] + t['vsize']]


def section_info(data):
    result = {}
    for section in range(1, struct.unpack_from('<H', data, 2)[0] + 1):
        at = 20 + 40 * (section - 1)
        size, raw = struct.unpack_from('<II', data, at + 16)
        result[section] = (at, size, raw, struct.unpack_from('<I', data, at + 36)[0])
    return result


# ---------------------------------------------------------------- snapshot
def obj_name(tu):
    base = os.path.splitext(os.path.basename(tu))[0]
    if tu.endswith('.asm'):
        return 'asm_' + base + '.obj'
    return ('m85_' if tu.startswith('src/m85/') else '') + base + '.obj'


def newest_report():
    return sorted(REPORTS.glob('check_*.json'))[-1]


def asm_first_fragment_alignment(raw, keyed):
    """exelink v2 gives every split PROC fragment alignment 1.  Restore the original segment alignment on the FIRST
    fragment of each original code segment, so that an unreserved (natural) link pads between asm objects as LINK did
    for the retail build.  Fragment numbering follows asm_procs._split_like_checker (sections in original order)."""
    out = bytearray(keyed)
    nsec = struct.unpack_from('<H', raw, 2)[0]
    heads = []
    for i in range(nsec):
        o = 20 + 40 * i
        heads.append((struct.unpack_from('<I', raw, o + 16)[0], struct.unpack_from('<I', raw, o + 36)[0]))
    bounds = collections.defaultdict(lambda: {0})
    for idx, name, value, sec, storage, aux in read_symbols(raw):
        o = struct.unpack_from('<I', raw, 8)[0] + 18 * idx
        typ = struct.unpack_from('<H', raw, o + 14)[0]
        if sec > 0 and storage in (2, 3) and (typ >> 4) == 2 and heads[sec - 1][1] & CODE:
            bounds[sec].add(value)
    n = 0
    for k, (size, flags) in enumerate(heads, 1):
        if k in bounds:
            b = sorted(bounds[k]) + [size]
            pieces = sum(1 for a, e in zip(b, b[1:]) if e > a)
        else:
            pieces = 1
        if flags & CODE and size and pieces:
            o = 20 + 40 * n + 36
            f = struct.unpack_from('<I', out, o)[0]
            struct.pack_into('<I', out, o, (f & ~0x00f00000) | (flags & 0x00f00000))
        n += pieces
    if n != struct.unpack_from('<H', keyed, 2)[0]:
        raise ValueError('asm fragment count differs from the split object')
    return bytes(out)


def snapshot(args):
    report = Path(args.report) if args.report else newest_report()
    rep = rj(report)
    dest = BUILD / 'objects'
    dest.mkdir(parents=True, exist_ok=True)
    units, problems = [], []
    seen = {}
    for i, tu in enumerate(sorted(rep['units'])):
        info = rep['units'][tu]
        name = obj_name(tu)
        if name in seen:
            problems.append(dict(tu=tu, problem='object name collides with ' + seen[name]))
        seen[name] = tu
        src = CHECKOBJ / name
        row = dict(tu=tu, object=None, returncode=info['returncode'], diagnostic='', check_object=name)
        if info['returncode'] != 0 or not src.is_file():
            row['returncode'] = 1
            problems.append(dict(tu=tu, problem='no object in the check'))
            units.append(row)
            continue
        data = src.read_bytes()
        if sha(data) != info.get('object_sha256'):
            row['returncode'] = 1
            problems.append(dict(tu=tu, problem='object sha256 differs from the check report (overwritten later)'))
            units.append(row)
            continue
        if tu.endswith('.asm'):
            raw = (CHECKOBJ / name.replace('.obj', '.uasm.obj')).read_bytes()
            if _split_like_checker(raw) != data:
                problems.append(dict(tu=tu, problem='checker split differs from exelink_v2 split'))
            data = asm_first_fragment_alignment(raw, split_asm_procs(raw, tu))
        out = 'u%05d.obj' % i
        (dest / out).write_bytes(data)
        row['object'] = 'objects/' + out
        units.append(row)
    wj(BUILD / 'objects.json', dict(schema='level2_compile_v1', report=report.name, units=units, problems=problems))
    print(json.dumps(dict(report=report.name, units=len(units), ok=sum(1 for u in units if u['object']),
                          problems=problems[:20])))


# ---------------------------------------------------------------- planning
def claim_sizes(report):
    return {(f['tu'], f['symbol'], int(f['rva'], 16)): f.get('size') for f in rj(report)['functions']}


def near_equal_rows(units):
    """level2_near_equal.json names the TU by basename; resolve it to the unit list."""
    by_base = collections.defaultdict(list)
    for u in units:
        by_base[os.path.basename(u['tu']).lower()].append(u['tu'])
    rows = []
    for f in rj(META / 'level2_near_equal.json')['functions']:
        cands = by_base.get(os.path.basename(f['tu']).lower(), [])
        rows.append(dict(rva=f['rva'], symbol=f['symbol'], tu=cands[0] if len(cands) == 1 else None,
                         kind='near_equal', tu_candidates=cands))
    return rows


def prepare_unit(tu, data, rows, text_start, text, tail_group=None):
    """exelink v2 prepare_unit: ordered sections -> '.text', the rest -> '.text$zz' (tail); statics get public keys."""
    out = bytearray(data)
    headers = section_info(data)
    symbols = read_symbols(data)
    symoff, count = struct.unpack_from('<II', data, 8)
    strings = symoff + 18 * count
    by_name = collections.defaultdict(list)
    keys = {}
    for idx, name, value, sec, storage, aux in symbols:
        if sec > 0 and headers[sec][3] & CODE and storage in (2, 3) and not value and not (storage == 3 and aux):
            by_name[name].append((idx, sec, storage))
            keys.setdefault(sec, (idx, name, storage))
    selected = set()
    for row in rows:
        matches = by_name.get(row['symbol'], [])
        if len(matches) != 1:
            row['reason'] = 'no unique code section starting at the symbol'
            continue
        idx, sec, storage = matches[0]
        at, size, raw, flags = headers[sec]
        row.update(section=sec, size=size, storage=storage)
        if not flags & COMDAT or not size or not raw:
            row['reason'] = 'definition lacks a nonempty orderable code COMDAT'
            continue
        if keys[sec][0] != idx:
            row['reason'] = 'definition is not the section COMDAT key'
            continue
        if sec in selected:
            row['reason'] = 'section already ordered for another row'
            continue
        if storage == 3:
            key = '_fl_local_%s_%d' % (sha(tu.encode())[:10], sec)
            off = symoff + 18 * idx
            struct.pack_into('<II', out, off, 0, len(out) - strings)
            out.extend(key.encode('ascii') + b'\0')
            out[off + 16] = 2
        else:
            key = row['symbol']
        selected.add(sec)
        row['link_symbol'] = key
        row['alignment'] = 1 << max(0, ((flags >> 20) & 15) - 1)
    for sec, (at, size, raw, flags) in headers.items():
        if flags & CODE:
            # final1: no '.text$zz' renaming (v2 did that): pick-any copies must keep one section name so that LINK's
            # own COMDAT selection and /ORDER work as in a real build.  Only the late asm TU gets its own group.
            if tail_group:
                out[at:at + 8] = tail_group
    struct.pack_into('<I', out, strings, len(out) - strings)
    return bytes(out)


def defined_undefined(data):
    d, u, fn = set(), set(), set()
    for idx, name, value, sec, storage, aux in read_symbols(data):
        if storage == 2:
            if sec > 0 or sec == -1 or (sec == 0 and value):
                d.add(name)
            elif sec == 0:
                u.add(name)
    return d, u


def import_hints(dll):
    """{import name: hint} from the retail import name table of `dll` (read-only)."""
    data = original()
    head, secs = pe_sections(data)
    def off(rva):
        for x in secs:
            if x['rva'] <= rva < x['rva'] + max(x['vsize'], x['rsize']):
                return x['raw'] + rva - x['rva']
    o = off(head['dirs'][1][0])
    out = {}
    while True:
        olt, ts, fc, nm, iat = struct.unpack_from('<IIIII', data, o)
        if not nm:
            return out
        n = off(nm)
        if data[n:data.index(b'\0', n)].decode('latin1').lower() == dll.lower():
            t = off(olt or iat)
            while True:
                v = struct.unpack_from('<I', data, t)[0]
                if not v:
                    break
                if not v & 0x80000000:
                    h = off(v)
                    out[data[h + 2:data.index(b'\0', h + 2)].decode('latin1')] = struct.unpack_from('<H', data, h)[0]
                t += 4
        o += 20


def short_import(symbol, dll, hint, name_type=1):
    """One short import object (PE/COFF spec 'Import Library Format'): code import, IMPORT_NAME by default."""
    body = symbol.encode('latin1') + b'\0' + dll.encode('latin1') + b'\0'
    return struct.pack('<HHHHIIHH', 0, 0xFFFF, 0, 0x14C, 0, len(body), hint, (name_type << 2)) + body


def make_bink_lib(build):
    """binkw32 has no VC6 import library: archive short import objects (import name = the decorated symbol, as in
    the retail import table, hint from the retail name table) with LIB.EXE."""
    hints = import_hints('binkw32.dll')
    names = sorted({(f['symbols'][0], f['import_name']) for f in rj(META / 'level2_import_thunks.json')['functions']
                    if f['member'].lower() == 'binkw32.dll'})
    for sym, imp in names:
        if sym != imp:
            raise ValueError('binkw32 import name differs from its symbol: %s %s' % (sym, imp))
    # LIB /DEF writes the descriptor members; `BinkClose@4` gives symbol _BinkClose@4 with name type NOPREFIX.
    # Patch each short member to name type NAME (import name = symbol, as retail) and the retail hint.
    lines = ['LIBRARY binkw32.dll', 'EXPORTS'] + ['  ' + sym[1:] for sym, _ in names]
    (build / 'binkw32.def').write_text('\n'.join(lines) + '\n', encoding='latin1')
    r = subprocess.run([str(LIBEXE), '/NOLOGO', '/MACHINE:IX86', '/DEF:binkw32.def', '/OUT:binkw32.lib'], cwd=build,
                       env=vc_env(build), capture_output=True, text=True, timeout=120)
    data = bytearray((build / 'binkw32.lib').read_bytes()) if r.returncode == 0 else None
    patched = 0
    if data:
        pos = 8
        while pos + 60 <= len(data):
            size = int(data[pos + 48:pos + 58].decode().strip())
            m = pos + 60
            if data[m:m + 4] == b'\0\0\xff\xff':
                symname = data[m + 20:data.index(b'\0', m + 20)].decode('latin1')
                struct.pack_into('<H', data, m + 16, hints.get(symname, 0))
                t = struct.unpack_from('<H', data, m + 18)[0]
                struct.pack_into('<H', data, m + 18, (t & ~0x1c) | (1 << 2))
                patched += 1
            pos = m + size + (size & 1)
        (build / 'binkw32.lib').write_bytes(bytes(data))
    return r.returncode, (r.stdout + r.stderr)[-1000:] + ' patched %d short members' % patched, \
        [dict(symbol=s, hint=hints.get(s)) for s, _ in names]


def archive(members, member_name):
    """Minimal MS COFF archive: first + second linker member, then the members (all named `member_name`)."""
    def header(name, size):
        return (name.ljust(16) + '0'.ljust(12) + ''.ljust(6) + ''.ljust(6) + '0'.ljust(8) + str(size).ljust(10)
                ).encode('latin1') + b'`\n'
    syms = [(s, i) for i, (_, ss) in enumerate(members) for s in ss]
    nsym = len(syms)
    strs1 = b''.join(s.encode('latin1') + b'\0' for s, _ in syms)
    first_size = 4 + 4 * nsym + len(strs1)
    srt = sorted(syms, key=lambda x: x[0].encode('latin1'))
    strs2 = b''.join(s.encode('latin1') + b'\0' for s, _ in srt)
    second_size = 4 + 4 * len(members) + 4 + 2 * nsym + len(strs2)
    pos = 8 + 60 + first_size + (first_size & 1) + 60 + second_size + (second_size & 1)
    offsets = []
    body = b''
    mname = member_name + '/'
    for data, _ in members:
        offsets.append(pos + len(body))
        body += header(mname, len(data)) + data + (b'\n' if len(data) & 1 else b'')
    first = struct.pack('>I', nsym) + b''.join(struct.pack('>I', offsets[i]) for _, i in syms) + strs1
    second = (struct.pack('<I', len(members)) + b''.join(struct.pack('<I', o) for o in offsets) +
              struct.pack('<I', nsym) + b''.join(struct.pack('<H', i + 1) for _, i in srt) + strs2)
    out = b'!<arch>\n' + header('/', first_size) + first + (b'\n' if first_size & 1 else b'')
    out += header('/', second_size) + second + (b'\n' if second_size & 1 else b'')
    if len(out) != pos:
        raise ValueError('archive layout error')
    return out + body


def vc_env(build):
    env = dict(os.environ)
    env.pop('CL', None)
    env['PATH'] = os.pathsep.join([str(VC6 / 'VC98' / 'BIN'), str(VC6 / 'COMMON' / 'MSDEV98' / 'BIN'), env['PATH']])
    env['LIB'] = str(VC6 / 'VC98' / 'LIB')
    tmp = build / 'temp'
    tmp.mkdir(exist_ok=True)
    env.update(TMP=str(tmp), TEMP=str(tmp))
    return env


def localize(data, names):
    """Make every strong definition of `names` in this object static (storage class 3); references stay by index."""
    out = bytearray(data)
    symoff = struct.unpack_from('<I', data, 8)[0]
    hit = []
    for idx, name, value, sec, storage, aux in read_symbols(data):
        if name in names and storage == 2 and sec > 0:
            out[symoff + 18 * idx + 16] = 3
            hit.append(name)
    return bytes(out), hit


def strong_definitions(data, names):
    headers = section_info(data)
    res = []
    syms = read_symbols(data)
    sel = {}
    symoff = struct.unpack_from('<I', data, 8)[0]
    for idx, name, value, sec, storage, aux in syms:
        if storage == 3 and aux and not value and sec > 0:
            sel[sec] = data[symoff + 18 * (idx + 1) + 14]
    for idx, name, value, sec, storage, aux in syms:
        if name in names and storage == 2 and sec > 0:
            comdat = bool(headers[sec][3] & COMDAT)
            res.append(dict(name=name, section=sec, comdat=comdat, selection=sel.get(sec) if comdat else None))
    return res


def link(args):
    mode, tag = args.mode, args.tag or args.mode + ('_cellfix' if args.cellfix else '') + ('_pickfix' if args.pickfix else '') + ('_optref' if args.optref else '')
    build = BUILD / tag
    if build.exists():
        shutil.rmtree(build)        # own private build folder only
    (build / 'objects').mkdir(parents=True)
    manifest = rj(BUILD / (getattr(args, 'objects', None) or 'objects.json'))   # extra1: --objects alternate manifest
    report = REPORTS / manifest['report']
    sizes = claim_sizes(report)
    orig = original()
    text_start, text = text_of(orig)
    units = [u for u in manifest['units'] if u['object']]
    claims = []
    for i, c in enumerate(rj(META / 'level2_functions.json')):
        claims.append(dict(index=i, rva=c['rva'], tu=c['tu'], symbol=c['symbol'], kind='claim', reason=None,
                           link_symbol=None, object=None,
                           checked_size=sizes.get((c['tu'], c['symbol'], int(c['rva'], 16)))))
    extra = near_equal_rows(units)
    for e in extra:          # readable names such as 'BuildingClass::Exit_Object' -> the object's mangled name
        if e['tu'] and '::' in e['symbol']:
            cls, meth = e['symbol'].split('::')
            prefix = '?%s@%s@@' % (meth, cls)
            u = next(u for u in units if u['tu'] == e['tu'])
            hits = sorted({nm for idx, nm, v, sec, sto, aux in read_symbols((BUILD / u['object']).read_bytes())
                           if nm.startswith(prefix) and sec > 0 and sto in (2, 3) and not v})
            if len(hits) == 1:
                e['readable'] = e['symbol']
                e['symbol'] = hits[0]
    symmap = rj(META / 'level2_symbols.json')
    by_tu = collections.defaultdict(list)
    for r in claims + [e for e in extra if e['tu']]:
        by_tu[r['tu']].append(r)
    # object command-line order = retail order of first ordered RVA (data placement follows object order)
    def first_rva(u):
        rows = by_tu.get(u['tu'], [])
        return min((int(r['rva'], 16) for r in rows), default=1 << 40)
    rank = rj(Path(__file__).with_name('module_ranks.json'))
    units.sort(key=lambda u: (rank.get(u['tu'], first_rva(u)), u['tu']))
    claimed_intervals = []
    prepared = {}
    objects = []
    for iu, u in enumerate(units):
        data = (BUILD / u['object']).read_bytes()
        name = 'o%05d.obj' % iu
        rows = by_tu.get(u['tu'], [])
        for r in rows:
            r['object'] = name
        if mode == 'strict':
            prepared[name] = (u['tu'], data, rows)
        else:
            tail = b'.text$y\0' if u['tu'] == TAIL_ASM else None
            prepared[name] = (u['tu'], prepare_unit(u['tu'], data, rows, text_start, text, tail), rows)
        objects.append(name)
    # named but unclaimed source functions with a retail address in an unclaimed interval: order them too
    claimed_rvas = {int(c['rva'], 16) for c in claims}
    named_extra = []
    if mode != 'strict':
        want = {}
        for s, e in symmap.items():
            if e['evidence'] in ('function_start', 'aligned_start'):
                rva = int(e['address'], 16) - BASE
                if text_start <= rva < GAME_END and rva not in claimed_rvas:
                    want[s] = rva
        taken = {r['symbol'] for r in extra}
        for name in objects:
            tu, data, rows = prepared[name]
            for idx, sym, value, sec, storage, aux in read_symbols(data):
                if storage == 2 and sec > 0 and not value and sym in want and sym not in taken:
                    hdr = section_info(data)[sec]
                    if hdr[3] & CODE and hdr[3] & COMDAT:
                        named_extra.append(dict(rva=hex(want[sym]), symbol=sym, tu=tu, kind='named_unclaimed',
                                                object=name, reason=None))
                        taken.add(sym)
        for r in named_extra:
            tu, data, rows = prepared[r['object']]
            raw = (BUILD / next(u['object'] for u in units if u['tu'] == tu)).read_bytes()
            rows.append(r)
            tail = b'.text$y\0' if tu == TAIL_ASM else None
            prepared[r['object']] = (tu, prepare_unit(tu, raw, rows, text_start, text, tail), rows)
    # final1: no exelink-v2 provider retirement (it localised ~9,000 pick-any copies that then stayed alive in the
    # tail and captured their own object's calls).  LINK's own COMDAT selection is used, as in a real build; the
    # only strong duplicates (CELL_NONE / COORD_NONE) get the link-phase fix: one external owner, static elsewhere.
    retired, pins, cellfix = [], [], []
    dup_defs = collections.defaultdict(list)
    for name in objects:
        tu, data, rows = prepared[name]
        for d in strong_definitions(data, CELL_DUPS):
            dup_defs[d['name']].append(dict(d, object=name, tu=tu))
    if args.cellfix or mode != 'strict':
        for sym, defs in dup_defs.items():
            strong = [d for d in defs if not d['comdat']]
            # owner: wolstart.cpp, the existing RA2_GEOCONST_OWNER of the other geometry constants; else the first
            owner = next((d for d in strong if d['tu'].endswith('/wolstart.cpp')), (strong or defs)[0])
            for d in defs:
                if d is owner:
                    continue
                tu, data, rows = prepared[d['object']]
                data, hit = localize(data, {sym})
                prepared[d['object']] = (tu, data, rows)
                cellfix.append(dict(symbol=sym, localized_in=tu, owner=owner['tu']))
    cell_defs = dup_defs
    labels = add_labels(objects, prepared, rj(Path(args.labels))) if getattr(args, 'labels', None) else []
    if getattr(args, 'pickfix', False):
        pick_any_fix.drop_dead = bool(getattr(args, 'pickfix_drop', False))     # tools6: --pickfix-drop
        pickfix = pick_any_fix(objects, prepared, claims, same_size=not getattr(args, 'pickfix_size_only', False))
    else:
        pickfix = []
    fold, fold_aliases = None, []
    if getattr(args, 'fold', None):
        # tools6: link-step folding of twin bodies (re-proved here, on the objects of this link)
        ftab = rj(Path(args.fold))
        fold, fold_aliases = fold_twins(objects, prepared, claims, ftab['rows'] if 'rows' in ftab else ftab,
                                        aliases=rj(Path(args.aliases)) if getattr(args, 'aliases', None) else None,
                                        labels={l['label'] for l in labels})
        fold['file'] = str(args.fold)
    for name in objects:
        (build / 'objects' / name).write_bytes(prepared[name][1])
    inputs = ['objects/' + n for n in objects]
    # order file
    ordered = sorted((r for r in claims + extra + named_extra if r.get('link_symbol') and not r.get('reason')),
                     key=lambda r: (int(r['rva'], 16), r.get('index', 1 << 30)))
    if mode == 'strict':
        # strict: public claim names only (statics cannot be ordered without changing the objects)
        ordered = []
        for r in claims:
            tu, data, rows = prepared[r['object']] if r['object'] else (None, None, None)
            r['link_symbol'] = r['symbol']
        ordered = sorted(claims, key=lambda r: (int(r['rva'], 16), r['index']))
    seen, order_lines, slots = set(), [], []
    for r in ordered:
        key = r['link_symbol']
        if key in seen or (mode != 'strict' and r['tu'] == TAIL_ASM):
            continue
        seen.add(key)
        slots.append(dict(rva=int(r['rva'], 16), kind=r['kind'], link_symbol=key, object=r.get('object'),
                          size=r.get('size') or r.get('checked_size'), index=r.get('index')))
    if mode == 'reserved':
        slots = reserve_gaps(slots, claims + extra + named_extra, text_start, text, build, inputs)
    order_lines = [s['link_symbol'][1:] if s['link_symbol'].startswith('_') else s['link_symbol'] for s in slots]
    libs = list(CRT_LIBS) + IMPORT_LIBS + list(getattr(args, 'lib', None) or [])   # link6: --lib UUID.LIB --lib DXGUID.LIB
    rc_b, log_b, bink = make_bink_lib(build)
    libs.append('binkw32.lib')
    # placeholders for undefined externals (diagnostic modes only)
    placeholders = []
    if mode != 'strict':
        defined, undefined = set(), set()
        for n in objects:
            d, u = defined_undefined(prepared[n][1])
            defined |= d
            undefined |= u
        lib_defs = library_publics([VC6 / 'VC98' / 'LIB' / l for l in libs if l != 'binkw32.lib'] + [build / 'binkw32.lib'])
        remaining = sorted(undefined - defined - lib_defs)
        # a reference whose retail address is claimed under another name -> weak alias to that claim's link symbol;
        # any other reference with a retail address -> absolute symbol at the retail VA (diagnostic: keeps the
        # relocated operand bytes comparable); else a 1-byte tail placeholder.
        claim_at = {}
        for r in claims:
            if r.get('link_symbol') and not r.get('reason'):
                claim_at.setdefault(int(r['rva'], 16), r['link_symbol'])
        ex = ObjectWriter()
        for nm in remaining:
            e = symmap.get(nm)
            va = int(e['address'], 16) if e else None
            if va is not None and va - BASE in claim_at and claim_at[va - BASE] != nm:
                ex.add_alias(nm, claim_at[va - BASE])
                placeholders.append(dict(symbol=nm, how='alias', target=claim_at[va - BASE]))
            elif va is not None:
                ex.add_absolute(nm, va)
                placeholders.append(dict(symbol=nm, how='absolute', va=hex(va)))
            else:
                ex.add_code_comdat([nm], 1, align=1, section='.text$zz')
                placeholders.append(dict(symbol=nm, how='tail placeholder'))
        (build / 'objects' / 'externs.obj').write_bytes(ex.build())
        inputs.append('objects/externs.obj')
    if getattr(args, 'aliases', None):
        # link7: labelled link-step name table (non-source): {referenced name: defined name at the same retail address}.
        # Each entry becomes a COFF weak external (search alias); no game-code byte changes, every relocation resolves
        # to the definition that sits at the retail target address.  Interim until the W18 source renames are made.
        al = rj(Path(args.aliases))
        aw = ObjectWriter()
        for nm, e in sorted(al.items()):
            aw.add_alias(nm, e['target'] if isinstance(e, dict) else e)
        (build / 'objects' / 'aliases.obj').write_bytes(aw.build())
        inputs.append('objects/aliases.obj')
        placeholders.append(dict(how='alias table', file=str(args.aliases), entries=len(al)))
    if fold_aliases:
        # tools6: folds.obj (weak externals twin -> claim).  Not named aliases*.obj, so the map rows at the claimed body keep the
        # claim class in level2_build_exe.unclaimed_code / level2_reach.classify_text.
        fw = ObjectWriter()
        for t, c in fold_aliases:
            fw.add_alias(t, c)
        (build / 'objects' / 'folds.obj').write_bytes(fw.build())
        inputs.append('objects/folds.obj')
    options = ['/NOLOGO', '/MACHINE:IX86', '/SUBSYSTEM:WINDOWS,4.0', '/NODEFAULTLIB', '/INCREMENTAL:NO',
               '/BASE:0x400000', '/FIXED', '/OPT:REF' if getattr(args, 'optref', False) else '/OPT:NOREF', '/OPT:NOICF', '/MAP:game.map',
               '/OUT:game.exe']
    if getattr(args, 'split_debug', False):
        options.extend(['/Brepro', '/DEBUG', '/DEBUGTYPE:CV', '/PDB:NONE'])
    if getattr(args, 'force', False):    # link6: /FORCE:UNRESOLVED only to get a map; the image is deleted below, never run
        options.insert(1, '/FORCE')   # unresolved AND multiply defined (the claimless twins)
    for entry in (Path(__file__).resolve().parents[4] / 'metadata/link/layout_guid_members.rsp').read_text(encoding='ascii').splitlines():
        if entry.startswith('/INCLUDE:'):
            options.append(entry)
        elif entry.upper().endswith('.LIB') and entry not in libs:
            libs.append(entry)
    # Optional standard-build hook, after all support objects and import libraries exist.
    prepare_order = getattr(args, 'prepare_order', None)
    if prepare_order:
        slots = prepare_order(build, units, objects, claims, libs)
        order_lines = [s['link_symbol'].removeprefix('_') for s in slots]
        options.insert(1, '/ORDER:@order.txt')
    (build / 'order.txt').write_text('\n'.join(order_lines) + '\n', encoding='latin1')
    (build / 'link.rsp').write_text('\n'.join(options + inputs + libs) + '\n', encoding='latin1')
    env = vc_env(build)
    link_view = getattr(args, 'link_view', None)
    view = link_view(build, VC6, env) if link_view else contextlib.nullcontext((build, env))
    with view as (work, child_env), (build / 'link.log').open('wb') as stream:
        p = subprocess.run([str(LINK), '@link.rsp'], cwd=work, env=child_env, stdout=stream, stderr=subprocess.STDOUT,
                           timeout=1800)
    log = (build / 'link.log').read_text(encoding='latin1')
    diags = collections.Counter(re.findall(r'\b(LNK\d+)\b', log))
    r3fix = None
    if getattr(args, 'r3fix', False) and (build / 'game.exe').is_file():
        # tools2 (port3 proposal 5): post-link patch of the ??_R3 attribute dwords that differ from retail's CHD of the same
        # type (rtti_check.py; non-game RTTI data, labelled in plan.json 'r3fix'; never code bytes)
        sys.path.insert(0, str(HERE))
        import rtti_check as R3
        res3 = R3.check((build / 'game.exe').read_bytes(), map_publics(build / 'game.map'))
        r3fix = dict(status=res3['status'], patched=0, patches=R3.patch(build, res3),
                     not_patched=[r for r in res3['rows'] if r['status'] in ('bases_differ', 'no_retail', 'unreadable')])
        r3fix['patched'] = len(r3fix['patches'])
    plan = dict(mode=mode, tag=tag, report=manifest['report'], objects=len(objects), libs=libs, options=options,
                claims=claims, extra=extra, named_extra=named_extra, slots=[dict(s, rva=hex(s['rva'])) for s in slots],
                retired=len(retired), pins=pins, cellfix=cellfix, pickfix=pickfix, labels=labels, r3fix=r3fix,
                cell_defs=cell_defs, placeholders=placeholders,
                bink_lib=dict(returncode=rc_b, log=log_b, names=bink),
                object_order=[dict(object=n, tu=prepared[n][0]) for n in objects])
    if fold is not None:                     # tools6: only with --fold (plan.json unchanged otherwise)
        plan['fold'] = fold
    wj(build / 'plan.json', plan)
    if retired:
        wj(build / 'retired.json', retired)
    res = dict(tag=tag, returncode=p.returncode, diagnostics=dict(diags), image=(build / 'game.exe').is_file(),
               map=(build / 'game.map').is_file(), placeholders=len(placeholders), retired=len(retired),
               pins=len(pins), cellfix=len(cellfix), pickfix=len(pickfix), labels=len(labels),
               r3fix=r3fix.get('patched') if r3fix else None)
    if fold is not None:                     # tools6: only with --fold (link_result.json unchanged otherwise)
        res['fold'] = dict(folded=fold['folded'], refused=len(fold['refused']), definitions_retired=fold['definitions_retired'])
    if getattr(args, 'pickfix_drop', False):
        res['pickfix_dropped'] = sum(1 for r in pickfix if r.get('dropped_sections'))
    wj(build / 'link_result.json', res)
    if getattr(args, 'force', False) and (build / 'game.exe').is_file():
        (build / 'game.exe').unlink()    # link6: the forced image is never kept or run
    print(json.dumps(res))


def code_comdats(data):
    """{public name: (symbol index, section, size, selection)} of the code COMDAT keys in one object."""
    headers = section_info(data)
    symoff = struct.unpack_from('<I', data, 8)[0]
    sel, out = {}, {}
    syms = read_symbols(data)
    for idx, name, value, sec, storage, aux in syms:
        if storage == 3 and aux and not value and sec > 0:
            sel[sec] = data[symoff + 18 * (idx + 1) + 14]
    for idx, name, value, sec, storage, aux in syms:
        if storage == 2 and sec > 0 and not value and headers[sec][3] & CODE and headers[sec][3] & COMDAT:
            out.setdefault(name, (idx, sec, headers[sec][1], sel.get(sec)))
    return out


def add_symbol(data, name, value, section, storage=2):
    """tools2: append one symbol record (no aux) to a COFF object.  Existing symbol indices (and so every relocation)
    stay valid; the string table moves by 18 bytes.  Refuses objects with section data or relocations after the symbol
    table (VC6 objects keep the symbol + string table last)."""
    nsec = struct.unpack_from('<H', data, 2)[0]
    symoff, count = struct.unpack_from('<II', data, 8)
    strings = symoff + 18 * count
    for i in range(nsec):
        at = 20 + 40 * i
        size, raw, relptr, lnptr = struct.unpack_from('<IIII', data, at + 16)
        nrel = struct.unpack_from('<H', data, at + 32)[0]
        if (raw and raw + size > symoff) or (nrel and relptr + 10 * nrel > symoff):
            raise ValueError('object has data after the symbol table')
    strsize = struct.unpack_from('<I', data, strings)[0]
    table = bytearray(data[strings:strings + strsize])
    enc = name.encode('latin1')
    if len(enc) <= 8:
        field = enc.ljust(8, b'\0')
    else:
        field = struct.pack('<II', 0, len(table))
        table.extend(enc + b'\0')
        struct.pack_into('<I', table, 0, len(table))
    rec = field + struct.pack('<IhHBB', value, section, 0, storage, 0)
    out = bytearray(data[:strings]) + rec + table + data[strings + strsize:]
    struct.pack_into('<I', out, 12, count + 1)
    return bytes(out)


def add_labels(objects, prepared, labels):
    """tools2 (2026-12-01, split1 proposal 2): link-step public labels inside an existing data object.

    labels JSON: {label decoration: {"base": base decoration, "offset": int or "0x..", "reason": text}}.
    For each entry the ONE object holding the strong definition of `base` (storage 2, section > 0) gets a new external
    symbol `label` in the same section at base value + offset, so every reference to `label` resolves to
    base + offset in the image.  Example: ?Online_Session_State@@3HA = ?Session@@3VSessionClass@@A + 0x0C
    (Session.TournamentState, retail 0xa255d4): the claimed wonline / wolstart / ownrdraw users and the near-equal
    stats.cpp reach the one retail field, with no code-byte change (AGENTS rule 22, non-game link step).
    Refused (SystemExit) when: the base has no or several strong definitions, any linked object already defines the
    label (remove the source definition first: LinkExtras.cpp), or the offset is outside the base's extent in its
    object (next symbol of the section, else the section end).  Rows: label, base, offset, object, tu, value, extent."""
    rows = []
    for label, e in sorted(labels.items()):
        base = e['base']
        off = int(e['offset'], 0) if isinstance(e['offset'], str) else int(e['offset'])
        hits, clash = [], []
        for n in objects:
            tu, data, _ = prepared[n]
            for idx, nm, value, sec, storage, aux in read_symbols(data):
                if storage == 2 and sec > 0 and nm == base:
                    hits.append((n, idx, value, sec))
                if storage == 2 and (sec > 0 or (sec == 0 and value)) and nm == label:
                    clash.append(prepared[n][0])
        if clash:
            raise SystemExit('add_labels: %s is already defined by %s' % (label, clash))
        if len(hits) != 1:
            raise SystemExit('add_labels: base %s has %d strong definitions' % (base, len(hits)))
        n, idx, value, sec = hits[0]
        tu, data, rows_ = prepared[n]
        size = section_info(data)[sec][1]
        nxt = sorted(v for i, nm, v, s, st, aux in read_symbols(data) if s == sec and st in (2, 3) and v > value
                     and not nm.startswith('.'))
        extent = (nxt[0] if nxt else size) - value
        if not 0 <= off < extent:
            raise SystemExit('add_labels: %s offset 0x%x outside %s extent 0x%x' % (label, off, base, extent))
        prepared[n] = (tu, add_symbol(data, label, value + off, sec), rows_)
        rows.append(dict(label=label, base=base, offset=hex(off), object=n, tu=tu, section=sec, value=hex(value + off),
                         extent=hex(extent), reason=e.get('reason')))
    return rows


def comdat_signature(data, sec):
    """tools2 (2026-12-01): (relocation-masked bytes, relocation targets) of code COMDAT section `sec` of one object.
    Targets: (offset, type, name) for an external (storage 2 / weak 105) symbol; for a static or section symbol the
    entry is ('local', offset, type, name) - a local of one object is never the same entity as another object's local,
    so a copy that reaches a local differs from every other copy.  Used by pick_any_fix and mirrored by
    level2_codetwin_audit.comdat_signature."""
    at, size, raw, flags = section_info(data)[sec]
    body = bytearray(data[raw:raw + size]) if raw else bytearray(size)
    relptr = struct.unpack_from('<I', data, at + 24)[0]
    nrel = struct.unpack_from('<H', data, at + 32)[0]
    syms = {s[0]: s for s in read_symbols(data)}
    targets = []
    for i in range(nrel):
        off, idx, typ = struct.unpack_from('<IIH', data, relptr + 10 * i)
        body[off:off + 4] = b'\0\0\0\0'
        _, name, value, tsec, storage, aux = syms[idx]
        if storage in (2, 105):
            targets.append((off, typ, name))
        else:
            targets.append(('local', off, typ, name))
    return bytes(body), tuple(targets)


def pick_any_fix(objects, prepared, claims, same_size=True):
    """--pickfix: where another object holds a pick-any copy of a claimed public COMDAT, retire that copy (exelink v2
    providers.rewrite: drop and forward, or localise) so LINK keeps the claimed one, when the copy
      * has a DIFFERENT size (final1 / exec2 rule), or
      * tools2 (2026-12-01, link10 proposal 2; off with --pickfix-size-only): has the SAME size but its relocation-masked
        bytes or its relocation targets differ from the claimed copy (comdat_signature).  This closes the same-size
        pick-any byte mismatches (??_GBitText, ??_GReferenceCounted, ??_GSuperClass, ??_GTerritory,
        DynamicVectorClass<MSAnim*>::ID).
    Identical copies (same size, bytes and targets) are left to LINK's own selection: whichever is picked runs the
    claimed code.  No game-code bytes change: the claimed body is linked as compiled (AGENTS rule 22 link step).
    tools2 fix: in strict mode the claim rows carry no link_symbol yet when this runs (it is set later from the symbol),
    so the old test `link_symbol == symbol` selected nothing and --pickfix was a no-op in every strict link.  A claim
    whose link_symbol is unset now counts with its own symbol.
    Each row records `why` (size / bytes / targets) and the rewrite action.
    names5 (2026-12-01): a claim whose own copy is NODUPLICATES (selection 1, a normal definition) also retires every pick-any
    (selection 2) copy of its name in another object: VC6 LINK rejects that pair (LNK2005 + LNK1169, measured), so an `inline`
    split-module twin that its TU still emits out of line can never coexist with the claim.  A NODUPLICATES pair stays a real
    duplicate definition (not touched).  Off with pick_any_fix.nodup = False."""
    tables = {n: code_comdats(prepared[n][1]) for n in objects}
    want = {}
    for c in claims:
        if c.get('object') and c.get('link_symbol') in (None, c['symbol']) and not c.get('reason'):
            t = tables[c['object']].get(c['symbol'])
            if t and t[3] == 2:
                want.setdefault(c['symbol'], (c['object'], t[2], t[1]))
            elif t and t[3] == 1 and getattr(pick_any_fix, 'nodup', True):
                # names5: a NODUPLICATES claim (a normal out-of-line definition) next to a pick-any copy of the same name in
                # another object (an `inline` split-module twin that its own TU still emits: keyboard.cpp Peek_Element ...)
                # is LNK2005 + LNK1169 in VC6 LINK whatever the bytes; the pick-any copy is always retired (claimed body runs).
                want.setdefault(c['symbol'], (c['object'], t[2], t[1], 'nodup'))
    sigs = {}

    def sig(n, sec):
        if (n, sec) not in sigs:
            sigs[(n, sec)] = comdat_signature(prepared[n][1], sec)
        return sigs[(n, sec)]
    done = []
    for n in objects:
        edits, why = {}, {}
        for name, (idx, sec, size, sel) in tables[n].items():
            if name not in want or want[name][0] == n:
                continue
            wobj, wsize, wsec = want[name][:3]
            if len(want[name]) > 3:   # names5: NODUPLICATES claim
                if sel == 2:
                    why[idx] = 'pick-any copy next to a NODUPLICATES claim (LNK2005)'
            elif size != wsize:
                why[idx] = 'size %d != claimed %d' % (size, wsize)
            elif same_size:
                b1, t1 = sig(n, sec)
                b2, t2 = sig(wobj, wsec)
                if b1 != b2:
                    why[idx] = 'same size, %d bytes differ' % sum(1 for x, y in zip(b1, b2) if x != y)
                elif t1 != t2:
                    why[idx] = 'same size and bytes, relocation targets differ'
            if idx in why:
                edits[idx] = ('retire', dict(name=name, object=n))
        if edits:
            tu, data, rows = prepared[n]
            caps = captured_refs(data, set(edits))
            new = rewrite(data, edits)
            redirected = {}
            for i, v in edits.items():
                if caps.get(i) and v[1].get('action') == 'localize definition in private object':
                    # tools2: the localised copy would keep its own object's references (vtable slots, direct calls).
                    # Append an undefined external of the same name and point exactly those relocations at it, so they
                    # resolve to the claimed public copy; the localised body is then dead.  Relocation symbol indices
                    # only: no section byte changes.
                    nidx = struct.unpack_from('<I', new, 12)[0]
                    new = bytearray(add_symbol(bytes(new), v[1]['name'], 0, 0))
                    for owner_, pos in caps[i]:
                        struct.pack_into('<I', new, pos, nidx)
                    redirected[i] = len(caps[i])
                    new = bytes(new)
            dropped = {}
            if getattr(pick_any_fix, 'drop_dead', False):
                # tools6 (dead2 PROPOSALS 3, --pickfix-drop): a localised copy that nothing in its object references any more
                # (captured_refs 0, or every captured reference redirected above) is dropped together with its associative
                # children (.debug$F) instead of staying in .text as dead code.  No byte of a kept section changes.
                for i, v in edits.items():
                    if v[1].get('action') == 'localize definition in private object':
                        new, dropped[i] = TF.drop_dead_local(bytes(new), i)
            prepared[n] = (tu, new, rows)
            rows_ = [dict(name=v[1]['name'], object=n, tu=tu, claimed_object=want[v[1]['name']][0], why=why[i],
                          action=v[1].get('action'), captured_refs=len(caps.get(i, [])),
                          captured_by=[x[0] for x in caps.get(i, [])], redirected=redirected.get(i, 0))
                     for i, v in edits.items()]
            if getattr(pick_any_fix, 'drop_dead', False):
                for r_, i in zip(rows_, edits):
                    r_['dropped_sections'] = dropped.get(i, 0)
            done += rows_
    return done


def fold_twins(objects, prepared, claims, table, aliases=None, labels=None):
    """tools6 (dead2 PROPOSALS 2, virt1 PROPOSALS 4; --fold TABLE): link-step folding of twin bodies (twinfold.py).
    table: {twin name: {target: claim symbol, ...}} (level2_twinfold.py output 'rows', or a reviewed copy).  Each row is RE-PROVED
    on the objects of this link (after --cellfix / --labels / --pickfix): every definition of the twin has the claimed body's
    relocation-masked bytes and the same relocation targets (names canonical under the surviving rows and the link_aliases table;
    greatest fixpoint).  A row that fails, names a claim, a link_aliases key or a label, whose claim has no public code COMDAT key in
    its object, or whose claim name holds several retail RVAs (one-body guard) is REFUSED (recorded, not applied).  Applied rows: every definition of the twin is retired (drop and forward,
    or localise + redirect + drop when dead) and folds.obj gets the weak external twin -> claim.  Returns (record, alias rows)."""
    linked = TF.Linked([(n, prepared[n][0], prepared[n][1]) for n in objects])
    cb = TF.claim_bodies(linked, claims)
    claim_names = {c['symbol'] for c in claims}
    base = {k: (v['target'] if isinstance(v, dict) else v) for k, v in (aliases or {}).items()}
    pre_refused, rows = {}, {}
    multi = TF.multi_rva_claims(claims)
    for t, e in sorted(table.items()):
        c = e['target'] if isinstance(e, dict) else e
        if c in multi:
            pre_refused[t] = 'one-body guard: claim holds %d retail bodies' % len(multi[c])
        elif t in claim_names:
            pre_refused[t] = 'twin name is a claim'
        elif t in base:
            pre_refused[t] = 'twin name is a link_aliases key'
        elif labels and t in labels:
            pre_refused[t] = 'twin name is a --labels label'
        else:
            rows[t] = c
    alive, why = TF.fixpoint(rows, linked, cb, base)
    why.update(pre_refused)
    applied = []
    by_obj = collections.defaultdict(set)
    for t in alive:
        for n, s in linked.definitions(t):
            by_obj[n].add(t)
    for n in objects:
        if n not in by_obj:
            continue
        tu, data, rows_ = prepared[n]
        new, recs = TF.retire_names(data, by_obj[n], rewrite)
        prepared[n] = (tu, new, rows_)
        applied += [dict(r, target=alive[r['name']], object=n, tu=tu) for r in recs]
    target_of = lambda t: table[t]['target'] if isinstance(table[t], dict) else table[t]
    rec = dict(table=len(table), folded=len(alive), definitions_retired=len(applied),
               refused=[dict(twin=t, target=target_of(t), reason=r) for t, r in sorted(why.items())],
               aliases=[dict(twin=t, target=c) for t, c in sorted(alive.items())], rows=applied)
    return rec, sorted(alive.items())


def captured_refs(data, indices):
    """tools2: {symbol index: [(owner symbol, file offset of the relocation's symbol-index field)]} for the relocations in
    this object that use exactly that index from a section that is not a COMDAT-associative child (.debug$F) of the
    symbol's own section.  When rewrite() LOCALISES a retired copy (its section has an associative .debug$F, so it cannot
    be dropped), those references would keep binding to the local, unclaimed copy; pick_any_fix redirects them to a new
    undefined external of the same name.  An empty list means the localised copy is dead already (VC6 emits a separate
    undefined symbol for most references, e.g. ??_E -> ??_G)."""
    syms = {s[0]: s for s in read_symbols(data)}
    symoff = struct.unpack_from('<I', data, 8)[0]
    assoc_parent = {}
    for idx, name, value, sec, storage, aux in syms.values():
        if sec > 0 and storage == 3 and aux and not value:
            at = symoff + 18 * (idx + 1)
            if data[at + 14] == 5:
                assoc_parent[sec] = struct.unpack_from('<H', data, at + 12)[0]
    owner = {}
    for idx, name, value, sec, storage, aux in syms.values():
        if sec > 0 and storage in (2, 3) and not name.startswith(('.', '$')):
            owner.setdefault(sec, []).append((value, name))
    out = collections.defaultdict(list)
    for source in range(1, struct.unpack_from('<H', data, 2)[0] + 1):
        at = 20 + 40 * (source - 1)
        relptr = struct.unpack_from('<I', data, at + 24)[0]
        nrel = struct.unpack_from('<H', data, at + 32)[0]
        for i in range(nrel):
            off, idx = struct.unpack_from('<II', data, relptr + 10 * i)
            if idx in indices and assoc_parent.get(source) != syms[idx][3]:
                cands = [x for x in sorted(owner.get(source, [])) if x[0] <= off]
                out[idx].append((cands[-1][1] if cands else data[at:at + 8].rstrip(b'\0').decode('latin1'),
                                 relptr + 10 * i + 4))
    return out


def library_publics(paths):
    """Public symbols of COFF archives (first linker member)."""
    names = set()
    for path in paths:
        data = Path(path).read_bytes()
        if data[:8] != b'!<arch>\n':
            continue
        size = int(data[8 + 48:8 + 58].decode().strip())
        body = data[68:68 + size]
        n = struct.unpack_from('>I', body)[0]
        strings = body[4 + 4 * n:]
        names.update(s.decode('latin1') for s in strings.split(b'\0')[:n])
    return names


def reserve_gaps(slots, rows, text_start, text, build, inputs):
    """Insert retail-byte stubs for every unclaimed interval of [text_start, GAME_END) between ordered slots.
    Slot extents come from the compiled COFF sizes; LINK alignment padding is absorbed by the stubs (align 1)."""
    out = []
    srt = sorted(slots, key=lambda s: s['rva'])
    w = ObjectWriter()
    pos = text_start
    n = 0
    for s in srt:
        if s['rva'] < GAME_END and s['rva'] > pos:
            name = '_fl_gap_%08x' % pos
            w.add_code_comdat([name], s['rva'] - pos, align=1,
                              fill=bytes(text[pos - text_start:s['rva'] - text_start]))
            out.append(dict(rva=pos, kind='gap', link_symbol=name, object='gaps.obj', size=s['rva'] - pos))
            n += 1
        out.append(s)
        pos = max(pos, s['rva'] + (s['size'] or 0))
    if pos < GAME_END:
        name = '_fl_gap_%08x' % pos
        w.add_code_comdat([name], GAME_END - pos, align=1, fill=bytes(text[pos - text_start:GAME_END - text_start]))
        out.append(dict(rva=pos, kind='gap', link_symbol=name, object='gaps.obj', size=GAME_END - pos))
    (build / 'objects' / 'gaps.obj').write_bytes(w.build())
    inputs.append('objects/gaps.obj')
    return out


# ---------------------------------------------------------------- measure
PUB = re.compile(r'^\s*([\da-f]{4}):([\da-f]{8})\s+(\S+)\s+([\da-f]{8})\s+(.*?)\s*$', re.I)


def map_publics(path):
    pubs = collections.defaultdict(list)
    statics = False
    for line in path.read_text(encoding='latin1').splitlines():
        if 'Static symbols' in line:
            statics = True
        m = PUB.match(line)
        if m and int(m[4], 16) >= BASE:
            prov = re.sub(r'^(?:(?:f|i)\s+)+', '', m[5], flags=re.I)
            pubs[m[3]].append((int(m[4], 16) - BASE, prov, statics))
    return pubs


def lookup(pubs, key, obj=None):
    """One map entry for `key`: the entry of the expected object, else the single public, else None."""
    cands = pubs.get(key, [])
    if obj:
        own = [c for c in cands if c[1].lower().split(':')[-1].startswith(obj[:-4].lower())]
        if len(own) == 1:
            return own[0]
        if own:
            return None
    pub = [c for c in cands if not c[2]]
    return pub[0] if len(pub) == 1 else (cands[0] if len(cands) == 1 else None)


def measure(args):
    build = BUILD / args.tag
    plan = rj(build / 'plan.json')
    pubs = map_publics(build / 'game.map')
    orig = original()
    res = dict(tag=args.tag, mode=plan['mode'])
    # claims
    st = collections.Counter()
    rows = []
    for c in plan['claims']:
        key = c.get('link_symbol') or c['symbol']
        target = int(c['rva'], 16)
        hit = lookup(pubs, key, c.get('object'))
        if hit is not None:
            got = hit[0]
            own = c.get('object') and hit[1].lower().split(':')[-1].startswith(c['object'][:-4].lower())
            status = ('exact' if got == target else 'displaced') + ('' if own else '_other_object')
        else:
            got, status = None, 'absent' if not pubs.get(key) else 'ambiguous'
        st[status] += 1
        rows.append(dict(index=c['index'], rva=c['rva'], tu=c['tu'], symbol=c['symbol'], status=status,
                         linked=hex(got) if got is not None else None, delta=(got - target) if got is not None else None,
                         reason=c.get('reason')))
    res['claims'] = dict(st)
    # transitions along the ordered slots
    trans = []
    prev = None
    unmeasured = 0
    for s in plan['slots']:
        hit = lookup(pubs, s['link_symbol'], s.get('object'))
        if hit is None:
            unmeasured += 1
            continue
        cand = [hit]
        rva = int(s['rva'], 16)
        delta = cand[0][0] - rva
        if prev is None or delta != prev['delta']:
            trans.append(dict(target=s['rva'], linked=hex(cand[0][0]), delta=delta, kind=s['kind'], symbol=s['link_symbol'],
                              prev=prev))
        prev = dict(target=s['rva'], delta=delta, kind=s['kind'], symbol=s['link_symbol'], size=s.get('size'),
                    linked=hex(cand[0][0]))
    res['transitions'] = len(trans)
    res['unmeasured_slots'] = unmeasured
    res['first_transitions'] = [classify(t, plan) for t in trans[:40]]
    # data placement
    symmap = rj(META / 'level2_symbols.json')
    head_o, secs_o = pe_sections(orig)
    def sec_of(secs, rva):
        for s in secs:
            if s['rva'] <= rva < s['rva'] + max(s['vsize'], s['rsize']):
                return s['name']
    dstat = collections.Counter()
    drows = []
    for name, e in symmap.items():
        if e['evidence'] != 'data':
            continue
        target = int(e['address'], 16) - BASE
        cand = pubs.get(name, [])
        sec = sec_of(secs_o, target) or '?'
        if not cand:
            dstat[(sec, 'absent')] += 1
            continue
        got = cand[0][0]
        k = 'exact' if any(c[0] == target for c in cand) else 'displaced'
        dstat[(sec, k)] += 1
        drows.append(dict(symbol=name, section=sec, target=hex(target), linked=hex(got), delta=got - target, status=k))
    res['data'] = {'%s %s' % k: v for k, v in sorted(dstat.items())}
    first_d = {}
    for d in sorted(drows, key=lambda d: int(d['target'], 16)):
        if d['status'] == 'displaced' and d['section'] not in first_d:
            first_d[d['section']] = d
    res['data_first_displaced'] = first_d
    dd = collections.defaultdict(collections.Counter)
    for d in drows:
        dd[d['section']][d['delta']] += 1
    res['data_delta_histogram'] = {k: v.most_common(8) for k, v in dd.items()}
    # image
    img = build / 'game.exe'
    if img.is_file():
        data = img.read_bytes()
        head_l, secs_l = pe_sections(data)
        res['sections_linked'] = [dict(s, rva=hex(s['rva']), vsize=hex(s['vsize'])) for s in secs_l]
        res['sections_original'] = [dict(s, rva=hex(s['rva']), vsize=hex(s['vsize'])) for s in secs_o]
        res['entry'] = dict(linked=hex(head_l['entry']), original=hex(head_o['entry']))
        cmp = {}
        for so in secs_o:
            sl = next((s for s in secs_l if s['name'] == so['name']), None)
            if not sl:
                cmp[so['name']] = 'missing in linked image'
                continue
            a = orig[so['raw']:so['raw'] + so['vsize']]
            b = data[sl['raw']:sl['raw'] + min(sl['vsize'], sl['rsize'])]
            n = min(len(a), len(b))
            diff = sum(1 for i in range(n) if a[i] != b[i]) if sl['rva'] == so['rva'] else None
            first = next((i for i in range(n) if a[i] != b[i]), None) if diff else None
            cmp[so['name']] = dict(same_rva=sl['rva'] == so['rva'], size_original=len(a), size_linked=sl['vsize'],
                                   differing_bytes=diff, first_difference=hex(so['rva'] + first) if first is not None else None)
            if so['name'] == '.text' and diff:
                cmp[so['name']]['runs_in_game_region'] = diff_runs(a, b, so['rva'], plan)
        res['section_compare'] = cmp
    wj(build / 'measure.json', res)
    if img.is_file():
        img.unlink()   # extra1: never keep or run a linked image
    wj(build / 'claims_rows.json', rows)
    print(json.dumps({k: res[k] for k in ('claims', 'transitions', 'unmeasured_slots', 'data')}))


def diff_runs(a, b, base, plan):
    """Differing bytes grouped by the ordered slot that contains them."""
    slots = sorted((int(s['rva'], 16), s) for s in plan['slots'])
    starts = [x[0] for x in slots]
    per = collections.Counter()
    for i in range(min(len(a), len(b))):
        if a[i] != b[i]:
            rva = base + i
            k = bisect.bisect_right(starts, rva) - 1
            s = slots[k][1] if k >= 0 else None
            per[(s['kind'], s['rva'], s['link_symbol']) if s and rva < GAME_END else ('tail', None, None)] += 1
    kinds = collections.Counter()
    for (kind, rva, sym), n in per.items():
        kinds[kind] += n
    return dict(by_kind=dict(kinds), slots_with_differences=len(per),
                top=[dict(kind=k, rva=r, symbol=s, bytes=n) for (k, r, s), n in per.most_common(25)])


def classify(t, plan):
    p = t['prev']
    if p is None:
        t['cause'] = 'first measured slot'
        return t
    span = int(t['target'], 16) - int(p['target'], 16)
    actual = int(t['linked'], 16) - int(p['linked'], 16)
    size = p.get('size') or 0
    if p['kind'] in ('near_equal', 'named_unclaimed') and size != span:
        cause = '%s body %d B against a %d B retail interval' % (p['kind'], size, span)
    elif size and size < span and actual < span:
        cause = 'unclaimed retail interval of %d B after the preceding body (missing function or fill)' % (span - size)
    elif actual > span:
        cause = 'preceding body/alignment takes %d B more than the retail interval' % (actual - span)
    else:
        cause = 'alignment or size: span %d, linked %d, body %d' % (span, actual, size)
    t['cause'] = cause
    t['retail_span'] = span
    t['linked_span'] = actual
    return t


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest='cmd', required=True)
    s = sub.add_parser('snapshot')
    s.add_argument('--report')
    l = sub.add_parser('link')
    l.add_argument('--mode', choices=('strict', 'natural', 'reserved'), required=True)
    l.add_argument('--cellfix', action='store_true')
    l.add_argument('--optref', action='store_true', help='/OPT:REF instead of /OPT:NOREF (drops unreferenced COMDATs)')
    l.add_argument('--pickfix', action='store_true', help='retire differing pick-any copies of claimed COMDATs')
    l.add_argument('--tag')
    l.add_argument('--objects', help='extra1: alternate object manifest below build/ (default objects.json)')
    l.add_argument('--lib', action='append', help='link6: extra library after the import libraries (UUID.LIB, DXGUID.LIB)')
    l.add_argument('--force', action='store_true', help='link6: strict link with /FORCE:UNRESOLVED for a map; the image is deleted')
    l.add_argument('--aliases', help='link7: JSON {referenced name: defined name (or {target: ...})} -> weak-alias object aliases.obj')
    l.add_argument('--keep', action='store_true', help='link7: keep the image for one immediate measurement by imgcheck.py (deleted there)')
    l.add_argument('--labels', help='tools2: JSON {label: {base, offset, reason}} -> public label at base + offset in the base object')
    l.add_argument('--pickfix-size-only', action='store_true', help='tools2: old --pickfix rule (retire only copies of another size)')
    l.add_argument('--r3fix', action='store_true', help='tools2: post-link patch of the ??_R3 attribute dwords that differ from GAME.EXE (rtti_check.py)')
    l.add_argument('--fold', help='tools6: twin fold table (level2_twinfold.py JSON {"rows": {twin: {target: claim}}}); each row re-proved')
    l.add_argument('--pickfix-drop', action='store_true', help='tools6: with --pickfix, drop localised copies nothing references (+ .debug$F)')
    m = sub.add_parser('measure')
    m.add_argument('--tag', required=True)
    a = ap.parse_args()
    {'snapshot': snapshot, 'link': link, 'measure': measure}[a.cmd](a)


if __name__ == '__main__':
    main()
