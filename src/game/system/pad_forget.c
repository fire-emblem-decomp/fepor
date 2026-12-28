#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"
#include "game/system/pad_record.h"

// takes the buttons of MASK out of this update, as if nobody had pressed them
void PadForget(void *PAD, s32 MASK) {
  Pad802F9918 *CONTROLLER = (Pad802F9918 *)PAD;
  s32 KEEP = ~(MASK | MASK);
  CONTROLLER->held &= KEEP;
  CONTROLLER->trig &= KEEP;
  CONTROLLER->rep &= KEEP;
}
