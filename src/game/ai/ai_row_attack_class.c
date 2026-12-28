#include "m2c/m2c_prelude.h"
#include "game/ai/ai_row.h"
#include "game/proto/system_functions_apart.h"
#include "game/proto/ai_attack_choice.h"
#include "game/unit/unit_record.h"
#include "game/ai/ai_row_record.h"

// row 104: attacks a unit of the class x14, or with x10 an enemy of any other class
void AiRowAttackClass(void *SELF) {
  Unit802BB9C4 *UNIT = (Unit802BB9C4 *)SELF;
  AiEnt80375BA0 *ROW = lbl_80375BA0;
  if (GetRnd(100) <= PORT_RD32(s32, ROW->x4)) {
    AiAttackBest((PORT_RD32(s32, ROW->x10) != 0 ? AiTargetIsOtherClass : AiTargetIsRowClass), MIND_ATTACK);
  }
  next_row(UNIT);
}
