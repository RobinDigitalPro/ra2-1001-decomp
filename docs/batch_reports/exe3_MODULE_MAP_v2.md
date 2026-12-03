# Original module reconstruction

The starting map contains 794 runs, 499 attributed translation units and 102 units appearing in multiple runs. A gap can also reflect an alternate inline provider. Run counts alone do not prove module ownership.

BitText was compiled as one TU in retail definition order. Six claim owners moved to src/m85/src/bittext.cpp, bringing its total to fifteen. The ra2 deleting-destructor copy disappears, removing one pickfix entry. The initializer symbol is _$E19 at RVA 0x32130. See the trial and acceptance records for the status of this merge.

NetShare has 17 runs per twin and 138 claims. Its ra2 file redeclares partial layouts for SessionClass, RulesClass, IPXAddressClass and other types imported through real m85 headers. The next merge requires reconciling those declarations with the common headers and verifying every member offset. MPCoop also carries a different Session/IPX declaration set in a large existing function. Neither pair is identified as merged.

After the accepted six claim transfers, the same retail ledger gives 787 runs, 498 attributed TUs and 100 TUs with multiple runs. Merged BitText occupies 1 run(s).

| Remaining TU in multiple runs | Retail runs |
|---|---:|
| src/ra2/netshare.cpp | 17 |
| src/m85/src/netshare.cpp | 17 |
| src/ra2/MPCoop.cpp | 12 |
| src/m85/src/mpcoop.cpp | 12 |
| src/ra2/WDTSel.cpp | 12 |
| src/m85/src/wdtsel.cpp | 11 |
| src/m85/src/mouse.cpp | 9 |
| src/ra2/netdlg2.cpp | 8 |
| src/m85/src/netdlg2.cpp | 8 |
| src/ra2/unnamed/TU_4D2270.cpp | 7 |
| src/m85/src/map.cpp | 7 |
| src/ra2/Super.CPP | 7 |
| src/m85/src/super.cpp | 7 |
| src/ra2/UICmnds.cpp | 7 |
| src/ra2/unnamed/TU_75F270.cpp | 7 |
| src/ra2/unnamed/BitFont.cpp | 6 |
| src/m85/src/uicmnds.cpp | 6 |
| src/m85/src/xsurface.cpp | 6 |
| src/m85/src/aircraft.cpp | 5 |
| src/m85/src/bitfont.cpp | 5 |
| src/m85/src/init.cpp | 5 |
| src/m85/src/progress.cpp | 5 |
| src/m85/src/display.cpp | 4 |
| src/m85/src/anim.cpp | 4 |
| src/m85/src/building.cpp | 4 |
| src/ra2/Init.CPP | 4 |
| src/ra2/ModemHst.cpp | 4 |
| src/m85/src/modemhst.cpp | 4 |
| src/m85/src/mpfreeforall.cpp | 4 |
| src/ra2/unnamed/TU_6166B0.cpp | 4 |
| src/m85/src/smudtype.cpp | 4 |
| src/ra2/unnamed/TU_67D300.cpp | 4 |
| src/ra2/ToolTip.cpp | 4 |
| src/m85/src/atracker.cpp | 3 |
| src/m85/src/_logic.cpp | 3 |
| src/m85/src/coopcamp.cpp | 3 |
| src/ra2/unnamed/TU_410A40.cpp | 3 |
| src/ra2/unnamed/TU_42FD50.cpp | 3 |
| src/m85/src/bfiofile2.cpp | 3 |
| src/m85/src/ccini.cpp | 3 |
| src/m85/src/options.cpp | 3 |
| src/ra2/coopcamp.cpp | 3 |
| src/ra2/Egos.CPP | 3 |
| src/m85/src/queue.cpp | 3 |
| src/ra2/unnamed/TU_714AB0.cpp | 3 |
| src/m85/src/ion.cpp | 3 |
| src/ra2/Ion.cpp | 3 |
| src/ra2/LdPrgMgr.cpp | 3 |
| src/m85/src/ldprgmgr.cpp | 3 |
| src/ra2/MPBattle.cpp | 3 |
| src/m85/src/mschoice.cpp | 3 |
| src/m85/src/radar.cpp | 3 |
| src/ra2/NullMgr.CPP | 3 |
| src/ra2/PhoneEd.cpp | 3 |
| src/m85/src/tooltip.cpp | 3 |
| src/m85/src/wdtconflict.cpp | 3 |
| src/m85/src/wdtterr.cpp | 3 |
| src/ra2/WDTTerr.cpp | 3 |
| src/m85/src/animtype.cpp | 2 |
| src/m85/src/ahandle.cpp | 2 |
| src/m85/src/abstract.cpp | 2 |
| src/m85/src/aitrig.cpp | 2 |
| src/m85/src/_astar2.cpp | 2 |
| src/m85/src/_rtti.cpp | 2 |
| src/m85/src/grphmenu.cpp | 2 |
| src/m85/src/abuffer.cpp | 2 |
| src/m85/src/taction.cpp | 2 |
| src/m85/src/unit.cpp | 2 |
| src/ra2/Beacon.CPP | 2 |
| src/m85/src/bounce.cpp | 2 |
| src/m85/src/quat.cpp | 2 |
| src/m85/src/bullet.cpp | 2 |
| src/m85/src/dropship.cpp | 2 |
| src/m85/src/drive.cpp | 2 |
| src/m85/src/droppod.cpp | 2 |
| src/m85/src/egos.cpp | 2 |
| src/m85/src/event.cpp | 2 |
| src/m85/src/fly.cpp | 2 |
| src/m85/src/hover.cpp | 2 |
| src/m85/src/score.cpp | 2 |
| src/m85/src/houstype.cpp | 2 |
| src/m85/src/rules.cpp | 2 |
| src/m85/src/infatype.cpp | 2 |
| src/m85/src/mapgen.cpp | 2 |
| src/ra2/ModemGst.cpp | 2 |
| src/ra2/Multiplayer.cpp | 2 |
| src/m85/src/nullmgr.cpp | 2 |
| src/ra2/Options.CPP | 2 |
| src/m85/src/ownrdraw.cpp | 2 |
| src/m85/src/phoneed.cpp | 2 |
| src/ra2/Power.CPP | 2 |
| src/m85/src/sendfile.cpp | 2 |
| src/ra2/SendFile.CPP | 2 |
| src/ra2/SerialEd.cpp | 2 |
| src/ra2/unnamed/TU_6E2F80.cpp | 2 |
| src/m85/src/wdtcampaign.cpp | 2 |
| src/m85/src/wdtmap.cpp | 2 |
| src/ra2/WOLPersonaInformation.cpp | 2 |
| src/m85/src/wonline.cpp | 2 |
| src/ra2/WorldDom.cpp | 2 |

The WDTSel consolidation remains outside state1. After restoring the two campaign getter names, the remaining missing claim was the scalar deleting destructor of rc_ptr<WorldDominationTour::Conflict> at RVA 0x31c880. The adjacent retail claims point to wdtconflict.cpp as the next provider to investigate.
