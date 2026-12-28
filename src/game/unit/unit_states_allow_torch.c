#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/proto/unit_functions.h"

// 1 when a torch can be used, which is always but in the turn it was lit
u32 UnitStatesAllowTorch(const Unit802BB9C4Status *STATUS) {
    s32 LEFT;

    LEFT = STATUS->TORCH;
    return (u32) ((4 - LEFT) | (LEFT - 4)) >> 0x1FU;
}
