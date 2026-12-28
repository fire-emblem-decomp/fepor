#include "m2c/m2c_prelude.h"
#include "game/proto/steal_target_filters.h"
#include "game/proto/ai_functions.h"
#include "game/proto/ai_attack_choice.h"
#include "game/proto/ai_search.h"
#include "game/unit/unit_record.h"
#include "game/ai/ai_staff_table.h"
#include "game/ai/ai_state.h"

// goes for ike with a staff, a theft or an attack. no order an army can have leads here (ArmyGetOrderStep)
s32 AiOrderAttackHero(u8 *UNIT) {
  s16 X;
  s16 Y;
  s32 HERO_FLAGS;
  HERO_FLAGS = ArmyGetOrderHero(((Unit802BB9C4 *)UNIT)->ORDER_ARMY)->FLAGS;
  if (HERO_FLAGS & UNIT_OFF_MAP) {
    lbl_803353C0.state[0] = AI_RESULT_DEAD;
    return 0;
  }
  if (HERO_FLAGS & UNIT_CARRIED) {
    lbl_803353C0.state[0] = AI_RESULT_CARRIED;
    return 0;
  }
  if (!AiUseOtherStaff((Unit802995C0 *)UNIT, AiTargetIsHero) && !AiSteal((Unit802BB9C4 *)UNIT, AiTargetIsHero) && !AiAttackBest(AiTargetIsHero, MIND_ATTACK) && AiFindNearestUnit(AiTargetIsHero, UNIT, &X, &Y)) {
    AiMoveToward(UNIT, X, Y, MIND_WAIT, 0xFFFF, 1, 0, -1);
  }
  return 1;
}
