#include "m2c/m2c_prelude.h"
#include "game/proto/item_functions.h"
#include "game/proto/unit_get_mpow.h"
#include "game/unit/unit_record.h"

// the range of a spell or staff that depends on magic: half of it, from 5 to 15
u8 UnitGetMagicRange(void *UNIT) {
    s8 MAGIC;
    u8 RANGE;

    MAGIC = UnitGetMpow(UNIT);
    RANGE = (u8) ((s32) (((u32) MAGIC >> 0x1FU) + MAGIC) >> 1);
    if (RANGE < 5U) {
        RANGE = 5;
    }
    if (RANGE > 0xFU) {
        RANGE = 0xF;
    }
    return RANGE;
}
