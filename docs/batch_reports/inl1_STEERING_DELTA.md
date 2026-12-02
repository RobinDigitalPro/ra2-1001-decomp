# inl1 STEERING delta (2026-12-02)

Counted: lines containing `level-2 1.001: STEERING` (STEERING and STEERING-COUNT) in inl1/base (P copy) and inl1/tree (after this batch); tools/inventory.py.

| | lines |
|---|---|
| before (P) | 149 |
| after (batch) | 131 |
| removed | 18 |
| added | 0 |

By category (tools/inventory.py): before {'LOCAL': 25, 'HDRSEL': 9, 'TWIN': 7, 'PTR': 19, 'CONV': 14, 'BUDGET': 20, 'OTHER': 55}; after {'LOCAL': 20, 'HDRSEL': 9, 'TWIN': 7, 'PTR': 16, 'CONV': 4, 'BUDGET': 20, 'OTHER': 55}.

## Per file (files that changed)

| file | before | after |
|---|---|---|
| src/m85/src/building.cpp | 5 | 2 |
| src/m85/src/egos.cpp | 1 | 0 |
| src/m85/src/getcpu.cpp | 1 | 0 |
| src/m85/src/mech.cpp | 3 | 0 |
| src/m85/src/particle.cpp | 5 | 0 |
| src/m85/src/radbeam.cpp | 2 | 0 |
| src/m85/src/strtable.cpp | 2 | 1 |
| src/m85/src/wdtmap.cpp | 3 | 1 |

## Removed lines (text as in P)

- src/m85/src/building.cpp:3342 [CONV, DirType::Direction(Cell,Cell) / As_Facing] `FacingType facing = DirType().Direction(Get_Cell(), target).As_Facing(); // level-2 1.001: STEERING keep the shipyard heading in the member result until conversion`
- src/m85/src/building.cpp:3495 [CONV, Coord(Cell,int) / ::Direction] `Coord const & exitcellcoord = Coord(exitcell, 0); // level-2 1.001: STEERING bind the direction coordinate for its full local lifetime to preserve other function relocati`
- src/m85/src/building.cpp:6552 [LOCAL, ::Direction(Coord,Coord)] `// level-2 1.001: STEERING (kind 1) file-local copy of ::Direction(Coord,Coord) for Mission_Missile's yaw: one copy tuple fewer keeps`
- src/m85/src/egos.cpp:263 [LOCAL, EgoClass::Scroll] `if (line->YPos < -20) { // level-2 1.001: STEERING retain the two return paths of EgoClass::Scroll`
- src/m85/src/getcpu.cpp:168 [PTR, Get_CPU_Type] `int (* classify)(void) = Get_CPU_Type; int type = classify(); // level-2 1.001: STEERING function-pointer local: the executable calls Get_CPU_Type (0x4D2130) out of line `
- src/m85/src/mech.cpp:261 [CONV, TubeClass::Get_Exit / Coord(Cell,int)] `HeadToCoord = Coord(Cell(tubeptr->Exit), 0); // level-2 1.001: STEERING keep a separate exit cell for the coordinate conversion`
- src/m85/src/mech.cpp:267 [CONV, TubeClass::Enter / Cell(TPoint2D)] `TPoint2D<short> const & enter = tubeptr->Enter; // level-2 1.001: STEERING use the entrance point to construct the two cell operands (structural: count-neutral pair gauge`
- src/m85/src/mech.cpp:270 [CONV, Adjacent_Cell(Cell,FacingType) / Coord(Cell)] `Coord offset = Map[Adjacent_Cell(Cell(enter), tubeptr->Dirs[0])].Cell_Coord() - Coord(Cell(enter)); // level-2 1.001: STEERING form the entrance offset before adding the `
- src/m85/src/particle.cpp:460 [LOCAL, Ballistic_Move (spark copy)] `// level-2 1.001: STEERING isolate spark stack allocation while retaining the shared gas implementation.`
- src/m85/src/particle.cpp:491 [CONV, Ballistic_Move (spark copy)] `// level-2 1.001: STEERING preserve the obstruction result through both building checks.`
- src/m85/src/particle.cpp:518 [CONV, Vector3 operator*=] `vec *= elasticity; // level-2 1.001: STEERING preserve the original vector scale call for unit elasticity.`
- src/m85/src/particle.cpp:538 [CONV, Coord(int,int,int)] `coord = Coord(coord.X, coord.Y, coord.Z); // level-2 1.001: STEERING reconstruct the current position before the ballistic step to retain both Coord calls.`
- src/m85/src/particle.cpp:542 [CONV, Ballistic_Move (spark copy)] `// level-2 1.001: STEERING keep the obstruction result in caller-owned storage.`
- src/m85/src/radbeam.cpp:306 [LOCAL, Pulse_Elevation] `static inline int Pulse_Elevation(double base, double offset) // level-2 1.001: STEERING Stage the sum before truncation to reproduce the pulse instruction schedule.`
- src/m85/src/radbeam.cpp:332 [CONV, Coord operator+ (RadBeam Next)] `Coord const &origin = Source; // level-2 1.001: STEERING Keep the source operand in the reference's register when forming Next (structural: count-neutral pair gauge negat`
- src/m85/src/strtable.cpp:444 [LOCAL, Collapse_White_Space] `// level-2 1.001: STEERING expand white-space collapse at this reader without changing its other caller.`
- src/m85/src/wdtmap.cpp:228 [PTR, Map::Get_Drawer] `ConvertClass * (Map::* get_drawer)(Wstring const &) = &Map::Get_Drawer; drawer = (this->*get_drawer)(value); // level-2 1.001: STEERING member-pointer local: Get_Drawer o`
- src/m85/src/wdtmap.cpp:285 [PTR, Map::Get_Drawer] `ConvertClass * (Map::* get_drawer)(Wstring const &) = &Map::Get_Drawer; anim_drawer = (this->*get_drawer)(palette); // level-2 1.001: STEERING as above // RA2: as above`

No STEERING, STEERING-COUNT or COUNT ANCHOR line was added. Comment-only relabel: egos.cpp (Westwood EgoClass::Scroll text, EA Red Alert CODE/EGOS.CPP).
Also removed without a STEERING label: particle.cpp Ballistic_Step and bounce.cpp's Ballistic_Move copy (one body now in the new
src/m85/include/ballistic.h), mech.cpp's two named cell locals in Movement_AI, radbeam.cpp's INFERRED Pulse_Elevation helper,
strtable.cpp's `__forceinline` Collapse_Text_Line copy (its STEERING line is counted above), and the Distance_YZX use in unit.cpp /
ebolt.cpp. Details per helper: HELPERS.md.
