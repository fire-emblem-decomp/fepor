#include "m2c/m2c_prelude.h"
#include "game/proto/text_functions.h"
#include "game/text/font_file.h"
#pragma use_lmw_stmw on

// the first letter from FIRST to END whose code is not below CODE
FontGlyph *FontLowerBound(FontGlyph *FIRST, FontGlyph *END, u16 *CODE, FontLetterTest IS_BEFORE) {
  s32 COUNT;
  FontGlyph *MIDDLE;
  s32 HALF;

  COUNT = END - FIRST;
  while (COUNT > 0) {
    HALF = COUNT / 2;
    MIDDLE = FIRST + HALF;
    if (IS_BEFORE(MIDDLE, *CODE)) {
      FIRST = MIDDLE + 1;
      COUNT -= HALF + 1;
    } else {
      COUNT = HALF;
    }
  }
  return FIRST;
}
