#include "m2c/m2c_prelude.h"
#include "game/ai/ai_row.h"
#include "game/ai/ai_row_record.h"
#include "game/unit/unit_record.h"
#include "game/ai/ai_state.h"

#include "game/proto/ident_base.h"

static inline s32 compare(AiEnt80375BA0 *ROW) {
  s32 *RESULT = &lbl_803353C0.state[PORT_RD32(s32, ROW->x4)];
  s32 VALUE = PORT_RD32(s32, ROW->xC);
  switch (PORT_RD32(s32, ROW->x8)) {
  case 0:
    return VALUE < *RESULT;
  case 1:
    return VALUE <= *RESULT;
  case 2:
    return *RESULT == VALUE;
  case 4:
    return *RESULT < VALUE;
  case 3:
    return *RESULT <= VALUE;
  case 5:
    return *RESULT != VALUE;
  }
  return 0;
}

// row 1: jumps to label x10 when the result x4 compares with xC as x8 says: 0 above, 1 at least, 2 equal, 3 at most, 4
// below, 5 not equal
void AiRowGotoIfResult(u8 *UNIT) {
  AiEnt80375BA0 *ROW;
  u8 STEP;
  s32 LABEL;

  if ((u8)compare(lbl_80375BA0)) {
    STEP = 0;
    LABEL = PORT_RD32(s32, lbl_80375BA0->x10);
    if (lbl_80375B9C == 0) {
      ROW = IdentFind(((Unit802BB9C4 *)UNIT)->ATTACK_BEHAVIOUR);
    } else {
      ROW = IdentFind(((Unit802BB9C4 *)UNIT)->MOVE_BEHAVIOUR);
    }
    if (LABEL != 0) {
      while (PORT_RD32(s32, ROW->KIND) != 0 || PORT_RD32(s32, ROW->xC) != LABEL) {
        ROW++;
        STEP++;
      }
      if (lbl_80375B9C == 0) {
        ((Unit802BB9C4 *)UNIT)->ATTACK_STEP = STEP;
      } else {
        ((Unit802BB9C4 *)UNIT)->MOVE_STEP = STEP;
      }
    } else if (lbl_80375B9C == 0) {
      ((Unit802BB9C4 *)UNIT)->ATTACK_STEP = 0;
    } else {
      ((Unit802BB9C4 *)UNIT)->MOVE_STEP = 0;
    }
  } else next_row((Unit802BB9C4 *)UNIT);
}
