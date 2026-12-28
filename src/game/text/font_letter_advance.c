#include "m2c/m2c_prelude.h"
#include "game/text/font_letters.h"

// how far the first letter of a text moves the pen, without the spacing
s32 FontLetterAdvance(const u8 *TEXT) {
  FontCtx *FONT = CURRENT_FONT;

  return find_letter(FONT, letter_code((char *)TEXT))->ADVANCE;
}
