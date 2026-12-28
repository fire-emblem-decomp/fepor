#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"
#include "game/debug/console_record.h"

// hides the debug console or shows it
void ConsoleSetHidden(s32 HIDDEN) {
  lbl_803753A0->HIDDEN = HIDDEN;
}
