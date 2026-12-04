"""Source discovery and VC6 settings for the retail build and its COFF tools."""
from pathlib import Path, PurePosixPath


CODE_DIRS = ('src/m85/src', 'src/game', 'src/game/unnamed', 'src/game/templates')
ASM_DIRS = ('src/game/asm', 'src/m85/src/asm')
DATA_DIR = 'src/game/data'

# Named modules using reconstructed declarations in addition to *_extended.cpp.
# Unnamed modules and templates also use these headers. All other C/C++ inputs use
# the Westwood declarations, including headers retained in the vendor tree.
RECONSTRUCTED_MODULES = frozenset({
    'abstype.cpp', 'beacon.cpp', 'campscor.cpp', 'connect.cpp', 'conquer.cpp', 'control.cpp',
    'coopcamp.cpp', 'directx_guids.cpp', 'ending.cpp', 'gamedlg.cpp', 'gauge.cpp',
    'gdlgsupp.cpp', 'link.cpp', 'linkextras.cpp', 'linkglobals.cpp', 'mapsel.cpp',
    'mpbattle.cpp', 'mplayer.cpp', 'mpobserver.cpp', 'mpscore.cpp', 'mpsiegeteam.cpp',
    'netdlg.cpp', 'netshare_ui.cpp', 'nulldlg.cpp', 'pipe.cpp', 'pixelfx.cpp', 'pkpipe.cpp',
    'pkstraw.cpp', 'shapebtn.cpp', 'slider.cpp', 'toggle.cpp', 'txtbuttn.cpp',
    'wdtgameoptions.cpp', 'wdtprops.cpp',
})


def tree_tus(root):
    units = []
    for directory in CODE_DIRS + ASM_DIRS:
        folder = Path(root) / directory
        extensions = ('.asm',) if directory in ASM_DIRS else ('.c', '.cpp')
        if not folder.is_dir():
            continue
        for file in sorted(folder.iterdir(), key=lambda entry: entry.name):
            if file.suffix.lower() not in extensions or not file.is_file():
                continue
            units.append(directory + '/' + file.name)
    return units


def reconstructed_headers(tu):
    path = PurePosixPath(tu)
    return (tu.startswith(('src/game/unnamed/', 'src/game/templates/'))
            or (path.parent.as_posix() == 'src/game'
                and (path.name.endswith('_extended.cpp') or path.name in RECONSTRUCTED_MODULES)))


def inc_dirs(tu):
    if tu.lower().endswith('.asm'):
        return [PurePosixPath(tu).parent.as_posix()]
    if reconstructed_headers(tu):
        return ['src/game/include/reconstructed']
    return ['src/game', 'src/m85/src', DATA_DIR, 'src/game/include', 'src/m85/include']


def cpp_flags(tu):
    return [] if reconstructed_headers(tu) else ['-DWIN32', '-W0']

# VC6 can choose a different COMDAT/RTTI section order when the spelling of
# a source, include folder or /Fo argument changes. These paths exist only
# in the temporary compiler snapshot. Input files always come from src/game
# or src/m85 in the checkout. Preserve case as passed on the CL command line.
RECONSTRUCTED_SPELLINGS = {
    "abstract_extended.cpp": "Abstract.cpp",
    "abstype.cpp": "AbsType.cpp",
    "beacon.cpp": "Beacon.CPP",
    "bitfont_extended.cpp": "unnamed/BitFont.cpp",
    "campscor.cpp": "CampScor.cpp",
    "connect.cpp": "Connect.CPP",
    "conquer.cpp": "Conquer.CPP",
    "control.cpp": "CONTROL.CPP",
    "dropship_extended.cpp": "Dropship.cpp",
    "ending.cpp": "Ending.cpp",
    "event_extended.cpp": "Event.CPP",
    "gadget_extended.cpp": "GADGET.CPP",
    "gamedlg.cpp": "GameDlg.CPP",
    "gauge.cpp": "GAUGE.CPP",
    "gdlgsupp.cpp": "GDlgSupp.cpp",
    "include/reconstructed/abstract.h": "ABSTRACT.H",
    "include/reconstructed/abstype.h": "ABSTYPE.H",
    "include/reconstructed/blit.h": "BLIT.H",
    "include/reconstructed/buffer.h": "BUFFER.H",
    "include/reconstructed/ccfile.h": "CCFILE.H",
    "include/reconstructed/ccini.h": "CCINI.H",
    "include/reconstructed/com.h": "COM.H",
    "include/reconstructed/coord.h": "COORD.H",
    "include/reconstructed/crc.h": "CRC.H",
    "include/reconstructed/fastmath.h": "FASTMATH.H",
    "include/reconstructed/fixstr.h": "FIXSTR.H",
    "include/reconstructed/gameconst.h": "GAMECONST.H",
    "include/reconstructed/noinit.h": "NOINIT.H",
    "include/reconstructed/osver.h": "OSVER.H",
    "include/reconstructed/point.h": "POINT.H",
    "include/reconstructed/rect.h": "RECT.H",
    "include/reconstructed/scenario.h": "SCENARIO.H",
    "include/reconstructed/strtable.h": "STRTABLE.H",
    "include/reconstructed/surface.h": "SURFACE.H",
    "include/reconstructed/swizzle.h": "SWIZZLE.H",
    "include/reconstructed/vector.h": "VECTOR.H",
    "init_extended.cpp": "Init.CPP",
    "ion_extended.cpp": "Ion.cpp",
    "ldprgmgr_extended.cpp": "LdPrgMgr.cpp",
    "link.cpp": "LINK.CPP",
    "linkextras.cpp": "LinkExtras.cpp",
    "linkglobals.cpp": "LinkGlobals.cpp",
    "mapsel.cpp": "MapSel.CPP",
    "modemgst_extended.cpp": "ModemGst.cpp",
    "modemhst_extended.cpp": "ModemHst.cpp",
    "mpbattle.cpp": "MPBattle.cpp",
    "mpcoop_extended.cpp": "MPCoop.cpp",
    "mplayer.cpp": "MPLayer.CPP",
    "mpobserver.cpp": "MPObserver.cpp",
    "mpscore.cpp": "MPScore.cpp",
    "mpsiegeteam.cpp": "MPSiegeTeam.cpp",
    "multiplayer_extended.cpp": "Multiplayer.cpp",
    "netdlg.cpp": "NetDlg.CPP",
    "netdlg2_extended.cpp": "netdlg2.cpp",
    "netshare_ui.cpp": "netshare.cpp",
    "nulldlg.cpp": "NullDlg.CPP",
    "nullmgr_extended.cpp": "NullMgr.CPP",
    "options_extended.cpp": "Options.CPP",
    "phoneed_extended.cpp": "PhoneEd.cpp",
    "pipe.cpp": "PIPE.CPP",
    "pixelfx.cpp": "PIXELFX.CPP",
    "pkpipe.cpp": "PKPIPE.CPP",
    "pkstraw.cpp": "PKSTRAW.CPP",
    "power_extended.cpp": "Power.CPP",
    "restate_extended.cpp": "Restate.cpp",
    "sendfile_extended.cpp": "SendFile.CPP",
    "serialed_extended.cpp": "SerialEd.cpp",
    "shapebtn.cpp": "SHAPEBTN.CPP",
    "skirmish_extended.cpp": "Skirmish.cpp",
    "slider.cpp": "SLIDER.CPP",
    "super_extended.cpp": "Super.CPP",
    "toggle.cpp": "TOGGLE.CPP",
    "tooltip_extended.cpp": "ToolTip.cpp",
    "txtbuttn.cpp": "TXTBUTTN.CPP",
    "uicmnds_extended.cpp": "UICmnds.cpp",
    "unnamed/TU_42F100.cpp": "unnamed/BFIOFILE.CPP",
    "wdtgameoptions.cpp": "WDTGameOptions.cpp",
    "wdtprops.cpp": "WDTProps.cpp",
    "wdtsel_extended.cpp": "WDTSel.cpp",
    "wdtterr_extended.cpp": "WDTTerr.cpp",
    "wolpersonainformation_extended.cpp": "WOLPersonaInformation.cpp",
    "worlddom_extended.cpp": "WorldDom.cpp"
}

def compiler_path(key):
    path = PurePosixPath(key)
    if not key.startswith('src/game/'):
        return path.as_posix()
    name = path.name
    relative = key[len('src/game/'):]
    if relative in RECONSTRUCTED_SPELLINGS:
        return 'src/ra2/' + RECONSTRUCTED_SPELLINGS[relative]
    if relative.startswith('include/reconstructed/'):
        return 'src/ra2/' + name
    if relative.startswith('include/'):
        return 'src/m85/' + relative
    if relative.startswith(('unnamed/', 'templates/')):
        return 'src/ra2/' + relative
    if reconstructed_headers(key):
        return 'src/ra2/' + name
    if relative.startswith('data/'):
        folder = 'src/m85/src/' if path.suffix.lower() == '.inc' else 'src/m85/src/retail_data/'
        return folder + name
    if relative.startswith('asm/'):
        return 'src/m85/src/' + relative
    return 'src/m85/src/' + name


def compiler_includes(key):
    path = compiler_path(key)
    if path.lower().endswith('.asm'):
        return [PurePosixPath(path).parent.as_posix()]
    if path.startswith('src/m85/'):
        return ['src/m85/src', 'src/m85/include']
    return ['src/ra2']


def compiler_object(key):
    path = compiler_path(key)
    name = PurePosixPath(path).stem + '.obj'
    if path.lower().endswith('.asm'):
        return 'asm_' + name
    return 'm85_' + name if path.startswith('src/m85/') else name
