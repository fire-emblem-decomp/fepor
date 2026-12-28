#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"
#include "game/debug/console_record.h"

// empties the debug console
void ConsoleClear(void) {
  s32 i;
  for (i = 0; i < lbl_803753A0->LINES; i++) {
    *lbl_803753A0->ROWS[i] = 0;
  }
  lbl_803753A0->f2C = 0;
  lbl_803753A0->f30 = 0;
}
