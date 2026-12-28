#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions.h"
#include "game/proto/ai_attack_choice.h"
#include "game/proto/ai_search.h"
#include "game/unit/unit_record.h"
#include "game/map/mind_ids.h"
#include "game/battle/battle_record.h"
#include "game/ai/ai_staff_table.h"
#include "game/proto/steal_target_filters.h"

// goes for every enemy with a staff or a theft, attacks those its strongest weapon can hurt and walks towards the nearest
// of them otherwise. no order an army can have leads here (ArmyGetOrderStep)
s32 AiOrderAttackAll(void *UNIT) {
  s16 X;
  s16 Y;

  if (!AiUseOtherStaff(UNIT, AiTargetIsEnemy) && !AiSteal(UNIT, AiTargetIsEnemy) && !AiAttackBest(AiTargetCanBeHurt, MIND_ATTACK) &&
      AiFindNearestUnit(AiTargetCanBeHurt, UNIT, &X, &Y)) {
    AiMoveToward(UNIT, X, Y, MIND_WAIT, 0xFFFF, 1, 0, -1);
  }
  return 1;
}
