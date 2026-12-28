#include "m2c/m2c_prelude.h"
#include "game/text/font_letters.h"
#pragma use_lmw_stmw on

// the same with the two the other way round: the pen's way in ADVANCE, and gives where the text goes on
const char *FontSkipLetter(const char *TEXT, s32 *ADVANCE) {
  FontCtx *FONT;
  const char *NEXT;
  u16 CODE;

  FONT = CURRENT_FONT;
  CODE = read_letter(TEXT, &NEXT);
  *ADVANCE = find_letter(FONT, CODE)->ADVANCE;
  return NEXT;
}
