#include "m2c/m2c_prelude.h"
#include "game/proto/ai_heal_staves.h"

// an enemy uses a rescue staff like a physic, on the friend with the least hp
u8 AiRodRescue(Unit802BB9C4 *UNIT, s32 INDEX, StealTargetPredicate FILTER) {
    return AiRodReblow(UNIT, INDEX, FILTER);
}
