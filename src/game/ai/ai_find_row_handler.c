#include "m2c/m2c_prelude.h"

#include "game/ai/ai_row_handlers.h"
typedef Handler8027C2C0 E_800FC0FC;
#define AI_HANDLER_KEY(ENTRY) ((ENTRY)->key)
// finds the handler for a kind of row, the table is in order
Handler8027C2C0 *AiFindRowHandler(Handler8027C2C0 *FIRST, Handler8027C2C0 *LAST, const s32 *TARGET) {
  s32 LENGTH = LAST - FIRST;
  s32 KIND = *TARGET;
  E_800FC0FC *MIDDLE;
  s32 HALF;

  while (LENGTH > 0) {
    HALF = LENGTH / 2;
    MIDDLE = FIRST + HALF;
    if (AI_HANDLER_KEY(MIDDLE) < KIND) {
      FIRST = MIDDLE + 1;
      LENGTH -= HALF + 1;
    } else {
      LENGTH = HALF;
    }
  }
  return FIRST;
}
