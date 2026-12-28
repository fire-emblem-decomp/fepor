#include "m2c/m2c_prelude.h"
#include "game/ai/ai_behaviour_kind.h"
#include "game/proto/ai_functions.h"
#include "game/proto/ident_base.h"
#include "game/ai/ai_row_record.h"
#pragma cplusplus on
#pragma opt_common_subs off
#include "game/ai/ai_row_handlers.h"
#include "game/map/mind_record.h"
#include "game/ai/ai_state.h"

#define AI_SEQUENCE_KEY(G) ((const char *)(G)->ATTACK_BEHAVIOUR)
#define AI_CURSOR(G) ((G)->ATTACK_STEP)

struct GameHolder {
  Unit802BB9C4 *game;
  u8 pad[0x14];
};

struct Cmp_800FBEE0 {};

struct State {
  u8 pad[4];
  s16 x4;
  u8 pad2[0x220 - 6];
};

extern "C" {

#ifdef __MWERKS__
Handler8027C2C0 *AiFindRowHandler(Handler8027C2C0 *b, Handler8027C2C0 *e, const s32 &key, Cmp_800FBEE0 c);
#endif

// runs one row of the action behaviour, 1 when it ends the behaviour for this turn
u8 AiRunActionRow(void) {
  Unit802BB9C4 *UNIT;
  AiEnt80375BA0 *ROW;
  Handler8027C2C0 *HANDLER;

  UNIT = lbl_802F99A8.UNIT;
  ROW = (AiEnt80375BA0 *)IdentFind(AI_SEQUENCE_KEY(UNIT));
  lbl_80375BA0 = ROW;
  ROW += AI_CURSOR(UNIT);
  lbl_80375B98 = 0;
  lbl_80375B9C = 0;
  lbl_80375BA0 = ROW;
  if (PORT_RD32(s32, ROW->x8) != 0) {
    lbl_803353C0.SDANGER_LIMIT = PORT_RD32(s32, ROW->x8);
  }
  {
    s32 KIND = PORT_RD32(s32, ROW->KIND);
#ifdef __MWERKS__
    Cmp_800FBEE0 C;
    HANDLER = AiFindRowHandler(lbl_8027C2C0, lbl_8027C2C0 + HANDLER_8027C2C0_COUNT, KIND, C);
#else
    HANDLER = AiFindRowHandler(lbl_8027C2C0, lbl_8027C2C0 + HANDLER_8027C2C0_COUNT, &KIND);
#endif
  }
  HANDLER->fn(UNIT);
  return lbl_80375B98;
}
}
