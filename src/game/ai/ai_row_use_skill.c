#include "m2c/m2c_prelude.h"
#include "game/proto/steal_target_filters.h"
#include "game/ai/ai_row.h"
#include "game/proto/system_functions_apart.h"
#include "game/proto/ai_functions.h"
#include "game/proto/ident_base.h"
#include "game/unit/skill_ref.h"
#include "game/ai/ai_row_record.h"
#include "game/unit/unit_record.h"

// row 110: uses the skill x18
void AiRowUseSkill(Unit802BB9C4 *UNIT) {
  AiEnt80375BA0 *ROW = lbl_80375BA0;

  if (GetRnd(100) <= PORT_RD32(s32, ROW->x4)) {
    StealTargetPredicate FILTER = row_targets(ROW);
    sptr SKILL = (sptr)IdentFind2(PORT_BPTR(void, lbl_80375BA0->x18.ptr));
    AiUseSkill((Unit802BB9C4 *)UNIT, (SkillRef *)SKILL, FILTER);
  }
  next_row(UNIT);
}
