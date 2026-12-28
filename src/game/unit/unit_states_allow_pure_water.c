#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/proto/unit_functions.h"

// 1 when pure water can be used, which is always but in the turn it was taken
u32 UnitStatesAllowPureWater(const Unit802BB9C4Status *STATUS) {
    s32 LEFT;

    LEFT = STATUS->MSHIELD;
    return (u32) ((7 - LEFT) | (LEFT - 7)) >> 0x1FU;
}
