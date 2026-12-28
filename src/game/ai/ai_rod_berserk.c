#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions.h"

// berserk staves go to the same targets as sleep staves
u8 AiRodBerserk(Unit802BB9C4 *UNIT, s32 INDEX, StealTargetPredicate FILTER) {
    return AiRodSleep(UNIT, INDEX, FILTER);
}
