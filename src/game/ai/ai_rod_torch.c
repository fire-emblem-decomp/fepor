#include "m2c/m2c_prelude.h"
#include "game/ai/steal_target_predicate.h"

// an enemy never uses a torch staff by itself
u8 AiRodTorch(Unit802BB9C4 *UNIT, s32 INDEX, StealTargetPredicate FILTER) {
    return 0;
}
