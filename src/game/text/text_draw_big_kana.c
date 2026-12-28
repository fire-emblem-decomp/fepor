#include "m2c/m2c_prelude.h"
#include "game/proto/text_functions.h"
#include "game/text/font_numbers.h"
#pragma use_lmw_stmw on

void TextDraw(f32 X, f32 Y, f32 Z, f32 SCALE, f32 SLANT, s32 SHADOW, s32 OUTLINE, s32 BRIGHTNESS, sptr TOP, sptr BOTTOM, sptr TEXT);

// draws a text (TextDraw) in the bigkana font, whatever font is set
void TextDrawBigKana(f32 X, f32 Y, f32 Z, f32 SCALE, f32 SLANT, s32 SHADOW, s32 OUTLINE, s32 BRIGHTNESS, sptr TOP, sptr BOTTOM, sptr TEXT) {
  s32 BEFORE;

  BEFORE = set_font(FONT_BIGKANA);
  TextDraw(X, Y, Z, SCALE, SLANT, SHADOW, OUTLINE, BRIGHTNESS, TOP, BOTTOM, TEXT);
  set_font(BEFORE);
}
