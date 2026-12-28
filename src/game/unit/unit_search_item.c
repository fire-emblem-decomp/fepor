#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_stats.h"

// the slot that holds an item, -1 without it
s32 UnitSearchItem(sptr UNIT, uptr WANTED) {
    s32 SLOT;
    ItemRec *ITEM;

    SLOT = 0;
loop_1:
    ITEM = UnitGetItemChecked((void *)UNIT, SLOT)->ITEM;
    if ((ITEM != NULL) && ((uptr)ITEM == WANTED)) {
        return SLOT;
    }
    SLOT += 1;
    if (SLOT >= 8) {
        return -1;
    }
    goto loop_1;
}
