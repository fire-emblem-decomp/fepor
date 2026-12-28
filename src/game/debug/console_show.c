#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"
#include "game/debug/console_record.h"

// shows the debug console with its text at the lower edge
void ConsoleShow(void) {
  lbl_803753A0->BASELINE = (s16)(lbl_803753A0->HEIGHT - 0x10);
  lbl_803753A0->HIDDEN = 0;
}
