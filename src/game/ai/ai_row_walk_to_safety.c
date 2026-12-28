#include "m2c/m2c_prelude.h"
#include "game/ai/ai_row.h"
#include "game/unit/unit_record.h"
#include "game/proto/ai_functions_apart.h"
#include "game/proto/ai_search.h"
#include "game/ai/ai_state.h"

// row 205: moves to the least dangerous tile in reach
void AiRowWalkToSafety(Unit802BB9C4 *UNIT) {
  s16 X;
  s16 Y;

  if (!(lbl_803353C0.flags & AI_IN_PLACE) && !(UNIT->FLAGS2 & UNIT_AI_IN_PLACE) && AiFindSafeTile(UNIT, &X, &Y) == 1) {
    AiSetDecision(MIND_WAIT, X, Y, 0, X, Y, -1, 0, 0);
  }
  next_row(UNIT);
}
