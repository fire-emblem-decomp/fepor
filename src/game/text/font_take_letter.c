#include "m2c/m2c_prelude.h"
#include "game/text/font_letters.h"
#pragma use_lmw_stmw on

// the same, and moves TEXT on to the next letter
s32 FontTakeLetter(const char **TEXT) {
  FontCtx *FONT;
  const char *NEXT;
  u16 CODE;
  s32 ADVANCE;

  FONT = CURRENT_FONT;
  CODE = read_letter(*TEXT, &NEXT);
  ADVANCE = find_letter(FONT, CODE)->ADVANCE;
  *TEXT = NEXT;
  return ADVANCE;
}
