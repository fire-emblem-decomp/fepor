#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/proto/ai_functions_apart.h"
#include "game/proto/ai_functions.h"
#include "game/proto/ai_search.h"
#include "game/ai/ai_state.h"

// keeps out of danger: goes to the least dangerous tile it can move to
s32 AiOrderSafety(void *UNIT) {
  s16 X;
  s16 Y;

  if ((lbl_803353C0.flags & AI_IN_PLACE) || (((Unit802BB9C4 *)UNIT)->FLAGS2 & UNIT_AI_IN_PLACE)) {
    return 0;
  }
  if (AiFindSafeTile(UNIT, &X, &Y) == 1) {
    AiSetDecision(MIND_WAIT, (s8)X, (s8)Y, 0, (s8)X, (s8)Y, -1, 0, 0);
  }
  return 1;
}
