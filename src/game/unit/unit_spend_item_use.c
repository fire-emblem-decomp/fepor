#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_stats.h"

#include "game/item/item_slot.h"
#ifdef __MWERKS__
u8 ItemSlotSpendUse(ItemSlot *SLOT);
#else
s32 ItemSlotSpendUse(ItemSlot *SLOT);
#endif

// takes one use off the item in a slot. returns 1 when that was the last one
s32 UnitSpendItemUse(void *UNIT, s32 SLOT) {
    if (ItemSlotSpendUse(UnitGetItemChecked(UNIT, SLOT)) != 0) {
        UnitCloseItemGaps((Unit802BB9C4 *)UNIT);
        return 1;
    }
    return 0;
}
