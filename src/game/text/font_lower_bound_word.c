#include "m2c/m2c_prelude.h"
#include "game/proto/text_functions.h"
#include "game/text/font_file.h"
#pragma use_lmw_stmw on

// the same for a code that is a constant word
FontGlyph *FontLowerBoundWord(FontGlyph *FIRST, FontGlyph *END, const u32 *CODE, FontLetterTest IS_BEFORE) {
  s32 COUNT = END - FIRST;
  while (COUNT > 0) {
    FontGlyph *MIDDLE = FIRST;
    s32 HALF = COUNT / 2;
    MIDDLE += HALF;
    if (IS_BEFORE(MIDDLE, *CODE)) {
      FIRST = ++MIDDLE;
      COUNT -= HALF + 1;
    } else {
      COUNT = HALF;
    }
  }
  return FIRST;
}
