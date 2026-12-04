"""Give the legacy compiler the same DOS paths and child environment on every build."""
import contextlib
import ctypes
from ctypes import wintypes
import os
import re
from pathlib import Path
import shutil
import tempfile

import source_layout as sources


# A fixed drive is needed even with relative source arguments: VC6 looks up its
# absolute working directory. Never substitute a different drive on collision.
DRIVE = 'R:'
ROOT = Path(DRIVE + '\\')
PROFILE = 'vc6-dos-view-v5'


@contextlib.contextmanager
def mapped_root(stage):
    """Serialize cooperating users of this drive; remove only our exact mapping."""
    kernel = ctypes.WinDLL('kernel32', use_last_error=True)
    create = kernel.CreateMutexW
    create.argtypes = [ctypes.c_void_p, wintypes.BOOL, wintypes.LPCWSTR]
    create.restype = wintypes.HANDLE
    wait = kernel.WaitForSingleObject
    wait.argtypes = [wintypes.HANDLE, wintypes.DWORD]
    wait.restype = wintypes.DWORD
    release = kernel.ReleaseMutex
    release.argtypes = [wintypes.HANDLE]
    close = kernel.CloseHandle
    close.argtypes = [wintypes.HANDLE]
    query = kernel.QueryDosDeviceW
    query.argtypes = [wintypes.LPCWSTR, wintypes.LPWSTR, wintypes.DWORD]
    define = kernel.DefineDosDeviceW
    define.argtypes = [wintypes.DWORD, wintypes.LPCWSTR, wintypes.LPCWSTR]

    # RAW_TARGET_PATH and NO_BROADCAST_SYSTEM. EXACT_MATCH_ON_REMOVE prevents
    # accidentally taking down a network drive or another program's mapping.
    flags = 0x1 | 0x8
    target = str(stage.resolve())
    if target.startswith('\\\\'):
        target = 'UNC\\' + target[2:]
    target = '\\??\\' + target
    mutex = create(None, False, r'Local\RA2_GAME_VC6_R_DRIVE')
    if not mutex:
        raise ctypes.WinError(ctypes.get_last_error())
    try:
        # Interruptible wait. If a previous owner died, the drive check below
        # still refuses to use any pre-existing mapping, including a stale one.
        while True:
            result = wait(mutex, 500)
            if result in (0, 0x80):
                break
            if result != 0x102:
                raise ctypes.WinError(ctypes.get_last_error())
        try:
            target_buf = ctypes.create_unicode_buffer(32768)
            if query(DRIVE, target_buf, len(target_buf)):
                raise SystemExit(f'compiler view requires a free {DRIVE} drive (currently {target_buf.value})')
            if ctypes.get_last_error() != 2:
                raise ctypes.WinError(ctypes.get_last_error())
            if not define(flags, DRIVE, target):
                raise ctypes.WinError(ctypes.get_last_error())
            try:
                if not ROOT.samefile(stage):
                    raise SystemExit(f'{DRIVE} does not resolve to the private compiler directory')
                yield ROOT
            finally:
                if not define(flags | 0x2 | 0x4, DRIVE, target):
                    raise ctypes.WinError(ctypes.get_last_error())
        finally:
            release(mutex)
    finally:
        close(mutex)


def copy_source(src, dst, unit):
    # Normalize only compiler input text. Preserve all other files verbatim.
    src = Path(src)
    if src.suffix.lower() in {'.c', '.cpp', '.h', '.hh', '.hpp', '.inc', '.asm'}:
        data = src.read_bytes()
        data = data.replace(b'\r\n', b'\n')
        # VC6 can change RTTI section order when a comment shifts the source.
        # Omit the split module's introductory note only in this DOS snapshot.
        if src.suffix.lower() == '.cpp' and data.startswith(b'// RA2 1.001 module '):
            note, blank, body = data.partition(b'\n\n')
            if blank and all(line.startswith(b'//') for line in note.splitlines()):
                data = body
        if unit == 'src/game/unnamed/TU_75F270.cpp':
            # VC6 uses the literal include argument when choosing RTTI section
            # order. Restore the relative paths from this historical layout.
            for header in (b'surface.h', b'blit.h'):
                data = re.sub(rb'(?m)^([ \t]*#[ \t]*include[ \t]+)"' + re.escape(header) + b'"',
                              rb'\1"../' + header.upper() + b'"', data)
        Path(dst).write_bytes(data)
    else:
        shutil.copyfile(src, dst)


@contextlib.contextmanager
def compiler_view(repo, build, vc6, uasm):
    source = repo / 'src'
    if build.resolve().is_relative_to(source.resolve()):
        raise SystemExit('the build output must be outside src for the compiler source snapshot')
    # Place both sides of object renames on the actual output volume. A normal
    # exit, exception, or keyboard interrupt releases the drive before cleanup.
    with tempfile.TemporaryDirectory(prefix='vc6-view-', dir=build) as tmp:
        stage = Path(tmp)
        with mapped_root(stage) as root:
            (stage / 'repo').mkdir()
            for file in source.rglob('*'):
                if not file.is_file() or file.suffix.lower() in {'.md', '.json', '.rc'}:
                    continue
                key = file.relative_to(repo).as_posix()
                target = stage / 'repo' / sources.compiler_path(key)
                target.parent.mkdir(parents=True, exist_ok=True)
                copy_source(file, target, key)
            for path in ('VC98/BIN', 'COMMON/MSDEV98/BIN', 'VC98/INCLUDE', 'VC98/ATL/INCLUDE'):
                shutil.copytree(vc6 / path, stage / 'vc6' / path)
            shutil.copyfile(uasm, stage / 'uasm.exe')
            (stage / 'obj').mkdir()
            (stage / 'temp').mkdir()
            yield root, stage


def compiler_environment(vc6, temp):
    # Only the Windows installation location comes from the machine. Keep PATH
    # limited to the hash-checked kit; CL/_CL_/INCLUDE/LINK cannot leak in.
    return {
        'SystemRoot': os.environ['SystemRoot'],
        'PATH': os.pathsep.join(str(vc6 / p) for p in ('VC98/BIN', 'COMMON/MSDEV98/BIN')),
        'INCLUDE': os.pathsep.join(str(vc6 / p) for p in ('VC98/INCLUDE', 'VC98/ATL/INCLUDE')),
        'LIB': str(vc6 / 'VC98/LIB'),
        'TMP': str(temp),
        'TEMP': str(temp),
    }



@contextlib.contextmanager
def linker_view(build, vc6, env):
    """Keep the resource temporary name and archive paths in CodeView independent of the checkout."""
    lib = build / 'temp' / 'vc6-lib'
    lib.mkdir()
    try:
        shutil.copytree(vc6 / 'VC98' / 'LIB', lib, dirs_exist_ok=True)
        with mapped_root(build.parent) as root:
            work = root / build.name
            temp = work / 'temp'
            yield work, dict(env, LIB=str(temp / lib.name), TMP=str(temp), TEMP=str(temp))
    finally:
        shutil.rmtree(lib)
