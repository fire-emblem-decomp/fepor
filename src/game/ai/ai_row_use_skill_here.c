#include "m2c/m2c_prelude.h"
#include "game/ai/ai_row.h"
#include "game/proto/system_functions_apart.h"
#include "game/proto/ai_functions.h"
#include "game/unit/unit_record.h"
#include "game/proto/ident_base.h"
#include "game/unit/skill_ref.h"
#include "game/ai/ai_row_record.h"
#include "game/ai/ai_state.h"

// row 111: uses the skill x18 from the tile it stands on
void AiRowUseSkillHere(void *SELF) {
  Unit802BB9C4 *UNIT = (Unit802BB9C4 *)SELF;
  AiEnt80375BA0 *ROW = lbl_80375BA0;
  if (GetRnd(100) <= PORT_RD32(s32, ROW->x4)) {
    StealTargetPredicate FILTER = row_targets(ROW);
    SkillRef *SKILL;
    lbl_803353C0.flags |= AI_IN_PLACE;
    SKILL = IdentFind2(PORT_BPTR(void, lbl_80375BA0->x18.ptr));
    AiUseSkill(UNIT, SKILL, FILTER);
    lbl_803353C0.flags &= ~AI_IN_PLACE;
  }
  next_row(UNIT);
}
