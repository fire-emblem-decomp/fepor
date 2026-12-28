#include "m2c/m2c_prelude.h"
#include "game/proto/steal_target_filters.h"
#include "game/proto/ai_functions.h"
#include "game/proto/ai_attack_choice.h"
#include "game/proto/ai_search.h"
#include "game/unit/unit_record.h"
#include "game/map/mind_ids.h"

// goes for the enemy's bosses with a staff, a theft or an attack, and towards the nearest one otherwise. no order an army
// can have leads here (ArmyGetOrderStep)
s32 AiOrderAttackBoss(void *UNIT) {
  s16 X;
  s16 Y;

  if (!AiUseOtherStaff(UNIT, AiTargetIsBoss) && !AiSteal(UNIT, AiTargetIsBoss) && !AiAttackBest(AiTargetIsBoss, MIND_ATTACK) &&
      AiFindNearestUnit(AiTargetIsBoss, UNIT, &X, &Y)) {
    AiMoveToward(UNIT, X, Y, MIND_WAIT, 0xFFFF, 1, 0, -1);
  }
  return 1;
}
