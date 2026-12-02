"""Compile the two Level-2 source roots using the project's level2_check.py flags.

Project adaptation of compile_tu from the supplied Level-2 checker.
Upstream exelink reference: gibbo101/ra2-decomp tools/exelink, 308c005
(MIT, derived from r-melvin/gagarin). No upstream program is invoked.
"""
import argparse
import concurrent.futures
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile


DEFAULT_W = Path("D:/CodexTemp/RedAlert2Temp")
FLAGS = ["-nologo", "-c", "-O2", "-Ob2", "-Gr", "-GR", "-DNDEBUG", "-Gy"]
UASM_FLAGS = ["-q", "-coff", "-Zg", "-X"]


def arguments():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--project", type=Path, required=True, help="root containing src/ and metadata/")
    p.add_argument("--vc6", type=Path, default=DEFAULT_W / "tools/portable/vc6")
    p.add_argument("--uasm", type=Path, default=DEFAULT_W / "tools/portable/uasm-2.57r/uasm64.exe")
    p.add_argument("--build", type=Path, default=DEFAULT_W / "build/P9/compile")
    p.add_argument("--jobs", type=int, default=min(6, os.cpu_count() or 1))
    return p.parse_args()


def compile_unit(item, project, root, vc6, uasm, env):
    index, name = item
    source = project / name
    obj = root / "objects" / ("u%05d.obj" % index)
    is_asm = source.suffix.lower() == ".asm"
    with tempfile.TemporaryDirectory(dir=root / "temp") as tmp:
        tmp = Path(tmp)
        local_env = dict(env, TMP=str(tmp), TEMP=str(tmp))
        if is_asm:
            raw = tmp / "raw.obj"
            cmd = [str(uasm), *UASM_FLAGS, "-I" + str(source.parent), "-Fo" + str(raw), str(source)]
        else:
            if name.startswith("src/m85/"):
                inc = ["-DWIN32", "-W0", "-I" + str(project / "src/m85/src"),
                       "-I" + str(project / "src/m85/include")]
            else:
                inc = ["-I" + str(project / "src/ra2")]
            raw = tmp / "code.obj"
            cmd = [str(vc6 / "VC98/BIN/CL.EXE"), *FLAGS, *inc, "-Fo" + str(raw), str(source)]
        try:
            result = subprocess.run(cmd, cwd=tmp, env=local_env, capture_output=True, timeout=300)
            message = (result.stdout + result.stderr).decode("cp1252", errors="replace")
            rc = result.returncode
            if rc == 0:
                if is_asm:
                    from asm_procs import split_asm_procs
                    raw.write_bytes(split_asm_procs(raw.read_bytes(), name))
                # The work directory can have an owner-only ACL on Windows.
                # Create the published file under objects/ to inherit its ACL.
                pending = obj.with_suffix(".pending")
                shutil.copyfile(raw, pending)
                os.replace(pending, obj)
        except (OSError, ValueError, subprocess.TimeoutExpired) as e:
            rc, message = 1, str(e)
    return {"tu": name, "object": obj.relative_to(root).as_posix() if rc == 0 else None,
            "returncode": rc, "diagnostic": message[-4000:].strip()}


def main():
    args = arguments()
    project, vc6 = args.project.resolve(), args.vc6.resolve()
    root, uasm = args.build.resolve(), args.uasm.resolve()
    cl = vc6 / "VC98/BIN/CL.EXE"
    if not cl.is_file() or args.jobs < 1:
        raise SystemExit("VC6 CL.EXE missing or --jobs < 1")
    for name in ("objects", "temp"):
        (root / name).mkdir(parents=True, exist_ok=True)
    env = dict(os.environ)
    env.pop("CL", None)
    env.pop("_CL_", None)
    env["PATH"] = os.pathsep.join(map(str, (cl.parent, vc6 / "COMMON/MSDEV98/BIN", env["PATH"])))
    env["INCLUDE"] = os.pathsep.join(map(str, (vc6 / "VC98/INCLUDE", vc6 / "VC98/ATL/INCLUDE")))
    env["LIB"] = str(vc6 / "VC98/LIB")
    claims = json.loads((project / "metadata/level2_functions.json").read_text(encoding="utf-8"))
    names = {p.relative_to(project).as_posix()
             for area in ("src/m85", "src/ra2") for p in (project / area).rglob("*")
             if p.suffix.lower() in (".cpp", ".c", ".asm", ".cc", ".cxx")}
    missing = {c["tu"] for c in claims} - names
    if missing:
        raise SystemExit("Claims outside source enumeration: " + str(sorted(missing)))
    units = []
    with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as pool:
        results = pool.map(lambda item: compile_unit(item, project, root, vc6, uasm, env),
                           enumerate(sorted(names)))
        for row in results:
            units.append(row)
            if len(units) % 100 == 0:
                print(f"Compiled {len(units)}/{len(names)} units attempted", flush=True)
    manifest = {"schema": "level2_compile_v1", "flags": FLAGS, "uasm_flags": UASM_FLAGS, "units": units}
    temp = root / "objects.json.tmp"
    temp.write_text(json.dumps(manifest, indent=1), encoding="utf-8")
    temp.replace(root / "objects.json")
    failed = sum(bool(row["returncode"]) for row in units)
    print(f"{len(units) - failed}/{len(units)} units compiled, {failed} failed", flush=True)
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())

