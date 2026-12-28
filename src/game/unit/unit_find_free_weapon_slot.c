#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"

u32 *UnitGetItem(sptr, s32);

// the first free one of the four weapon slots, -1 without one
s32 UnitFindFreeWeaponSlot(sptr UNIT) {
    s32 SLOT;

    SLOT = 0;
loop_1:
    if ((u32) *UnitGetItem(UNIT, SLOT) == 0U) {
        return SLOT;
    }
    SLOT += 1;
    if (SLOT >= 4) {
        return -1;
    }
    goto loop_1;
}
