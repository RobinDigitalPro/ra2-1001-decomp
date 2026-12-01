"""Level-2 check: compile src/ra2 translation units with VC6 and verify claimed byte matches.

Inputs (canonical):  P/metadata/level2_functions.json, P/metadata/level2_symbols.json, P/src/ra2/*.
Outputs (generated): W/build/level2/*.obj and W/analysis/level2/reports/check_<utc>.json.
Read-only on GAME.EXE.  A function is 'matched' only when every byte outside relocations is equal
and every relocation is bound to an address with verified evidence.  This never edits metadata.

Unpatched-image mode (default since repack2, 2026-12-01): GAME.EXE is loaded, every entry of
P/metadata/level2_repack_patches.json is verified (patched_hex == GAME.EXE bytes) and reverted to original_hex in memory, and
all claims are checked against that 1.001 image.  Claims containing table entries are reported as "matched with repack
patch" (rule 15).  usage: python -I level2_check.py [<tu substring> ...] [--shipped-image] [--out DIR] [--library-json PATH]
  --shipped-image  diagnostic: check against the shipped bytes without reverting the table.
  --out DIR        objects go to DIR/obj and the report to DIR (default W/build/level2 and W/analysis/level2/reports); for agents
                   that must not share the canonical object folder.
  --library-json   read the VC6 library rows from PATH instead of P/metadata/level2_library.json (review of a proposed row patch).

Library names (tools3, 2026-12-01): a binding whose symbol is a NAMED VC6 library / CRT / import function (a public of the
libraries finallink links: LIBCMT, LIBCPMT, COMSUPP, OLDNAMES and the import libraries; or a level2_library / crt_calibration /
import-thunk name) that is neither claimed nor defined by a game object, at a .text address, verifies ONLY by name: the
level2_library row of that symbol (or of its OLDNAMES default, e.g. _strdup -> __strdup) starts at the address, a verified
import-thunk row of that name, or a level2_symbols 'crt' / 'import_thunk' entry whose crt_symbol / IAT import is that name.  An
autobind 'function_start' / 'aligned_start' entry (the original operand's address, i.e. pairing) no longer verifies such a name:
reach1 found OwnerDraw::Edit_Text calling _mbsnbcnt where retail calls __mbsnccnt, accepted as 'indexed function start'.
Failures read 'library name without retail row' (no row names it) or 'library function X: retail row at A, not B'.  A name
listed both as a row's own (first) symbol and as an extra symbol of another row counts only at its own row.
The report also lists 'name_conflicts' (diagnostic, status unchanged): a game-name binding verified by an autobind
function_start / aligned_start entry at an address that is the claim RVA of a DIFFERENT symbol (same retail body, two names).
names5 (2026-12-01): each entry carries 'class' = icf_fold (two different functions - other class / template arguments, or
another member of one template instance - whose own compiled body equals the retail body: identical COMDAT folding, not an
error), executed_twin (defined by a game object, not a fold) or second_declaration (only referenced); plus 'defined_in' and
'folded_body'.  The summary prints the open count without icf_fold.
"""
import hashlib, json, os, re, struct, subprocess, sys, time
P = r'D:\OneDrive - RDI\Coding\RedAlert2'
W = r'D:\CodexTemp\RedAlert2Temp'
CRT_LIBS = ['LIBCMT.LIB', 'LIBCPMT.LIB', 'COMSUPP.LIB', 'OLDNAMES.LIB']   # the libraries finallink.py links (CRT_LIBS + IMPORT_LIBS)
IMPORT_LIBS = ['KERNEL32.LIB', 'USER32.LIB', 'GDI32.LIB', 'ADVAPI32.LIB', 'SHELL32.LIB', 'OLE32.LIB', 'OLEAUT32.LIB',
               'WINMM.LIB', 'WSOCK32.LIB', 'DDRAW.LIB', 'DSOUND.LIB', 'VERSION.LIB', 'COMCTL32.LIB', 'IMM32.LIB']
sys.path.insert(0, os.path.join(W, 'analysis', 'level2'))
from coffmatch import Obj, match_function  # noqa: E402

VC6 = os.path.join(W, 'tools', 'portable', 'vc6')
FLAGS = ['-nologo', '-c', '-O2', '-Ob2', '-Gr', '-GR', '-DNDEBUG', '-Gy']
SHA = '7fe00ee313b38b22e68d6c05aede041018206e29b71f5db9cc1afacc61588c6e'
FUNCS = os.path.join(W, 'analysis', 'functions_%s.jsonl' % SHA)
RTTI = os.path.join(W, 'analysis', 'level2', 'rtti_catalog.json')
ORD = json.load(open(os.path.join(W, 'analysis', 'level2', 'import_ordinals.json')))['tables']
CRT = os.path.join(W, 'analysis', 'level2', 'crt_calibration.json')


def image():
    B = open(os.path.join(P, 'RA2Original', 'GAME.EXE'), 'rb').read()
    if hashlib.sha256(B).hexdigest() != SHA:
        raise SystemExit('GAME.EXE identity mismatch')
    pe = struct.unpack_from('<I', B, 0x3c)[0]; n = struct.unpack_from('<H', B, pe + 6)[0]; so = struct.unpack_from('<H', B, pe + 20)[0]
    secs = []
    for i in range(n):
        o = pe + 24 + so + 40 * i
        name = B[o:o + 8].rstrip(b'\0').decode()
        vs, va, rs, ra = struct.unpack_from('<IIII', B, o + 8)
        secs.append((name, va, vs, rs, ra))
    return B, secs


REPACK = os.path.join(P, 'metadata', 'level2_repack_patches.json')   # AGENTS rule 15 patch table


def unpatch(B, secs):
    """Unpatched-image mode (repack2, 2026-12-01; AGENTS rules 15 and 22).  Returns (image bytes with every repack table entry
    reverted to original_hex, list of entry records).  Before reverting, each entry is verified: original_hex and patched_hex
    have the entry's length, the range lies inside one section's raw data, no two entries overlap, and patched_hex equals the
    GAME.EXE bytes there.  Any failure stops the check (a wrong table must never silently change claim results).  The claims
    are then checked against the 1.001 image as Westwood linked it, so the original C++ of a patched function or literal is
    checked like any other claim; the shipped GAME.EXE is that image plus the table.  A missing table file gives the image
    unchanged."""
    if not os.path.exists(REPACK):
        return B, []
    tab = json.load(open(REPACK, encoding='utf-8'))
    out, done = bytearray(B), []
    for e in tab.get('entries', []):
        rva, n = int(e['rva'], 16), int(e['length'])
        orig, pat = bytes.fromhex(e['original_hex']), bytes.fromhex(e['patched_hex'])
        if len(orig) != n or len(pat) != n or n <= 0:
            raise SystemExit('repack table entry %s: length %d, original %d, patched %d bytes' % (e['rva'], n, len(orig), len(pat)))
        sec = next(((name, sva, ra) for name, sva, vs, rs, ra in secs if sva <= rva and rva + n <= sva + rs), None)
        if sec is None:
            raise SystemExit('repack table entry %s (+%d): not inside the raw data of one section' % (e['rva'], n))
        off = sec[2] + rva - sec[1]
        if any(off < d['off'] + d['length'] and d['off'] < off + n for d in done):
            raise SystemExit('repack table entry %s overlaps another entry' % e['rva'])
        if bytes(out[off:off + n]) != pat:
            raise SystemExit('repack table entry %s: patched_hex %s differs from GAME.EXE %s' % (e['rva'], pat.hex(), bytes(out[off:off + n]).hex()))
        out[off:off + n] = orig
        done.append(dict(rva=e['rva'], length=n, section=sec[0], off=off, function=e.get('function', ''), kind=e.get('kind', 'code')))
    return bytes(out), done


def _mapped(vs, rs):
    """Mapped extent of a section: the loader maps max(VirtualSize, RawSize) rounded up to the 4 KB page and zero-fills the slack
    (2026-11-21: the repack no-CD patch keeps a variable at 0xb11ee0 in the .data page slack)."""
    return (max(vs, rs) + 0xfff) & ~0xfff


def read(B, secs, va, size):
    rva = va - 0x400000
    for name, sva, vs, rs, ra in secs:
        if sva <= rva < sva + _mapped(vs, rs):
            raw = B[ra + rva - sva: ra + min(rva - sva + size, rs)]
            return raw + b'\0' * (size - len(raw))  # bss tail reads as zero
    return None


def section_of(secs, va):
    rva = va - 0x400000
    for name, sva, vs, rs, ra in secs:
        if sva <= rva < sva + _mapped(vs, rs):
            return name


def import_map(B, secs):
    pe = struct.unpack_from('<I', B, 0x3c)[0]
    imp = struct.unpack_from('<I', B, pe + 24 + 96 + 8)[0]
    def off(rva):
        for name, sva, vs, rs, ra in secs:
            if sva <= rva < sva + rs:
                return ra + rva - sva
    out = {}
    o = off(imp)
    while True:
        ilt, ts, fc, name, iat = struct.unpack_from('<IIIII', B, o)
        if name == 0:
            break
        dll = B[off(name):B.index(b'\0', off(name))].decode()
        k = 0
        while True:
            e = struct.unpack_from('<I', B, off(ilt or iat) + 4 * k)[0]
            if e == 0:
                break
            fn = ('#%d' % (e & 0xffff)) if e & 0x80000000 else B[off(e) + 2:B.index(b'\0', off(e) + 2)].decode()
            out[0x400000 + iat + 4 * k] = (dll, fn)
            k += 1
        o += 20
    return out


TWIN_SKIP = ('??_C@', '__real@', '??_R', '??_7', '__imp_', '$L', '_$E', '??_G', '??_E', '__except_list')   # linkdefs1: not data objects of the game
UASM = os.path.join(W, 'tools', 'portable', 'uasm-2.57r', 'uasm64.exe')   # MASM-compatible (user-approved 2026-11-19)
UASM_FLAGS = ['-q', '-coff', '-Zg', '-X']


def split_asm_procs(data):
    """.asm TUs only: rewrite an assembler COFF object so that every PROC (function symbol) starts its own section,
    as CL /Gy does for C++, because match_function compares whole sections.  The code bytes are unchanged and
    relocations move with their PROC.  A relocation against the split code section's own section symbol is
    retargeted to the PROC that starts at its target, or else to a '$LA<n>' label (storage class 6) at the target
    inside the PROC that contains it (verified like a jump-table label only within the same PROC).  File-local
    (static) non-PROC labels in a split code section likewise become labels (storage class 6) of their PROC."""
    machine, nsec, ts, symptr, nsym, optsz, fchars = struct.unpack_from('<HHIIIHH', data, 0)
    strtab = data[symptr + 18 * nsym:]
    secs = []
    for i in range(nsec):
        o = 20 + optsz + 40 * i
        size, ptr, relptr, _, nrel, _, chars = struct.unpack_from('<IIIIHHI', data, o + 16)
        hdr = bytearray(data[o:o + 40])
        if hdr[0] == ord('/'):   # long name '/<offset>': UASM leaves stale bytes after the NUL; clear them
            hdr[0:8] = hdr[0:hdr.index(0, 0, 8) if 0 in hdr[0:8] else 8].ljust(8, b'\0')
        secs.append(dict(hdr=hdr, size=size, raw=bytearray(data[ptr:ptr + size]) if ptr else None,
                         rels=[list(struct.unpack_from('<IIH', data, relptr + 10 * k)) for k in range(nrel)], chars=chars))
    syms = []   # [record, [aux records], original index]
    i = 0
    while i < nsym:
        o = symptr + 18 * i
        syms.append([bytearray(data[o:o + 18]), [bytearray(data[o + 18 * (k + 1):o + 18 * (k + 2)]) for k in range(data[o + 17])], i])
        i += 1 + data[o + 17]

    def fields(rec):
        return struct.unpack_from('<IhHBB', rec, 8)   # value, section, type, storage class, aux count

    bounds = {}   # code section -> PROC start offsets
    for rec, aux, _ in syms:
        value, sec, typ, cls, _ = fields(rec)
        if sec > 0 and cls in (2, 3) and (typ >> 4) == 2 and secs[sec - 1]['chars'] & 0x20:
            bounds.setdefault(sec, {0}).add(value)
    newsecs, chunks = [], {}   # old section -> [(start, end, new section number)]
    for k, s in enumerate(secs, 1):
        if k not in bounds:
            newsecs.append(s); chunks[k] = [(0, s['size'], len(newsecs))]; continue
        b = sorted(bounds[k]) + [s['size']]
        chunks[k] = []
        for a, e in zip(b, b[1:]):
            if e > a:
                newsecs.append(dict(hdr=bytearray(s['hdr']), size=e - a, raw=bytearray(s['raw'][a:e]), chars=s['chars'],
                                    rels=[[r[0] - a, r[1], r[2]] for r in s['rels'] if a <= r[0] < e]))
                chunks[k].append((a, e, len(newsecs)))

    def locate(sec, value):
        for a, e, n in chunks[sec]:
            if a <= value < e:
                return n, value - a
        a, e, n = chunks[sec][-1]
        return n, value - a

    secsym = {}   # split old section -> original index of its section symbol
    for rec, aux, oi in syms:
        value, sec, typ, cls, _ = fields(rec)
        if sec > 0:
            if cls == 3 and value == 0 and not (typ >> 4) and sec in bounds and aux and sec not in secsym:
                secsym[sec] = oi; n = chunks[sec][0][2]
            else:
                n, value = locate(sec, value)
                if cls == 3 and not aux and (typ >> 4) != 2 and sec in bounds:
                    rec[16] = 6   # a file-local code label (e.g. a table after its PROC) becomes a label of its PROC
            struct.pack_into('<Ih', rec, 8, value, n)
    total = sum(1 + len(s[1]) for s in syms)
    extra = []
    for sec in bounds:
        for a, e, n in chunks[sec][1:]:
            rec = bytearray(next(s[0] for s in syms if s[2] == secsym[sec])) if sec in secsym else bytearray(b'.text\0\0\0' + bytes(10))
            struct.pack_into('<IhHBB', rec, 8, 0, n, 0, 3, 1)
            extra.append([rec, [bytearray(18)]])
    t = total + 2 * len(extra)
    funcs_at = {}
    for rec, aux, oi in syms:
        value, sec, typ, cls, _ = fields(rec)
        if sec > 0 and (typ >> 4) == 2 and value == 0:
            funcs_at.setdefault(sec, oi)
    labels = []
    for c in newsecs:
        for r in c['rels']:
            old = next((s for s, oi in secsym.items() if oi == r[1]), None)
            if old is None:
                continue
            rel32 = r[2] == 0x14
            target = struct.unpack_from('<i', c['raw'], r[0])[0] + (4 if rel32 else 0)
            m, off = locate(old, target)
            if off == 0 and m in funcs_at:
                r[1] = funcs_at[m]
            else:
                lab = bytearray(18); lab[0:8] = ('$LA%x' % len(labels)).encode().ljust(8, b'\0')
                struct.pack_into('<IhHBB', lab, 8, off, m, 0, 6, 0)
                r[1] = t; t += 1; labels.append([lab, []])
            struct.pack_into('<i', c['raw'], r[0], -4 if rel32 else 0)
    allsyms = [(s[0], s[1]) for s in syms] + [tuple(x) for x in extra] + [tuple(x) for x in labels]
    for rec, aux in allsyms:
        value, sec, typ, cls, na = fields(rec)
        if cls == 3 and value == 0 and aux and sec > 0 and not (typ >> 4):
            struct.pack_into('<IHH', aux[0], 0, newsecs[sec - 1]['size'], len(newsecs[sec - 1]['rels']), 0)
    head = bytearray(struct.pack('<HHIIIHH', machine, len(newsecs), ts, 0, 0, 0, fchars))
    pos = 20 + 40 * len(newsecs)
    body = bytearray()
    for c in newsecs:
        rawptr = pos + len(body) if c['raw'] is not None and c['size'] else 0
        if c['raw'] is not None:
            body += c['raw']
        relptr = pos + len(body) if c['rels'] else 0
        for r in c['rels']:
            body += struct.pack('<IIH', r[0], r[1], r[2])
        struct.pack_into('<IIIIHH', c['hdr'], 16, c['size'], rawptr, relptr, 0, len(c['rels']), 0)
        head += c['hdr']
    out = head + body
    symoff = len(out)
    for rec, aux in allsyms:
        out += rec + b''.join(aux)
    struct.pack_into('<II', out, 8, symoff, sum(1 + len(a) for _, a in allsyms))
    return bytes(out + strtab)


def compile_tu(tu, outdir):
    if tu.endswith('.asm'):   # hand-written assembly (MASM 6.13 objects in GAME.EXE), assembled with UASM
        base = os.path.splitext(os.path.basename(tu))[0]
        obj, raw = os.path.join(outdir, 'asm_' + base + '.obj'), os.path.join(outdir, 'asm_' + base + '.uasm.obj')
        for x in (obj, raw):
            if os.path.exists(x):
                os.remove(x)
        cmd = [UASM] + UASM_FLAGS + ['-I' + os.path.dirname(os.path.join(P, tu)), '-Fo' + raw, os.path.join(P, tu)]
        r = subprocess.run(cmd, capture_output=True, text=True, timeout=300)
        rc = r.returncode
        if rc == 0 and os.path.exists(raw):
            open(obj, 'wb').write(split_asm_procs(open(raw, 'rb').read()))
        else:
            rc = rc or 1
        return obj, dict(command=' '.join(cmd[1:]) + ' (then one section per PROC)', returncode=rc, output=(r.stdout + r.stderr)[-4000:])
    env = dict(os.environ)
    env['PATH'] = os.pathsep.join([os.path.join(VC6, 'VC98', 'BIN'), os.path.join(VC6, 'COMMON', 'MSDEV98', 'BIN'), env['PATH']])
    env['INCLUDE'] = os.path.join(VC6, 'VC98', 'INCLUDE') + os.pathsep + os.path.join(VC6, 'VC98', 'ATL', 'INCLUDE')
    env['LIB'] = os.path.join(VC6, 'VC98', 'LIB')
    if tu.startswith('src/m85/'):   # adopted upstream tree (mischa85 RA2 1.006, GPL-3.0-or-later)
        obj = os.path.join(outdir, 'm85_' + os.path.splitext(os.path.basename(tu))[0] + '.obj')
        inc = ['-DWIN32', '-W0', '-I' + os.path.join(P, 'src', 'm85', 'src'), '-I' + os.path.join(P, 'src', 'm85', 'include')]
    else:
        obj = os.path.join(outdir, os.path.splitext(os.path.basename(tu))[0] + '.obj')
        inc = ['-I' + os.path.join(P, 'src', 'ra2')]
    if os.path.exists(obj):
        os.remove(obj)
    cmd = [os.path.join(VC6, 'VC98', 'BIN', 'CL.EXE')] + FLAGS + inc + ['-Fo' + obj, os.path.join(P, tu)]
    r = subprocess.run(cmd, env=env, capture_output=True, text=True, timeout=300)
    return obj, dict(command=' '.join(cmd[1:]), returncode=r.returncode, output=(r.stdout + r.stderr)[-4000:])


THUNKS = os.path.join(P, 'metadata', 'level2_import_thunks.json')   # linker import thunks (lib1 proposal 2026-11-29)


def import_thunks(B, secs, imports=None):
    """Entries of P/metadata/level2_import_thunks.json, each re-verified against GAME.EXE: 6 bytes `FF 25 <IAT>` in
    .text, the IAT slot equal to the entry's iat, and the import directory importing import_name from the entry's DLL
    (member).  Returns (verified, rejected); rejected entries carry a 'why'.  A missing file gives ([], [])."""
    if not os.path.exists(THUNKS):
        return [], []
    if imports is None:
        imports = import_map(B, secs)
    good, bad = [], []
    for f in json.load(open(THUNKS, encoding='utf-8'))['functions']:
        va = int(f['rva'], 16) + 0x400000
        raw = read(B, secs, va, 6)
        iat = int.from_bytes(raw[2:6], 'little') if raw else None
        got = imports.get(iat)
        why = ('not 6 bytes' if f.get('size') != 6 else 'not in .text' if section_of(secs, va) != '.text' else
               'no jmp [IAT]' if raw is None or raw[:2] != b'\xff\x25' else 'IAT slot differs' if iat != int(f['iat'], 16) else
               'IAT slot imports %s' % (got,) if not got or got[1] != f['import_name'] or got[0].upper() != f['member'].upper() else
               'no symbol' if not f.get('symbols') else None)
        (bad.append(dict(f, why=why)) if why else good.append(f))
    return good, bad


_LIBORD = {}


def lib_import_ordinal(dll, impsym):
    """Ordinal by which the VC6 import library of `dll` imports `impsym` (for example COMCTL32.LIB imports
    __imp__InitCommonControls@0 by ordinal 17), or None.  Only the library named after the DLL is read, and the
    member must define exactly this __imp_ symbol for this DLL's import descriptor."""
    key = (dll.upper(), impsym)
    if key in _LIBORD:
        return _LIBORD[key]
    base = os.path.splitext(dll)[0].upper()
    path = os.path.join(VC6, 'VC98', 'LIB', base + '.LIB')
    res = None
    if os.path.exists(path):
        A = open(path, 'rb').read()
        pos = 8
        while pos + 60 <= len(A) and res is None:
            size = int(A[pos + 48:pos + 58]); body = A[pos + 60:pos + 60 + size]
            if body[:4] == b'\0\0\xff\xff':          # short import format
                ordhint, typ = struct.unpack_from('<HH', body, 16)
                nm = body[20:body.index(b'\0', 20)].decode('latin-1')
                dl = body[21 + len(nm):body.index(b'\0', 21 + len(nm))].decode('latin-1')
                if '__imp_' + nm == impsym and dl.upper() == dll.upper() and (typ >> 2) & 7 == 0:
                    res = ordhint
            elif body[:2] == b'\x4c\x01' and impsym.encode() + b'\0' in body:   # long format (.idata$5 entry)
                o = Obj(body)
                names = {x['name'].upper() for x in o.by_index.values()}
                s = next((x for x in o.by_index.values() if x['name'] == impsym and x['section'] > 0), None)
                if s is not None and '__IMPORT_DESCRIPTOR_' + base in names:
                    raw = o.sections[s['section'] - 1]['raw'][s['value']:s['value'] + 4]
                    v = int.from_bytes(raw, 'little')
                    if len(raw) == 4 and v & 0x80000000:
                        res = v & 0xffff
            pos += 60 + size + (size & 1)
    _LIBORD[key] = res
    return res


def _archive_members(path):
    """(member name, body) of a COFF archive, linker members and the long-name member skipped."""
    data = open(path, 'rb').read()
    if data[:8] != b'!<arch>\n':
        return
    pos, longn = 8, b''
    while pos + 60 <= len(data):
        name = data[pos:pos + 16].decode('latin-1').rstrip()
        size = int(data[pos + 48:pos + 58])
        body = data[pos + 60:pos + 60 + size]
        if name == '//':
            longn = body
        elif name != '/':
            if name.startswith('/') and name[1:].isdigit():
                o = int(name[1:]); name = longn[o:longn.find(b'\0', o)].decode('latin-1')
            yield name.rstrip('/'), body
        pos += 60 + size + (size & 1)


def _weak_externals(body):
    """{weak external name: default name} of one COFF object (storage class 105, aux TagIndex)."""
    if len(body) < 20 or body[:2] not in (b'\x4c\x01', b'\0\0') or body[2:4] == b'\xff\xff':   # OLDNAMES members: machine 0
        return {}
    _, _, _, symptr, nsym, _, _ = struct.unpack_from('<HHIIIHH', body, 0)
    strtab = symptr + 18 * nsym

    def name(i):
        raw = body[symptr + 18 * i:symptr + 18 * i + 8]
        if raw[:4] == b'\0\0\0\0':
            o = strtab + struct.unpack_from('<I', raw, 4)[0]
            return body[o:body.index(b'\0', o)].decode('latin-1')
        return raw.rstrip(b'\0').decode('latin-1')
    out, i = {}, 0
    while i < nsym:
        o = symptr + 18 * i
        cls, naux = body[o + 16], body[o + 17]
        if cls == 105 and naux:
            out[name(i)] = name(struct.unpack_from('<I', body, o + 18)[0])
        i += 1 + naux
    return out


def library_publics():
    """({public name: library} of CRT_LIBS + IMPORT_LIBS from each archive's first linker member, {OLDNAMES alias: default})."""
    pubs, alias = {}, {}
    for lib in CRT_LIBS + IMPORT_LIBS:
        path = os.path.join(VC6, 'VC98', 'LIB', lib)
        if not os.path.exists(path):
            continue
        data = open(path, 'rb').read()
        size = int(data[8 + 48:8 + 58])
        body = data[68:68 + size]
        n = struct.unpack_from('>I', body)[0]
        for s in body[4 + 4 * n:].split(b'\0')[:n]:
            pubs.setdefault(s.decode('latin-1'), lib)
        if lib == 'OLDNAMES.LIB':
            for _, mb in _archive_members(path):
                alias.update(_weak_externals(mb))
    return pubs, alias


def library_rows(path):
    """(libsyms {(symbol, VA): label}, by_name {symbol: [VA]}, at {VA: [symbols]}, ambiguous [...]) from level2_library.json.
    A row's FIRST symbol is its own name.  A symbol that is the first symbol of some row and also an extra symbol of another
    row (e.g. _toupper in the __toupper_lk row) is bound only at its own row; the extra listing is returned in `ambiguous`."""
    rows = json.load(open(path, encoding='utf-8'))['functions']
    primary = {x['symbols'][0] for x in rows if x.get('symbols')}
    libsyms, by_name, at, amb = {}, {}, {}, []
    for x in rows:
        va = int(x['rva'], 16) + 0x400000
        label = '%s %s' % (x.get('library', ''), os.path.basename(x.get('member', '').replace('\\', '/')))
        at[va] = list(x.get('symbols', []))
        for i, s in enumerate(x.get('symbols', [])):
            if i and s in primary and s != x['symbols'][0]:
                amb.append(dict(symbol=s, row=x['rva'], row_symbols=x['symbols'])); continue
            libsyms[(s, va)] = label
            by_name.setdefault(s, []).append(va)
    return libsyms, by_name, at, amb


_CLASSKEY = re.compile(r'(?:(?<=[@$])|(?<=PA)|(?<=PB)|(?<=QA)|(?<=QB)|(?<=AA)|(?<=AB))[UV](?=[A-Za-z_?])')


def vtable_entry(catalog, symbol):
    """(RTTI class entry, subobject offset) that a ??_7 vtable symbol names, or (None, None)."""
    if symbol.startswith('??_7?$') and symbol.endswith('@6B@'):
        part = symbol[4:-3]
        entry = next((c for c in catalog['classes'] if c['type'] in ('.?AV' + part, '.?AU' + part)), None)
        if entry is None:
            # class-key spelling only (struct vs class, mangled U vs V) of a template argument: the same C++ type.
            # Accept only a single RTTI class whose name equals ours up to those class-key letters.
            want = _CLASSKEY.sub('#', '.?AV' + part)
            cand = [c for c in catalog['classes'] if c['type'].startswith(('.?AV?$', '.?AU?$')) and _CLASSKEY.sub('#', '.?AV' + c['type'][4:]) == want]
            entry = cand[0] if len(cand) == 1 else None
        return (entry, 0) if entry else (None, None)
    m = re.match(r'\?\?_7(\w+(?:@\w+)*)@@6B(?:(\w+(?:@\w+)*)@@)?@$', symbol)   # nested class names: A@B@C
    if not m:
        return None, None
    cls, base = m.group(1), m.group(2)
    entry = next((c for c in catalog['classes'] if c['type'] in ('.?AV%s@@' % cls, '.?AU%s@@' % cls)), None)
    if not entry:
        return None, None
    offset = 0
    if base:
        b = next((b for b in entry['hierarchy']['bases'][1:] if b['type'] in ('.?AV%s@@' % base, '.?AU%s@@' % base)), None)
        if b is None:
            return None, None
        offset = b['mdisp']
    return entry, offset


def vtable_address(catalog, symbol):
    entry, offset = vtable_entry(catalog, symbol)
    if entry is None:
        return None
    v = next((v for v in entry['vtables'] if v['subobject_offset'] == offset), None)
    return int(v['vtable'], 16) if v else None


def comdat_any_sections(obj):
    """Section numbers that are COMDATs with selection ANY (2): inline, template and compiler-generated code,
    which every TU emits for itself.  Ordinary -Gy functions are NODUPLICATES (1)."""
    data = obj.data
    _, nsec, _, symptr, nsym, _, _ = struct.unpack_from('<HHIIIHH', data, 0)
    out = set()
    i = 0
    while i < nsym:
        o = symptr + 18 * i
        value, secnum, typ, cls, aux = struct.unpack_from('<IhHBB', data, o + 8)
        if cls == 3 and value == 0 and aux >= 1 and secnum > 0 and obj.sections[secnum - 1]['chars'] & 0x1000:
            sel = data[o + 18 + 14]
            if sel == 2:
                out.add(secnum)
        i += 1 + aux
    return out



# names5 (2026-12-01): name_conflict classes (diagnostic only; match status unchanged)
def undecorate(symbol):
    """Qualified name of a decorated C++ symbol (dbghelp UnDecorateSymbolName, UNDNAME_NAME_ONLY); None when unavailable."""
    try:
        import ctypes
        f = ctypes.windll.dbghelp.UnDecorateSymbolName
        f.argtypes = [ctypes.c_char_p, ctypes.c_char_p, ctypes.c_uint, ctypes.c_uint]
        buf = ctypes.create_string_buffer(4096)
        n = f(symbol.encode('latin1'), buf, 4096, 0x1000)
        out = buf.value.decode('latin1')
        return out if n and out != symbol else None
    except Exception:
        return None


def split_qualified(q):
    """('scope', 'name') of a qualified name; the split is the last '::' outside template brackets."""
    depth, cut = 0, -1
    for i, ch in enumerate(q):
        if ch == '<':
            depth += 1
        elif ch == '>':
            depth -= 1
        elif ch == ':' and depth == 0 and q[i:i + 2] == '::':
            cut = i
    return (q[:cut], q[cut + 2:]) if cut >= 0 else ('', q)


def icf_pair(symbol, other):
    """True when symbol and other are DIFFERENT functions that the retail linker can have folded (identical COMDAT
    folding): members of different classes (template instances with other arguments, Point2D vs TPoint3D<int>), or
    different members of one template instance (operator-> vs operator IStream &).  Free functions with other names,
    and the same member under another signature / const, are second declarations of ONE function, never folds."""
    a, b = undecorate(symbol), undecorate(other)
    if not a or not b:
        return False
    (sa, na), (sb, nb) = split_qualified(a), split_qualified(b)
    if sa and sb and sa != sb:
        return True
    return bool(sa) and sa == sb and '<' in sa and na != nb


def classify_name_conflicts(conflicts, objs, read_at):
    """Add 'class' to each name_conflicts entry:
      icf_fold            the conflicting name is DEFINED by a compiled game object, its own body equals the retail body at the
                          address (relocations masked) and icf_pair() holds for every claimed name there: two functions, one
                          folded retail body - not a decoration error;
      executed_twin       defined by a game object, but not a fold (another body, or a second copy of the same function);
      second_declaration  only referenced (a stub / header declaration or an alias): fix the declaration.
    'defined_in' lists the defining objects, 'folded_body' the ones whose body equals the retail bytes."""
    for v in conflicts:
        address = int(v['address'], 16)
        defined, folded = [], []
        for tu, o in objs.items():
            x = o.symbols.get(v['symbol'])
            if x is None or x['section'] <= 0 or x['storage'] != 2 or not (o.sections[x['section'] - 1]['chars'] & 0x20):
                continue
            defined.append(tu)
            raw = o.function(v['symbol'])['raw']
            hr = match_function(o, v['symbol'], read_at(address, len(raw)), address, lambda s: None)
            if hr.get('byte_differences') == 0 and not hr.get('relocation_problems') and hr.get('status') != 'size_mismatch':
                folded.append(tu)
        pair = all(icf_pair(v['symbol'], c) for c in v['claimed_there'])
        v['class'] = ('icf_fold' if folded and pair else 'executed_twin' if defined else 'second_declaration')
        v['defined_in'] = sorted(defined)
        v['folded_body'] = sorted(folded)
    return conflicts

def main():
    B, secs = image()
    only = sys.argv[1:]
    shipped = '--shipped-image' in only   # diagnostic only: check against the shipped bytes (repack table not reverted)
    only = [o for o in only if o != '--shipped-image']
    opt = {}
    for k in ('--out', '--library-json'):
        if k in only:
            i = only.index(k)
            if i + 1 >= len(only):
                raise SystemExit('%s needs a value' % k)
            opt[k] = only[i + 1]; del only[i:i + 2]
    libjson = opt.get('--library-json') or os.path.join(P, 'metadata', 'level2_library.json')
    B, repack = (B, []) if shipped else unpatch(B, secs)
    funcs = json.load(open(os.path.join(P, 'metadata', 'level2_functions.json'), encoding='utf-8'))
    allfuncs = funcs
    if only:
        funcs = [f for f in funcs if any(o in f['tu'] for o in only)]
    symmap = json.load(open(os.path.join(P, 'metadata', 'level2_symbols.json'), encoding='utf-8'))
    catalog = json.load(open(RTTI))
    starts = {int(json.loads(l)['rva'], 16) + 0x400000 for l in open(FUNCS)}
    mapstarts = {int(f['rva'], 16) + 0x400000 for f in json.load(open(os.path.join(W, 'analysis', 'level2', 'function_map.json')))['map']}
    crt = {(r['symbol'], int(r['rva'], 16) + 0x400000) for r in json.load(open(CRT))['results']}
    imports = import_map(B, secs)
    outdir = os.path.join(opt['--out'], 'obj') if '--out' in opt else os.path.join(W, 'build', 'level2'); os.makedirs(outdir, exist_ok=True)
    report = dict(schema='level2_check_v1', utc=time.strftime('%Y-%m-%dT%H:%M:%SZ', time.gmtime()), binary_sha256=SHA,
                  compiler=dict(flags=' '.join(FLAGS)), units={}, functions=[], symbol_conflicts=[],
                  image='shipped GAME.EXE (diagnostic --shipped-image)' if shipped else 'unpatched: GAME.EXE with %d repack table entries verified and reverted' % len(repack),
                  repack_entries_verified=[{k: v for k, v in d.items() if k != 'off'} for d in repack])
    objs = {}
    for tu in sorted({f['tu'] for f in funcs}):
        obj, info = compile_tu(tu, outdir)
        info['source_sha256'] = hashlib.sha256(open(os.path.join(P, tu), 'rb').read()).hexdigest()
        if info['returncode'] == 0 and os.path.exists(obj):
            data = open(obj, 'rb').read(); info['object_sha256'] = hashlib.sha256(data).hexdigest(); objs[tu] = Obj(data)
        report['units'][tu] = info
    bound = {}
    data_ents = {}   # linkdefs1: retail data address -> {linked entity: const}
    claimed, claimed_global = {}, {}   # (tu, symbol) -> addresses; symbol -> addresses (all TUs)
    for f in allfuncs:
        claimed.setdefault((f['tu'], f['symbol']), set()).add(int(f['rva'], 16) + 0x400000)
        if not f['symbol'].startswith('_$E'):
            claimed_global.setdefault(f['symbol'], set()).add(int(f['rva'], 16) + 0x400000)
    # (symbol, VA) -> 'LIB member' for the VC6 library functions identified in level2_library.json (tools3: a row's extra
    # symbol that is another row's own name is not bound here; see library_rows)
    libsyms, lib_by_name, lib_at, lib_ambiguous = library_rows(libjson)
    report['library_json'] = libjson
    report['library_rows_ambiguous'] = lib_ambiguous
    thunk_syms = {}   # (symbol, VA) -> import name, for the verified linker import thunks (level2_import_thunks.json)
    thunk_by_name = {}
    for x in import_thunks(B, secs, imports)[0]:
        for s in x['symbols']:
            thunk_syms[(s, int(x['rva'], 16) + 0x400000)] = '%s!%s' % (x['member'], x['import_name'])
            thunk_by_name.setdefault(s, []).append(int(x['rva'], 16) + 0x400000)
    # tools3: named library / CRT / import functions (see the module docstring)
    lib_pubs, oldnames = library_publics()
    crt_names = {s for s, _ in crt}
    lib_names = set(lib_pubs) | set(oldnames) | set(lib_by_name) | crt_names | set(thunk_by_name)
    game_defined = set(claimed_global)   # external names a compiled game object defines are game code, not library
    for o in objs.values():
        game_defined.update(x['name'] for x in o.by_index.values() if x['section'] > 0 and x['storage'] == 2)
    claim_at = {}   # VA -> claimed symbols (name_conflicts diagnostic)
    for f in allfuncs:
        claim_at.setdefault(int(f['rva'], 16) + 0x400000, set()).add(f['symbol'])
    name_conflicts = {}

    def lib_aliases(symbol):
        out = [symbol]
        while oldnames.get(out[-1]) and oldnames[out[-1]] not in out and len(out) < 4:
            out.append(oldnames[out[-1]])
        return out

    def is_library_function(obj, symbol, address):
        if symbol not in lib_names or symbol in game_defined or symbol.startswith('__imp_'):
            return False
        if any(x['name'] == symbol and x['section'] > 0 for x in obj.by_index.values()):
            return False
        return section_of(secs, address) == '.text'

    def library_name(symbol, address):
        names = lib_aliases(symbol)
        via = lambda n: '' if n == symbol else ' (OLDNAMES alias %s -> %s)' % (symbol, n)
        for n in names:
            if (n, address) in libsyms:
                return True, 'VC6 library function %s (%s)%s' % (n, libsyms[(n, address)], via(n))
            if (n, address) in thunk_syms:
                return True, 'linker import thunk %s (jmp [IAT] -> %s)%s' % (n, thunk_syms[(n, address)], via(n))
        for n in names:
            e = symmap.get(n)
            if not e or int(e['address'], 16) != address:
                continue
            if e['evidence'] == 'crt' and e.get('crt_symbol') in names and (e['crt_symbol'], address) in crt:
                return True, 'CRT calibration match %s by name%s' % (e['crt_symbol'], via(n))
            if e['evidence'] == 'import_thunk':
                raw = read(B, secs, address, 6)
                if raw is not None and raw[:2] == b'\xff\x25':
                    ok, why = check_import('__imp_' + n, int.from_bytes(raw[2:6], 'little'))
                    if ok:
                        return True, 'import thunk %s by IAT import name: %s%s' % (n, why, via(n))
        here = lib_at.get(address) or [k for (k, a) in thunk_syms if a == address] or sorted(claim_at.get(address, ())) or None
        rows = sorted({a for n in names for a in lib_by_name.get(n, []) + thunk_by_name.get(n, [])})
        what = 'the retail row of %s' % ', '.join(here) if here else 'no library row'
        if not rows:
            return False, 'library name without retail row: %s%s; retail %s is %s' % (symbol, ''.join(via(n) for n in names[1:2]), hex(address), what)
        return False, 'library function %s: retail row at %s, not %s (%s)' % (symbol, ','.join(hex(a) for a in rows), hex(address), what)
    vt_owner = {}   # catalogued vtable address -> {(class type, subobject offset)}
    for c in catalog['classes']:
        for x in c['vtables']:
            vt_owner.setdefault(int(x['vtable'], 16), set()).add((c['type'], x['subobject_offset']))
    any_secs = {}

    def local_copy(obj, symbol):
        # a function this object emits for itself: inline/template/compiler-generated (COMDAT ANY) or static
        x = obj.symbols.get(symbol)
        if x is None:
            return False
        if id(obj) not in any_secs:
            any_secs[id(obj)] = comdat_any_sections(obj)
        return x['storage'] == 3 or x['section'] in any_secs[id(obj)]

    vt_stack = []
    copy_stack = set()

    def verify_copy(obj, symbol, address, tu):
        # bytes of this TU's own copy at the referenced address, and every relocation of it verified in turn
        if (symbol, address) in copy_stack:
            return True, 'recursive reference to %s under verification' % symbol
        if len(copy_stack) > 24 or section_of(secs, address) != '.text':
            return False, 'TU-local copy %s: not verifiable at %s' % (symbol, hex(address))
        hs = obj.function(symbol)['raw']
        hr = match_function(obj, symbol, read(B, secs, address, len(hs)), address, lambda s: None)
        if hr.get('byte_differences') != 0 or hr.get('relocation_problems'):
            return False, 'TU-local copy %s differs at %s' % (symbol, hex(address))
        hsec = obj.symbols[symbol]['section']
        copy_stack.add((symbol, address))
        try:
            for b in hr['unresolved_bindings']:
                a = int(b['required_address'], 16)
                lab = next((x for x in obj.by_index.values() if x['name'] == b['symbol'] and x['storage'] == 6), None)
                if lab is not None and lab['section'] == hsec:
                    ok, why = a == address + lab['value'], 'label'
                else:
                    ok, why = verify(obj, b['symbol'], a, tu)
                if not ok:
                    return False, 'TU-local copy %s at %s: %s not verified (%s)' % (symbol, hex(address), b['symbol'][:50], why)
        finally:
            copy_stack.discard((symbol, address))
        return True, 'TU-local copy %s byte-identical at the referenced address, %d binding(s) verified' % (symbol, len(hr['unresolved_bindings']))

    def check_import(symbol, address):
        want = symbol[7:].split('@')[0]
        got = imports.get(address)
        ok = bool(got) and (got[1] in (want, '_' + symbol[7:]) or ORD.get(got[0].upper(), {}).get(got[1][1:]) == want.lstrip('_')
                            or (got[1].startswith('#') and lib_import_ordinal(got[0], symbol) == int(got[1][1:])))
        return ok, 'import address table entry %s' % (got,)

    def verify(obj, symbol, address, tu=None):
        if symbol.startswith('__imp__'):
            return check_import(symbol, address)
        # 2026-11-22 (SEH in WinMain): three evidence kinds the __try/__except code needs
        if (symbol, address) in libsyms:
            return True, 'VC6 library function %s (%s)' % (symbol, libsyms[(symbol, address)])
        if (symbol, address) in thunk_syms:   # re-verified FF 25 + IAT import by import_thunks()
            return True, 'linker import thunk %s (jmp [IAT] -> %s)' % (symbol, thunk_syms[(symbol, address)])
        if symbol == '__except_list':   # LIBCMT defines it as the absolute 0: fs:[0], the SEH registration list head
            return address == 0, 'LIBCMT absolute __except_list = 0 (fs:[0])'
        if is_library_function(obj, symbol, address):   # tools3: a named library function verifies by name only
            return library_name(symbol, address)
        aidx = next((x for x in obj.by_index.values() if x['name'] == symbol and x['section'] == -1), None)   # IMAGE_SYM_ABSOLUTE
        if aidx is not None:
            return (aidx['value'] & 0xffffffff) == address, 'absolute symbol value %s (e.g. __except_list = fs:[0])' % hex(aidx['value'])
        if symbol.startswith('$L') and tu is not None:
            lab = next((x for x in obj.by_index.values() if x['name'] == symbol and x['section'] > 0), None)
            if lab is not None and obj.sections[lab['section'] - 1]['chars'] & 0x20:
                owners = [x['name'] for x in obj.by_index.values() if x['section'] == lab['section'] and x['value'] == 0
                          and x['storage'] == 2 and not x['name'].startswith('$')]
                for fn in owners:
                    if (tu, fn) in claimed and (address - lab['value']) in claimed[(tu, fn)]:
                        return True, 'code label %s = %s + 0x%x (claimed function of this TU)' % (symbol, fn[:40], lab['value'])
                return False, 'code label %s: its function %s is not claimed at %s - 0x%x' % (symbol, owners[:1], hex(address), lab['value'])
        sidx = next((i for i, x in obj.by_index.items() if x['name'] == symbol and x['section'] > 0 and x['storage'] in (2, 3)
                     and not symbol.startswith('??_7') and not (obj.sections[x['section'] - 1]['chars'] & 0x20)), None)   # DATA defined here is checked by content first (vtables via RTTI/map)
        if symbol in symmap and sidx is None and not symbol.startswith(('??_C@', '__real@')):
            e = symmap[symbol]
            if int(e['address'], 16) != address:
                return False, 'symbol map address %s differs' % e['address']
            kind = e['evidence']
            if kind in ('function_start', 'aligned_start') and claim_at.get(address) and symbol not in claim_at[address]:
                # tools3 diagnostic (status unchanged): the autobind address is another symbol's claim RVA
                name_conflicts.setdefault((symbol, address), dict(symbol=symbol, address=hex(address), evidence=kind,
                                                                  claimed_there=sorted(claim_at[address]), by=set()))['by'].add(tu)
            if kind == 'function_start':
                if address in starts:
                    return True, 'indexed function start'
                return address in mapstarts, 'function_map start (recursive descent)'
            if kind == 'crt':
                return (e.get('crt_symbol'), address) in crt, 'CRT calibration match'
            if kind == 'data':
                return section_of(secs, address) in ('.data', '.rdata'), 'data section address'
            if kind == 'aligned_start':
                prev = read(B, secs, address - 1, 1)
                prev3 = read(B, secs, address - 3, 3)
                ok = address % 16 == 0 and section_of(secs, address) == '.text' and prev is not None and (prev[0] in (0x90, 0xcc, 0xc3) or (prev3 is not None and prev3[0] == 0xc2 and prev3[2] == 0))
                return ok, 'aligned code start after padding/ret (not in either function map)'
            if kind == 'import_thunk':
                # linker import thunk `jmp dword ptr [IAT]` (FF 25 imm32); the IAT slot must import this symbol
                raw = read(B, secs, address, 6)
                if raw is None or raw[:2] != b'\xff\x25' or section_of(secs, address) != '.text':
                    return False, 'import thunk: no jmp [IAT] at the address'
                iat = int.from_bytes(raw[2:6], 'little')
                ok, why = check_import('__imp_' + symbol, iat)
                return ok, 'import thunk jmp [%s]: %s' % (hex(iat), why)
            if kind == 'guid':
                import uuid
                return read(B, secs, address, 16) == uuid.UUID(e['guid']).bytes_le, 'GUID bytes %s' % e['guid']
            return False, 'unknown evidence kind'
        idx = next((i for i, s in obj.by_index.items() if s['name'] == symbol and s['section'] > 0), None)
        if idx is not None and not symbol.startswith('??_7') and not (obj.sections[obj.by_index[idx]['section'] - 1]['chars'] & 0x20):
            secno = obj.by_index[idx]['section']
            sec = obj.sections[secno - 1]
            start = obj.by_index[idx]['value']
            later = sorted(x['value'] for x in obj.by_index.values() if x['section'] == secno and x['value'] > start)
            end = later[0] if later else len(sec['raw'])
            data = sec['raw'][start:end]
            overlap = any(start <= r[0] + k < end for r in sec['relocs'] for k in range(4))
            if not overlap and data:
                static = obj.by_index[idx]['storage'] == 3
                ok = read(B, secs, address, len(data)) == data and section_of(secs, address) in ('.data', '.rdata')
                pad = 0
                if not ok and section_of(secs, address) in ('.data', '.rdata'):
                    # the span up to the next symbol may end in alignment padding (zeros) that the original layout
                    # does not have; compare only up to the last 4-byte word that is non-zero, if <= 15 bytes are dropped
                    core = len(data.rstrip(bytes(1))); core = (core + 3) & ~3
                    if 0 < core < len(data) and len(data) - core <= 15 and read(B, secs, address, core) == data[:core]:
                        ok, pad = True, len(data) - core
                return ok, ('TU-static ' if static else '') + 'object-defined data content (%d bytes%s)' % (len(data) - pad, ', %d trailing zero padding bytes not compared' % pad if pad else '')
            rin = [r for r in sec['relocs'] if start <= r[0] < end]
            if overlap and data and rin and all(r[2] == 6 and r[0] + 4 <= end for r in rin) and len(rin) == sum(1 for r in sec['relocs'] if any(start <= r[0] + k < end for k in range(4))):
                # initialised data with DIR32 pointers: non-pointer bytes must equal the original, and every
                # pointer target must itself be verified (e.g. a string literal by content)
                orig = read(B, secs, address, len(data))
                if orig is None or section_of(secs, address) not in ('.data', '.rdata'):
                    return False, 'object-defined data with pointers: not in a data section'
                masked = set(r[0] - start + k for r in rin for k in range(4))
                if any(orig[i] != data[i] for i in range(len(data)) if i not in masked):
                    return False, 'object-defined data with pointers: non-pointer bytes differ'
                for r in rin:
                    o = r[0] - start
                    addend = int.from_bytes(data[o:o + 4], 'little')
                    target = int.from_bytes(orig[o:o + 4], 'little') - addend
                    tname = obj.by_index[r[1]]['name']
                    ok, why = verify(obj, tname, target, tu)
                    if not ok:
                        return False, 'pointer to %s at %s not verified (%s)' % (tname, hex(target), why)
                return True, ('TU-static ' if obj.by_index[idx]['storage'] == 3 else '') + 'object-defined data with %d verified pointer(s)' % len(rin)
        if (symbol.startswith('_$E') or 'search_compfunc@' in symbol) and symbol in obj.symbols and tu is not None:
            # this TU's own static-initializer/atexit helper: verify its compiled bytes at the referenced address
            hs = obj.function(symbol)['raw']
            hr = match_function(obj, symbol, read(B, secs, address, len(hs)), address, lambda s: None)
            if section_of(secs, address) == '.text' and hr['byte_differences'] == 0 and not hr['relocation_problems']:
                return True, 'TU-local helper %s byte-identical at the referenced address' % symbol
        if (tu, symbol) in claimed:
            hit = address in claimed[(tu, symbol)]
            mine = ','.join(hex(a) for a in sorted(claimed[(tu, symbol)]))
            if not hit and local_copy(obj, symbol) and address in claimed_global.get(symbol, ()):
                # 2026-11-28 (tool1): GAME.EXE holds several copies of one inline/template COMDAT (e.g. VectorClass<TRect<int>>
                # ::Clear at 0x58b490 and 0x720110) and a function of this TU calls another TU's claimed copy.  Accept that
                # address only as this TU's own local copy: byte-identical there and every binding of it verified in turn.
                ok, why = verify_copy(obj, symbol, address, tu)
                return ok, 'level-2 claim of this TU at %s; copy claimed by another TU at %s: %s' % (mine, hex(address), why)
            return hit, 'level-2 claim of this TU at %s' % mine
        addrs = claimed_global.get(symbol, set())
        if len(addrs) == 1 and address in addrs:
            return True, 'level-2 claimed function at %s' % hex(address)
        if tu is not None and local_copy(obj, symbol):
            return verify_copy(obj, symbol, address, tu)
        if len(addrs) > 1:
            return False, 'symbol claimed at several RVAs %s (not a TU-local copy): conflict' % ','.join(hex(a) for a in sorted(addrs))
        if addrs:
            return False, 'level-2 claimed function at %s' % hex(next(iter(addrs)))
        if symbol.startswith('??_7'):
            v = vtable_address(catalog, symbol)
            ent, off = vtable_entry(catalog, symbol)
            if ent is not None and any(int(x['vtable'], 16) == address and x['subobject_offset'] == off for x in ent['vtables']):
                return True, 'RTTI vtable %s (%s subobject %d)' % (hex(address), ent['type'], off)
            mq = re.match(r'\?\?_7(\w+(?:@\w+)*)@@6B@$', symbol)
            if mq and ent is not None:
                # an unqualified name denotes the class's own vfptr; with multiple inheritance that is the one subobject
                # whose vtable no qualified name (??_7Class@@6BBase@@@) of this object takes
                taken = {vtable_entry(catalog, x['name'])[1] for x in obj.by_index.values()
                         if x['name'].startswith('??_7%s@@6B' % mq.group(1)) and x['name'] != symbol and x['section'] > 0}
                rest = {x['subobject_offset'] for x in ent['vtables']} - taken
                if None not in taken and len(rest) == 1 and any(int(x['vtable'], 16) == address and x['subobject_offset'] in rest for x in ent['vtables']):
                    return True, 'RTTI vtable %s: own vfptr of %s at subobject %d (the qualified names take %s)' % (hex(address), ent['type'], min(rest), sorted(taken))
            if address in vt_owner:
                # the catalogue assigns this table to another class, or to another subobject than the name says
                return False, 'RTTI assigns %s to %s' % (hex(address), sorted(vt_owner[address])[:2])
            # fallback: a vtable COMDAT defined in this object (template vtables exist in several copies in GAME.EXE);
            # every slot of the original table at this address must be a verified address of the compiled slot symbol
            vi = next((i for i, x in obj.by_index.items() if x['name'] == symbol and x['section'] > 0), None)
            if vi is not None and section_of(secs, address) in ('.data', '.rdata') and not vt_stack:
                vs = obj.by_index[vi]; vsec = obj.sections[vs['section'] - 1]
                rel = sorted((r for r in vsec['relocs'] if r[0] >= vs['value'] and r[2] == 6), key=lambda r: r[0])
                if rel:
                    vt_stack.append(symbol)
                    try:
                        for off, si, _ in rel:
                            raw = read(B, secs, address + off - vs['value'], 4)
                            if raw is None:
                                return False, 'vtable slot unreadable'
                            tgt = int.from_bytes(raw, 'little')
                            ok, why = verify(obj, obj.by_index[si]['name'], tgt, tu)
                            if not ok:
                                return False, 'RTTI vtable %s; slot +0x%x (%s) not verified: %s' % (hex(v) if v else 'not found', off - vs['value'], obj.by_index[si]['name'][:40], why)
                    finally:
                        vt_stack.pop()
                    return True, 'vtable copy with %d verified slots' % len(rel)
            return False, 'RTTI vtable %s' % (hex(v) if v else 'not found')
        if symbol.startswith('??_C@'):
            idx = next((i for i, s in obj.by_index.items() if s['name'] == symbol and s['section'] > 0), None)
            if idx is None:
                return False, 'literal not defined in object'
            lit = obj.sections[obj.by_index[idx]['section'] - 1]['raw']
            return read(B, secs, address, len(lit)) == lit, 'string literal content (%d bytes)' % len(lit)
        return False, 'no evidence'

    for f in funcs:
        obj = objs.get(f['tu'])
        if obj is None:
            report['functions'].append(dict(rva=f['rva'], status='compile_failed')); continue
        va = int(f['rva'], 16) + 0x400000
        if f['symbol'] not in obj.symbols and not any(x['name'] == f['symbol'] for x in obj.by_index.values()):
            report['functions'].append(dict(rva=f['rva'], status='symbol_missing', symbol=f['symbol'])); continue
        size = len(obj.function(f['symbol'])['raw'])
        r = match_function(obj, f['symbol'], read(B, secs, va, size), va, lambda s: None)
        checks = []
        fsec = obj.symbols[f['symbol']]['section'] if f['symbol'] in obj.symbols else None
        for b in r['unresolved_bindings']:
            a = int(b['required_address'], 16)
            lab = next((x for x in obj.by_index.values() if x['name'] == b['symbol'] and x['storage'] == 6), None)
            if lab is not None and lab['section'] == fsec:
                ok, why = (a == va + lab['value']), 'jump-table label inside the same function (+0x%x)' % lab['value']
            else:
                ok, why = verify(obj, b['symbol'], a, f['tu'])
            checks.append(dict(symbol=b['symbol'], address=hex(a), verified=ok, evidence=why))
            sidx = next((i for i, x in obj.by_index.items() if x['name'] == b['symbol']), None)
            dsec = obj.by_index[sidx]['section'] if sidx is not None else 0
            perdef = dsec > 0 and not (obj.sections[dsec - 1]['chars'] & 0x20)   # data defined in this object: per-TU copy
            key = (f['tu'], b['symbol']) if (sidx is not None and obj.by_index[sidx]['storage'] in (3, 6)) or perdef or local_copy(obj, b['symbol']) or b['symbol'].startswith(('??_C@', '$L', '_$E')) or 'search_compfunc@' in b['symbol'] else b['symbol']
            prev = bound.setdefault(key, a)
            if prev != a:
                report['symbol_conflicts'].append(dict(symbol=str(key), addresses=[hex(prev), hex(a)]))
            # linkdefs1 (2026-12-01, W43): the LINKED entity behind a data binding: a static (storage 3) is one copy per object,
            # anything else one external object for the whole link.  Two entities at one retail data address = a data twin
            # warning (report key data_twin_warnings); match status is not affected.
            if not b['symbol'].startswith(TWIN_SKIP) and section_of(secs, a) not in (None, '.text', '.rsrc'):
                static = sidx is not None and obj.by_index[sidx]['storage'] == 3
                ent = ('S', f['tu'], b['symbol']) if static else ('G', b['symbol'])
                cst = (bool(re.search(r'@@[0-9][^@]*B$', b['symbol'])) or b['symbol'].startswith(('_CLSID_', '_IID_', '__GUID_'))
                       or section_of(secs, a) == '.rdata' or (dsec > 0 and obj.sections[dsec - 1]['name'].startswith('.rdata')))
                data_ents.setdefault(a, {})
                data_ents[a][ent] = data_ents[a].get(ent, True) and cst
        allok = r['byte_differences'] == 0 and not r['relocation_problems'] and all(c['verified'] for c in checks)
        dup = None
        if not f['symbol'].startswith('_$E') and len(claimed_global.get(f['symbol'], ())) > 1 and not local_copy(obj, f['symbol']):
            # one ordinary (non-inline, non-static) function cannot live at two addresses: every such claim is unproven
            dup = sorted(hex(a) for a in claimed_global[f['symbol']])
            report.setdefault('duplicate_claims', []).append(dict(rva=f['rva'], tu=f['tu'], symbol=f['symbol'], addresses=dup))
        report['functions'].append(dict(rva=f['rva'], tu=f['tu'], symbol=f['symbol'], size=size,
                                        byte_differences=r['byte_differences'], first_differences=r['first_differences'],
                                        bindings=checks, status='duplicate_claim' if (dup and allok) else 'matched' if allok else 'not_matched'))
        # repack2: a claim whose own bytes contain table entries is "matched with repack patch" (rule 15, reported separately);
        # one that references a patched data entry (e.g. the "%c:\\" literal) is listed as using repack-patched data.
        fr = int(f['rva'], 16)
        inside = [d['rva'] for d in repack if fr <= int(d['rva'], 16) < fr + size]
        used = sorted({d['rva'] for d in repack if d['section'] != '.text' for c in checks
                       if int(d['rva'], 16) + 0x400000 <= int(c['address'], 16) < int(d['rva'], 16) + 0x400000 + d['length']})
        if inside:
            report['functions'][-1]['repack_patch'] = inside
        if used:
            report['functions'][-1]['repack_patched_data'] = used
    rev = {}
    for s, a in bound.items():
        rev.setdefault(a, set()).add(str(s))
    report['shared_addresses'] = {hex(a): sorted(s) for a, s in rev.items() if len(s) > 1}
    nstat = {}   # linkdefs1: a static C name defined in >= 5 objects is a header constant (CELL_NONE, BRIDGE_LEPTON_HEIGHT ...)
    for o in objs.values():
        for x in {s['name'] for s in o.by_index.values() if s['storage'] == 3 and s['section'] > 0 and s['name'].startswith('_')}:
            nstat[x] = nstat.get(x, 0) + 1
    report['data_twin_warnings'] = [dict(address=hex(a), const=all(v or nstat.get(e[-1], 0) >= 5 for e, v in es.items()),
                                         entities=sorted('%s:%s' % (e[1], e[2]) if e[0] == 'S' else e[1] for e in es))
                                    for a, es in sorted(data_ents.items()) if len(es) > 1]
    report['name_conflicts'] = classify_name_conflicts([dict(v, by=sorted(v['by'], key=str)) for _, v in sorted(name_conflicts.items())],
                                                       objs, lambda a, n: read(B, secs, a, n))   # names5: icf_fold / executed_twin / second_declaration
    lib_fail = [dict(rva=f['rva'], tu=f['tu'], symbol=f['symbol'], binding=c) for f in report['functions'] for c in f.get('bindings', [])
                if not c['verified'] and c['evidence'].startswith(('library name without retail row', 'library function '))]
    report['library_name_failures'] = lib_fail
    repdir = opt.get('--out') or os.path.join(W, 'analysis', 'level2', 'reports')
    os.makedirs(repdir, exist_ok=True)
    out = os.path.join(repdir, 'check_%s.json' % report['utc'].replace(':', ''))
    json.dump(report, open(out, 'w'), indent=1)
    m = sum(1 for f in report['functions'] if f['status'] == 'matched')
    print('matched %d/%d; conflicts %d; report %s' % (m, len(report['functions']), len(report['symbol_conflicts']), out))
    print('library-name bindings unverified %d (claims %d); ambiguous library row listings %d; name_conflicts (diagnostic) %d' % (
        len(lib_fail), len({x['rva'] for x in lib_fail}), len(report['library_rows_ambiguous']), len(report['name_conflicts'])))
    ncc = {}
    for v in report['name_conflicts']:
        ncc[v['class']] = ncc.get(v['class'], 0) + 1
    print('name_conflicts by class: %s; open (excluding icf_fold) %d' % (', '.join('%s %d' % kv for kv in sorted(ncc.items())),
          len(report['name_conflicts']) - ncc.get('icf_fold', 0)))   # names5
    rp = [f for f in report['functions'] if f['status'] == 'matched' and f.get('repack_patch')]
    rd_ = [f for f in report['functions'] if f['status'] == 'matched' and f.get('repack_patched_data') and not f.get('repack_patch')]
    print('image: %s; matched with repack patch %d%s; matched claims reading repack-patched data %d' % (
        report['image'], len(rp), (' (' + ', '.join('%s %s' % (f['rva'], ','.join(f['repack_patch'])) for f in rp) + ')') if rp else '', len(rd_)))
    tw = report['data_twin_warnings']
    for w in tw:
        if not w['const']:
            print('WARNING data twin %s: %s (two linked entities bound at one retail data address; match status unchanged)'
                  % (w['address'], ' | '.join(w['entities'])))
    if tw:
        print('WARNING data twins: %d addresses with two linked entities (%d mutable, %d const-only); details in report '
              'data_twin_warnings and W/tools/level2_datatwin_audit.py' % (len(tw), sum(1 for w in tw if not w['const']),
                                                                        sum(1 for w in tw if w['const'])))
    for f in report['functions']:
        if f['status'] != 'matched':
            print(' ', f['rva'], f['status'], [c for c in f.get('bindings', []) if not c['verified']][:4], f.get('first_differences'))


if __name__ == '__main__':
    main()
