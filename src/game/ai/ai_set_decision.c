#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions_apart.h"
#include "game/map/mind_record.h"
#include "game/ai/ai_state.h"

// the unit has decided: where it goes, what it does there and to whom
void AiSetDecision(u8 MIND, s8 X, s8 Y, void *TARGET, s8 TARGET_X, s8 TARGET_Y, s8 SLOT, u8 VALUE, u8 VALUE2) {
  lbl_802F99A8.MODE = MIND;
  lbl_802F99A8.UX = X;
  lbl_802F99A8.UY = Y;
  lbl_802F99A8.TARGET = TARGET;
  lbl_802F99A8.TARGET_X = TARGET_X;
  lbl_802F99A8.TARGET_Y = TARGET_Y;
  lbl_802F99A8.SLOT = SLOT;
  lbl_802F99A8.VALUE = VALUE;
  lbl_802F99A8.VALUE2 = VALUE2;
  lbl_803353C0.done = 1;
}
