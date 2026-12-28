#include "m2c/m2c_prelude.h"
#include "game/proto/steal_target_filters.h"
#include "game/ai/ai_row.h"
#include "game/proto/system_functions_apart.h"
#include "game/proto/ai_attack_choice.h"
#include "game/ai/ai_row_record.h"
#include "game/unit/unit_record.h"

// row 116: attacks a target from the next tile, or from further off when there is no such target
void AiRowAttackMeleeFirst(Unit802BB9C4 *UNIT) {
  AiEnt80375BA0 *ROW = lbl_80375BA0;

  if (GetRnd(100) <= PORT_RD32(s32, ROW->x4)) {
    StealTargetPredicate FILTER = row_targets(ROW);
    if (AiAttackMelee(FILTER, MIND_ATTACK) == 0) {
      AiAttackRanged(FILTER, MIND_ATTACK);
    }
  }
  next_row(UNIT);
}
