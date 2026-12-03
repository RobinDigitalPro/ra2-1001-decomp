# Retail code order by current translation unit

794 runs, 499 translation units, 102 units in multiple runs. Alignment fill does not break a run. Other unattributed code breaks a run.

The JSON records each named function in retail address order. Inline and template selection can fragment these runs. Original module boundaries, source declaration order and alternative COMDAT providers require independent object evidence.

| Current TU | Runs |
|---|---:|
| src/m85/src/netshare.cpp | 17 |
| src/ra2/netshare.cpp | 17 |
| src/ra2/WDTSel.cpp | 12 |
| src/ra2/MPCoop.cpp | 12 |
| src/m85/src/mpcoop.cpp | 12 |
| src/m85/src/wdtsel.cpp | 11 |
| src/m85/src/mouse.cpp | 9 |
| src/m85/src/netdlg2.cpp | 8 |
| src/ra2/netdlg2.cpp | 8 |
| src/m85/src/map.cpp | 7 |
| src/ra2/Super.CPP | 7 |
| src/m85/src/super.cpp | 7 |
| src/ra2/unnamed/TU_4D2270.cpp | 7 |
| src/ra2/UICmnds.cpp | 7 |
| src/ra2/unnamed/TU_75F270.cpp | 7 |
| src/ra2/unnamed/BitFont.cpp | 6 |
| src/m85/src/uicmnds.cpp | 6 |
| src/m85/src/xsurface.cpp | 6 |
| src/m85/src/progress.cpp | 5 |
| src/m85/src/init.cpp | 5 |
| src/m85/src/aircraft.cpp | 5 |
| src/m85/src/bitfont.cpp | 5 |
| src/m85/src/mpfreeforall.cpp | 4 |
| src/m85/src/smudtype.cpp | 4 |
| src/m85/src/modemhst.cpp | 4 |
| src/ra2/ModemHst.cpp | 4 |
| src/ra2/unnamed/BitText.cpp | 4 |
| src/ra2/Init.CPP | 4 |
| src/m85/src/anim.cpp | 4 |
| src/ra2/unnamed/TU_67D300.cpp | 4 |
| src/m85/src/bittext.cpp | 4 |
| src/ra2/ToolTip.cpp | 4 |
| src/ra2/unnamed/TU_6166B0.cpp | 4 |
| src/m85/src/building.cpp | 4 |
| src/m85/src/display.cpp | 4 |
| src/m85/src/queue.cpp | 3 |
| src/ra2/LdPrgMgr.cpp | 3 |
| src/m85/src/wdtconflict.cpp | 3 |
| src/ra2/Ion.cpp | 3 |
| src/ra2/MPBattle.cpp | 3 |
| src/m85/src/wdtterr.cpp | 3 |
| src/m85/src/tooltip.cpp | 3 |
| src/m85/src/radar.cpp | 3 |
| src/ra2/NullMgr.CPP | 3 |
| src/ra2/coopcamp.cpp | 3 |
| src/ra2/unnamed/TU_42FD50.cpp | 3 |
| src/m85/src/mschoice.cpp | 3 |
| src/ra2/PhoneEd.cpp | 3 |
| src/ra2/Egos.CPP | 3 |
| src/m85/src/ldprgmgr.cpp | 3 |
| src/m85/src/_logic.cpp | 3 |
| src/m85/src/ion.cpp | 3 |
| src/ra2/WDTTerr.cpp | 3 |
| src/ra2/unnamed/TU_714AB0.cpp | 3 |
| src/ra2/unnamed/TU_410A40.cpp | 3 |
| src/m85/src/options.cpp | 3 |
| src/m85/src/coopcamp.cpp | 3 |
| src/m85/src/atracker.cpp | 3 |
| src/m85/src/ccini.cpp | 3 |
| src/m85/src/bfiofile2.cpp | 3 |
| src/ra2/unnamed/TU_6E2F80.cpp | 2 |
| src/ra2/Options.CPP | 2 |
| src/ra2/SerialEd.cpp | 2 |
| src/ra2/SendFile.CPP | 2 |
| src/ra2/Power.CPP | 2 |
| src/ra2/Multiplayer.cpp | 2 |
| src/ra2/ModemGst.cpp | 2 |
| src/m85/src/_astar2.cpp | 2 |
| src/m85/src/rules.cpp | 2 |
| src/m85/src/wonline.cpp | 2 |
| src/m85/src/_rtti.cpp | 2 |
| src/m85/src/abstract.cpp | 2 |
| src/m85/src/abuffer.cpp | 2 |
| src/m85/src/ahandle.cpp | 2 |
| src/m85/src/aitrig.cpp | 2 |
| src/m85/src/animtype.cpp | 2 |
| src/m85/src/bounce.cpp | 2 |
| src/m85/src/bullet.cpp | 2 |
| src/m85/src/drive.cpp | 2 |
| src/m85/src/droppod.cpp | 2 |
| src/m85/src/dropship.cpp | 2 |
| src/m85/src/egos.cpp | 2 |
| src/m85/src/event.cpp | 2 |
| src/m85/src/fly.cpp | 2 |
| src/ra2/Beacon.CPP | 2 |
| src/m85/src/grphmenu.cpp | 2 |
| src/m85/src/hover.cpp | 2 |
| src/m85/src/infatype.cpp | 2 |
| src/m85/src/mapgen.cpp | 2 |
| src/m85/src/nullmgr.cpp | 2 |
| src/m85/src/ownrdraw.cpp | 2 |
| src/m85/src/phoneed.cpp | 2 |
| src/m85/src/quat.cpp | 2 |
| src/ra2/WOLPersonaInformation.cpp | 2 |
| src/m85/src/score.cpp | 2 |
| src/m85/src/sendfile.cpp | 2 |
| src/m85/src/taction.cpp | 2 |
| src/m85/src/unit.cpp | 2 |
| src/m85/src/wdtcampaign.cpp | 2 |
| src/m85/src/wdtmap.cpp | 2 |
| src/m85/src/houstype.cpp | 2 |
| src/ra2/WorldDom.cpp | 2 |

## Raw-object and linked-provider evidence

The object section index and symbol offset resolve all 17,891 source claims in the fresh build. There are 1,002 competing pick-any keys. Within 231 translation units there are 82,533 inverted function pairs and 609 descending adjacent pairs. A source split requires independent evidence because merged paths, templates and first-provider selection can produce the same pattern.

The earliest defining object differs from the metadata owner on 233 rows. The linked provider differs from that owner on 226 paired rows. Four unpaired or folded rows were excluded. Three raw-first providers differ from the selected provider: BitText, SuperClass and Territory scalar deleting destructors. In all three cases the existing pickfix receipt records a different-size competing body.

Two examples illustrate why the lowest claimed RVA is a poor placement key. In animtype.cpp, header pick-anys occur at 0x1980 and 0x19a0. Its first noncompeting claim is at 0x24c40 and the explicit constructor is at 0x24e30. In ahandle.cpp, DebugString at 0x68f0 is a pick-any. The initializer at 0x11400 and Timer_Callback_Audio_Handler at 0x11420 belong to this unit.

The strongest adjacent same-stem clusters spanning multiple present-day TUs include netshare (34 runs, 138 claims), mpcoop (22 runs, 98 claims), and wdtsel (21 runs, 67 claims). These clusters identify candidates for source review. No supplied original object manifest certifies historical TU boundaries.
