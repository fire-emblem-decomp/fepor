#include "m2c/m2c_prelude.h"
#include "game/ai/ai_row.h"
#include "game/unit/unit_record.h"
#include "game/proto/ai_search.h"
#include "game/ai/ai_row_record.h"
#include "game/ai/ai_state.h"

// row 203: walks to the nearest unit of a class
void AiRowWalkToClass(u8 *SELF) {
  Unit802BB9C4 *UNIT = (Unit802BB9C4 *)SELF;
  s16 X;
  s16 Y;
  AiEnt80375BA0 *ROW = lbl_80375BA0;
  if (!(lbl_803353C0.flags & AI_IN_PLACE) && !(UNIT->FLAGS2 & UNIT_AI_IN_PLACE) &&
      (u8)AiFindClass(PORT_BPTR(void, ROW->x14.ptr), &X, &Y)) {
    AiMoveToward(SELF, X, Y, MIND_WAIT, lbl_803353C0.DANGER_LIMIT, 1, 0, -1);
  }
  next_row(UNIT);
}
