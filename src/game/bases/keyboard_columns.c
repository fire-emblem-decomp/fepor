#include "m2c/m2c_prelude.h"
#include "game/bases/keyboard_keys.h"
#include "game/proto/bases_functions.h"

// how many columns the keyboard has
s32 KeyboardColumns(s32 KEY_SET) {
  s32 COUNT = 0;
  char **KEY = key_table(KEY_SET);
#ifndef __MWERKS__
  if (KEY == NULL) {
    return 0;
  }
#endif
  while (**KEY != '\n') {
    KEY++;
    COUNT++;
  }
  return COUNT;
}
