#include "m2c/m2c_prelude.h"
#include "game/bases/keyboard_keys.h"
#include "game/proto/bases_functions.h"

// a line feed in the texts of the table
PORT_C_BEGIN
extern char lbl_80287B30[];
#ifndef __MWERKS__
extern char lbl_80287B46[];
#endif
PORT_C_END
#ifdef __MWERKS__
#define LINE_FEED (lbl_80287B30 + 0x16)
#else
#define LINE_FEED lbl_80287B46
#endif

// the key at this place of the keyboard, below the last row a line feed as at the end of each
char *KeyboardKeyAt(s32 KEY_SET, s16 COLUMN, s16 ROW) {
  s16 STRIDE = keys_in_row(KEY_SET) + 1;
  char *KEY = key_table(KEY_SET)[COLUMN + STRIDE * ROW];
  if (KEY == NULL) {
    return LINE_FEED;
  }
  return KEY;
}
