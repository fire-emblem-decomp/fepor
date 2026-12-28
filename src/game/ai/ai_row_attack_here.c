#include "m2c/m2c_prelude.h"
#include "game/proto/steal_target_filters.h"
#include "game/ai/ai_row.h"
#include "game/proto/system_functions_apart.h"
#include "game/proto/ai_attack_choice.h"
#include "game/ai/ai_row_record.h"
#include "game/unit/unit_record.h"
#include "game/ai/ai_state.h"

// row 103: attacks from the tile it stands on
void AiRowAttackHere(Unit802BB9C4 *UNIT) {
  AiEnt80375BA0 *ROW = lbl_80375BA0;
  StealTargetPredicate FILTER;

  if (GetRnd(100) <= PORT_RD32(s32, ROW->x4)) {
    FILTER = row_targets(ROW);
    lbl_803353C0.flags |= AI_IN_PLACE;
    AiAttackBest(FILTER, MIND_ATTACK);
    lbl_803353C0.flags &= ~AI_IN_PLACE;
  }
  next_row(UNIT);
}
