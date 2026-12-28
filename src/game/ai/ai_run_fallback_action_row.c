#include "m2c/m2c_prelude.h"
#include "game/ai/ai_behaviour_kind.h"
#include "game/proto/ai_functions.h"
#include "game/ai/ai_row_record.h"
#pragma opt_propagation off
#include "game/ai/ai_row_handlers.h"
#include "game/map/mind_record.h"
#include "game/ai/ai_state.h"

typedef struct {
  u8 x;
} Cmp_fn_800FC04C;

extern AiEnt80375BA0 lbl_8027C250[];
#ifdef __MWERKS__
void *AiFindRowHandler(void *arg0, void *arg1, s32 *arg2, void *ARG3);
#endif

// a row of the stock action behaviour, for one that runs in circles: attack anyone
u8 AiRunFallbackActionRow(void) {
  Unit802BB9C4 *UNIT = lbl_802F99A8.UNIT;
  Cmp_fn_800FC04C C2;
  Cmp_fn_800FC04C C;
  s32 KIND;
  Handler8027C2C0 *HANDLER;
  AiEnt80375BA0 *ROW;
  lbl_80375BA0 = lbl_8027C250;
  ROW = &lbl_8027C250[UNIT->ATTACK_STEP];
  lbl_80375B98 = 0;
  lbl_80375B9C = 0;
  lbl_80375BA0 = ROW;
  if (PORT_RD32(s32, lbl_80375BA0->x8) != 0) {
    lbl_803353C0.SDANGER_LIMIT = PORT_RD32(s32, lbl_80375BA0->x8);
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
