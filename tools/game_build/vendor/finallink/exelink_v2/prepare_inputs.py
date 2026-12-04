"""Stage the supplied P9 source archive and assembler into a fresh private build.

Run compile.py on the returned project directory, with --uasm pointing to
the staged assembler. The retained compiler installation is read-only.
"""
import argparse
import hashlib
import json
from pathlib import Path, PureWindowsPath
import shutil
import uuid
from zipfile import ZipFile


def digest(path):
    h = hashlib.sha256()
    with path.open("rb") as f:
        for data in iter(lambda: f.read(1024 * 1024), b""):
            h.update(data)
    return h.hexdigest()


def stage(archive, assembler, destination):
    destination = destination.resolve()
    if destination.exists():
        raise FileExistsError(f"Use a new staging directory: {destination}")
    destination.parent.mkdir(parents=True, exist_ok=True)
    # Use the build directory's normal inherited permissions for staged files.
    root = destination.with_name(f"{destination.name}.staging-{uuid.uuid4().hex}")
    root.mkdir()
    try:
        project = root / "project"
        project.mkdir(parents=True)
        with ZipFile(archive) as z:
            for info in z.infolist():
                name = PureWindowsPath(info.filename)
                if name.anchor or ".." in name.parts or ":" in info.filename:
                    raise ValueError(f"Unexpected archive path: {info.filename}")
                path = project.joinpath(*name.parts)
                if info.is_dir():
                    path.mkdir(parents=True, exist_ok=True)
                else:
                    path.parent.mkdir(parents=True, exist_ok=True)
                    with z.open(info) as src, path.open("xb") as dst:
                        shutil.copyfileobj(src, dst)
        for target in ("src/m85", "src/game", "metadata/level2_functions.json",
                       "metadata/level2_symbols.json"):
            if not (project / target).exists():
                raise ValueError(f"Missing input {target}")
        shutil.copyfile(assembler, root / "uasm64.exe")
        identity = {"source_archive_sha256": digest(archive),
                    "uasm_sha256": digest(root / "uasm64.exe")}
        (root / "inputs.json").write_text(json.dumps(identity, indent=2) + "\n",
                                          encoding="utf-8")
        root.rename(destination)
    finally:
        if root.exists():
            shutil.rmtree(root)
    return destination / "project", destination / "uasm64.exe"


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--source-zip", required=True, type=Path)
    parser.add_argument("--uasm", required=True, type=Path)
    parser.add_argument("--destination", required=True, type=Path)
    args = parser.parse_args()
    project, assembler = stage(args.source_zip, args.uasm, args.destination)
    print(f"Project: {project}\nAssembler: {assembler}")

