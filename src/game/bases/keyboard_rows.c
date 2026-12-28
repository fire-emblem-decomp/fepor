#include "m2c/m2c_prelude.h"
#include "game/bases/keyboard_keys.h"
#include "game/proto/bases_functions.h"

// how many rows the keyboard has
s32 KeyboardRows(s32 KEY_SET) {
  s32 COUNT = 0;
  s16 STRIDE;
  char **ROW;
#ifndef __MWERKS__
  if (key_table(KEY_SET) == NULL) {
    return 0;
  }
#endif
  STRIDE = keys_in_row(KEY_SET) + 1;
  ROW = key_table(KEY_SET);
  while (*ROW != NULL) {
    ROW += STRIDE;
    COUNT++;
  }
  return COUNT;
}
