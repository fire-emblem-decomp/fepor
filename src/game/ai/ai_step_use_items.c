#include "m2c/m2c_prelude.h"
#include "game/proto/lesson.h"
#include "game/ai/ai_state.h"

// a step of a unit's turn: use what is in its bag
s32 AiStepUseItems(Unit802BB9C4 *UNIT) {
  if (lbl_803353C0.flags & AI_IDLE) {
    return 0;
  }
  AiOpenOrUseItems(UNIT);
  return 1;
}
