#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions.h"
#include "game/map/mind_record.h"
#include "game/ai/ai_state.h"

// the same decision on the tile an earlier row has chosen
void AiSetDecisionAtTile(u8 MIND, sptr TARGET, s8 TARGET_X, s8 TARGET_Y, s32 SLOT, s32 VALUE, s32 VALUE2) {
  lbl_802F99A8.MODE = MIND;
  lbl_802F99A8.TARGET = (void *)TARGET;
  lbl_802F99A8.TARGET_X = TARGET_X;
  lbl_802F99A8.TARGET_Y = TARGET_Y;
  lbl_802F99A8.SLOT = SLOT;
  lbl_802F99A8.VALUE = VALUE;
  lbl_802F99A8.VALUE2 = VALUE2;
  lbl_803353C0.done = 1;
}
