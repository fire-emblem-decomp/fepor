#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
extern const char *lbl_802991D8[16];

// the name of a state, for the debug menu
const char *UnitStateGetName(s32 STATE) { return lbl_802991D8[STATE]; }
