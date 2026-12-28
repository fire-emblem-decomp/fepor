#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions.h"
#include "game/ai/ai_state.h"

// a step of a unit's turn: the rows of its action behaviour, at most 256 of them
s32 AiStepAct(void) {
  s32 i;
  if (lbl_803353C0.flags & AI_IDLE) {
    return 1;
  }
  i = 0;
  while (1) {
    if (AiRunActionRow() == 1) {
      break;
    }
    if (i > 255) {
      AiRunFallbackActionRow();
      break;
    }
    i++;
  }
  return 1;
}
