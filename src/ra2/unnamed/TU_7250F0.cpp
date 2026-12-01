// unidentified translation unit (GAMECONST.H initializers at 0x3250f0) (level-2 reconstruction of GAME.EXE 1.001)
// Inferred content: WorldDominationTour::State (RTTI .?AVState@WorldDominationTour@@, vtable 0x79a25c,
// size 0x14), the owner of every territory at one stage of a World Domination Tour campaign, taken
// from the shared WDTState. The original file name is unknown; class names come from RTTI, all
// other names are provisional.
//
// TU boundary: the 16-byte zeroing initializer 0x3250d0 (.bss 0xb0d440, directly before this file's
// GAMECONST data 0xb0d450..0xb0d47c) starts the file, followed by the GAMECONST initializers
// 0x3250f0..0x3252a0; the code runs from 0x3252c0 to 0x325544. The zeroing initializer 0x325550
// (.bss 0xb0d4b8, directly before WDTTerr.cpp's GAMECONST data 0xb0d4c8..) starts WDTTerr.cpp.
#include "../RECT.H"
static RectangleStruct const ZeroRectA(0, 0, 0, 0);
#include "../GAMECONST.H"

// ---- local declarations (to be moved to headers by the integrator) ----
#include <stddef.h>

// RTTI .?AVReferenceCounted@@, vtable 0x793cd4.
class ReferenceCounted {
public:
    ReferenceCounted() : ReferenceCount(0) {}
    virtual ~ReferenceCounted();                 // 0x230cb0 (deleting 0x230cf0)
    virtual bool Is_Kind(int kind) const;        // 0x230ce0
    virtual void Release();                      // 0x230cc0
    void Add_Ref() { ++ReferenceCount; }
    int ReferenceCount;
};

// RTTI .?AVrc_ptr_base@@, vtable 0x793ccc.
class rc_ptr_base {
public:
    rc_ptr_base();                               // 0x230a80
    rc_ptr_base(ReferenceCounted * pointer);     // 0x230a90
    rc_ptr_base(rc_ptr_base const & other);      // 0x230b00
    virtual ~rc_ptr_base();                      // 0x230ab0 (deleting 0x230b20)
    void Assign(void * pointer);              // 0x230ad0
protected:
    ReferenceCounted * Pointer;
};

template<class T>
class rc_ptr : public rc_ptr_base {
public:
    rc_ptr() {}
    rc_ptr(T * pointer) { Assign(pointer); }
    rc_ptr(rc_ptr<T> const & other) { Assign(other.Pointer); }
    virtual ~rc_ptr() {}
    T * Get() const { return (T *)Pointer; }
    T * operator -> () const { if (Pointer != NULL && Pointer != NULL) { /* nothing in release */ } return (T *)Pointer; }   // the m85 rcptr.h form (merge2: Owner_Of matches only so)
    T * operator -> ();
};

template<class T>
T * rc_ptr<T>::operator -> ()
{
    if (Pointer != NULL) {
        return (T *)Pointer;
    }
    return NULL;
}

// RTTI .?AVWDTState@@, vtable 0x79a198. Only the fields used here are named.
class WDTState : public ReferenceCounted {
public:
    enum State { UNASSIGNED = -1, CONTESTED, GDI, NOD };   // owner codes (m85 wdtnet.h, merge2)
    char * ShortDescriptionLabel;    // +08
    char * LongDescriptionLabel;     // +0C
    char * CampaignName;             // +10
    bool IsEnabled;                  // +14
    int CampaignID;                  // +18
    int Unknown1C;                   // +1C
    unsigned NumTerritories;         // +20
    unsigned StageCount;             // +24
    char Unknown28[0x44 - 0x28];     // +28
    unsigned char ** StageOwners;    // +44 (per stage: one owner code per territory)
};

namespace WorldDominationTour {

// RTTI .?AVState@WorldDominationTour@@, vtable 0x79a25c, size 0x14.
class State : public ReferenceCounted {
public:
    State();                                                                   // 0x3253b0
    State(rc_ptr<WDTState> const & state, unsigned stage);                     // 0x3253f0
    virtual ~State();                                                          // 0x3254a0 (deleting 0x325510)

    static rc_ptr<State> Create(rc_ptr<WDTState> const & state, unsigned stage);   // 0x3252c0
    static rc_ptr<State> Create();                                             // 0x325350

    int Owner_Of(unsigned int terr) const;    // 0x325450 (m85 wdtnet.h name; body moved from src/m85/src/wdtstate.cpp, merge2)
    int Count_Owned(int side) const;                                     // 0x3254c0
    bool Is_Valid() const { return TourState.Get() != NULL && Owners != NULL; }

    rc_ptr<WDTState> TourState;      // +08
    unsigned char * Owners;          // +10 (owner code per territory: 0, 1 or 2)
};

}
// ---- end of local declarations ----

using namespace WorldDominationTour;

// 0x3252c0
rc_ptr<State> State::Create(rc_ptr<WDTState> const & state, unsigned stage)
{
    return rc_ptr<State>(new State(state, stage));
}

// 0x325350
rc_ptr<State> State::Create()
{
    return rc_ptr<State>(new State());
}

// 0x3253b0
State::State() :
    Owners(NULL)
{
}

// 0x3253f0
State::State(rc_ptr<WDTState> const & state, unsigned stage) :
    TourState(state),
    Owners(NULL)
{
    if (TourState.Get() != NULL && stage < TourState.Get()->StageCount) {
        Owners = TourState.Get()->StageOwners[stage];
    }
}

// 0x325450
// level-2 1.001: MERGED (merge2) from src/m85/src/wdtstate.cpp, verbatim (it replaces the unclaimed same-body Get_Owner)
/// <summary>
/// Fetches who holds a territory in this snapshot.
/// This routine is used by the tour map display to color each territory according to the
/// side that owned it at the moment the snapshot was taken.
/// </summary>
/// <param name="terr">Index of the territory to examine.</param>
/// <returns>Returns with the owning side of that territory. A territory nobody has claimed
/// yet, or an index this snapshot cannot answer for, comes back as 0.</returns>
int State::Owner_Of(unsigned int terr) const // RA2: what the snapshot records for a territory: 1 (disputed), 2 and 3 (the two sides) for the bytes 0 to 2, 0 for anything else (0x00730890)
{
	if (TourState.Get() != NULL && Owners != NULL && terr < TourState->NumTerritories) { // RA2: as above
		switch (Owners[terr]) { // RA2: as above
			case WDTState::CONTESTED: // RA2: as above
				return(1); // RA2: as above
			case WDTState::GDI: // RA2: as above
				return(2); // RA2: as above
			case WDTState::NOD: // RA2: as above
				return(3); // RA2: as above
		}
	}
	return(0); // RA2: as above
}

// 0x3254a0
State::~State()
{
}

// 0x3254c0
int State::Count_Owned(int side) const
{
    if (Is_Valid()) {
        int score = 0;
        unsigned char const * owner = Owners;
        unsigned count = TourState->NumTerritories;
        while (count--) {
            switch (*owner++) {
                case 1:
                    if (side == 2) {
                        ++score;
                    }
                    break;
                case 2:
                    if (side == 3) {
                        ++score;
                    }
                    break;
            }
        }
        return score;
    }
    return 0;
}
