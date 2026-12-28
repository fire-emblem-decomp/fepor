#include "m2c/m2c_prelude.h"
#include "game/proto/item_functions.h"
#include "game/proto/unit_get_mpow.h"
#include "game/unit/unit_record.h"
#include "game/item/item_record.h"

// the maximum range of an item in a unit's hands, see UnitGetMagicRange for ITEM_RANGE_MAGIC
u8 ItemGetMaxRangeFor(void *ITEM_DATA, Unit802BB9C4 *UNIT) {
    s8 MAGIC;
    u8 RANGE;

    RANGE = ((ItemRec *)ITEM_DATA)->COMBAT[ITEM_MAX_RANGE];
    if (RANGE == ITEM_RANGE_MAGIC) {
        MAGIC = UnitGetMpow((Unit802BB9C4 *)UNIT);
        RANGE = (u8) ((s32) (((u32) MAGIC >> 0x1FU) + MAGIC) >> 1);
        if (RANGE < 5U) {
            RANGE = 5;
        }
        if (RANGE > 0xFU) {
            RANGE = 0xF;
        }
    }
    return RANGE;
}
