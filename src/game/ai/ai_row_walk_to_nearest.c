#include "m2c/m2c_prelude.h"
#include "game/ai/ai_row.h"
#include "game/unit/unit_record.h"
#include "game/ai/ai_row_record.h"
#include "game/ai/ai_state.h"

#ifdef __MWERKS__
void AiMoveToward(Unit802BB9C4 *arg0, s16 arg1, s16 arg2, s32 arg3, u16 arg4, s32 arg5, u8 arg6, s32 arg7);
u8 AiFindNearestUnit(StealTargetPredicate pred, Unit802BB9C4 *buf, s16 *ox, s16 *oy);
#else
#include "game/proto/ai_search.h"
#endif

// row 206: walks to the nearest target. with xC it also moves when that brings it no nearer
void AiRowWalkToNearest(Unit802BB9C4 *UNIT) {
  s16 X;
  s16 Y;
  AiEnt80375BA0 *ROW = lbl_80375BA0;
  if (!(lbl_803353C0.flags & AI_IN_PLACE) && !(UNIT->FLAGS2 & UNIT_AI_IN_PLACE)) {
    StealTargetPredicate FILTER = row_targets(ROW);
    if (AiFindNearestUnit(FILTER, UNIT, &X, &Y) == 1) {
      AiMoveToward(UNIT, X, Y, MIND_WAIT, (u16)lbl_803353C0.DANGER_LIMIT, 1, PORT_RD32(s32, ROW->xC) != 0, -1);
    }
  }
  next_row(UNIT);
}
