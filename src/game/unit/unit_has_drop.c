#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_stats.h"

// 1 when the unit has an item it will drop
u8 UnitHasDrop(Unit802BB9C4 *UNIT) {
    s32 SLOT;
    const ItemSlot *ITEM_SLOT;

    SLOT = 0;
loop_1:
    ITEM_SLOT = UnitGetItemChecked(UNIT, SLOT);
    if ((ITEM_SLOT != NULL) && (ITEM_SLOT->ITEM != NULL) && (ITEM_SLOT->DROPS)) {
        return 1;
    }
    SLOT += 1;
    if (SLOT >= 8) {
        return 0;
    }
    goto loop_1;
}
