#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/proto/ai_functions.h"
#include "game/proto/event_runner.h"
#include "game/proto/ai_search.h"
#include "game/map/mind_record.h"
#include "game/ai/ai_state.h"

s8 ArmyGetOrderY(void *arg0);
s8 ArmyGetOrderX(void *arg0);

static inline s32 is_order_x(u8 *UNIT, s8 X) {
  s8 ORDER_X = ArmyGetOrderX(UNIT + PORT_OFFSET(Unit802BB9C4, ORDER_ARMY));
  return ORDER_X == X;
}

static inline s32 is_order_y(u8 *UNIT, s8 Y) {
  s8 ORDER_Y = ArmyGetOrderY(UNIT + PORT_OFFSET(Unit802BB9C4, ORDER_ARMY));
  return ORDER_Y == Y;
}

// goes to the tile the army was sent to. a unit that gets there leaves the map when it can escape from that tile
s32 AiOrderMove(u8 *UNIT) {
  s8 ORDER_X;
  s8 ORDER_Y;
  ORDER_Y = ArmyGetOrderY(UNIT + PORT_OFFSET(Unit802BB9C4, ORDER_ARMY));
  ORDER_X = ArmyGetOrderX(UNIT + PORT_OFFSET(Unit802BB9C4, ORDER_ARMY));
  if ((lbl_803353C0.flags & AI_IN_PLACE) || (((Unit802BB9C4 *)UNIT)->FLAGS2 & UNIT_AI_IN_PLACE)) {
    return 0;
  }
  AiMoveToward(UNIT, ORDER_X, ORDER_Y, MIND_WAIT, 0xFFFF, 1, 0, -1);
  if (lbl_803353C0.done == 0) {
    AiFlyToward(UNIT, ORDER_X, ORDER_Y, MIND_WAIT, 0xFFFF, 1, 0, -1);
  }
  if (lbl_803353C0.done != 0) {
    if (is_order_x(UNIT, lbl_802F99A8.X) && is_order_y(UNIT, lbl_802F99A8.Y) && EventHasPoke(MIND_ESCAPE, lbl_802F99A8.X, lbl_802F99A8.Y)) {
      lbl_802F99A8.MODE = MIND_ESCAPE;
    }
  }
  return 1;
}
