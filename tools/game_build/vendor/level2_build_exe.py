"""level2_build_exe.py - build a complete GAME.EXE 1.001 from the level-2 source with documented link steps (end phase, AGENTS rule 22).

Agent final3, 2026-12-01.  One repeatable pipeline:

    GAME.EXE identity -> stage the W link tools into <root> -> finallink snapshot (check objects) -> tree manifest
    -> resources (.res extracted at BUILD TIME from the user's own GAME.EXE into <root>/build) -> standard strict link (GUIDE W53:
    --cellfix --pickfix --labels --r3fix, aliases, UUID + DXGUID, plus the .res) -> link-step patches (Westwood build stamp check,
    repack table, split-symbols debug record, header TimeDateStamp, CheckSum) -> verification (step proofs, PE structural comparison
    with GAME.EXE, imgcheck of every claim in the final image) -> receipt.

The image is NEVER run by this tool (project rule).  Game code is never patched except by the labelled repack table (rule 15).  No game
asset or GAME.EXE byte is written anywhere except below <root> (default W/build/level2_exe); never commit that folder.

Usage (always `python -I`, one run at a time; heavy disk work, do not overlap with other links or full checks):
  python -I level2_build_exe.py build [--root DIR] [--tree DIR] [--report CHECK_JSON] [--tag NAME] [--meta DIR]
                                      [--check-objects DIR] [--ref-root DIR]
                                      [--repack apply|omit] [--dbg-misc copy|synth|omit] [--timestamp retail|link|0xHEX]
                                      [--checksum compute|retail|zero] [--audit-cache DIR] [--no-keep] [--skip-snapshot]
                                      [--stage-from DIR]
      --root     work root (default W/build/level2_exe).  Gets tool/ (copy of W/tools/level2_link/finallink), work/tools/ (copies of
                 manifest.py, imgcheck.py and the link JSON tables), build/ (objects, link folder), out/GAME.EXE, out/receipt.json.
                 The staged copies are hashed in the receipt; W/tools itself is never written.
      --tree     source tree holding src/ (default P).  --report: full level2_check report (default: newest full one in
                 W/analysis/level2/reports, i.e. the newest with >= 500 units).
      --repack   apply (default): metadata/level2_repack_patches.json is applied after the link (shipped-equal 1.001 + repack);
                 omit: the clean 1.001 (no-CD checks active; repack-patched claims then differ from the shipped GAME.EXE by design).
      --dbg-misc copy (default): Westwood's split-symbols record (IMAGE_DEBUG_TYPE_MISC, 272 bytes naming tsun.dbg) is copied from
                 the user's GAME.EXE at build time and appended as overlay, with a debug directory entry in the header slack;
                 synth: the same record generated (name only, zero fill); omit: no debug directory (the loader does not need it).
      --timestamp retail (default 0x39f7c4fc, 2000-10-26 05:45:32 UTC) | link (LINK's own) | an explicit hex value.
      --checksum compute (default: standard PE checksum of the final file, what LINK /RELEASE computes) | retail (0x435fbb, which
                 describes Westwood's pre-repack retail layout, not this file) | zero.
      --no-keep  measurement run: delete every image after the verification (agents); default keeps out/GAME.EXE.
      --skip-snapshot  reuse <root>/build/objects.json from an earlier run of the same report.
      --stage-from DIR  stage patched copies (imgcheck.py, manifest.py, level2_reach.py, link tables) found in DIR instead of the W
                 copies (agents testing a tool before installation); the staged hashes are in the receipt as always.
  After imgcheck (tools3, 2026-12-01): unclaimed_code() classifies the linked .text per address (aliases at one address = one body;
  statics count as claims only in the claim's own object) and level2_reach.py (staged from W/tools) writes build/<tag>/reach/; the
  receipt gets imgcheck name_check / library_status and the reach summary (counts, claim -> library name audit).
  tools4 (2026-12-01): link check of an agent's scratch batch, and the --audit-cache duplicate.
      --meta DIR  metadata folder (level2_functions / symbols / near_equal / library / import_thunks / repack_patches, optional
                 level2_link_stamp); default P/metadata.  Used by this tool, and passed as FL_META to the staged finallink,
                 imgcheck and level2_reach.  The folder and the sha256 of every file read are in the receipt ('meta').
      --report   a check report OUTSIDE W/analysis/level2/reports is a SCRATCH report: its objects are read from
                 --check-objects DIR, default <report dir>/obj when that folder exists (level2_check --out DIR layout), else
                 <report dir> (chk.py layout).  The staged finallink is then run through tool/fl_scratch.py, which sets
                 finallink.REPORTS = <report dir> and finallink.CHECKOBJ = <objects dir> (finallink.py itself stays the W copy;
                 the wrapper is hashed in the receipt).  The manifest's --ref-root (the tree the report compiled) defaults to
                 --tree for a scratch report, P otherwise; --ref-root overrides.  The snapshot still verifies every object sha256
                 against the report; a snapshot in which no unit has an object stops the build (wrong objects folder), and so
                 does an .asm TU without a verified object (the manifest cannot rebuild asm; before, this surfaced only as
                 LNK2001 x50 after the manifest compiled for minutes, e.g. while a full check was rewriting W/build/level2).
                 A report inside W/analysis/level2/reports (the default) runs exactly as before: no wrapper, ref-root P.
      Agents: build --root <own dir> --tree <scratch tree> --meta <scratch metadata> --report <scratch full check> --no-keep
                 (result/LINKCHECK.md "Link check for agents").
      --skip-snapshot now re-snapshots when build/objects.json names another report than --report (stale snapshot).
      Link-step TU: src/m85/src/asm/repack_nocd.asm is assembled by this tool (step 2b), so it is added to the manifest's exclude
                 list (work/tools/link_exclude_build.json = link_exclude.json + that row; both hashed in the receipt).  Before,
                 --audit-cache supplied its object as well, which gave LNK2005 _RepackNoCD_LastDisk (kbfix1 PROPOSALS 2).
      Manifest cache guard (before the manifest): build/tree_cc/cache.json entries for an excluded or link-step TU, for an .asm
                 TU (the manifest never assembles; only the check snapshot provides split asm objects), for a TU absent from
                 the tree, or whose object is missing / differs from its sha256 are POISONED: the cache is backed up to
                 cache.json.bak_<utc>, those entries are dropped (rebuilt by the manifest) and listed in receipt
                 'manifest_cache_guard'.  After the manifest: a link-step or excluded TU, a TU listed twice, or an .asm unit
                 not taken from the check stops the build before LINK (the bad cache entry is dropped first).
  tools5 (2026-12-02):
      Check lock: the snapshot step (which sha256-verifies and copies the report's objects) holds <objects dir>/.level2_check.lock
                 (W/tools/level2_lock.py; objects dir = W/build/level2, or the scratch report's objects folder), the same file
                 level2_check.py holds while it writes that folder.  A live lock stops the build before the snapshot (exit 3),
                 unless --lock-wait SECONDS gives a finite wait; a stale lock (holder pid gone) is reported and stops it too,
                 unless --clear-stale-lock (recorded in receipt 'check_lock').  --skip-snapshot without a re-snapshot reads
                 no check objects and takes no lock.
      Startup table: after reach, level2_crttable.py (staged from W/tools like level2_reach.py; combines level2_crtlist.py and
                 level2_retailcrt.py) writes build/<tag>/crt/crt.json and the receipt gets 'crt': game .CRT$XCU entries
                 (claimed / unclaimed) vs library roots, and the retail slot comparison (retail slots, present, missing,
                 claimed_not_in_retail, extra, unclaimed game entries listed).  It reports only; it never fails the build
                 (a tool error is recorded as crt.error).  Expected 2026-12-02 (ownrdraw held): retail 3,582, missing 0, extra 12.
  tools6 (2026-12-02; every option below is OFF by default: without them the receipt and the link are unchanged):
      --fold TABLE      link-step folding of twin bodies (level2_twinfold.py table).  Staged as work/tools/link_folds.json (hashed)
                 and passed to finallink `--fold`, which RE-PROVES every row on the objects of this link (masked bytes + canonical
                 relocation targets, greatest fixpoint) and applies only the proven rows (retire every twin definition, weak external
                 twin -> claim in objects/folds.obj).  Receipt 'fold': table rows, folded, refused (with reasons), definitions retired.
      --pickfix-drop    finallink --pickfix-drop: a pickfix-localised copy that nothing references (captured_refs 0, or all captured
                 references redirected) is dropped with its .debug$F child instead of staying in .text.  Receipt link.pickfix_dropped.
      --reach-comdat kept   level2_reach.py --comdat kept: discarded COMDAT copies (game.map keeps another object's) are no nodes;
                 references resolve through the kept definition.  Receipt reach.comdat.
      --compare-receipt OTHER   receipt 'compare' (and the printed summary): deltas against another receipt.json of imgcheck status
                 counts, linked_code_by_proof counts / bytes (no_retail_address ...), reach totals, crt fields, link diagnostics.
      --expect-exact N  after imgcheck: receipt 'expect_exact' {expected, got, ok}; exit 5 (after the receipt is written) when the
                 number of exact claims differs from N.
      --stage-from DIR  also takes DIR/finallink/ (a patched finallink folder, e.g. with twinfold.py) instead of W/tools/level2_link/finallink.
  python -I level2_build_exe.py compare IMAGE [--map MAP]   PE structural comparison of IMAGE with GAME.EXE (JSON on stdout).
  python -I level2_build_exe.py res OUT.res                  only write the build-time .res from GAME.EXE (for inspection).

Routes per item (inventory: final3 result/INVENTORY.md):
  .rsrc        build-time .res from GAME.EXE (all 109 leaves, ids, language, data) linked by LINK/CVTRES; verified leaf by leaf
               and as rebased section bytes.
  imports      from the import libraries + generated binkw32.lib (finallink); verified per DLL / name.
  entry / CRT  LIBCMT _WinMainCRTStartup chosen by LINK (/SUBSYSTEM:WINDOWS); verified by map name.
  TLS / relocs none in retail (/FIXED, no static TLS); verified absent.
  debug / overlay  --dbg-misc.   build stamp  compiled in source (TU_4D2270 BuildNumber / BuildDate); verified, applied only if the
               placeholder is found.   repack  --repack.   header  --timestamp / --checksum; other fields come from LINK and are compared.
Credits: finallink.py / imgcheck.py / manifest.py (agents final1, link6-10, tools2, sizes1; exelink v2 from gibbo101/ra2-decomp
tools/exelink @308c005, MIT).
"""
import argparse
import collections
import datetime
import functools
import hashlib
import json
import os
from pathlib import Path
import shutil
import struct
import subprocess
import sys
import time

sys.dont_write_bytecode = True
P = Path(r'D:\OneDrive - RDI\Coding\RedAlert2')
W = Path(r'D:\CodexTemp\RedAlert2Temp')
GAME = P / 'RA2Original' / 'GAME.EXE'
GAME_SHA = '7fe00ee313b38b22e68d6c05aede041018206e29b71f5db9cc1afacc61588c6e'
WLINK = W / 'tools' / 'level2_link'
REPORTS = W / 'analysis' / 'level2' / 'reports'
META = P / 'metadata'
BASE = 0x400000
RETAIL_TS = 0x39f7c4fc
RETAIL_CHECKSUM = 0x435fbb
# Westwood post-link build stamp (repack2 2026-12-01 proposal level2_link_stamp_PROPOSED.json; used when P/metadata/level2_link_stamp.json
# does not exist).  Our source already compiles the stamped values, so normally this is a verification only.
DEFAULT_STAMPS = [
    dict(rva='0x3c39a0', length=8, symbol='?BuildNumber@@3PADA', placeholder_hex='7878787820202020', stamped_hex='e900000068797500'),
    dict(rva='0x3c39e0', length=8, symbol='?BuildDate@@3PADA', placeholder_hex='7878787820202020', stamped_hex='009ee05ad53ec001'),
]
STAGE_TOOL_FILES = ['manifest.py', 'imgcheck.py', 'link_aliases.json', 'link_exclude.json', 'link_labels.json']
REACH_TOOL = W / 'tools' / 'level2_reach.py'   # tools3: staged into work/tools and run after imgcheck (image-free)
CRT_TOOL = W / 'tools' / 'level2_crttable.py'  # tools5: staged beside level2_reach.py; startup-table receipt field (reports only)
LOCK_TOOL = Path(__file__).resolve().parent / 'level2_lock.py'   # tools5: check-object folder lock (shared with level2_check.py)
if not LOCK_TOOL.is_file():                     # tools6: a copy run from an agent folder uses the installed lock module
    LOCK_TOOL = W / 'tools' / 'level2_lock.py'
CHECK_OBJECTS = W / 'build' / 'level2'          # finallink's CHECKOBJ for a canonical report
UASM = W / 'tools' / 'portable' / 'uasm-2.57r' / 'uasm64.exe'     # as level2_check.py (user-approved 2026-11-19)
UASM_FLAGS = ['-q', '-coff', '-Zg', '-X']
# tools4: the TU that this tool assembles itself (step 2b); never taken by the manifest (check, cache or --audit-cache)
LINK_STEP_TUS = {'src/m85/src/asm/repack_nocd.asm': 'tools4: link-step input assembled by level2_build_exe (step 2b, --repack apply); '
                                                    'a manifest copy (e.g. from --audit-cache) gave LNK2005 _RepackNoCD_LastDisk'}
META_REQUIRED = ['level2_functions.json', 'level2_symbols.json', 'level2_near_equal.json', 'level2_library.json',
                 'level2_import_thunks.json', 'level2_repack_patches.json']
META_OPTIONAL = ['level2_link_stamp.json']
# tools4: run the staged finallink with REPORTS / CHECKOBJ of a scratch check (finallink.py itself stays byte-identical)
FL_SCRATCH = '''"""fl_scratch.py - generated by level2_build_exe.py (tools4): run the staged finallink.py with the report folder and the check
objects folder of a SCRATCH check (env FL_REPORTS / FL_CHECKOBJ).  finallink.py is not modified."""
import os
import sys
from pathlib import Path
sys.dont_write_bytecode = True
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import finallink as F                              # noqa: E402
F.REPORTS = Path(os.environ['FL_REPORTS'])
F.CHECKOBJ = Path(os.environ['FL_CHECKOBJ'])
F.main()
'''


def sha(b):
    return hashlib.sha256(b).hexdigest()


def rj(p):
    return json.loads(Path(p).read_text(encoding='utf-8-sig'))


def wj(p, v):
    Path(p).write_text(json.dumps(v, indent=1) + '\n', encoding='utf-8')


def game_bytes():
    d = GAME.read_bytes()
    if sha(d) != GAME_SHA:
        raise SystemExit('GAME.EXE sha256 differs from docs/BINARY_ANALYSIS.md: refusing to build')
    return d


# ------------------------------------------------------------------------------------------------------------------ PE model
class PE:
    def __init__(self, data):
        self.d = bytearray(data)
        d = self.d
        self.e = struct.unpack_from('<I', d, 0x3c)[0]
        self.fh = self.e + 4
        self.oh = self.fh + 20
        self.nsec = struct.unpack_from('<H', d, self.fh + 2)[0]
        sopt = struct.unpack_from('<H', d, self.fh + 16)[0]
        self.so = self.oh + sopt
        self.nrva = struct.unpack_from('<I', d, self.oh + 92)[0]
        self.secs = []
        for i in range(self.nsec):
            nm, vs, va, rs, ra = struct.unpack_from('<8sIIII', d, self.so + 40 * i)
            ch = struct.unpack_from('<I', d, self.so + 40 * i + 36)[0]
            self.secs.append(dict(name=nm.rstrip(b'\0').decode('latin1'), vsize=vs, rva=va, rsize=rs, raw=ra, ch=ch))

    # header fields: (offset from optional header or file header, struct format)
    F = dict(machine=('fh', 0, 'H'), nsec=('fh', 2, 'H'), timedatestamp=('fh', 4, 'I'), characteristics=('fh', 18, 'H'),
             linker_major=('oh', 2, 'B'), linker_minor=('oh', 3, 'B'), entry=('oh', 16, 'I'), image_base=('oh', 28, 'I'),
             section_alignment=('oh', 32, 'I'), file_alignment=('oh', 36, 'I'), os_major=('oh', 40, 'H'), os_minor=('oh', 42, 'H'),
             image_major=('oh', 44, 'H'), image_minor=('oh', 46, 'H'), subsystem_major=('oh', 48, 'H'), subsystem_minor=('oh', 50, 'H'),
             size_of_image=('oh', 56, 'I'), size_of_headers=('oh', 60, 'I'), checksum=('oh', 64, 'I'), subsystem=('oh', 68, 'H'),
             dll_characteristics=('oh', 70, 'H'), stack_reserve=('oh', 72, 'I'), stack_commit=('oh', 76, 'I'),
             heap_reserve=('oh', 80, 'I'), heap_commit=('oh', 84, 'I'), loader_flags=('oh', 88, 'I'), size_of_code=('oh', 4, 'I'),
             size_of_initialized_data=('oh', 8, 'I'), size_of_uninitialized_data=('oh', 12, 'I'))

    def get(self, k):
        base, off, fmt = self.F[k]
        return struct.unpack_from('<' + fmt, self.d, getattr(self, base) + off)[0]

    def put(self, k, v):
        base, off, fmt = self.F[k]
        struct.pack_into('<' + fmt, self.d, getattr(self, base) + off, v)

    def dir(self, i):
        return struct.unpack_from('<II', self.d, self.oh + 96 + 8 * i) if i < self.nrva else (0, 0)

    def set_dir(self, i, rva, size):
        struct.pack_into('<II', self.d, self.oh + 96 + 8 * i, rva, size)

    def off(self, rva):
        if rva < self.get('size_of_headers'):
            return rva
        for s in self.secs:
            if s['rva'] <= rva < s['rva'] + max(s['vsize'], s['rsize']):
                o = rva - s['rva']
                return s['raw'] + o if o < s['rsize'] else None
        return None

    def read(self, rva, n):
        o = self.off(rva)
        if o is None or self.off(rva + n - 1) is None:
            return None
        return bytes(self.d[o:o + n])

    def write(self, rva, b):
        o = self.off(rva)
        if o is None or self.off(rva + len(b) - 1) != o + len(b) - 1:
            raise SystemExit('write outside raw data at rva %#x' % rva)
        self.d[o:o + len(b)] = b

    def cstr(self, rva):
        o = self.off(rva)
        return bytes(self.d[o:self.d.index(0, o)]).decode('latin1')

    def end_of_sections(self):
        return max(s['raw'] + s['rsize'] for s in self.secs)

    def imports(self):
        out = collections.OrderedDict()
        rva = self.dir(1)[0]
        if not rva:
            return out
        p = rva
        while True:
            oft, _, _, nm, ft = struct.unpack_from('<IIIII', self.read(p, 20))
            if not (oft or nm or ft):
                break
            names, q = [], oft or ft
            while True:
                v = struct.unpack_from('<I', self.read(q, 4))[0]
                if not v:
                    break
                names.append(('#%d' % (v & 0xffff)) if v & 0x80000000 else self.cstr(v + 2))
                q += 4
            out[self.cstr(nm)] = dict(names=names, iat=ft, ilt=oft)
            p += 20
        return out

    def resources(self):
        """[(type, name, lang) -> (data rva, size, codepage)] in directory order."""
        rva = self.dir(2)[0]
        out = []
        if not rva:
            return out, None
        base = self.off(rva)
        d = self.d

        def key(name):
            if name & 0x80000000:
                p = base + (name & 0x7fffffff)
                n = struct.unpack_from('<H', d, p)[0]
                return d[p + 2:p + 2 + 2 * n].decode('utf-16le')
            return name

        def walk(o, path):
            nn, ni = struct.unpack_from('<HH', d, base + o + 12)
            for k in range(nn + ni):
                name, tgt = struct.unpack_from('<II', d, base + o + 16 + 8 * k)
                if tgt & 0x80000000:
                    walk(tgt & 0x7fffffff, path + [key(name)])
                else:
                    drva, dsz, cp, _ = struct.unpack_from('<IIII', d, base + tgt)
                    out.append((tuple(path + [key(name)]), drva, dsz, cp, tgt))
        walk(0, [])
        return out, rva

    def debug_entries(self):
        rva, size = self.dir(6)
        rows = []
        for k in range(size // 28 if rva else 0):
            c, t, mj, mn, ty, sz, ad, pr = struct.unpack_from('<IIHHIIII', self.read(rva + 28 * k, 28))
            rows.append(dict(characteristics=c, timedatestamp=t, type=ty, size=sz, rva=ad, raw=pr))
        return rows

    def checksum(self):
        d = bytes(self.d)
        csoff = self.oh + 64
        if len(d) % 2:
            d += b'\0'
        total = 0
        for i, (w,) in enumerate(struct.iter_unpack('<H', d)):
            if i * 2 in (csoff, csoff + 2):
                continue
            total += w
            total = (total & 0xffff) + (total >> 16)
        total = (total & 0xffff) + (total >> 16)
        return (total & 0xffff) + len(self.d)


# ------------------------------------------------------------------------------------------------------------------ resources
def res_from_pe(pe):
    """A .res file (32-bit resource file format) with every resource leaf of pe, in directory order."""
    def idf(v):
        return struct.pack('<HH', 0xffff, v) if isinstance(v, int) else v.encode('utf-16le') + b'\0\0'
    out = bytearray(struct.pack('<II', 0, 32) + struct.pack('<HHHH', 0xffff, 0, 0xffff, 0) + struct.pack('<IHHII', 0, 0, 0, 0, 0))
    leaves, _ = pe.resources()
    rows = []
    # data order of the retail section (= Westwood's .res order; CVTRES/LINK place the data in .res order, the directory is sorted)
    for (typ, name, lang), drva, dsz, cp, _ in sorted(leaves, key=lambda t: t[1]):
        data = pe.read(drva, dsz)
        if data is None:
            raise SystemExit('resource data outside raw data: %r' % ((typ, name, lang),))
        hdr = idf(typ) + idf(name)
        while (8 + len(hdr)) % 4:
            hdr += b'\0'
        hdr += struct.pack('<IHHII', 0, 0x1030, lang, 0, 0)
        out += struct.pack('<II', dsz, 8 + len(hdr)) + hdr + data
        while len(out) % 4:
            out += b'\0'
        rows.append(dict(type=typ, name=name, lang=lang, size=dsz, sha256=sha(data)))
    return bytes(out), rows


def compare_resources(img, org):
    li, lrva = img.resources()
    lo, orva = org.resources()
    ki = {k: (img.read(r, s), cp) for k, r, s, cp, _ in li}
    ko = {k: (org.read(r, s), cp) for k, r, s, cp, _ in lo}
    res = dict(leaves_image=len(ki), leaves_retail=len(ko), missing=[list(map(str, k)) for k in ko if k not in ki],
               extra=[list(map(str, k)) for k in ki if k not in ko],
               data_differs=[list(map(str, k)) for k in ko if k in ki and ki[k][0] != ko[k][0]],
               codepage_differs=[list(map(str, k)) for k in ko if k in ki and ki[k][1] != ko[k][1]],
               directory_order_equal=[k for k, *_ in li] == [k for k, *_ in lo])
    # rebased section compare: shift every data-entry RVA of the image by (retail .rsrc rva - image .rsrc rva)
    si = next((s for s in img.secs if s['rva'] == lrva), None) if lrva else None
    so = next((s for s in org.secs if s['rva'] == orva), None) if orva else None
    if si and so:
        sec = bytearray(img.d[si['raw']:si['raw'] + si['vsize']])
        delta = orva - lrva
        for k, r, s, cp, tgt in li:
            struct.pack_into('<I', sec, tgt, r + delta)
        ref = bytes(org.d[so['raw']:so['raw'] + so['vsize']])
        n = min(len(sec), len(ref))
        diff = [i for i in range(n) if sec[i] != ref[i]]
        res['rebased_section'] = dict(size_image=si['vsize'], size_retail=so['vsize'], differing_bytes=len(diff) + abs(len(sec) - len(ref)),
                                      first_difference=hex(diff[0]) if diff else None, identical=not diff and len(sec) == len(ref))
    res['equal'] = not (res['missing'] or res['extra'] or res['data_differs'] or res['codepage_differs'])
    return res


# ------------------------------------------------------------------------------------------------------------------ map
def map_publics(path):
    import re
    pub = re.compile(r'^\s*([0-9a-fA-F]{4}):([0-9a-fA-F]{8})\s+(\S+)\s+([0-9a-fA-F]{8})\s+(.*)$')
    out = collections.defaultdict(list)
    entry = None
    for line in Path(path).read_text(encoding='latin1').splitlines():
        if 'entry point at' in line:
            entry = line.split()[-1]
        m = pub.match(line)
        if m and int(m[4], 16) >= BASE:
            out[m[3]].append(int(m[4], 16) - BASE)
    return out, entry


def by_address(pubs):
    rev = collections.defaultdict(list)
    for n, v in pubs.items():
        for r in v:
            rev[r].append(n)
    return rev


# ------------------------------------------------------------------------------------------------------------------ link steps
def retail_symbol_table():
    syms = rj(META / 'level2_symbols.json')
    rev = collections.defaultdict(list)
    fwd = {}
    for n, e in syms.items():
        a = int(e['address'], 16) - BASE
        rev[a].append(n)
        fwd[n] = a
    for c in rj(META / 'level2_functions.json'):
        a = int(c['rva'], 16)
        rev[a].append(c['symbol'])
        fwd.setdefault(c['symbol'], a)
    return fwd, rev


def operand_ok(pe, pubs, rev, at, orig, cur):
    """Every differing byte of orig vs cur at rva `at` lies in a dword whose orig value is a retail VA of a symbol that is linked at cur's value."""
    bad, covered = [], set()
    for i in range(len(orig)):
        if orig[i] == cur[i] or i in covered:
            continue
        ok = False
        for k in range(max(0, i - 3), i + 1):
            if k + 4 > len(orig):
                continue
            ov, cv = struct.unpack_from('<I', orig, k)[0], struct.unpack_from('<I', cur, k)[0]
            names = rev.get(ov - BASE, [])
            if any(cv - BASE in pubs.get(n, []) for n in names):
                covered.update(range(k, k + 4))
                ok = True
                break
        if not ok:
            bad.append(i)
    return bad


def apply_repack(pe, pubs, mode):
    table = rj(META / 'level2_repack_patches.json')
    fwd, rev = retail_symbol_table()
    funcs = sorted(((int(f['rva'], 16), f) for f in table['functions']), key=lambda t: t[0])
    rows = []
    for e in table['entries']:
        rva, n = int(e['rva'], 16), int(e['length'])
        orig, patched = bytes.fromhex(e['original_hex']), bytes.fromhex(e['patched_hex'])
        row = dict(rva=e['rva'], length=n, function=e.get('function'), kind=e.get('kind', 'code'))
        if e.get('kind') == 'data':
            sym, off = e['symbol'], 0
        else:
            f = [f for a, f in funcs if a <= rva]
            if not f:
                raise SystemExit('repack entry %s: no function record' % e['rva'])
            f = f[-1]
            sym, off = f['symbol'], rva - int(f['rva'], 16)
            if f.get('size') and off + n > int(f['size']):
                raise SystemExit('repack entry %s outside %s' % (e['rva'], sym))
        locs = pubs.get(sym, [])
        row.update(symbol=sym, offset=off, linked=[hex(x + off) for x in locs])
        if len(locs) != 1:
            raise SystemExit('repack entry %s: symbol %s linked %d times' % (e['rva'], sym, len(locs)))
        at = locs[0] + off
        cur = pe.read(at, n)
        bad = operand_ok(pe, pubs, rev, at, orig, cur)
        row['original_verified'] = not bad
        if bad:
            raise SystemExit('repack entry %s: image bytes differ from original_hex at offsets %s (not a relocated operand)' % (e['rva'], bad[:8]))
        new = bytearray(patched)
        fix = []
        for fx in e.get('operand_fixups') or []:
            o = int(fx['offset'])
            if struct.unpack_from('<I', new, o)[0] != int(fx['value'], 16):
                raise SystemExit('repack entry %s: operand fixup value mismatch at +%d' % (e['rva'], o))
            t = pubs.get(fx['target'], [])
            if len(t) != 1:
                raise SystemExit('repack entry %s: fixup target %s linked %d times' % (e['rva'], fx['target'], len(t)))
            struct.pack_into('<I', new, o, t[0] + BASE)
            fix.append(dict(offset=o, target=fx['target'], linked_va=hex(t[0] + BASE), retail_va=fx['value']))
        if b'\xe8' in patched[:max(0, n - 4)] and not e.get('operand_fixups'):
            row['warning'] = 'patched bytes contain 0xE8: if it is a rel32 call, its displacement is placement-dependent; review the entry'
        row['operand_fixups'] = fix
        if mode == 'apply':
            pe.write(at, bytes(new))
            row['applied'] = True
        rows.append(row)
    return rows


def stamp_rows():
    p = META / 'level2_link_stamp.json'
    if p.is_file():
        return rj(p).get('stamps', []), str(p)
    return DEFAULT_STAMPS, 'built-in (repack2 level2_link_stamp_PROPOSED.json)'


def apply_stamps(pe, pubs):
    fwd, _ = retail_symbol_table()
    stamps, src = stamp_rows()
    rows = []
    for s in stamps:
        sym = s['symbol']
        off = int(s['rva'], 16) - fwd[sym]
        locs = pubs.get(sym, [])
        if len(locs) != 1:
            raise SystemExit('stamp %s: symbol linked %d times' % (sym, len(locs)))
        at = locs[0] + off
        cur = pe.read(at, int(s['length']))
        ph, st = bytes.fromhex(s['placeholder_hex']), bytes.fromhex(s['stamped_hex'])
        if cur == st:
            how = 'compiled stamped in source (no patch)'
        elif cur == ph:
            pe.write(at, st)
            how = 'placeholder found, stamp applied'
        else:
            raise SystemExit('stamp %s: neither placeholder nor stamped bytes at %#x' % (sym, at))
        rows.append(dict(symbol=sym, offset=off, linked=hex(at), result=how))
    return dict(source=src, rows=rows)


def apply_dbg_misc(pe, org, mode, ts):
    """Westwood split-symbols record: IMAGE_DEBUG_DIRECTORY (type 4 MISC) in the header slack + the MISC record as overlay."""
    if mode == 'omit':
        return dict(mode=mode)
    ent = [r for r in org.debug_entries() if r['type'] == 4]
    if len(ent) != 1:
        raise SystemExit('retail debug directory: expected one MISC entry')
    rec_len = ent[0]['size']
    if mode == 'copy':
        rec = bytes(org.d[ent[0]['raw']:ent[0]['raw'] + rec_len])
    else:
        name = bytes(org.d[ent[0]['raw'] + 12:ent[0]['raw'] + rec_len]).split(b'\0')[0]
        rec = struct.pack('<IIB3x', 1, rec_len, 0) + name
        rec += b'\0' * (rec_len - len(rec))
    if pe.dir(6)[0]:
        raise SystemExit('linked image already has a debug directory')
    if len(pe.d) != pe.end_of_sections():
        raise SystemExit('linked image already has an overlay')
    slot = (pe.so + 40 * pe.nsec + 3) & ~3
    slot = max(slot, (pe.so + 40 * (pe.nsec + 1) + 15) & ~15)    # keep room for one more section header
    if slot + 28 > pe.get('size_of_headers') or any(pe.d[slot:slot + 28]):
        raise SystemExit('no zero header slack for the debug directory')
    raw = len(pe.d)
    pe.d[slot:slot + 28] = struct.pack('<IIHHIIII', 0, ts, 0, 0, 4, rec_len, 0, raw)
    pe.d += rec
    pe.set_dir(6, slot, 28)
    pe.put('characteristics', pe.get('characteristics') | 0x200)     # IMAGE_FILE_DEBUG_STRIPPED, as retail
    return dict(mode=mode, directory_rva=hex(slot), record_raw=hex(raw), record_size=rec_len, record_sha256=sha(rec),
                equals_retail_record=rec == bytes(org.d[ent[0]['raw']:ent[0]['raw'] + rec_len]))


# ------------------------------------------------------------------------------------------------------------------ compare
def compare(img, org, map_path=None):
    fields = {}
    for k in PE.F:
        a, b = img.get(k), org.get(k)
        fields[k] = dict(image=hex(a), retail=hex(b), equal=a == b)
    secs = dict(image=[dict(s, rva=hex(s['rva']), vsize=hex(s['vsize']), rsize=hex(s['rsize']), raw=hex(s['raw']), ch=hex(s['ch'])) for s in img.secs],
                retail=[dict(s, rva=hex(s['rva']), vsize=hex(s['vsize']), rsize=hex(s['rsize']), raw=hex(s['raw']), ch=hex(s['ch'])) for s in org.secs])
    secs['names_equal'] = [s['name'] for s in img.secs] == [s['name'] for s in org.secs]
    secs['characteristics_equal'] = {s['name']: s['ch'] == next((o['ch'] for o in org.secs if o['name'] == s['name']), None) for s in img.secs}
    dirs = {}
    names = ['export', 'import', 'resource', 'exception', 'security', 'basereloc', 'debug', 'copyright', 'globalptr', 'tls',
             'load_config', 'bound_import', 'iat', 'delay_import', 'com', 'reserved']
    for i, n in enumerate(names):
        a, b = img.dir(i), org.dir(i)
        if a != (0, 0) or b != (0, 0):
            dirs[n] = dict(image=[hex(a[0]), hex(a[1])], retail=[hex(b[0]), hex(b[1])], present_both=bool(a[0]) == bool(b[0]))
    ii, io = img.imports(), org.imports()
    li = {k.lower(): v for k, v in ii.items()}
    lo = {k.lower(): v for k, v in io.items()}
    imp = dict(dlls_image=list(ii), dlls_retail=list(io), missing_dlls=[k for k in lo if k not in li], extra_dlls=[k for k in li if k not in lo],
               per_dll={})
    for k in sorted(set(li) | set(lo)):
        a, b = set(li.get(k, {}).get('names', [])), set(lo.get(k, {}).get('names', []))
        imp['per_dll'][k] = dict(image=len(a), retail=len(b), missing=sorted(b - a), extra=sorted(a - b),
                                 order_equal=li.get(k, {}).get('names') == lo.get(k, {}).get('names'))
    imp['equal_sets'] = not imp['missing_dlls'] and not imp['extra_dlls'] and all(not v['missing'] and not v['extra'] for v in imp['per_dll'].values())
    res = compare_resources(img, org)
    entry = dict(image=hex(img.get('entry')), retail=hex(org.get('entry')), retail_symbol=None, image_symbol=None)
    for f in rj(META / 'level2_library.json')['functions']:
        if int(f['rva'], 16) == org.get('entry'):
            entry['retail_symbol'] = f['symbols']
    if map_path and Path(map_path).is_file():
        pubs, _ = map_publics(map_path)
        entry['image_symbol'] = sorted(by_address(pubs).get(img.get('entry'), []))
    entry['equal'] = bool(entry['retail_symbol']) and bool(entry['image_symbol']) and set(entry['retail_symbol']) <= set(entry['image_symbol'])
    tls = dict(image=img.dir(9)[0] != 0, retail=org.dir(9)[0] != 0)
    rel = dict(image_dir=img.dir(5)[0] != 0, retail_dir=org.dir(5)[0] != 0,
               image_relocs_stripped=bool(img.get('characteristics') & 1), retail_relocs_stripped=bool(org.get('characteristics') & 1),
               image_reloc_section=any(s['name'] == '.reloc' for s in img.secs))
    dbg = dict(image=[dict(r, raw=hex(r['raw'])) for r in img.debug_entries()], retail=[dict(r, raw=hex(r['raw'])) for r in org.debug_entries()])
    ovi, ovo = bytes(img.d[img.end_of_sections():]), bytes(org.d[org.end_of_sections():])
    overlay = dict(image=len(ovi), retail=len(ovo), equal=ovi == ovo)
    rich_i, rich_o = img.d.find(b'Rich', 0x80, img.e), org.d.find(b'Rich', 0x80, org.e)
    out = dict(file_size=dict(image=len(img.d), retail=len(org.d)), fields=fields, sections=secs, directories=dirs, imports=imp,
               resources=res, entry=entry, tls=tls, relocations=rel, debug=dbg, overlay=overlay,
               rich_header=dict(image=rich_i > 0, retail=rich_o > 0),
               checksum=dict(image_field=hex(img.get('checksum')), image_computed=hex(img.checksum()),
                             valid=img.get('checksum') in (0, img.checksum())))
    out['field_differences'] = sorted(k for k, v in fields.items() if not v['equal'])
    return out


# ------------------------------------------------------------------------------------------------------------------ pipeline
def newest_full_report():
    for p in sorted(REPORTS.glob('check_*.json'), reverse=True):
        try:
            if len(rj(p).get('units', {})) >= 450:   # 2026-12-02: 499 units after BLIT_INSTANCES.cpp lost its last claims (lnk3)
                return p
        except Exception:
            continue
    raise SystemExit('no full check report')


# ------------------------------------------------------------------------------------------------------------------ tools4 helpers
def meta_files(meta):
    """Validate a metadata folder; return [{file, sha256}] of the files this pipeline reads (required + present optional)."""
    meta = Path(meta)
    if not meta.is_dir():
        raise SystemExit('--meta %s is not a directory' % meta)
    missing = [f for f in META_REQUIRED if not (meta / f).is_file()]
    if missing:
        raise SystemExit('--meta %s lacks %s' % (meta, missing))
    return [dict(file=f, sha256=sha((meta / f).read_bytes())) for f in META_REQUIRED + META_OPTIONAL if (meta / f).is_file()]


def check_source(report, check_objects=None, reports_dir=None):
    """(scratch, report folder, objects folder) for a check report.  A report in W/analysis/level2/reports with no explicit
    --check-objects is canonical (scratch False: finallink's own REPORTS / CHECKOBJ, as before tools4)."""
    report = Path(report).resolve()
    rdir = report.parent
    canonical = Path(reports_dir or REPORTS).resolve()
    if check_objects:
        od = Path(check_objects).resolve()
        if not od.is_dir():
            raise SystemExit('--check-objects %s is not a directory' % od)
        return True, rdir, od
    if os.path.normcase(str(rdir)) == os.path.normcase(str(canonical)):
        return False, rdir, None
    od = rdir / 'obj' if (rdir / 'obj').is_dir() else rdir
    return True, rdir, od


def write_exclude(src, dst):
    """link_exclude.json + LINK_STEP_TUS (rows already present keep their own reason).  Returns the added TUs."""
    ex = rj(src)
    added = []
    for tu, why in LINK_STEP_TUS.items():
        if tu not in ex:
            ex[tu] = why
            added.append(tu)
    wj(dst, ex)
    return added


def guard_cache(cc, tree_tus, excluded):
    """Pre-manifest guard of build/tree_cc/cache.json (the manifest's own object cache).  Poisoned entries are dropped after a
    backup: excluded / link-step TU, .asm TU, TU not in the tree, missing object, object sha256 differs.  Returns the receipt row."""
    cpath = Path(cc) / 'cache.json'
    row = dict(cache=str(cpath), entries=0, dropped=[], backup=None)
    if not cpath.is_file():
        return row
    cache = rj(cpath)
    row['entries'] = len(cache)
    tus = set(tree_tus)
    keep = {}
    for tu, e in cache.items():
        why = None
        obj = Path(cc) / (e.get('object') or '')
        if tu in excluded or tu in LINK_STEP_TUS:
            why = 'excluded or link-step TU'
        elif tu.lower().endswith('.asm'):
            why = 'asm TU (only the check snapshot provides asm objects)'
        elif tu not in tus:
            why = 'TU not in the tree'
        elif not e.get('object') or not obj.is_file():
            why = 'object missing'
        elif sha(obj.read_bytes()) != e.get('object_sha256'):
            why = 'object sha256 differs'
        if why:
            row['dropped'].append(dict(tu=tu, object=e.get('object'), origin=e.get('origin'), reason=why))
        else:
            keep[tu] = e
    if row['dropped']:
        bak = cpath.with_name('cache.json.bak_' + datetime.datetime.utcnow().strftime('%Y%m%dT%H%M%SZ'))
        shutil.copy2(cpath, bak)
        row['backup'] = str(bak)
        wj(cpath, keep)
    return row


def guard_manifest(units, excluded, cc=None):
    """Post-manifest guard: problems that would give LNK2005 or an unsplit asm object.  A problem's cache entry is dropped from
    build/tree_cc/cache.json (when cc is given) so that the next run rebuilds it.  Returns the problem list (empty = clean)."""
    bad, seen = [], collections.Counter(u['tu'] for u in units)
    for u in units:
        tu = u['tu']
        if tu in LINK_STEP_TUS or tu in excluded:
            bad.append(dict(tu=tu, origin=u.get('origin'), problem='link-step or excluded TU in the manifest'))
        elif tu.lower().endswith('.asm') and u.get('origin') not in ('check', 'replace'):
            bad.append(dict(tu=tu, origin=u.get('origin'), problem='asm object not from the check snapshot'))
    for tu, n in seen.items():
        if n > 1:
            bad.append(dict(tu=tu, problem='TU listed %d times' % n))
    if bad and cc and (Path(cc) / 'cache.json').is_file():
        cache = rj(Path(cc) / 'cache.json')
        drop = [b['tu'] for b in bad if b['tu'] in cache]
        if drop:
            for tu in drop:
                cache.pop(tu)
            wj(Path(cc) / 'cache.json', cache)
    return bad


def stage(root, overrides=None):
    """Copy the link tools below <root>.  overrides (tools3, testing a patched tool before installation): directory whose files
    with a STAGE_TOOL_FILES / level2_reach.py name replace the W copies; every staged file is hashed in the receipt."""
    tool, wt = root / 'tool', root / 'work' / 'tools'
    rows = []
    if tool.exists():
        shutil.rmtree(tool)
    ov = Path(overrides) if overrides else None
    fl_src = ov / 'finallink' if ov and (ov / 'finallink' / 'finallink.py').is_file() else WLINK / 'finallink'   # tools6
    shutil.copytree(fl_src, tool, ignore=shutil.ignore_patterns('__pycache__', 'build', '*.pyc'))
    wt.mkdir(parents=True, exist_ok=True)
    for f in STAGE_TOOL_FILES:
        shutil.copy2(ov / f if ov and (ov / f).is_file() else WLINK / f, wt / f)
    shutil.copy2(ov / REACH_TOOL.name if ov and (ov / REACH_TOOL.name).is_file() else REACH_TOOL, wt / REACH_TOOL.name)
    crt_src = ov / CRT_TOOL.name if ov and (ov / CRT_TOOL.name).is_file() else CRT_TOOL   # tools5: optional (crt.error when absent)
    if crt_src.is_file():
        shutil.copy2(crt_src, wt / CRT_TOOL.name)
    elif (wt / CRT_TOOL.name).exists():
        (wt / CRT_TOOL.name).unlink()           # never run a stale staged copy
    for p in sorted(list(tool.rglob('*')) + [wt / f for f in STAGE_TOOL_FILES + [REACH_TOOL.name, CRT_TOOL.name]]):
        if p.is_file():
            rows.append(dict(path=str(p.relative_to(root)), sha256=sha(p.read_bytes())))
    return rows


def take_check_lock(obj_dir, wait, clear_stale, receipt, out_dir):
    """tools5: hold <obj_dir>/.level2_check.lock for the snapshot.  On a live (after the finite --lock-wait), unknown or stale
    (without --clear-stale-lock) lock: receipt 'check_lock' + receipt.json written, exit 3.  Returns the Lock."""
    sys.path.insert(0, str(LOCK_TOOL.parent))
    import level2_lock
    t0 = time.time()
    row = receipt['check_lock'] = dict(taken=False, dir=str(obj_dir), wait_limit=wait, clear_stale=bool(clear_stale))
    try:
        lock = level2_lock.acquire_wait(str(obj_dir), 'level2_build_exe snapshot', wait or 0, clear_stale)
    except level2_lock.LockError as e:
        row.update(state=e.state, holder={k: v for k, v in (e.info or {}).items() if k != 'token'}, error=str(e),
                   waited=round(time.time() - t0, 1))
        wj(out_dir / 'receipt.json', receipt)
        print('level2_build_exe: refused before the snapshot: %s' % e, flush=True)
        sys.exit(3)
    row.update(taken=True, waited=round(time.time() - t0, 1), lock=lock.path)
    if lock.cleared:
        row['stale_cleared'] = {k: v for k, v in lock.cleared.items() if k != 'token'}
    return lock


def crt_record(steps, py, root, env, logs, lb, tag):
    """tools5 (endE PROPOSALS 2): the startup-table record of the staged level2_crttable.py (reports only, never fails)."""
    tool = root / 'work' / 'tools' / CRT_TOOL.name
    if not tool.is_file():
        return dict(error='level2_crttable.py not staged (not installed in W/tools and no --stage-from copy)')
    out = lb / 'crt' / 'crt.json'
    try:
        run(steps, 'crt', py + [tool.name, str(lb), '--functions', str(META / 'level2_functions.json'), '--out', str(out)],
            root / 'work' / 'tools', env, logs / 'crt.log', 900)
        rec = rj(out)
    except (SystemExit, subprocess.TimeoutExpired, OSError, ValueError) as ex:
        return dict(error=str(ex)[:2000])
    keep = ('roots', 'game_roots', 'library_roots', 'game_entries', 'game_by_section', 'library_by_section', 'game_xcu', 'retail',
            'retail_present', 'retail_missing', 'claimed_not_in_retail', 'extra', 'summary')
    row = {k: rec.get(k) for k in keep}
    row.update(file='build/%s/crt/crt.json' % tag, retail_missing_rows=rec.get('retail_missing_rows', [])[:50],
               claimed_not_in_retail_rows=rec.get('claimed_not_in_retail_rows', [])[:50],
               unclaimed_game_entries=rec.get('unclaimed_game_entries', [])[:200])
    return row


def run(steps, name, cmd, cwd, env, log, timeout):
    t0 = time.time()
    with open(log, 'wb') as fh:
        p = subprocess.run(cmd, cwd=str(cwd), env=env, stdout=fh, stderr=subprocess.STDOUT, timeout=timeout)
    steps.append(dict(step=name, returncode=p.returncode, seconds=round(time.time() - t0, 1), log=str(log)))
    print('%-10s rc=%d %6.1fs' % (name, p.returncode, time.time() - t0), flush=True)
    if p.returncode:
        tail = Path(log).read_text(encoding='latin1', errors='replace')[-2000:]
        raise SystemExit('%s failed (rc %d); log %s\n%s' % (name, p.returncode, log, tail))
    return Path(log).read_text(encoding='latin1', errors='replace')


UNCLAIMED_RANK = ('library_or_import', 'claim', 'near_equal', 'retail_named_unclaimed', 'no_retail_address', 'no_retail_address_static',
                  'static_name_of_other_claim')


def unclaimed_code(b):
    """Every linked .text address by proof status: claim / near_equal / retail_named_unclaimed (a 1.001 address, no claim) /
    no_retail_address(_static) (link-step helpers, 1.006 extras, template instances) / static_name_of_other_claim; library and import
    code apart.  Sizes = distance to the next linked address (approximation).
    tools3 (2026-12-01, reach1 classification = level2_reach.classify_text, map only):
      * map rows that share one address (weak aliases ??_E -> ??_G, aliases.obj names, OLDNAMES) are ONE body; it takes the best
        class of its names (claim > near_equal > retail_named_unclaimed > no_retail_address).  The old rule gave the size to the
        LAST name at an address, which counted 427 alias names of claimed bodies as unproven (reach1).
      * a static body counts as a claim only in the claim's own object; a module-local `_$E` initialiser or pickfix copy whose NAME
        is claimed in another object is static_name_of_other_claim (unproven; the old rule counted it as a claim).
    `legacy_counts` / `legacy_bytes` keep the old per-name classification for comparison."""
    import re
    plan = rj(b / 'plan.json')
    claims = {c.get('link_symbol') or c['symbol'] for c in plan['claims']} | {c['symbol'] for c in plan['claims']}
    claim_obj = {(n, (c.get('object') or '').lower()) for c in plan['claims'] for n in (c.get('link_symbol') or c['symbol'], c['symbol'])}
    extra = {e['symbol'] for e in plan.get('extra', [])}
    syms = rj(META / 'level2_symbols.json')
    lib = set()
    for f in rj(META / 'level2_library.json')['functions']:
        lib.update(f.get('symbols', []))
    pub = re.compile(r'^\s*([\da-f]{4}):([\da-f]{8})\s+(\S+)\s+([\da-f]{8})\s+(.*?)\s*$', re.I)
    rows, static = [], False
    for line in (b / 'game.map').read_text(encoding='latin1').splitlines():
        static = static or 'Static symbols' in line
        m = pub.match(line)
        if m and int(m[1], 16) == 1 and int(m[4], 16) >= BASE:
            rows.append(dict(off=int(m[2], 16), name=m[3], obj=re.sub(r'^(?:(?:f|i)\s+)+', '', m[5], flags=re.I), static=static))

    def one(r, legacy=False):
        p = r['obj']
        if ':' in p or p.lower().startswith(('binkw32', 'aliases')):
            return 'library_or_import'
        if not legacy and r['static'] and r['name'] in claims and (r['name'], p.lower()) not in claim_obj:
            return 'static_name_of_other_claim'
        if r['name'] in claims:
            return 'claim'
        if r['name'] in extra:
            return 'near_equal'
        if r['name'] in syms or r['name'] in lib:
            return 'retail_named_unclaimed'
        return 'no_retail_address' + ('_static' if r['static'] else '')
    rows.sort(key=lambda r: r['off'])
    groups = collections.OrderedDict()
    for r in rows:
        groups.setdefault(r['off'], []).append(r)
    offs = list(groups)
    cnt, byt, samples = collections.Counter(), collections.Counter(), collections.defaultdict(list)
    lcnt, lbyt = collections.Counter(), collections.Counter()
    for i, off in enumerate(offs):
        size = (offs[i + 1] - off) if i + 1 < len(offs) else 0
        if not size:
            continue
        g = groups[off]
        ks = [one(r) for r in g]
        best = min(range(len(g)), key=lambda j: UNCLAIMED_RANK.index(ks[j]))
        k, r = ks[best], g[best]
        cnt[k] += 1
        byt[k] += size
        lk = one(g[-1], legacy=True)   # the old rule: the last name at the address, names only
        lcnt[lk] += 1
        lbyt[lk] += size
        if k not in ('claim', 'library_or_import'):
            samples[k].append(dict(name=r['name'], obj=r['obj'], size=size, va=hex(BASE + 0x1000 + off),
                                   aliases=[x['name'] for j, x in enumerate(g) if j != best]))
    return dict(counts=dict(cnt), bytes=dict(byt), legacy_counts=dict(lcnt), legacy_bytes=dict(lbyt), rows=samples)


def tree_tus(root):
    """The TUs of a source tree, exactly as manifest.py tree_tus() lists them (same folders and extensions)."""
    out = []
    for d, ext in [('src/m85/src', ('.cpp', '.c')), ('src/ra2', ('.cpp', '.c')), ('src/ra2/unnamed', ('.cpp', '.c')),
                   ('src/ra2/templates', ('.cpp', '.c')), ('src/m85/src/asm', ('.asm',))]:
        p = Path(root) / d
        if p.is_dir():
            out += [d + '/' + f for f in sorted(os.listdir(p)) if f.lower().endswith(ext) and (p / f).is_file()]
    return out


def build(a):
    global META
    META = Path(a.meta).resolve()          # tools4: --meta (default P/metadata); every META reader below uses it
    root = Path(a.root).resolve()
    if ' ' in str(root):
        raise SystemExit('--root must not contain spaces (finallink writes link.rsp lines unquoted)')
    meta_rows = meta_files(META)
    org_bytes = game_bytes()
    org = PE(org_bytes)
    root.mkdir(parents=True, exist_ok=True)
    (root / 'build').mkdir(exist_ok=True)
    out_dir = root / 'out'
    out_dir.mkdir(exist_ok=True)
    report = Path(a.report).resolve() if a.report else newest_full_report()
    if not report.is_file():
        raise SystemExit('--report %s does not exist' % report)
    scratch, rep_dir, obj_dir = check_source(report, a.check_objects)
    tree = Path(a.tree).resolve()
    ref_root = Path(a.ref_root).resolve() if a.ref_root else (tree if scratch else None)
    tag = a.tag or 'exe'
    receipt = dict(schema='level2_build_exe_v1', utc=datetime.datetime.utcnow().strftime('%Y-%m-%dT%H:%M:%SZ'), root=str(root),
                   tree=str(tree), report=report.name, game_exe_sha256=GAME_SHA,
                   options=dict(repack=a.repack, dbg_misc=a.dbg_misc, timestamp=a.timestamp, checksum=a.checksum, keep=not a.no_keep),
                   staged=stage(root, a.stage_from), steps=[])
    receipt['meta'] = dict(dir=str(META), files=meta_rows)
    receipt['check'] = dict(scratch=scratch, report=str(report), report_sha256=sha(report.read_bytes()), objects=str(obj_dir) if obj_dir else None,
                            ref_root=str(ref_root) if ref_root else 'manifest default (P)')
    steps = receipt['steps']
    env = dict(os.environ, FL_META=str(META))
    fl = [str(root / 'tool' / 'finallink.py')]
    if scratch:                             # tools4: finallink with the scratch check's report / objects folders
        wrap = root / 'tool' / 'fl_scratch.py'
        wrap.write_text(FL_SCRATCH, encoding='utf-8')
        receipt['staged'].append(dict(path=str(wrap.relative_to(root)), sha256=sha(wrap.read_bytes()), generated='tools4 scratch wrapper'))
        env.update(FL_REPORTS=str(rep_dir), FL_CHECKOBJ=str(obj_dir))
        fl = [str(wrap)]
    py = [sys.executable, '-I']
    logs = root / 'build' / 'logs'
    logs.mkdir(exist_ok=True)
    # 1. objects of the full check (sha256-verified) and the tree manifest (stale / changed TUs compiled into build/tree_cc)
    ojs = root / 'build' / 'objects.json'
    snap_report = rj(ojs).get('report') if ojs.is_file() else None
    if a.skip_snapshot and snap_report and snap_report != report.name:
        receipt['snapshot_note'] = 'tools4: --skip-snapshot ignored, build/objects.json was made from %s' % snap_report
    if not a.skip_snapshot or snap_report != report.name:
        # tools5: no level2_check may write the objects folder while the snapshot verifies and copies it
        lock = take_check_lock(Path(obj_dir) if obj_dir else CHECK_OBJECTS, a.lock_wait, a.clear_stale_lock, receipt, out_dir)
        try:
            run(steps, 'snapshot', py + fl + ['snapshot', '--report', str(report)], root / 'tool', env, logs / 'snapshot.log', 1800)
        finally:
            receipt['check_lock']['released'] = lock.release()
    else:
        receipt['check_lock'] = dict(taken=False, reason='--skip-snapshot: build/objects.json of the same report reused')
    snap = rj(ojs)
    receipt['snapshot'] = dict(report=snap['report'], units=len(snap['units']), with_object=sum(1 for u in snap['units'] if u['object']),
                               problems=len(snap.get('problems', [])), problem_sample=snap.get('problems', [])[:10])
    if snap['units'] and not receipt['snapshot']['with_object']:
        raise SystemExit('snapshot: no unit has a verified object (check objects folder %s?)' % (obj_dir or 'W/build/level2'))
    # tools4: the manifest cannot rebuild an asm TU (only the check's split objects are linkable); a missing / overwritten asm
    # object ends in dozens of LNK2001 after minutes of compiling, so stop here (t1: a concurrent full check was rewriting
    # W/build/level2 -> 'object sha256 differs ... (overwritten later)' for every asm TU, LINK LNK2001 x50)
    asm_bad = [p for p in snap.get('problems', []) if p['tu'].lower().endswith('.asm') and p['tu'] not in LINK_STEP_TUS]
    if asm_bad:
        wj(out_dir / 'receipt.json', receipt)
        raise SystemExit('snapshot: %d asm TU(s) without a verified check object (%s): the check objects were overwritten after the '
                         'report (a check running?) or are missing; rerun with the newest full report when no check is writing them'
                         % (len(asm_bad), asm_bad[0]))
    # tools4: the link-step TU leaves the manifest; the manifest cache is guarded before and after
    wt = root / 'work' / 'tools'
    excl_path = wt / 'link_exclude_build.json'
    added = write_exclude(wt / 'link_exclude.json', excl_path)
    excluded = set(rj(excl_path))
    receipt['exclude'] = dict(file=str(excl_path.relative_to(root)), sha256=sha(excl_path.read_bytes()), added=added)
    cc = root / 'build' / 'tree_cc'
    receipt['manifest_cache_guard'] = guard_cache(cc, tree_tus(tree), excluded)
    mcmd = py + ['manifest.py', str(tree), '--report', str(report), '--exclude', str(excl_path), '--out', 'objects_%s.json' % tag]
    if ref_root:
        mcmd += ['--ref-root', str(ref_root)]
    if a.audit_cache:
        mcmd += ['--audit-cache', str(Path(a.audit_cache).resolve())]
    run(steps, 'manifest', mcmd, wt, env, logs / 'manifest.log', 7200)
    receipt['manifest_summary'] = rj(root / 'build' / ('objects_%s_summary.json' % tag))
    bad = guard_manifest(rj(root / 'build' / ('objects_%s.json' % tag))['units'], excluded, cc)
    receipt['manifest_cache_guard']['after_manifest'] = bad
    if bad:
        wj(out_dir / 'receipt.json', receipt)
        raise SystemExit('manifest guard: %s (cache entries dropped; rerun)' % json.dumps(bad[:5]))
    # 2. resources: .res from the user's own GAME.EXE, at build time, below <root>/build only
    rdir = root / 'build' / 'rsrc'
    rdir.mkdir(exist_ok=True)
    res, res_rows = res_from_pe(org)
    (rdir / 'game.res').write_bytes(res)
    steps.append(dict(step='res', leaves=len(res_rows), bytes=len(res), sha256=sha(res)))
    # 2b. repack link-step data (only with --repack apply): src/m85/src/asm/repack_nocd.asm defines _RepackNoCD_LastDisk, the dword the
    #     repack keeps in the .data page slack (VA 0xB11EE0); it has no claim, so it is not in the check report / tree manifest.
    extra_inputs = [str(rdir / 'game.res')]
    if a.repack == 'apply':
        ldir = root / 'build' / 'linkstep'
        ldir.mkdir(exist_ok=True)
        asm = Path(a.tree).resolve() / 'src' / 'm85' / 'src' / 'asm' / 'repack_nocd.asm'
        obj = ldir / 'repack_nocd.obj'
        if obj.exists():
            obj.unlink()
        run(steps, 'uasm', [str(UASM)] + UASM_FLAGS + ['-Fo' + str(obj), str(asm)], ldir, env, logs / 'uasm.log', 300)
        extra_inputs.append(str(obj))
        steps[-1].update(source=str(asm), source_sha256=sha(asm.read_bytes()), object_sha256=sha(obj.read_bytes()))
    # 3. standard strict link (GUIDE W53) + the .res (LINK runs CVTRES) + link-step objects; finallink writes --lib entries into
    #    link.rsp verbatim, which LINK takes as inputs by their type (.res / .obj)
    lcmd = py + fl + ['link', '--mode', 'strict', '--cellfix', '--pickfix', '--r3fix',
                 '--labels', str(root / 'work' / 'tools' / 'link_labels.json'), '--aliases', str(root / 'work' / 'tools' / 'link_aliases.json'),
                 '--objects', 'objects_%s.json' % tag, '--lib', 'UUID.LIB', '--lib', 'DXGUID.LIB', '--tag', tag, '--keep']
    for x in extra_inputs:
        lcmd += ['--lib', x]
    if a.fold:                              # tools6: twin folds (re-proved by finallink at this link)
        fdst = root / 'work' / 'tools' / 'link_folds.json'
        shutil.copy2(a.fold, fdst)
        receipt['staged'].append(dict(path=str(fdst.relative_to(root)), sha256=sha(fdst.read_bytes()), source=str(Path(a.fold).resolve())))
        lcmd += ['--fold', str(fdst)]
    if a.pickfix_drop:                      # tools6
        lcmd += ['--pickfix-drop']
    lb = root / 'build' / tag
    try:
        build_after_link(a, root, report, tag, receipt, steps, env, py, logs, lcmd, lb, org, out_dir)
    finally:
        for p in list(lb.glob('*.exe')) + (list(out_dir.glob('*.exe')) if a.no_keep else []):
            p.unlink()                      # never leave an unverified or measurement image behind


def build_after_link(a, root, report, tag, receipt, steps, env, py, logs, lcmd, lb, org, out_dir):
    run(steps, 'link', lcmd, root / 'tool', env, logs / 'link.log', 3600)
    lres = rj(lb / 'link_result.json')
    receipt['link'] = lres
    diags = lres.get('diagnostics', {})
    if lres.get('returncode') or not lres.get('image') or diags.get('LNK2001') or diags.get('LNK2005'):
        raise SystemExit('strict link did not resolve: %s' % json.dumps(lres))
    img_path = lb / 'game.exe'
    linked = img_path.read_bytes()
    receipt['linked_sha256'] = sha(linked)
    pe = PE(linked)
    pubs, map_entry = map_publics(lb / 'game.map')
    # 4. link steps (each recorded; game code only through the repack table)
    ls = receipt['link_steps'] = {}
    ls['stamp'] = apply_stamps(pe, pubs)
    ls['repack'] = dict(mode=a.repack, entries=apply_repack(pe, pubs, a.repack))
    ts = {'retail': RETAIL_TS, 'link': pe.get('timedatestamp')}.get(a.timestamp)
    ts = int(a.timestamp, 16) if ts is None else ts
    ls['dbg_misc'] = apply_dbg_misc(pe, org, a.dbg_misc, ts)
    ls['timestamp'] = dict(linked=hex(pe.get('timedatestamp')), final=hex(ts))
    pe.put('timedatestamp', ts)
    cs = {'compute': None, 'retail': RETAIL_CHECKSUM, 'zero': 0}[a.checksum]
    if cs is None:
        pe.put('checksum', 0)
        cs = pe.checksum()
    pe.put('checksum', cs)
    ls['checksum'] = dict(mode=a.checksum, value=hex(cs), note='retail 0x435fbb describes the pre-stamp, pre-repack retail layout (repack1)')
    final = bytes(pe.d)
    img_path.write_bytes(final)            # imgcheck measures the FINAL image (repack applied = shipped GAME.EXE bytes)
    receipt['final_sha256'] = sha(final)
    receipt['final_size'] = len(final)
    # 5. verification: structural comparison + imgcheck (imgcheck deletes build/<tag>/game.exe)
    cmpres = compare(PE(final), org, lb / 'game.map')
    wj(lb / 'pe_compare.json', cmpres)
    receipt['pe_compare'] = 'build/%s/pe_compare.json' % tag
    if not a.no_keep:
        shutil.copy2(img_path, out_dir / 'GAME.EXE')
        receipt['output'] = str(out_dir / 'GAME.EXE')
    run(steps, 'imgcheck', py + ['imgcheck.py', str(lb)], root / 'work' / 'tools', env, logs / 'imgcheck.log', 3600)
    ic = rj(lb / 'imgcheck.json')
    receipt['imgcheck'] = dict(claims=ic['claims'], status=ic['status'], extent_hits=len(ic.get('extent_hits', [])),
                               labels=[dict(label=l['label'], references=l['references'], all_at_label=l['all_at_label']) for l in ic.get('labels', [])],
                               name_check=ic.get('name_check'), name_check_failures=[r for r in ic.get('name_check_rows', [])][:50],
                               pairing_name_differs_data=len(ic.get('pairing_name_differs_data', [])),
                               library_status=ic.get('library_status'), library_bytes=ic.get('library_bytes'))
    # a repack entry with operand_fixups holds the LINKED address of its link-step dword where GAME.EXE holds 0x00B11EE0: imgcheck
    # (no relocation there; patch bytes) reports exactly those differing bytes.  Anything else stays unexplained.
    expected = collections.Counter()
    for e in receipt['link_steps']['repack']['entries']:
        for fx in e.get('operand_fixups', []):
            a_, b_ = struct.pack('<I', int(fx['linked_va'], 16)), struct.pack('<I', int(fx['retail_va'], 16))
            expected[e['symbol']] += sum(1 for x, y in zip(a_, b_) if x != y)
    explained, unexplained = [], []
    for r in ic['non_exact']:
        if r['status'] in ('byte_mismatch', 'reloc_mismatch', 'reloc_name_mismatch', 'reloc_name_unverified'):   # tools3: name statuses
            repack_syms = {e['symbol'] for e in receipt['link_steps']['repack']['entries']}
            if a.repack == 'apply':
                ok = r['status'] == 'byte_mismatch' and expected.get(r['symbol']) == r['bytes_differing']
                why = 'repack operand fixup to the linked _RepackNoCD_LastDisk'
            else:
                ok = r['status'] == 'byte_mismatch' and r['symbol'] in repack_syms
                why = '--repack omit: clean 1.001 bytes where GAME.EXE has the repack patch'
            (explained if ok else unexplained).append(dict(rva=r['rva'], symbol=r['symbol'], status=r['status'], bytes=r['bytes_differing'],
                                                           reason=why if ok else None))
    receipt['imgcheck'].update(mismatch_explained_by_repack_fixups=explained, mismatch_unexplained=unexplained)
    if img_path.exists():
        img_path.unlink()
    if a.no_keep:
        for p in list(lb.glob('*.exe')) + list(out_dir.glob('*.exe')):
            p.unlink()
    unc = unclaimed_code(lb)
    wj(lb / 'unclaimed_code.json', unc)
    receipt['linked_code_by_proof'] = dict(counts=unc['counts'], bytes=unc['bytes'], legacy_counts=unc['legacy_counts'],
                                           legacy_bytes=unc['legacy_bytes'], file='build/%s/unclaimed_code.json' % tag)
    # tools3 (reach1 proposal 2b): reachability of the unproven linked code + the claim -> library name audit (image-free)
    try:
        run(steps, 'reach', py + [REACH_TOOL.name, str(lb), '--out', str(lb / 'reach')] + (['--comdat', a.reach_comdat] if a.reach_comdat != 'all' else []),
            root / 'work' / 'tools', env, logs / 'reach.log', 1800)
        rr = rj(lb / 'reach' / 'reach.json')
    except (SystemExit, subprocess.TimeoutExpired, OSError, ValueError) as ex:   # the image is verified already; record, do not abort
        rr = dict(error=str(ex)[:2000])
    receipt['reach'] = dict(file='build/%s/reach/reach.json' % tag, entry=rr.get('entry'), roots=rr.get('roots'), graph={k: v for k, v in rr.get('graph', {}).items() if k != 'unresolved_sample'},
                            claims=rr.get('claims'), text_by_proof=rr.get('text_by_proof'), counts=rr.get('counts'), library=rr.get('library'),
                            claim_library_refs=rr.get('claim_library_refs'), error=rr.get('error'))
    if a.reach_comdat != 'all':              # tools6
        receipt['reach']['comdat'] = rr.get('comdat')
    if a.fold:                              # tools6: what finallink proved and applied
        fp = rj(lb / 'plan.json').get('fold') or {}
        receipt['fold'] = dict(file=fp.get('file'), table=fp.get('table'), folded=fp.get('folded'),
                               definitions_retired=fp.get('definitions_retired'), refused=fp.get('refused', []),
                               aliases=fp.get('aliases', []))
    if a.expect_exact is not None:          # tools6
        got = receipt['imgcheck']['status'].get('exact', 0)
        receipt['expect_exact'] = dict(expected=a.expect_exact, got=got, ok=got == a.expect_exact)
    receipt['crt'] = crt_record(steps, py, root, env, logs, lb, tag)   # tools5: startup table vs retail (reports only)
    left = [str(p) for p in list(lb.glob('*.exe')) + list(out_dir.glob('*.exe'))]
    receipt['images_left'] = left
    if a.compare_receipt:                   # tools6
        receipt['compare'] = compare_receipts(receipt, rj(a.compare_receipt), a.compare_receipt)
    wj(out_dir / 'receipt.json', receipt)
    summary = dict(report=report.name, link=dict(rc=lres['returncode'], diagnostics=diags), imgcheck=receipt['imgcheck']['status'],
                   mismatch_explained=receipt['imgcheck']['mismatch_explained_by_repack_fixups'],
                   mismatch_unexplained=receipt['imgcheck']['mismatch_unexplained'], linked_code_by_proof=unc['counts'],
                   name_check=receipt['imgcheck']['name_check'], library_status=receipt['imgcheck']['library_status'],
                   reach=receipt['reach']['counts'].get('total') if receipt['reach'].get('counts') else None,
                   claim_library_refs=(receipt['reach'].get('claim_library_refs') or {}).get('counts'),
                   crt=receipt['crt'].get('summary') or receipt['crt'].get('error'),
                   field_differences=cmpres['field_differences'], resources_equal=cmpres['resources']['equal'],
                   rsrc_rebased_identical=cmpres['resources'].get('rebased_section', {}).get('identical'),
                   imports_equal_sets=cmpres['imports']['equal_sets'], entry_equal=cmpres['entry']['equal'], images_left=left)
    for k in ('fold', 'compare', 'expect_exact'):        # tools6: only when the option was given
        if k in receipt:
            summary[k] = {x: y for x, y in receipt[k].items() if x not in ('refused', 'aliases')} if k == 'fold' else receipt[k]
    if 'fold' in receipt:
        summary['fold']['refused'] = len(receipt['fold']['refused'])
    if a.pickfix_drop:
        summary['pickfix_dropped'] = lres.get('pickfix_dropped')
    print(json.dumps(summary, indent=1))
    if a.expect_exact is not None and not receipt['expect_exact']['ok']:
        print('expect-exact: %d exact claims, expected %d (receipt %s)' % (receipt['expect_exact']['got'], a.expect_exact,
                                                                        out_dir / 'receipt.json'), flush=True)
        sys.exit(5)


def _counter_delta(a, b):
    """{key: [this, other, this - other]} for every key of two count dicts whose values differ."""
    a, b = a or {}, b or {}
    out = {}
    for k in sorted(set(a) | set(b)):
        x, y = a.get(k, 0), b.get(k, 0)
        if x != y and isinstance(x, (int, float)) and isinstance(y, (int, float)):
            out[k] = [x, y, x - y]
    return out


def compare_receipts(cur, other, other_path):
    """tools6 (--compare-receipt): deltas of this receipt against another one (scratch link vs canonical link; GUIDE W64: compare
    by counts, never by sha256).  Every delta is [this, other, this - other]; an empty dict means equal."""
    g = lambda r, *ks: functools.reduce(lambda d, k: (d or {}).get(k) if isinstance(d, dict) else None, ks, r)
    crt_keys = ('retail', 'retail_present', 'retail_missing', 'claimed_not_in_retail', 'extra', 'game_entries')
    res = dict(other=str(other_path), other_utc=other.get('utc'), other_report=other.get('report'), this_report=cur.get('report'),
               imgcheck_status=_counter_delta(g(cur, 'imgcheck', 'status'), g(other, 'imgcheck', 'status')),
               imgcheck_claims=_counter_delta({'claims': g(cur, 'imgcheck', 'claims')}, {'claims': g(other, 'imgcheck', 'claims')}),
               mismatch_unexplained=[len(g(cur, 'imgcheck', 'mismatch_unexplained') or []), len(g(other, 'imgcheck', 'mismatch_unexplained') or [])],
               linked_code_by_proof=_counter_delta(g(cur, 'linked_code_by_proof', 'counts'), g(other, 'linked_code_by_proof', 'counts')),
               linked_bytes_by_proof=_counter_delta(g(cur, 'linked_code_by_proof', 'bytes'), g(other, 'linked_code_by_proof', 'bytes')),
               no_retail_address=[g(cur, 'linked_code_by_proof', 'counts', 'no_retail_address'), g(other, 'linked_code_by_proof', 'counts', 'no_retail_address')],
               reach_total=_counter_delta(g(cur, 'reach', 'counts', 'total'), g(other, 'reach', 'counts', 'total')),
               reach_total_bytes=_counter_delta(g(cur, 'reach', 'counts', 'total_bytes'), g(other, 'reach', 'counts', 'total_bytes')),
               crt=_counter_delta({k: g(cur, 'crt', k) for k in crt_keys}, {k: g(other, 'crt', k) for k in crt_keys}),
               crt_summary=[g(cur, 'crt', 'summary'), g(other, 'crt', 'summary')],
               link_diagnostics=_counter_delta(g(cur, 'link', 'diagnostics'), g(other, 'link', 'diagnostics')),
               name_check=_counter_delta(g(cur, 'imgcheck', 'name_check'), g(other, 'imgcheck', 'name_check')),
               library_status=_counter_delta(g(cur, 'imgcheck', 'library_status'), g(other, 'imgcheck', 'library_status')))
    res['crt_summary_equal'] = res['crt_summary'][0] == res['crt_summary'][1]
    res['equal'] = not any(res[k] for k in ('imgcheck_status', 'imgcheck_claims', 'linked_code_by_proof', 'reach_total', 'crt',
                                            'link_diagnostics', 'name_check', 'library_status')) and res['crt_summary_equal'] \
        and res['mismatch_unexplained'][0] == res['mismatch_unexplained'][1]
    return res


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    sub = ap.add_subparsers(dest='cmd', required=True)
    b = sub.add_parser('build')
    b.add_argument('--root', default=str(W / 'build' / 'level2_exe'))
    b.add_argument('--tree', default=str(P))
    b.add_argument('--report')
    b.add_argument('--tag')
    b.add_argument('--repack', choices=('apply', 'omit'), default='apply')
    b.add_argument('--dbg-misc', choices=('copy', 'synth', 'omit'), default='copy')
    b.add_argument('--timestamp', default='retail')
    b.add_argument('--checksum', choices=('compute', 'retail', 'zero'), default='compute')
    b.add_argument('--audit-cache')
    b.add_argument('--no-keep', action='store_true')
    b.add_argument('--skip-snapshot', action='store_true')
    b.add_argument('--stage-from', help='directory with patched copies of the staged tools (testing before installation)')
    b.add_argument('--meta', default=str(P / 'metadata'), help='tools4: metadata folder (default P/metadata)')
    b.add_argument('--check-objects', help='tools4: objects folder of a scratch --report (default <report dir>/obj or <report dir>)')
    b.add_argument('--ref-root', help='tools4: tree the --report compiled (manifest --ref-root; default --tree for a scratch report, else P)')
    b.add_argument('--lock-wait', type=float, default=0, help='tools5: seconds to wait for a live check lock before the snapshot (finite)')
    b.add_argument('--clear-stale-lock', action='store_true', help='tools5: remove a STALE check lock (holder pid gone) and record it')
    b.add_argument('--fold', help='tools6: twin fold table (level2_twinfold.py output); finallink re-proves and applies it')
    b.add_argument('--pickfix-drop', action='store_true', help='tools6: drop pickfix-localised copies that nothing references')
    b.add_argument('--reach-comdat', choices=('all', 'kept'), default='all', help='tools6: level2_reach --comdat (kept = follow the linker pick)')
    b.add_argument('--compare-receipt', help='tools6: receipt.json of another link: deltas in receipt "compare"')
    b.add_argument('--expect-exact', type=int, help='tools6: exit 5 when imgcheck exact != N (after the receipt is written)')
    c = sub.add_parser('compare')
    c.add_argument('image')
    c.add_argument('--map')
    r = sub.add_parser('res')
    r.add_argument('out')
    a = ap.parse_args()
    if a.cmd == 'build':
        build(a)
    elif a.cmd == 'compare':
        print(json.dumps(compare(PE(Path(a.image).read_bytes()), PE(game_bytes()), a.map), indent=1))
    else:
        data, rows = res_from_pe(PE(game_bytes()))
        Path(a.out).write_bytes(data)
        print(json.dumps(dict(leaves=len(rows), bytes=len(data), sha256=sha(data))))


if __name__ == '__main__':
    main()
