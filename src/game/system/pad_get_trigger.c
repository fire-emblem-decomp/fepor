#include "m2c/m2c_prelude.h"
#include "game/system/pad_record.h"
#include "game/proto/system_functions.h"

s32 PadGetTrigger(const Pad802F9918 *PAD) {
  return PAD->trig;
}
