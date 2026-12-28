#include "m2c/m2c_prelude.h"
#include "game/ai/ai_row.h"
#include "game/unit/unit_record.h"
#include "game/ai/ai_row_record.h"
#include "game/ai/ai_state.h"

#ifdef __MWERKS__
// the native caller declares the narrow types, which schedules the argument loads as the original. the definition takes words
void AiFlyToward(void *arg0, s16 arg1, s16 arg2, s32 arg3, u16 arg4, s32 arg5, u8 arg6, s32 arg7);
#else
#include "game/proto/ai_search.h"
#endif
u8 AiFindNearestByAir(StealTargetPredicate filt, Unit802BB9C4 *u, s16 *ox, s16 *oy);

// row 207: walks to the nearest target as a flier would. with xC it also moves when that brings it no nearer
void AiRowFlyToNearest(Unit802BB9C4 *UNIT)
{
  int new_var;
  s16 X;
  StealTargetPredicate FILTER;
  s16 Y;
  AiEnt80375BA0 *ROW;
  ROW = lbl_80375BA0;
  if ((!(lbl_803353C0.flags & AI_IN_PLACE)) && (!(UNIT->FLAGS2 & UNIT_AI_IN_PLACE)))
  {
    FILTER = row_targets(ROW);
    if (AiFindNearestByAir(FILTER, UNIT, &X, &Y) == 1)
    {
      AiFlyToward(UNIT, X, Y, MIND_WAIT, new_var = lbl_803353C0.DANGER_LIMIT, 1, PORT_RD32(s32, ROW->xC) != 0, -1);
    }
  }
  next_row(UNIT);
}
