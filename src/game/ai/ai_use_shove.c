#include "m2c/m2c_prelude.h"
#include "game/ai/steal_target_predicate.h"

// units that decide on their own never use shove
u8 AiUseShove(Unit802BB9C4 *UNIT, StealTargetPredicate FILTER) {
  return 0;
}
