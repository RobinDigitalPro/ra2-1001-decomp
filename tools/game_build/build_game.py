"""build_game.py - build the complete GAME.EXE 1.001 from a clone of this repository (level-2 end phase).

Everything the build reads is in the repository, except the licensed toolchain (Visual C++ 6.0, UASM) named in a local config
file.  The user's own GAME.EXE is NOT needed to build.  When one is configured and its sha256 is the 1.001 repack baseline,
the optional verification (--verify) compares the result with it. The default retail layout uses our own resources.
Explicit original resources use the same RC script with local reference content, and require an external output folder.

Usage (from the clone root, Python 3.9+, standard library only; always `python -I`):
  python -I tools/game_build/build_game.py build  [--config FILE] [--out DIR] [--jobs N] [--clean]
                                                  [--layout retail|link] [--fill-from-original]
                                                  [--repack apply|omit] [--res auto|own|original|none]
                                                  [--dbg-misc table|synth|omit]
                                                  [--timestamp retail|link|0xHEX] [--checksum pre-repack|link|compute|retail|zero]
                                                  [--no-fold] [--file-paths relative|absolute] [--verify] [--game-exe PATH]
                                                  [--no-toolchain-check] [--station-smoke]
  python -I tools/game_build/build_game.py verify [--config FILE] [--out DIR] [--game-exe PATH]   (verify an earlier build)
  python -I tools/game_build/build_game.py tables --game-exe PATH --out DIR     (re-derive the committed fact tables)
  python -I tools/game_build/build_game.py toolchain [--config FILE]            (check the toolchain against toolchain.json)

Config (tools/game_build/build_config.json, not committed; copy build_config.example.json).  Environment variables override it:
  vc6        RA2_VC6        folder holding VC98/ and COMMON/ of the user's licensed Visual C++ 6.0 (c2.dll 12.00.8168, RTM)
  uasm       RA2_UASM       uasm64.exe 2.57r (for the game assembly modules, retail residual data and repack link-step data)
  capstone   RA2_CAPSTONE   optional, folder holding the capstone 5.0.6 Python package (verification: three imgcheck rules)
  game_exe   RA2_GAME_EXE   optional, the user's own GAME.EXE (sha256 checked) for verification, explicit donor fill,
                            or original resources with either layout
  resources  RA2_RESOURCES  auto (default) | own | original | none; --res on the command line overrides both

Steps of `build` (output below --out, default <clone>/out; never commit it):
  1. toolchain check: sha256 of the compiler, linker and libraries against tools/game_build/toolchain.json.
  2. compile every translation unit of src/m85/src, src/ra2, src/ra2/unnamed, src/ra2/templates with CL (-O2 -Ob2 -Gr -GR
     -DNDEBUG -Gy; src/m85 adds -DWIN32 -W0 and its include folders), and src/m85/src/asm/*.asm with UASM (then one section
     per PROC, as the level-2 checker splits them).  TUs listed in metadata/link/link_exclude.json are left out (each with its
     reason); src/m85/src/asm/repack_nocd.asm is the repack link-step input (step 4).  Objects are cached per TU under a key of
     the flags, the toolchain and the sha256 of every project file in the TU's include closure.
     --file-paths relative (default) compiles from the staged repository root using relative source and include paths; absolute passes
     the full paths within the compiler view.  __FILE__ never shows either: the sources set #line "C:\\RA2\\<file>".
     VC6 compiles an LF snapshot with fixed paths under a temporary R: drive and a clean environment. R: must be free.
     Compilation in simultaneous builds is serialized while the drive is in use. Object timestamps are still real.
     --station-smoke checks the adjacent MSPDB60.DLL and compiles a fresh i386 object before starting the compiler pool.
     Normal builds can load MSPDB60.DLL from COMMON/MSDEV98/BIN.
  3. resources (--res, or `resources` in the config): the mode is decided before compiling and printed.
       own      our resource script src/res/ra2_1001.rc: the text header is generated from src/res/ra2_1001_text.json
                (res_text.py: our own playful texts, each fitted to its slot length), the icons and the cursor are drawn by
                res_make_art.py, our own version strings; compiled with RC.EXE into <out>/build/rsrc.  Every one of the
                109 leaves must match src/res/manifest.json (type, id, language, size, functional skeleton).
       original the same RC script, with 1,015 original text slots and local icon/cursor content read from the verified
                GAME.EXE. RC rebuilds all 109 leaves, each checked against the reference before LINK.
       auto     own for retail layout. For link layout, original when the configured image has the pinned hash, else own.
       none     no .rsrc section (diagnostic).
     Nothing derived from GAME.EXE is written outside --out.
  4. Strict VC6 LINK uses module_ranks.json and each module's first claimed RVA to order objects on the command line.
     Retail layout prepares private and duplicate order keys, assembly placement and CRT subsections for /ORDER.
     Link layout omits /ORDER. Both use /OPT:NOREF and /OPT:NOICF. Inputs include the CRT, import libraries,
     generated binkw32.lib, CELL_NONE / COORD_NONE owner fix, pick-any COMDAT fix, link labels, aliases and twin folds.
     --no-fold disables the folds and the removal of dead pick-any copies. The RTTI R3 patch is disabled.
  5. Retail layout places object code and data using the native link and committed coordinate evidence, then applies
     the selected post-link writes. --fill-from-original explicitly fills the separately inventoried original ranges.
     Link layout starts from the unchanged native LINK output. Source build stamps must already match their declarations.
     The default post-link writes cover the repack table, PE TimeDateStamp and 272-byte IMAGE_DEBUG_MISC record.
     The debug record uses the file-name facts in metadata/link/pe_facts.json, including the SUN.exe remnant at offset 21.
     VC6 REBASE splits FPO and CodeView into a separate symbol file. By default, the PE checksum covers this build's selected
     resources and final layout, with LINK's two build-stamp placeholders and before the repack table. The other checksum modes
     are explicit diagnostics. --checksum link preserves the native split image's checksum, and compute uses the final bytes.
  6. out/GAME.EXE, out/game.map, out/receipt.json (every input hash, step, timing and link-step row).
`--verify` (or `verify` later): GAME.EXE identity, the committed fact tables re-derived from it and compared, PE structural
comparison (out/pe_compare.json), the resources (original: every leaf and the rebased .rsrc section identical; own: every
leaf with the same type / id / language / size and skeleton, every byte outside the text and pixel payloads identical, every
payload different and no text equal to an original text) and imgcheck of every claim in the final image (out/imgcheck.json);
the receipt gets 'verify'.  The built image is never run by this tool.

Exit codes: 0 pass, 2 build or verification failure, 3 configuration / toolchain problem.
Vendored code (vendor/, list in vendor/VENDORED.json): finallink.py, twinfold.py, rtti_check.py, exelink_v2/ (adapted from
gibbo101/ra2-decomp tools/exelink @308c005, MIT, see vendor/finallink/exelink_v2/LICENSE), imgcheck.py, level2_build_exe.py,
coffmatch.py.  This script sets their path constants, supplies finallink's optional ordering hook and replaces their GAME.EXE reads with the
committed tables.  Our resource tools sit next to this script: res_lib.py (parsers, skeleton), res_text.py (text header),
res_make_art.py (icons, cursor), res_verify.py (manual check of a .res).
"""
import argparse
import collections
import concurrent.futures
import ctypes
import datetime
import hashlib
import json
import os
import platform
import re
import runpy
import shutil
import struct
import subprocess
import sys
import time
import threading
import tempfile
from pathlib import Path
from types import SimpleNamespace

sys.dont_write_bytecode = True
HERE = Path(__file__).resolve().parent
REPO = HERE.parents[1]
VENDOR = HERE / 'vendor'
LINKMETA = REPO / 'metadata' / 'link'
META = REPO / 'metadata'
RESDIR = REPO / 'src' / 'res'
RES_MODES = ('auto', 'own', 'original', 'none')
GAME_SHA = '7fe00ee313b38b22e68d6c05aede041018206e29b71f5db9cc1afacc61588c6e'   # docs/BINARY_ANALYSIS.md (repack 1.001)
FLAGS = ['-nologo', '-c', '-O2', '-Ob2', '-Gr', '-GR', '-DNDEBUG', '-Gy']
UASM_FLAGS = ['-q', '-coff', '-Zg', '-X']
DIRS = [('src/m85/src', ('.cpp', '.c')), ('src/ra2', ('.cpp', '.c')), ('src/ra2/unnamed', ('.cpp', '.c')),
        ('src/ra2/templates', ('.cpp', '.c')), ('src/m85/src/asm', ('.asm',))]
LINK_STEP_TU = 'src/m85/src/asm/repack_nocd.asm'
INCLUDE_RE = re.compile(r'^\s*#\s*include\s*[<"]([^">]+)[">]', re.M)

sys.path.insert(0, str(VENDOR / 'finallink'))
sys.path.insert(0, str(VENDOR))
sys.path.insert(0, str(HERE))
import compiler_view as CV
import res_lib as RL             # noqa: E402  (our resource tools, next to this script)
import res_make_art              # noqa: E402
import res_original              # noqa: E402
import res_text                  # noqa: E402
import finallink as F            # noqa: E402
import rtti_check as R3          # noqa: E402
import level2_build_exe as B     # noqa: E402
import coffmatch                 # noqa: E402,F401  (imgcheck imports it by name; this copy wins)
import retail_order
from asm_procs import split_asm_procs   # noqa: E402

_ORIG = dict(import_hints=F.import_hints, text_of=F.text_of, original=F.original, r3check=R3.check)
GAME_DATA = None                  # set only by the verification


def sha(b):
    return hashlib.sha256(b).hexdigest()


def rj(p):
    return json.loads(Path(p).read_text(encoding='utf-8-sig'))


def wj(p, v):
    Path(p).write_text(json.dumps(v, indent=1) + '\n', encoding='utf-8')


def utc():
    return datetime.datetime.utcnow().strftime('%Y-%m-%dT%H:%M:%SZ')


def log(*a):
    print(*a, flush=True)


# ------------------------------------------------------------------------------------------------------------- configuration
def load_config(a):
    cfg = {}
    path = Path(a.config) if getattr(a, 'config', None) else HERE / 'build_config.json'
    if path.is_file():
        cfg = rj(path)
    for k, env in (('vc6', 'RA2_VC6'), ('uasm', 'RA2_UASM'), ('capstone', 'RA2_CAPSTONE'), ('game_exe', 'RA2_GAME_EXE'),
                   ('resources', 'RA2_RESOURCES')):
        if os.environ.get(env):
            cfg[k] = os.environ[env]
    if getattr(a, 'game_exe', None):
        cfg['game_exe'] = a.game_exe
    cfg['_file'] = str(path) if path.is_file() else None
    return cfg


def need(cfg, key):
    v = cfg.get(key)
    if not v or not Path(v).exists():
        log('config: %s is not set or does not exist (%r); see tools/game_build/build_config.example.json' % (key, v))
        sys.exit(3)
    return Path(v)


def toolchain_check(cfg, strict=True):
    """sha256 of every required toolchain file against toolchain.json; advisory digests (headers) reported only."""
    tc = rj(HERE / 'toolchain.json')
    vc6 = need(cfg, 'vc6')
    rows, bad = [], []
    for f in tc['vc6_required']:
        p = vc6 / f['path']
        got = sha(p.read_bytes()) if p.is_file() else None
        ok = got == f['sha256']
        rows.append(dict(path=f['path'], ok=ok, sha256=got))
        if not ok:
            bad.append(f['path'])
    adv = []
    for d in tc.get('vc6_advisory_digests', []):
        got = tree_digest(vc6 / d['path'])
        adv.append(dict(path=d['path'], ok=got == d['digest'], digest=got))
    up = cfg.get('uasm')
    uasm = dict(path=up, ok=bool(up) and Path(up).is_file() and sha(Path(up).read_bytes()) == tc['uasm']['sha256'])
    if not uasm['ok']:
        bad.append('uasm')
    res = dict(required_ok=not bad, failed=bad, required=rows, advisory=adv, uasm=uasm)
    if bad and strict:
        log('toolchain check failed: %s (toolchain.json; --no-toolchain-check to build anyway, recorded in the receipt)' % bad)
        sys.exit(3)
    return res


def tree_digest(root):
    """sha256 over (relative path lower-case, sha256) of every file below root."""
    h = hashlib.sha256()
    root = Path(root)
    if not root.is_dir():
        return None
    rows = []
    for d, ds, fs in os.walk(root):
        for f in fs:
            p = Path(d) / f
            rows.append((p.relative_to(root).as_posix().lower(), sha(p.read_bytes())))
    for r in sorted(rows):
        h.update(('%s %s\n' % r).encode())
    return h.hexdigest()


def vc_env(vc6, tmp):
    env = dict(os.environ)
    env.pop('CL', None)
    env.pop('LINK', None)
    env['PATH'] = os.pathsep.join([str(vc6 / 'VC98' / 'BIN'), str(vc6 / 'COMMON' / 'MSDEV98' / 'BIN'), env.get('PATH', '')])
    env['INCLUDE'] = str(vc6 / 'VC98' / 'INCLUDE') + os.pathsep + str(vc6 / 'VC98' / 'ATL' / 'INCLUDE')
    env['LIB'] = str(vc6 / 'VC98' / 'LIB')
    Path(tmp).mkdir(parents=True, exist_ok=True)
    env.update(TMP=str(tmp), TEMP=str(tmp))
    return env


# ------------------------------------------------------------------------------------------------------------- sources
def tree_tus():
    out = []
    for d, ext in DIRS:
        p = REPO / d
        if p.is_dir():
            out += [d + '/' + f for f in sorted(os.listdir(p)) if f.lower().endswith(ext) and (p / f).is_file()]
    return out


def inc_dirs(tu):
    if tu.endswith('.asm'):
        return [os.path.dirname(tu)]
    if tu.startswith('src/m85/'):
        return ['src/m85/src', 'src/m85/include']
    return ['src/ra2']


class Closure:
    """Project files of a TU's #include closure (over-approximation: every #include line, conditional or not)."""

    def __init__(self):
        self.memo, self.exists, self.hashes = {}, {}, {}

    def is_file(self, rel):
        if rel not in self.exists:
            self.exists[rel] = (REPO / rel).is_file()
        return self.exists[rel]

    def sha(self, rel):
        if rel not in self.hashes:
            self.hashes[rel] = sha((REPO / rel).read_bytes())
        return self.hashes[rel]

    def includes(self, path):
        if path not in self.memo:
            try:
                text = (REPO / path).read_text(encoding='latin1')
            except OSError:
                text = ''
            self.memo[path] = INCLUDE_RE.findall(text)
        return self.memo[path]

    def files(self, tu):
        dirs = inc_dirs(tu)
        seen, todo = set(), [tu]
        while todo:
            p = todo.pop()
            if p in seen:
                continue
            seen.add(p)
            for name in self.includes(p):
                name = name.replace('\\', '/')
                for base in [os.path.dirname(p)] + dirs:
                    q = os.path.normpath(os.path.join(base, name)).replace('\\', '/')
                    if self.is_file(q):
                        todo.append(q)
                        break
        return sorted(seen)


def obj_name(tu):
    return F.obj_name(tu)


def compile_one(tu, objdir, vc6, uasm, env, file_paths, source_root=REPO, stop=None):
    """(object path, returncode, output tail).  C++/C with CL; asm with UASM + the checker's PROC split."""
    if stop is not None and stop.is_set():
        raise SystemExit('compile cancelled after Windows loader error')
    obj = objdir / obj_name(tu)
    src = tu.replace('/', '\\') if file_paths == 'relative' else str(source_root / tu)
    incs = [(d.replace('/', '\\') if file_paths == 'relative' else str(source_root / d)) for d in inc_dirs(tu)]
    for x in (obj, obj.with_suffix('.uasm.obj')):
        if x.exists():
            x.unlink()
    if tu.endswith('.asm'):
        raw = obj.with_suffix('.uasm.obj')
        cmd = [str(uasm)] + UASM_FLAGS + ['-I' + incs[0], '-Fo' + str(raw), src]
        r = subprocess.run(cmd, cwd=str(source_root), env=env, capture_output=True, text=True, timeout=600)
        if r.returncode or not raw.is_file():
            return obj, r.returncode or 1, (r.stdout + r.stderr)[-1500:]
        data = raw.read_bytes()
        obj.write_bytes(F.asm_first_fragment_alignment(data, split_asm_procs(data, tu)))
        return obj, 0, ''
    if tu.startswith('src/m85/'):
        opts = ['-DWIN32', '-W0'] + ['-I' + d for d in incs]
    else:
        opts = ['-I' + d for d in incs]
    cmd = [str(vc6 / 'VC98' / 'BIN' / 'CL.EXE')] + FLAGS + opts + ['-Fo' + str(obj), src]
    try:
        r = subprocess.run(cmd, cwd=str(source_root), env=env, capture_output=True, text=True, timeout=900)
    except OSError as exc:
        if stop is not None:
            stop.set()
        log('Could not start %s: %s' % (cmd[0], exc))
        raise SystemExit(str(exc)) from exc
    if r.returncode & 0xffffffff in (0xc0000135, 0xc0000139, 0xc000007b, 0xc0000142):
        if stop is not None:
            stop.set()
        message = 'Windows loader error for %s: %#x' % (cmd[0], r.returncode & 0xffffffff)
        log(message)
        raise SystemExit(message)
    return obj, r.returncode, (r.stdout + r.stderr)[-1500:]


def compile_all(a, cfg, tc_rows, build, receipt):
    vc6, uasm = need(cfg, 'vc6'), need(cfg, 'uasm')
    objdir = build / 'obj'
    objdir.mkdir(parents=True, exist_ok=True)
    exclude = rj(LINKMETA / 'link_exclude.json')
    tus = tree_tus()
    todo = [t for t in tus if t not in exclude and t != LINK_STEP_TU]
    # These retained data definitions have retail placement records. Their
    # objects are excluded from the native fallback LINK response file.
    layout_tus = []
    if a.layout == 'retail':
        layout_tus = sorted(p.relative_to(REPO).as_posix()
                            for p in (REPO / 'src/m85/src/retail_data').iterdir()
                            if p.is_file() and p.suffix in ('.cpp', '.asm'))
        todo.extend(layout_tus)
    clo = Closure()
    cpath = objdir / 'cache.json'
    cache = {} if a.clean or not cpath.is_file() else rj(cpath)
    tool_key = sha(json.dumps([r['sha256'] for r in tc_rows['required']] + [tc_rows['uasm'].get('ok')]).encode())
    units, jobs, keys = [], [], {}
    for tu in todo:
        files = clo.files(tu)
        k = hashlib.sha256()
        k.update(json.dumps([CV.PROFILE, FLAGS, UASM_FLAGS, inc_dirs(tu), a.file_paths, tool_key, tu]).encode())
        for f in files:
            k.update(('%s %s\n' % (f, clo.sha(f))).encode())
        key = k.hexdigest()
        keys[tu] = (key, len(files))
        e = cache.get(tu)
        o = objdir / obj_name(tu)
        if e and e.get('key') == key and o.is_file() and sha(o.read_bytes()) == e.get('object_sha256'):
            if tu.endswith('.asm') and a.layout == 'retail':
                raw = o.with_suffix('.uasm.obj')
                if raw.is_file() and sha(raw.read_bytes()) == e.get('raw_asm_sha256'):
                    continue
            else:
                continue
        jobs.append(tu)
    t0 = time.time()
    failed = []
    log('compile: %d TUs, %d cached, %d to build, jobs %d' % (len(todo), len(todo) - len(jobs), len(jobs), a.jobs))
    if jobs or a.station_smoke:
        with CV.compiler_view(REPO, build, vc6, uasm) as (root, stage):
            env = CV.compiler_environment(root / 'vc6', root / 'temp')
            if a.station_smoke:
                station_smoke(root / 'vc6', root / 'temp', env, vc6)
            stop = threading.Event()
            with concurrent.futures.ThreadPoolExecutor(max_workers=max(1, a.jobs)) as ex:
                futs = {ex.submit(compile_one, tu, root / 'obj', root / 'vc6', root / 'uasm.exe', env,
                                      a.file_paths, root / 'repo', stop): tu for tu in jobs}
                done = 0
                for fu in concurrent.futures.as_completed(futs):
                    tu = futs[fu]
                    obj, rc, out = fu.result()
                    done += 1
                    if rc:
                        failed.append(dict(tu=tu, returncode=rc, output=out))
                        cache.pop(tu, None)
                        log('  FAILED %s' % tu)
                    else:
                        # Publish only completed outputs from this private compile, byte-for-byte.
                        obj = (stage / 'obj' / obj.name).replace(objdir / obj.name)
                        raw = stage / 'obj' / obj.with_suffix('.uasm.obj').name
                        cache[tu] = dict(key=keys[tu][0], object=obj.name, object_sha256=sha(obj.read_bytes()))
                        if raw.is_file():
                            raw = raw.replace(objdir / raw.name)
                            cache[tu]['raw_asm_sha256'] = sha(raw.read_bytes())
                    if done % 50 == 0:
                        log('  %d / %d  %.0fs' % (done, len(jobs), time.time() - t0))
                        wj(cpath, cache)
    wj(cpath, cache)
    for tu in todo:
        if tu in cache:
            units.append(dict(tu=tu, object='obj/' + cache[tu]['object'], returncode=0, diagnostic='', origin='compile',
                              object_sha256=cache[tu]['object_sha256'], closure_files=keys[tu][1]))
    receipt['compile'] = dict(tus_in_tree=len(tus), excluded=sorted(exclude), link_step=LINK_STEP_TU, units=len(units),
                              compiled=len(jobs), cached=len(todo) - len(jobs), failed=failed, seconds=round(time.time() - t0, 1),
                              jobs=a.jobs, file_paths=a.file_paths, flags=FLAGS, uasm_flags=UASM_FLAGS,
                              compiler_view=CV.PROFILE, compiler_root=str(CV.ROOT), environment='allowlist')
    if failed:
        raise SystemExit('compile: %d TU(s) failed, first %s' % (len(failed), failed[0]['tu']))
    wj(build / 'objects_game.json', dict(schema='level2_compile_v1', report='none (clone build)', convention='clone build: every tree TU',
                                         units=[r for r in units if r['tu'] not in layout_tus],
                                         layout_units=[r for r in units if r['tu'] in layout_tus], problems=[]))
    receipt['objects_manifest_sha256'] = sha((build / 'objects_game.json').read_bytes())
    return vc_env(vc6, build / 'temp')


# ------------------------------------------------------------------------------------------------------------- tables
def fact_tables():
    return dict(pe=rj(LINKMETA / 'pe_facts.json'), rtti=rj(LINKMETA / 'rtti_chd_retail.json'),
                bink=rj(LINKMETA / 'binkw32_import_hints.json'))


def derive_tables(game):
    """The committed fact tables, re-derived from a GAME.EXE (bytes).  Returns {file name: value}."""
    global GAME_DATA
    org = B.PE(game)
    ent = [r for r in org.debug_entries() if r['type'] == 4]
    rec = bytes(org.d[ent[0]['raw']:ent[0]['raw'] + ent[0]['size']])
    dtype, length, uni = struct.unpack_from('<IIB', rec)
    name = rec[12:].split(b'\0')[0]
    tail = [dict(offset=i, value=b) for i, b in enumerate(rec) if i >= 12 + len(name) and b]
    runs, cur = [], None
    for t in tail:
        if cur and t['offset'] == cur['offset'] + len(cur['bytes']):
            cur['bytes'].append(t['value'])
        else:
            cur = dict(offset=t['offset'], bytes=[t['value']])
            runs.append(cur)
    pe = dict(schema='level2_pe_facts_v1',
              source='derived from GAME.EXE 1.001 repack (sha256 %s): numbers and names only' % GAME_SHA,
              timedatestamp=hex(org.get('timedatestamp')),
              checksum_retail=hex(org.get('checksum')),
              checksum_note="Westwood computed /RELEASE before stamping and repacking. By default the build checksums its own "
                            "image at that stage (--checksum pre-repack).",
              debug_misc=dict(directory_type=4, record_size=length, misc_data_type=dtype, unicode=uni, name=name.decode('latin1'),
                              residual_after_name=[dict(offset=r['offset'], ascii=bytes(r['bytes']).decode('latin1')) for r in runs],
                              note='IMAGE_DEBUG_MISC record (split symbols, tsun.dbg) appended as overlay; residual_after_name are '
                                   'the non-zero bytes the original linker left after the name (a file-name remnant)'),
              characteristics_debug_stripped=bool(org.get('characteristics') & 0x200))
    rt = R3.retail_chds(R3.PE(game))
    rtti = dict(schema='level2_rtti_chd_v1', source=pe['source'],
                note='every retail RTTI class hierarchy descriptor (??_R3): type name -> attributes, base count, base type names '
                     '(VA informational).  finallink --r3fix writes the attribute dword of a linked ??_R3 that differs.',
                types={k: dict(va=hex(v['va']), attributes=hex(v['attributes']), bases=v['bases'], names=v['names'])
                       for k, v in sorted(rt.items())})
    saved = F.original
    F.original = lambda: game                    # finallink.import_hints reads the retail import name table
    try:
        hints = _ORIG['import_hints']('binkw32.dll')
    finally:
        F.original = saved
    bink = dict(schema='level2_import_hints_v1', source=pe['source'], dll='binkw32.dll',
                note='hint of every binkw32.dll import in the retail import name table; the build writes them into its '
                     'generated binkw32.lib (binkw32 ships no import library for VC6)', hints=dict(sorted(hints.items())))
    return {'pe_facts.json': pe, 'rtti_chd_retail.json': rtti, 'binkw32_import_hints.json': bink}


def tables_cmd(a):
    game = read_game(Path(a.game_exe))
    out = Path(a.out)
    out.mkdir(parents=True, exist_ok=True)
    for n, v in derive_tables(game).items():
        wj(out / n, v)
        log('wrote', out / n)


def tables_check(game):
    got = derive_tables(game)
    res = {}
    for n, v in got.items():
        com = rj(LINKMETA / n)
        keys = [k for k in v if k not in ('source', 'note', 'checksum_note')]
        diff = [k for k in keys if v[k] != com.get(k)]
        res[n] = dict(equal=not diff, differing_keys=diff)
    return res


def read_game(path):
    if not path or not Path(path).is_file():
        raise SystemExit('GAME.EXE not found: %s' % path)
    d = Path(path).read_bytes()
    if sha(d) != GAME_SHA:
        raise SystemExit('GAME.EXE sha256 differs from the 1.001 repack baseline: refusing to verify against it')
    return d


# ------------------------------------------------------------------------------------------------------------- vendored modules
def configure_vendor(build, vc6, tables):
    """Point the vendored modules at this clone and replace their GAME.EXE reads by the committed tables."""
    F.P = REPO
    F.W = build
    F.BUILD = build
    F.META = META
    F.VC6 = vc6
    F.LINK = vc6 / 'VC98' / 'BIN' / 'LINK.EXE'
    F.LIBEXE = vc6 / 'VC98' / 'BIN' / 'LIB.EXE'
    F.REPORTS = build
    F.CHECKOBJ = build / 'obj'
    F.ORIGINAL = build / 'GAME.EXE.not-used'
    F.claim_sizes = lambda report: {}           # the check report's sizes only label the /ORDER slots

    def original():
        if GAME_DATA is None:
            return None                          # strict link: nothing reads it (text_of below)
        return GAME_DATA
    F.original = original
    F.text_of = lambda data: (0x1000, b'') if data is None else _ORIG['text_of'](data)
    hints = tables['bink']['hints']

    def import_hints(dll):
        if GAME_DATA is not None:
            return _ORIG['import_hints'](dll)
        if dll.lower() != tables['bink']['dll']:
            raise SystemExit('import hints for %s are not in metadata/link' % dll)
        return dict(hints)
    F.import_hints = import_hints
    rt = {k: dict(va=int(v['va'], 16), attributes=int(v['attributes'], 16), bases=v['bases'], names=v['names'])
          for k, v in tables['rtti']['types'].items()}

    def r3check(img_data, pubs, orig_data=None):
        """rtti_check.check with the retail CHDs from metadata/link/rtti_chd_retail.json (same rows and statuses)."""
        img = R3.PE(img_data)
        rows, st = [], collections.Counter()
        for sym, va, prov, got in sorted(R3.image_chds(img, pubs)):
            if not got:
                st['unreadable'] += 1
                rows.append(dict(symbol=sym, va=hex(va), provider=prov, status='unreadable'))
                continue
            attr, nb, names = got
            r = rt.get(names[0])
            row = dict(symbol=sym, type=names[0], va=hex(va), provider=prov, attributes=hex(attr), bases=nb)
            if not r:
                row['status'] = 'no_retail'
            else:
                row.update(retail_va=hex(r['va']), retail_attributes=hex(r['attributes']), retail_bases=r['bases'])
                if r['bases'] != nb or r['names'] != names:
                    row['status'] = 'bases_differ'
                    row['retail_names'], row['names'] = r['names'], names
                elif r['attributes'] != attr:
                    row['status'] = 'attr_differs'
                else:
                    row['status'] = 'same'
            st[row['status']] += 1
            rows.append(row)
        return dict(retail_chds=len(rt), image_chds=len(rows), status=dict(st), rows=rows, source='metadata/link/rtti_chd_retail.json')
    R3.check = r3check
    B.META = META
    B.P = REPO
    B.W = build


def vendored_rows():
    rows = []
    for p in sorted(VENDOR.rglob('*')):
        if p.is_file() and '__pycache__' not in p.parts:
            rows.append(dict(path=p.relative_to(REPO).as_posix(), sha256=sha(p.read_bytes())))
    return rows


# ------------------------------------------------------------------------------------------------------------- resources / link step
def game_exe_status(cfg):
    """('ok' | 'not configured' | 'not found' | 'sha256 differs', path).  Reads the file only to hash it."""
    p = cfg.get('game_exe')
    if not p:
        return 'not configured', None
    if not Path(p).is_file():
        return 'not found', p
    return ('ok' if sha(Path(p).read_bytes()) == GAME_SHA else 'sha256 differs'), p


def resolve_resources(a, cfg):
    """The resource mode of this build, decided before compiling: (requested, mode, reason, GAME.EXE status)."""
    req = a.res or cfg.get('resources') or 'auto'
    src = 'command line' if a.res else ('config file or RA2_RESOURCES' if cfg.get('resources') else 'default')
    if req not in RES_MODES:
        log('config: resources = %r; expected one of %s' % (req, ', '.join(RES_MODES)))
        sys.exit(3)
    if a.layout == 'retail' and req != 'original':
        if req not in ('auto', 'own'):
            raise SystemExit(f'--res {req} requires --layout link. The retail layout requires a resource section.')
        return dict(requested=req, requested_by=src, mode='own', reason='retail layout uses source resources',
                    game_exe='not checked')
    st, path = game_exe_status(cfg) if req in ('auto', 'original') else ('not checked', cfg.get('game_exe') or None)
    if req == 'original' and st != 'ok':
        log('resources = original needs your GAME.EXE 1.001 (sha256 %s...): game_exe %s (%s). Set game_exe in the config, '
            'RA2_GAME_EXE or --game-exe, or build with --res own.' % (GAME_SHA[:16], st, path))
        sys.exit(3)
    if req == 'auto':
        mode = 'original' if st == 'ok' else 'own'
        reason = 'auto: GAME.EXE configured and sha256 is the 1.001 baseline' if st == 'ok' else 'auto: GAME.EXE %s' % st
    else:
        mode, reason = req, 'set on the %s' % src if a.res else 'set in the %s' % src
    return dict(requested=req, requested_by=src, mode=mode, reason=reason, game_exe=st)


def manifest_check(data):
    """Every leaf of a .res against src/res/manifest.json: type / id / language present, size and skeleton sha256 equal."""
    man = rj(RESDIR / 'manifest.json')
    mm = {(r['type'], r['id'], r['lang']): r for r in man['rows']}
    lv = {RL.leaf_key(x): x for x in RL.parse_res(data)}
    bad = []
    for k in sorted(set(mm) | set(lv), key=str):
        if k not in mm or k not in lv:
            bad.append(dict(leaf=str(k), problem='missing' if k in mm else 'extra'))
            continue
        sk, _ = RL.structure(lv[k])
        if len(lv[k]['data']) != mm[k]['size']:
            bad.append(dict(leaf=str(k), problem='size %d != %d' % (len(lv[k]['data']), mm[k]['size'])))
        elif RL.skeleton_hash(sk) != mm[k]['structure_sha256']:
            bad.append(dict(leaf=str(k), problem='skeleton differs'))
    return dict(manifest_leaves=len(mm), res_leaves=len(lv), passed=len(mm) - len([b for b in bad if b['problem'] != 'extra']),
                failed=bad, ok=not bad, total_bytes=sum(len(x['data']) for x in lv.values()))


def compile_resources(vc6, rdir, res, row, game=None):
    """Build the same RC declarations with either locally decoded content or our own texts and art."""
    rc = RESDIR / 'ra2_1001.rc'
    table = RESDIR / 'ra2_1001_text.json'
    for p in (rc, table, RESDIR / 'manifest.json'):
        if not p.is_file():
            raise SystemExit('resource source missing: %s' % p.relative_to(REPO).as_posix())
    work = rdir / ('own_src' if game is None else 'original_src')
    work.mkdir(parents=True)
    shutil.copyfile(rc, work / rc.name)
    if game is None:
        hdr = res_text.write(table, work / 'ra2_1001_text.h')
        artwork = res_make_art.build()
    else:
        hdr, artwork, expected = res_original.inputs(game, table, work / 'ra2_1001_text.h')
    art = {}
    (work / 'art').mkdir()
    for name, data in artwork.items():
        (work / 'art' / name).write_bytes(data)
        art[name] = sha(data)
    rcexe = vc6 / 'COMMON' / 'MSDEV98' / 'BIN' / 'RC.EXE'
    env = dict(os.environ)
    env['PATH'] = str(rcexe.parent) + os.pathsep + env.get('PATH', '')
    env.pop('INCLUDE', None)                     # the script includes no system header
    cmd = [str(rcexe), '/l', '0x409', '/c', '1252', '/fo', str(res), rc.name]
    r = subprocess.run(cmd, cwd=str(work), env=env, capture_output=True, text=True, timeout=300)
    if r.returncode or not res.is_file():
        # RC diagnostics may quote private resource strings. Only persist them for own sources.
        detail = (r.stdout + r.stderr)[-1500:] if game is None else str(r.returncode)
        raise SystemExit('RC.EXE failed: %s' % detail)
    row.update(source='src/res/ra2_1001.rc', source_sha256=sha(rc.read_bytes()), text_table='src/res/ra2_1001_text.json',
               text_table_sha256=hdr['table_sha256'], text_header_sha256=hdr['header_sha256'], text_slots=hdr['slots'],
               text_trimmed=hdr['trimmed'], art=art, rc_returncode=r.returncode, rc_output=(r.stdout + r.stderr)[-1500:] if game is None else '',
               content_source='authored text and procedural artwork' if game is None else 'personal verified GAME.EXE',
               version_info='our own (src/res/ra2_1001_text.json, kind version)' if game is None else 'original text slots')
    if game is not None:
        actual = RL.parse_res(res.read_bytes())
        by_key = {RL.leaf_key(x): x['data'] for x in actual}
        if len(actual) != len(expected) or by_key != {k: v['data'] for k, v in expected.items()}:
            raise SystemExit('original content: RC output differs from the verified reference leaves')
        row.update(leaves=len(actual), rc_leaves_byte_identical=len(expected))


def resources(a, cfg, vc6, build, receipt, plan):
    rdir = build / 'rsrc'
    if rdir.exists():
        shutil.rmtree(rdir)                      # nothing of an earlier mode stays behind
    rdir.mkdir(parents=True)
    res = rdir / 'resources.res'
    row = dict(plan)
    if plan['mode'] in ('own', 'original'):
        game = read_game(Path(cfg['game_exe'])) if plan['mode'] == 'original' else None
        compile_resources(vc6, rdir, res, row, game)
    if res.is_file():
        data = res.read_bytes()
        row.update(bytes=len(data), sha256=sha(data), file=str(res), link_input='../rsrc/resources.res',
                   manifest=manifest_check(data))
        if not row['manifest']['ok']:
            raise SystemExit('resources (%s) do not match src/res/manifest.json: %s' % (plan['mode'], row['manifest']['failed'][:5]))
    receipt['resources'] = row
    m = row.get('manifest') or {}
    if plan['mode'] == 'own':
        log('resources: OWN - src/res/ra2_1001.rc with our texts (src/res/ra2_1001_text.json), our art and our version '
            'information; %d/%d leaves match src/res/manifest.json, %d bytes [%s]' % (m['passed'], m['manifest_leaves'],
                                                                                    m['total_bytes'], plan['reason']))
    elif plan['mode'] == 'original':
        log('resources: ORIGINAL - RC compiled %d verified leaves from our script with your local content, writing %s '
            '(local, never commit); %d/%d match src/res/manifest.json [%s]' % (row['leaves'], res, m['passed'],
                                                                            m['manifest_leaves'], plan['reason']))
    else:
        log('resources: NONE - no .rsrc section [%s]' % plan['reason'])
    return row.get('link_input')


def repack_step_object(a, cfg, build, env, receipt):
    # assembled in both modes: level2_build_exe.apply_repack resolves the operand fixup target (_RepackNoCD_LastDisk) even when
    # it only verifies (--repack omit); there the dword is linked but unreferenced
    ldir = build / 'linkstep'
    ldir.mkdir(parents=True, exist_ok=True)
    obj = ldir / 'repack_nocd.obj'
    if obj.exists():
        obj.unlink()
    src = LINK_STEP_TU.replace('/', '\\') if a.file_paths == 'relative' else str(REPO / LINK_STEP_TU)
    cmd = [str(need(cfg, 'uasm'))] + UASM_FLAGS + ['-Fo' + str(obj), src]
    r = subprocess.run(cmd, cwd=str(REPO), env=env, capture_output=True, text=True, timeout=300)
    if r.returncode or not obj.is_file():
        raise SystemExit('UASM failed on %s: %s' % (LINK_STEP_TU, (r.stdout + r.stderr)[-1500:]))
    receipt['repack_link_step'] = dict(source=LINK_STEP_TU, source_sha256=sha((REPO / LINK_STEP_TU).read_bytes()),
                                       object_sha256=sha(obj.read_bytes()))
    return '../linkstep/repack_nocd.obj'


class TableRecord:
    """A stand-in for GAME.EXE in level2_build_exe.apply_dbg_misc: one debug entry whose record comes from pe_facts.json."""

    def __init__(self, pe_facts, mode):
        dm = pe_facts['debug_misc']
        n = int(dm['record_size'])
        rec = bytearray(struct.pack('<IIB3x', int(dm['misc_data_type']), n, int(dm['unicode'])) + dm['name'].encode('latin1'))
        rec += b'\0' * (n - len(rec))
        if mode == 'table':
            for r in dm.get('residual_after_name', []):
                b = r['ascii'].encode('latin1')
                rec[r['offset']:r['offset'] + len(b)] = b
        self.d = bytes(rec)

    def debug_entries(self):
        return [dict(type=4, size=len(self.d), raw=0)]


# ------------------------------------------------------------------------------------------------------------- build
def station_smoke(vc6, tmp, env, original_vc6):
    cl = vc6 / 'VC98/BIN/CL.EXE'
    dll = original_vc6 / 'COMMON/MSDEV98/BIN/MSPDB60.DLL'
    adjacent = cl.with_name('MSPDB60.DLL')
    if not adjacent.is_file() or sha(adjacent.read_bytes()) != sha(dll.read_bytes()):
        raise SystemExit('station smoke requires the matching MSPDB60.DLL next to ' + str(cl))
    src = tmp / 'smoke.cpp'
    obj = tmp / 'smoke.obj'
    src.write_bytes(b'int smoke(int x) { return x + 1; }\n')
    r = subprocess.run([str(cl), '/nologo', '/c', '/Fo' + str(obj), str(src)], cwd=tmp, env=env)
    if r.returncode:
        raise SystemExit('VC6 smoke failed for %s: %#x' % (cl, r.returncode & 0xffffffff))
    if not obj.is_file() or obj.read_bytes()[:2] != b'\x4c\x01':
        raise SystemExit('VC6 smoke did not produce a fresh i386 object')


def build(a):
    t_all = time.time()
    cfg = load_config(a)
    out = Path(a.out).resolve() if a.out else REPO / 'out'
    bdir = out / 'build'
    if cfg.get('game_exe'):
        original_path = Path(cfg['game_exe']).resolve()
        if original_path == (out / 'GAME.EXE').resolve() or original_path.is_relative_to(bdir.resolve()):
            raise SystemExit('the configured original GAME.EXE must be outside the build files')
    donor = None
    if a.layout == 'retail' and a.no_fold:
        raise SystemExit('--no-fold requires --layout link: retail placement uses the pinned twin folds')
    if a.layout == 'retail' and a.dbg_misc == 'omit':
        raise SystemExit('--dbg-misc omit requires --layout link: retail placement uses the split-debug header layout')
    if a.fill_from_original:
        if a.layout != 'retail':
            raise SystemExit('--fill-from-original requires --layout retail')
        # Check the final path as well as the folder, including existing directory junctions.
        if out.is_relative_to(REPO) or (out / 'GAME.EXE').resolve().is_relative_to(REPO):
            raise SystemExit('--fill-from-original requires --out outside the repository')
        donor = read_game(Path(cfg.get('game_exe') or ''))
    vc6 = need(cfg, 'vc6')
    if os.name == 'nt':
        ctypes.windll.kernel32.SetErrorMode(0x8003)
    tc = toolchain_check(cfg, strict=not a.no_toolchain_check)
    tables = fact_tables()
    plan = resolve_resources(a, cfg)            # configuration problems stop here, before an earlier output is touched
    if plan['mode'] == 'original' and (out.is_relative_to(REPO) or (out / 'GAME.EXE').resolve().is_relative_to(REPO)
                                       or (bdir / 'rsrc').resolve().is_relative_to(REPO)):
        raise SystemExit('original resources require --out outside the repository')
    log('resources: %s (%s)' % (plan['mode'], plan['reason']))
    bdir.mkdir(parents=True, exist_ok=True)
    (out / 'GAME.EXE').unlink(missing_ok=True)
    for p in (out / 'receipt.json', out / 'imgcheck.json', out / 'pe_compare.json'):
        if p.exists():
            p.unlink()
    receipt = dict(schema='level2_clone_build_v1', utc=utc(), repo=str(REPO), out=str(out), git_head=git_head(),
                   python=platform.python_version(), config=dict(file=cfg.get('_file'), vc6=str(vc6), uasm=cfg.get('uasm'),
                                                                 capstone=cfg.get('capstone'),
                                                                 game_exe_configured=bool(cfg.get('game_exe'))),
                   options=dict(layout=a.layout, fill_from_original=a.fill_from_original, repack=a.repack, res=plan['requested'], res_mode=plan['mode'], dbg_misc=a.dbg_misc,
                                timestamp=a.timestamp, checksum=a.checksum, fold=not a.no_fold, file_paths=a.file_paths,
                                jobs=a.jobs, verify=a.verify),
                   toolchain=tc, vendored=vendored_rows(),
                   inputs=dict(metadata={p.name: sha(p.read_bytes()) for p in sorted(META.glob('level2_*.json'))},
                               link_tables={p.name: sha(p.read_bytes()) for p in sorted(LINKMETA.glob('*.json'))},
                               resources={p.name: sha(p.read_bytes()) for p in sorted(RESDIR.glob('*')) if p.is_file()}),
                   steps=[], game_exe_read_by_build=donor is not None or plan['game_exe'] not in ('not configured', 'not checked', 'not found'))
    try:
        t0 = time.time()
        env = compile_all(a, cfg, tc, bdir, receipt)
        receipt['steps'].append(dict(step='compile', seconds=round(time.time() - t0, 1)))
        configure_vendor(bdir, vc6, tables)
        t0 = time.time()
        extra = [x for x in (resources(a, cfg, vc6, bdir, receipt, plan), repack_step_object(a, cfg, bdir, env, receipt)) if x]
        receipt['steps'].append(dict(step='resources+linkstep', seconds=round(time.time() - t0, 1)))
        t0 = time.time()
        lb = link(a, bdir, extra, receipt)
        receipt['steps'].append(dict(step='link', seconds=round(time.time() - t0, 1)))
        t0 = time.time()
        if a.layout == 'retail':
            import retail_layout
            linked = (lb / 'game.exe').read_bytes()
            receipt['linked_sha256'] = sha(linked)
            final = retail_layout.compose(REPO, lb, linked, a, tables, receipt, donor)
        else:
            final = link_steps(a, lb, tables, receipt)
        receipt['steps'].append(dict(step='link_steps', seconds=round(time.time() - t0, 1)))
        (out / 'GAME.EXE').write_bytes(final)
        shutil.copy2(lb / 'game.map', out / 'game.map')
        for p in lb.glob('*.exe'):
            p.unlink()                       # the only image left is out/GAME.EXE
        receipt.update(output=str(out / 'GAME.EXE'), final_sha256=sha(final), final_size=len(final))
        receipt['result'] = 'built'
    except (ValueError, SystemExit) as e:
        receipt['result'] = 'failed'
        receipt['error'] = str(e)
        receipt['seconds'] = round(time.time() - t_all, 1)
        wj(out / 'receipt.json', receipt)
        log('build FAILED: %s' % e)
        sys.exit(2)
    receipt['seconds'] = round(time.time() - t_all, 1)
    wj(out / 'receipt.json', receipt)
    log('built %s (%d bytes, sha256 %s) in %.0fs; resources %s; debug record %s' % (
        out / 'GAME.EXE', len(final), sha(final)[:16], receipt['seconds'], plan['mode'], a.dbg_misc))
    if a.verify:
        verify(a, cfg=cfg, out=out)


def link(a, bdir, extra, receipt):
    folds = LINKMETA / 'link_folds.json'
    ns = SimpleNamespace(mode='strict', tag='game', cellfix=True, pickfix=True, optref=False, objects='objects_game.json',
                         lib=['UUID.LIB', 'DXGUID.LIB'] + extra, force=False, aliases=str(LINKMETA / 'link_aliases.json'),
                         keep=True, labels=str(LINKMETA / 'link_labels.json'), pickfix_size_only=False, r3fix=False,
                         fold=None if a.no_fold else str(folds), pickfix_drop=not a.no_fold, split_debug=a.dbg_misc != 'omit',
                         link_view=CV.linker_view if a.dbg_misc != 'omit' else None)
    if a.layout == 'retail':
        def prepare_order(build, units, objects, claims, libs):
            paths = [build / name if (build / name).is_file() else F.VC6 / 'VC98/LIB' / name for name in libs]
            return retail_order.prepare(build, units, objects, claims, paths, receipt)
        ns.prepare_order = prepare_order
    F.link(ns)
    lb = bdir / 'game'
    lres = rj(lb / 'link_result.json')
    receipt['link'] = lres
    plan = rj(lb / 'plan.json')
    receipt['link_plan'] = dict(objects=plan['objects'], libs=plan['libs'], options=plan['options'], cellfix=len(plan['cellfix']),
                                pickfix=len(plan['pickfix']), labels=plan['labels'], r3fix=dict(
                                    status=(plan.get('r3fix') or {}).get('status'), patched=(plan.get('r3fix') or {}).get('patched')),
                                fold=dict((k, v) for k, v in (plan.get('fold') or {}).items() if k in ('table', 'folded', 'definitions_retired'))
                                | dict(refused=(plan.get('fold') or {}).get('refused', [])) if plan.get('fold') else None,
                                bink_lib=plan['bink_lib'])
    d = lres.get('diagnostics', {})
    if lres.get('returncode') or not lres.get('image') or d.get('LNK2001') or d.get('LNK2005'):
        raise SystemExit('strict link did not resolve: %s (log %s)' % (json.dumps(lres), lb / 'link.log'))
    if a.layout == 'retail':
        order = receipt['object_order']
        order['claim_starts'] = retail_order.placements(lb, plan)
        if order['claim_starts'].get('at', 0) != len(plan['claims']):
            raise ValueError(f'ordered LINK did not place every claim at its target RVA: {order["claim_starts"]}')
    return lb


def split_debug_image(linked, lb, pe_facts, mode):
    pe = B.PE(linked)
    records = pe.debug_entries()
    if [r['type'] for r in records] != [4, 3, 2] or any(r['timedatestamp'] != 0xffffffff for r in records):
        raise SystemExit('VC6 LINK did not produce the reproducible MISC, FPO and CodeView directory')
    misc = records[0]
    dm = pe_facts['debug_misc']
    image_name = Path(dm['name']).with_suffix('.exe').name
    n = dm['record_size']
    if misc['size'] != n or misc['rva'] or misc['raw'] != pe.end_of_sections():
        raise SystemExit('unexpected VC6 LINK debug MISC record')
    # The linker leaves the three reserved bytes uninitialized and embeds the absolute output path.
    # Give the genuine splitter a portable MISC record before it calculates its own image checksum.
    header = struct.pack('<IIB3x', dm['misc_data_type'], n, dm['unicode'])
    portable = header + image_name.encode('ascii') + b'\0'
    if len(portable) > n:
        raise SystemExit('debug image name exceeds the LINK MISC record')
    pe.d[misc['raw']:misc['raw'] + n] = portable.ljust(n, b'\0')
    with tempfile.TemporaryDirectory(dir=lb) as work:
        root = Path(work)
        path = root / image_name
        path.write_bytes(pe.d)
        (root / 'symbols').mkdir()
        splitter = F.LINK.with_name('REBASE.EXE')
        command = [str(splitter), '-b', hex(pe.get('image_base')), '-a', '-x', 'symbols', image_name]
        proc = subprocess.run(command, cwd=root, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=180)
        debug_file = root / 'symbols' / 'exe' / Path(dm['name']).name
        if proc.returncode or not debug_file.is_file():
            raise SystemExit('VC6 REBASE failed to produce the separate symbols: ' + proc.stdout.decode('latin1'))
        sep = debug_file.read_bytes()
        split = B.PE(path.read_bytes())
        entries = split.debug_entries()
        if (len(sep) < 48 or sep[:2] != b'DI' or len(entries) != 1 or entries[0]['type'] != 4
                or entries[0]['size'] != n or entries[0]['rva'] or entries[0]['raw'] != split.end_of_sections()
                or len(split.d) != entries[0]['raw'] + n or split.dir(6) != (pe.dir(6)[0], 28)
                or not split.get('characteristics') & 0x200 or split.get('image_base') != pe.get('image_base')):
            raise SystemExit('unexpected VC6 separate debug file or split image')
    record = TableRecord(pe_facts, mode).d
    r = entries[0]
    split.d[r['raw']:r['raw'] + n] = record
    return split, dict(mode=mode, source='metadata/link/pe_facts.json', directory_rva=hex(split.dir(6)[0]),
                       record_raw=hex(r['raw']), record_size=n, record_sha256=sha(record),
                       splitter='VC6 REBASE -a -x', splitter_sha256=sha(splitter.read_bytes()),
                       separate_debug_size=len(sep), linked_debug_types=[r['type'] for r in records])


def finish_image(pe, pubs, options, tables, steps):
    mode = options.checksum
    checksum_step = dict(mode=mode)
    if mode == 'pre-repack':
        # Our source contains the finished build stamps. Resolve and verify them in this layout,
        # then reproduce the LINK-stage image using Westwood's documented placeholder strings.
        stamps, _ = B.stamp_rows()
        locations = B.apply_stamps(pe, pubs)['rows']
        for stamp, site in zip(stamps, locations):
            pe.write(int(site['linked'], 16), bytes.fromhex(stamp['placeholder_hex']))
        pe.put('checksum', 0)
        checksum_step['input_sha256_with_zero_checksum'] = sha(pe.d)
        pe.put('checksum', pe.checksum())
        steps['stamp'] = B.apply_stamps(pe, pubs)
    steps['repack'] = dict(mode=options.repack, entries=B.apply_repack(pe, pubs, options.repack))
    if mode == 'compute':
        pe.put('checksum', pe.checksum())
    elif mode == 'zero':
        pe.put('checksum', 0)
    elif mode == 'retail':
        pe.put('checksum', int(tables['pe']['checksum_retail'], 16))
    checksum_step['value'] = hex(pe.get('checksum'))
    steps['checksum'] = checksum_step


def link_steps(a, lb, tables, receipt):
    linked = (lb / 'game.exe').read_bytes()
    receipt['linked_sha256'] = sha(linked)
    pe = B.PE(linked)
    pubs, _ = B.map_publics(lb / 'game.map')
    ls = receipt['link_steps'] = {}
    ls['stamp'] = B.apply_stamps(pe, pubs)
    if bytes(pe.d) != linked:
        raise SystemExit("Source timestamp constants differ from the expected declarations")
    if a.dbg_misc != 'omit':
        pe, ls['dbg_misc'] = split_debug_image(linked, lb, tables['pe'], a.dbg_misc)
    ts = {'retail': int(tables['pe']['timedatestamp'], 16), 'link': pe.get('timedatestamp')}.get(a.timestamp)
    ts = int(a.timestamp, 16) if ts is None else ts
    if a.dbg_misc == 'omit':
        ls['dbg_misc'] = dict(mode='omit')
    else:
        struct.pack_into('<I', pe.d, pe.off(pe.dir(6)[0]) + 4, ts)
    ls['timestamp'] = dict(linked=hex(pe.get('timedatestamp')), final=hex(ts))
    pe.put('timedatestamp', ts)
    finish_image(pe, pubs, a, tables, ls)
    return bytes(pe.d)


# ------------------------------------------------------------------------------------------------------------- verify
def rsrc_section(d):
    """Section RVA, virtual size and raw bytes including file alignment, at the resource directory."""
    e = struct.unpack_from('<I', d, 0x3c)[0]
    n = struct.unpack_from('<H', d, e + 6)[0]
    osz = struct.unpack_from('<H', d, e + 20)[0]
    rva = struct.unpack_from('<I', d, e + 24 + 96 + 16)[0]
    for i in range(n):
        s = e + 24 + osz + 40 * i
        vs, va, rs, raw = struct.unpack_from('<IIII', d, s + 8)
        if rva and va == rva:
            return rva, vs, bytearray(d[raw:raw + rs])
    return None, None, None


def rsrc_data_entries(buf):
    out = []

    def walk(o, path):
        nn, ni = struct.unpack_from('<HH', buf, o + 12)
        for k in range(nn + ni):
            n, t = struct.unpack_from('<II', buf, o + 16 + 8 * k)
            if t & 0x80000000:
                walk(t & 0x7fffffff, path + [n])
            else:
                out.append((tuple(path + [n]), t))
    walk(0, [])
    return out


def verify_resources(mode, final, game):
    """Resources of the built image against GAME.EXE, leaf by leaf and as the rebased .rsrc section."""
    if mode == 'none':
        return dict(mode=mode, ok=None, note='no .rsrc section was built')
    own = {RL.leaf_key(x): x for x in RL.pe_resources(final)}
    ret = {RL.leaf_key(x): x for x in RL.pe_resources(game)}
    retail_texts = set()
    for x in ret.values():
        retail_texts |= {p for p in RL.structure(x)[1] if isinstance(p, str) and p}
    c, bad = collections.Counter(), []
    for k in sorted(set(own) | set(ret), key=str):
        if k not in own or k not in ret:
            bad.append(dict(leaf=str(k), problem='missing' if k in ret else 'extra'))
            continue
        o, r = own[k], ret[k]
        c['leaves'] += 1
        c['identical'] += o['data'] == r['data']
        c['size_equal'] += len(o['data']) == len(r['data'])
        sko, payo = RL.structure(o)
        skr, payr = RL.structure(r)
        spans = RL.payload_spans(r)
        st = sko == skr and RL.payload_spans(o) == spans and RL.outside_spans_equal(o['data'], r['data'], spans)
        c['structure_equal'] += st
        if not st:
            bad.append(dict(leaf=str(k), problem='structure differs'))
        if k[0] in (12, 14):
            c['directories'] += 1                # group directories: ids and sizes only, no content
            continue
        same = sum(1 for p, q in zip(payo, payr) if p == q)
        copied = sum(1 for p in payo if isinstance(p, str) and p in retail_texts)
        c['content_leaves'] += 1
        c['content_differs'] += not same and not copied and len(payo) == len(payr)
        c['same_slot_payloads'] += same
        c['copied_texts'] += copied
    # rebased section: shift our data-entry RVAs onto the original section RVA, then compare byte by byte
    ra, retail_virtual_size, rs = rsrc_section(game)
    la, linked_virtual_size, ls = rsrc_section(final)
    differing_runs = 0
    where = collections.Counter()
    if ls is not None and rs is not None:
        spans = []
        for (ty, nm, lg), t in rsrc_data_entries(ls):
            r0, s0 = struct.unpack_from('<II', ls, t)
            leaf = dict(type=ty, name=nm, lang=lg, data=bytes(ls[r0 - la:r0 - la + s0]))
            spans += [(r0 - la + x, r0 - la + y, ty) for x, y in RL.payload_spans(leaf)]
            struct.pack_into('<I', ls, t, r0 - la + ra)
        # Mark replaceable bytes once. Any other difference is a directory, structural or padding error.
        location = bytearray(len(ls))
        for start, stop, ty in spans:
            location[start:stop] = bytes([ty]) * (stop - start)
        previous_equal = True
        for i, (actual, expected) in enumerate(zip(ls, rs)):
            if actual != expected:
                where[RL.TYPE_NAMES.get(location[i], 'OUTSIDE_PAYLOAD')] += 1
                differing_runs += previous_equal
            previous_equal = actual == expected
    sec = dict(size_image=linked_virtual_size, size_original=retail_virtual_size,
               raw_size_image=len(ls) if ls is not None else None, raw_size_original=len(rs) if rs is not None else None,
               differing_runs=differing_runs, differing_bytes=sum(where.values()), by_location=dict(where))
    same_size = ls is not None and rs is not None and linked_virtual_size == retail_virtual_size and len(ls) == len(rs)
    sec['identical'] = same_size and not where
    res = dict(mode=mode, leaves_original=len(ret), leaves_image=len(own), counts=dict(c), problems=bad[:20], rebased_section=sec)
    if mode == 'original':
        res['ok'] = not bad and c['identical'] == len(ret) and sec['identical']
    else:
        res['ok'] = (not bad and c['size_equal'] == c['structure_equal'] == len(ret) and c['content_differs'] == c['content_leaves']
                     and not c['copied_texts'] and same_size and not where.get('OUTSIDE_PAYLOAD'))
    return res


def verify_retail_layout(image, retail, lb, repack):
    """Compare every raw COFF claim at its pinned address, independent of imgcheck's relocation rules."""
    if image.d[:2] != b'MZ' or image.d[image.e:image.e + 4] != b'PE\0\0':
        raise ValueError('missing DOS or PE signature')
    if image.get('machine') != 0x14c or struct.unpack_from('<H', image.d, image.oh)[0] != 0x10b:
        raise ValueError('expected an i386 PE32 executable')
    layout = ('name', 'rva', 'vsize', 'raw', 'rsize')
    if [[s[k] for k in layout] for s in image.secs] != [[s[k] for k in layout] for s in retail.secs]:
        raise ValueError('final section names, RVAs or physical bounds differ from the retail layout')
    if len(image.d) != len(retail.d) or image.end_of_sections() > len(image.d):
        raise ValueError('final file size or section bounds differ from the retail layout')

    counts = {}
    ranges = [('headers', 0, image.secs[0]['raw'])]
    ranges.extend((s['name'], s['raw'], s['rsize']) for s in image.secs)
    ranges.append(('overlay', image.end_of_sections(), len(image.d) - image.end_of_sections()))
    for name, pos, size in ranges:
        equal = sum(a == b for a, b in zip(image.d[pos:pos + size], retail.d[pos:pos + size]))
        counts[name] = dict(bytes=size, equal=equal, different=size - equal)

    plan = rj(lb / 'plan.json')
    claims = {int(c['rva'], 16): (c['symbol'], c['tu']) for c in plan['claims']}
    pinned = {int(c['rva'], 16): (c['symbol'], c['tu']) for c in rj(META / 'level2_functions.json')}
    slots = {int(s['rva'], 16): s for s in plan['slots']}
    if claims != pinned or slots.keys() != pinned.keys() or len(slots) != len(plan['slots']) or len(claims) != len(plan['claims']):
        raise ValueError('order plan and claim metadata differ')
    expected = retail
    if repack == 'omit':
        expected = B.PE(retail.d)
        for e in rj(META / 'level2_repack_patches.json')['entries']:
            expected.write(int(e['rva'], 16), bytes.fromhex(e['original_hex']))
    publics = F.map_publics(lb / 'game.map')
    starts = exact = 0
    failed = []
    for rva, slot in slots.items():
        size = slot['size']
        hit = F.lookup(publics, slot['link_symbol'], slot['object'])
        at = hit is not None and hit[0] == rva
        starts += at
        actual = image.read(rva, size) if size > 0 else None
        if at and actual is not None and len(actual) == size:
            exact += actual == retail.read(rva, size)
            if actual == expected.read(rva, size):
                continue
        failed.append(dict(rva=hex(rva), symbol=claims[rva][0], size=size, linked_rva=hex(hit[0]) if hit else None))
    from retail_pe import compare_headers
    return dict(header_fields=compare_headers(image, retail),
                claims=len(pinned), starts_at_retail_rva=starts, raw_exact_at_retail_rva=exact,
                comparisons_failed=failed, equal_bytes_by_section=counts, pass_=not failed)


def verify(a, cfg=None, out=None):
    global GAME_DATA
    cfg = cfg or load_config(a)
    out = out or (Path(a.out).resolve() if a.out else REPO / 'out')
    rpath = out / 'receipt.json'
    receipt = rj(rpath)
    if receipt.get('result') != 'built' or not (out / 'GAME.EXE').is_file():
        raise SystemExit('verify: no finished build in %s' % out)
    vc6 = need(cfg, 'vc6')
    bdir = out / 'build'
    lb = bdir / 'game'
    t0 = time.time()
    game = read_game(Path(cfg.get('game_exe') or ''))
    v = receipt['verify'] = dict(utc=utc(), game_exe_sha256=GAME_SHA, identity='ok')
    configure_vendor(bdir, vc6, fact_tables())
    v['tables'] = tables_check(game)
    final = (out / 'GAME.EXE').read_bytes()
    if sha(final) != receipt['final_sha256']:
        raise SystemExit('verify: out/GAME.EXE differs from the receipt')
    retail_mode = receipt.get('options', {}).get('layout') == 'retail'
    filled = receipt.get('options', {}).get('fill_from_original', False)
    resource_mode = 'original' if filled else receipt['resources']['mode']
    try:
        image, reference = B.PE(final), B.PE(game)
        if retail_mode:
            from retail_layout import compare_categories
            inventory = rj(REPO / 'metadata/link/retail_donor_ranges.json')
            v['category_comparison'] = compare_categories(final, game, inventory)
            v['retail_layout'] = verify_retail_layout(image, reference, lb, receipt['options']['repack'])
        code_map = lb / 'game.map'
        if retail_mode:
            from retail_code import write_composed_code_map
            code_map = out / 'composed-code.map'
            write_composed_code_map(REPO, vc6, lb / 'game.map', code_map)
        cmp = B.compare(image, reference, code_map)
        v['resources'] = verify_resources(resource_mode, final, game)
    except (ValueError, KeyError, TypeError, IndexError, struct.error, RecursionError) as e:
        v.update(parseable=False, error=str(e), seconds=round(time.time() - t0, 1))
        v['pass'] = False
        wj(rpath, receipt)
        raise SystemExit('verify: cannot validate final image: ' + str(e))
    v['parseable'] = True
    wj(out / 'pe_compare.json', cmp)
    ovl_img, ovl_ret = final[image.end_of_sections():], game[reference.end_of_sections():]
    v['pe'] = dict(file_size=cmp['file_size'], field_differences=cmp['field_differences'],
                   fields={k: cmp['fields'][k] for k in cmp['field_differences']},
                   sections_image=[(s['name'], s['vsize']) for s in cmp['sections']['image']],
                   sections_retail=[(s['name'], s['vsize']) for s in cmp['sections']['retail']],
                   section_names_equal=cmp['sections']['names_equal'], imports_equal_sets=cmp['imports']['equal_sets'],
                   import_order_equal={k: x['order_equal'] for k, x in cmp['imports']['per_dll'].items()},
                   import_dlls_order_equal=[d.lower() for d in cmp['imports']['dlls_image']] == [d.lower() for d in cmp['imports']['dlls_retail']],
                   resources=dict((k, x) for k, x in cmp['resources'].items() if k not in ('missing', 'extra', 'data_differs')) |
                   dict(missing=len(cmp['resources']['missing']), extra=len(cmp['resources']['extra']),
                        data_differs=len(cmp['resources']['data_differs'])),
                   entry=cmp['entry'], tls=cmp['tls'], relocations=cmp['relocations'], overlay=cmp['overlay'],
                   overlay_equal=ovl_img == ovl_ret, checksum=cmp['checksum'], directories=cmp['directories'])
    v['resources']['link_input_mode'] = receipt['resources']['mode']
    log('verify resources (%s): %s' % (v['resources']['mode'], json.dumps(dict(
        ok=v['resources']['ok'], counts=v['resources'].get('counts'), rebased_section=v['resources'].get('rebased_section')))))
    # imgcheck of every claim in the final image (vendored imgcheck.py; it deletes its copy of the image)
    check_image = lb / 'game.exe'
    if filled and (lb.resolve().is_relative_to(REPO) or check_image.resolve().is_relative_to(REPO)):
        raise SystemExit('--fill-from-original verification requires a working folder outside the repository')
    # Never follow an old file link while staging the private verifier's image.
    check_image.unlink(missing_ok=True)
    with check_image.open('xb') as f:
        f.write(final)
    GAME_DATA = game
    if cfg.get('capstone') and Path(cfg['capstone']).is_dir():
        sys.path.insert(0, str(cfg['capstone']))
        try:
            import capstone      # noqa: F401
        except Exception as e:   # imgcheck then skips its three capstone rules (recorded as tools7.capstone false)
            v['capstone_error'] = str(e)
    argv = sys.argv
    sys.argv = ['imgcheck.py', str(lb)]
    if retail_mode:
        sys.argv.extend(['--code-map', str(code_map)])
    try:
        runpy.run_path(str(VENDOR / 'imgcheck.py'), run_name='__main__')
    finally:
        sys.argv = argv
        GAME_DATA = None
        if (lb / 'game.exe').exists():
            (lb / 'game.exe').unlink()
    ic = rj(lb / 'imgcheck.json')
    shutil.copy2(lb / 'imgcheck.json', out / 'imgcheck.json')
    v['modules'] = dict(capstone=getattr(sys.modules.get('capstone'), '__file__', None), coffmatch=sys.modules['coffmatch'].__file__,
                        finallink=F.__file__, imgcheck=str(VENDOR / 'imgcheck.py'))
    v['imgcheck'] = dict(claims=ic['claims'], status=ic['status'], name_check=ic.get('name_check'),
                         library_status=ic.get('library_status'), tools7=ic.get('tools7'),
                         labels=[dict(label=l['label'], references=l['references'], all_at_label=l['all_at_label']) for l in ic.get('labels', [])])
    expected = collections.Counter()
    for e in receipt['link_steps']['repack']['entries']:
        for fx in e.get('operand_fixups', []):
            x, y = struct.pack('<I', int(fx['linked_va'], 16)), struct.pack('<I', int(fx['retail_va'], 16))
            expected[e['symbol']] += sum(1 for p, q in zip(x, y) if p != q)
    repack_syms = {e['symbol'] for e in receipt['link_steps']['repack']['entries']}
    explained, unexplained = [], []
    for r in ic['non_exact']:
        if r['status'] in ('byte_mismatch', 'reloc_mismatch', 'reloc_name_mismatch', 'reloc_name_unverified', 'reloc_unmapped',
                           'reloc_extent', 'reloc_extent_bound', 'absent'):
            if receipt['options']['repack'] == 'apply':
                ok = r['status'] == 'byte_mismatch' and expected.get(r['symbol']) == r.get('bytes_differing')
                why = 'repack operand fixup to the linked _RepackNoCD_LastDisk'
            else:
                ok = r['status'] == 'byte_mismatch' and r['symbol'] in repack_syms
                why = '--repack omit: clean 1.001 bytes where GAME.EXE has the repack patch'
            (explained if ok else unexplained).append(dict(rva=r['rva'], symbol=r['symbol'], status=r['status'],
                                                           bytes=r.get('bytes_differing'), reason=why if ok else None))
    v['imgcheck'].update(mismatch_explained=explained, mismatch_unexplained=unexplained)
    v['images_left'] = [str(p) for p in lb.glob('*.exe')]
    v['seconds'] = round(time.time() - t0, 1)
    v['pass'] = (not unexplained and not v['images_left'] and all(x['equal'] for x in v['tables'].values())
                 and v['resources']['ok'] is not False
                 and (not retail_mode or v['retail_layout']['pass_']))
    wj(rpath, receipt)
    log(json.dumps(dict(imgcheck=v['imgcheck']['status'], unexplained=len(unexplained), explained=len(explained),
                        tables={k: x['equal'] for k, x in v['tables'].items()}, pe_field_differences=v['pe']['field_differences'],
                        file_size=v['pe']['file_size'], resources_mode=v['resources']['mode'], resources_ok=v['resources']['ok'],
                        resources_equal=cmp['resources']['equal'], overlay_equal=v['pe']['overlay_equal'],
                        imports_equal_sets=v['pe']['imports_equal_sets'], entry_equal=cmp['entry']['equal'], pass_=v['pass']), indent=1))
    if not v['pass']:
        sys.exit(2)


def git_head():
    try:
        r = subprocess.run(['git', '-C', str(REPO), 'rev-parse', 'HEAD'], capture_output=True, text=True, timeout=30)
        return r.stdout.strip() or None
    except Exception:
        return None


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    sub = ap.add_subparsers(dest='cmd', required=True)
    b = sub.add_parser('build')
    b.add_argument('--config')
    b.add_argument('--out')
    b.add_argument('--jobs', type=int, default=max(1, min(4, (os.cpu_count() or 2) // 2)))
    b.add_argument('--station-smoke', action='store_true', help='verify the adjacent compiler DLL and compile a fresh i386 test object')
    b.add_argument('--clean', action='store_true', help='ignore the object cache')
    b.add_argument('--layout', choices=('retail', 'link'), default='retail',
                   help='retail (default): ordered objects and source-byte placement; link: legacy pure-link layout')
    b.add_argument('--fill-from-original', action='store_true',
                   help='fill inventoried ranges from your hash-checked GAME.EXE; requires --out outside the repository')
    b.add_argument('--repack', choices=('apply', 'omit'), default='apply')
    b.add_argument('--res', choices=RES_MODES, default=None,
                   help='retail auto uses our own content; link auto selects original when configured. Explicit original uses RC on either layout')
    b.add_argument('--dbg-misc', choices=('table', 'synth', 'omit'), default='table')
    b.add_argument('--timestamp', default='retail')
    b.add_argument('--checksum', choices=('pre-repack', 'link', 'compute', 'retail', 'zero'), default='pre-repack')
    b.add_argument('--no-fold', action='store_true', help='leave out the twin-fold table (and the dead pick-any drop)')
    b.add_argument('--file-paths', choices=('relative', 'absolute'), default='relative')
    b.add_argument('--verify', action='store_true')
    b.add_argument('--game-exe')
    b.add_argument('--no-toolchain-check', action='store_true')
    v = sub.add_parser('verify')
    v.add_argument('--config')
    v.add_argument('--out')
    v.add_argument('--game-exe')
    t = sub.add_parser('tables')
    t.add_argument('--game-exe', required=True)
    t.add_argument('--out', required=True)
    c = sub.add_parser('toolchain')
    c.add_argument('--config')
    a = ap.parse_args()
    if a.cmd == 'build':
        build(a)
    elif a.cmd == 'verify':
        verify(a)
    elif a.cmd == 'tables':
        tables_cmd(a)
    else:
        log(json.dumps(toolchain_check(load_config(a), strict=False), indent=1))


if __name__ == '__main__':
    main()
