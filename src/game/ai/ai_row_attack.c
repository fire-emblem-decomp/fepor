#include "m2c/m2c_prelude.h"
#include "game/ai/ai_row.h"
#include "game/proto/system_functions_apart.h"
#include "game/proto/ai_attack_choice.h"
#include "game/ai/ai_row_record.h"
#include "game/unit/unit_record.h"

// row 101: attacks
void AiRowAttack(Unit802BB9C4 *UNIT) {
  AiEnt80375BA0 *ROW = lbl_80375BA0;

  if (GetRnd(100) <= PORT_RD32(s32, ROW->x4)) {
    AiAttackBest(row_targets(ROW), MIND_ATTACK);
  }
  next_row(UNIT);
}
