#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"
#include "game/system/pad_record.h"

// the buttons of MASK do nothing until PadUnlock gives them back
void PadLock(void *PAD, s32 MASK) {
  Pad802F9918 *CONTROLLER = (Pad802F9918 *)PAD;
  CONTROLLER->LOCKED |= MASK;
}
