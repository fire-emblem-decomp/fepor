#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions.h"

// 1 when the first unit has its turn before the second
s32 AiUnitGoesBefore(void *FIRST, void *SECOND) {
    return (u32)((Unit802BB9C4 *)FIRST)->TURN_ORDER < (u32)((Unit802BB9C4 *)SECOND)->TURN_ORDER;
}
