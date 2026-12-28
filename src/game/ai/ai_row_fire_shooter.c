#include "m2c/m2c_prelude.h"
#include "game/ai/ai_row.h"
#include "game/proto/system_functions_apart.h"
#include "game/ai/ai_row_record.h"
#include "game/unit/unit_record.h"

#include "game/proto/ai_attack_choice.h"

// row 112: goes to a shooter on the map and fires it, an onager first
void AiRowFireShooter(Unit802BB9C4 *UNIT) {
  AiEnt80375BA0 *ROW = lbl_80375BA0;

  if (GetRnd(100) <= PORT_RD32(s32, ROW->x4)) {
    StealTargetPredicate FILTER = row_targets(ROW);
    if (AiAttackWithOnager(FILTER, MIND_SHOOTER_TILE) == 0) {
      AiAttackWithShooter(FILTER, MIND_SHOOTER);
    }
  }
  next_row(UNIT);
}
