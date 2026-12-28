#pragma opt_propagation off
#include "m2c/m2c_prelude.h"
#include "game/ai/ai_behaviour_kind.h"
#include "game/proto/ai_functions.h"
#include "game/ai/ai_row_record.h"
#include "game/ai/ai_row_handlers.h"
#include "game/map/mind_record.h"
#include "game/ai/ai_state.h"
typedef struct {
  u8 dummy;
} Pred;
typedef struct {
  u8 pad[0x250];
  u8 idx;
  u8 pad2[0xf];
  u8 x260;
} Game;
extern AiEnt80375BA0 lbl_8027C288[];
#ifdef __MWERKS__
void *AiFindRowHandler(void *arg0, void *arg1, s32 *arg2, void *ARG3);
#endif

// a row of the stock move behaviour, for one that runs in circles: walk to the nearest enemy
u8 AiRunFallbackMoveRow(void) {
  Unit802BB9C4 *UNIT = lbl_802F99A8.UNIT;
  s32 KIND;
  Pred C2;
  Pred C;
  AiEnt80375BA0 *ROW;
  lbl_80375BA0 = lbl_8027C288;
  ROW = &lbl_8027C288[UNIT->ATTACK_STEP];
  lbl_80375B98 = 0;
  lbl_80375B9C = 1;
  lbl_80375BA0 = ROW;
  UNIT->ROUTE = 0x10;
  if (PORT_RD32(s32, lbl_80375BA0->x8) != 0) {
    lbl_803353C0.SDANGER_LIMIT = PORT_RD32(s32, lbl_80375BA0->x8);
  }
  KIND = PORT_RD32(s32, lbl_80375BA0->KIND);
  {
    Handler8027C2C0 *HANDLER;
    C = C2;
#ifdef __MWERKS__
    HANDLER = AiFindRowHandler(lbl_8027C2C0, lbl_8027C2C0 + HANDLER_8027C2C0_COUNT, &KIND, &C);
#else
    HANDLER = AiFindRowHandler(lbl_8027C2C0, lbl_8027C2C0 + HANDLER_8027C2C0_COUNT, &KIND);
#endif
    HANDLER->fn(UNIT);
  }
  return lbl_80375B98;
}
