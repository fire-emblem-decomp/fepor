#include "m2c/m2c_prelude.h"
#include "game/ai/ai_behaviour_kind.h"
#include "game/proto/ai_functions.h"
#include "game/proto/ident_base.h"
#include "game/ai/ai_row_record.h"
#pragma opt_propagation off
#include "game/ai/ai_row_handlers.h"
#include "game/map/mind_record.h"
#include "game/ai/ai_state.h"

typedef struct {
  u8 x;
} Cmp_fn_800FBE30;

#ifdef __MWERKS__
void *AiFindRowHandler(void *arg0, void *arg1, s32 *arg2, void *ARG3);
#endif

// runs one row of the move behaviour, 1 when it ends the behaviour for this turn
u8 AiRunMoveRow(void) {
  Unit802BB9C4 *UNIT = lbl_802F99A8.UNIT;
  Cmp_fn_800FBE30 C2;
  Cmp_fn_800FBE30 C;
  s32 KIND;
  Handler8027C2C0 *HANDLER;
  AiEnt80375BA0 *ROW;
  AiEnt80375BA0 *ROWS = IdentFind(UNIT->MOVE_BEHAVIOUR);
  lbl_80375BA0 = ROWS;
  ROW = &ROWS[UNIT->MOVE_STEP];
  lbl_80375B98 = 0;
  lbl_80375B9C = 1;
  lbl_80375BA0 = ROW;
  if (PORT_RD32(s32, ROW->x8) != 0) {
    lbl_803353C0.SDANGER_LIMIT = PORT_RD32(s32, ROW->x8);
  }
  KIND = PORT_RD32(s32, ROW->KIND);
  C = C2;
#ifdef __MWERKS__
  HANDLER = AiFindRowHandler(lbl_8027C2C0, lbl_8027C2C0 + HANDLER_8027C2C0_COUNT, &KIND, &C);
#else
  HANDLER = AiFindRowHandler(lbl_8027C2C0, lbl_8027C2C0 + HANDLER_8027C2C0_COUNT, &KIND);
#endif
  HANDLER->fn(UNIT);
  return lbl_80375B98;
}
