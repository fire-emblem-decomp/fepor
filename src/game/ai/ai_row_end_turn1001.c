#include "m2c/m2c_prelude.h"
#include "game/ai/ai_behaviour_kind.h"
#include "game/proto/ident_base.h"
#include "game/ai/ai_row_record.h"
#include "game/unit/unit_record.h"

// row 1001: goes back to label x10 and ends the behaviour for this turn. label 0 is the first row
void AiRowEndTurn1001(u8 *UNIT) {
  s8 STEP = 0;
  s32 LABEL;
  AiEnt80375BA0 *ROW;

  LABEL = PORT_RD32(s32, lbl_80375BA0->x10);
  if (lbl_80375B9C == 0) {
    ROW = IdentFind(((Unit802BB9C4 *)UNIT)->ATTACK_BEHAVIOUR);
  } else {
    ROW = IdentFind(((Unit802BB9C4 *)UNIT)->MOVE_BEHAVIOUR);
  }
  if (LABEL != 0) {
    // a label is a row of kind 0
    while (PORT_RD32(s32, ROW->KIND) != 0 || PORT_RD32(s32, ROW->xC) != LABEL) {
      ROW++;
      STEP++;
    }
    if (lbl_80375B9C == 0) {
      ((Unit802BB9C4 *)UNIT)->ATTACK_STEP = STEP;
    } else {
      ((Unit802BB9C4 *)UNIT)->MOVE_STEP = STEP;
    }
  } else {
    if (lbl_80375B9C == 0) {
      ((Unit802BB9C4 *)UNIT)->ATTACK_STEP = 0;
    } else {
      ((Unit802BB9C4 *)UNIT)->MOVE_STEP = 0;
    }
  }
  lbl_80375B98 = 1;
}
