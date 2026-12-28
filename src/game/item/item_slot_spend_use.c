#include "m2c/m2c_prelude.h"
#include "game/item/empty_item_flags.h"
#include "game/item/forge_records.h"
#include "game/proto/item_functions.h"
#pragma cplusplus on
#include "game/item/item_slot.h"

// takes one use off an item, unless it lasts forever, and empties the slot with the last one. returns 1 when it did
extern "C" s32 ItemSlotSpendUse(ItemSlot *SLOT) {
    const u64 *FLAGS;

    if (lbl_803754C0 == 0) {
        lbl_803754CC = 0;
        lbl_803754C8 = 0;
        lbl_803754C0 = 1;
    }
    if (SLOT->ITEM != 0) {
        FLAGS = &SLOT->ITEM->flags;
    } else {
        FLAGS = EMPTY_ITEM_FLAGS;
    }
    if (*FLAGS & ITEM_INFINITY) {
        return 0;
    }
    SLOT->USES--;
    if (SLOT->USES == 0) {
        SLOT->ITEM = 0;
        SLOT->USES = 0;
        SLOT->EQUIPPED = 0;
        SLOT->DROPS = 0;
        if (SLOT->FORGED != 0) {
            ForgeRecordFree(FORGE_RECORDS_TABLE, SLOT->FORGED);
            SLOT->FORGED = 0;
        }
        return 1;
    }
    return 0;
}
