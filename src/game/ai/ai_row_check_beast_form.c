#include "m2c/m2c_prelude.h"
#include "game/ai/ai_row.h"
#include "game/unit/unit_record.h"
#include "game/proto/unit_tst_skill.h"
#include "game/ai/ai_row_record.h"
#include "game/ai/ai_state.h"

// row 501: writes as result x4 whether the unit is in beast form
void AiRowCheckBeastForm(Unit802BB9C4 *UNIT) {
  AiEnt80375BA0 *ROW = lbl_80375BA0;

  if (UnitTstSkill(UNIT->SKILLS, SID_LYCANTHROPE)) {
    lbl_803353C0.state[PORT_RD32(s32, ROW->x4)] = AI_RESULT_BEAST_FORM;
  } else {
    lbl_803353C0.state[PORT_RD32(s32, ROW->x4)] = AI_RESULT_NONE;
  }
  next_row(UNIT);
}
