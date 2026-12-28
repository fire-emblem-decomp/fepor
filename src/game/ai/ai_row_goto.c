#include "m2c/m2c_prelude.h"
#include "game/ai/ai_behaviour_kind.h"
#include "game/unit/unit_record.h"
#include "game/proto/ident_base.h"
#include "game/ai/ai_row_record.h"

// row 4: jumps to label x10, 0 is the first row
void AiRowGoto(Unit802BB9C4 *UNIT) {
  s32 LABEL;
  u8 STEP;
  AiEnt80375BA0 *ROW;

  STEP = 0;
  LABEL = PORT_RD32(s32, lbl_80375BA0->x10);

  if (lbl_80375B9C == 0) {
    ROW = IdentFind(UNIT->ATTACK_BEHAVIOUR);
  } else {
    ROW = IdentFind(UNIT->MOVE_BEHAVIOUR);
  }
  if (LABEL != 0) {
    for (; PORT_RD32(s32, ROW->KIND) != 0 || PORT_RD32(s32, ROW->xC) != LABEL; ROW++, STEP++) {
    }
    if (lbl_80375B9C == 0) {
      UNIT->ATTACK_STEP = STEP;
    } else {
      UNIT->MOVE_STEP = STEP;
    }
  } else {
    if (lbl_80375B9C == 0) {
      UNIT->ATTACK_STEP = 0;
    } else {
      UNIT->MOVE_STEP = 0;
    }
  }
}
