// Retained scalar objects for the dropship screen and its two drawing helpers.

#define DROPSHIP_CONSTANT(type, name, value) extern "C" const type screen##name = value;
#include "../dropship_screen_constants.inc"
#undef DROPSHIP_CONSTANT

#define DROPSHIP_CONSTANT(type, name, value) extern "C" const type cost##name = value;
#include "../dropship_cost_constants.inc"
#undef DROPSHIP_CONSTANT

#define DROPSHIP_CONSTANT(type, name, value) extern "C" const type unit##name = value;
#include "../dropship_unit_constants.inc"
#undef DROPSHIP_CONSTANT
