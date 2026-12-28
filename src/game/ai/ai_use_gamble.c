#include "m2c/m2c_prelude.h"
#include "game/ai/steal_target_predicate.h"
#include "game/unit/unit_record.h"
#include "game/map/mind_ids.h"
#include "game/proto/ai_attack_choice.h"

// a unit with gamble attacks with it
u8 AiUseGamble(Unit802BB9C4 *UNIT, StealTargetPredicate FILTER) {
  return AiAttackBest(FILTER, MIND_GAMBLE);
}
