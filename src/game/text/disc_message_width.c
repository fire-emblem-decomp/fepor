#include "m2c/m2c_prelude.h"
#include "game/text/disc_message_font.h"
#include "game/proto/text_functions.h"
#pragma use_lmw_stmw on

// how wide a message about the disc is, its longest line
s32 DiscMessageWidth(const char *TEXT) {
#ifndef __MWERKS__
  if (MESSAGE_ROM_FONT.COUNT == 0) {
    return 0;
  }
#endif
  u8 WIDE;
  s32 WIDEST;
  s32 WIDTH;
  const char *CURSOR;

  WIDEST = 0;
  CURSOR = TEXT;
  WIDTH = 0;
  while (*CURSOR != 0) {
    if (*CURSOR == '\n') {
      if (WIDEST < WIDTH) {
        WIDEST = WIDTH;
      }
      WIDTH = 0;
      CURSOR++;
    } else {
      u16 CODE;
      Glyph *LETTER;
      if (OSGetFontEncode() != ROM_FONT_SJIS) {
        CODE = *(u8 *)CURSOR;
        CURSOR++;
      } else if (!check_wide_letter((const u8 *)CURSOR, &WIDE)) {
        CODE = *(u8 *)CURSOR;
        CURSOR++;
      } else {
        CODE = wide_code(CURSOR);
        CURSOR += 2;
      }
      find_glyph(CODE, &LETTER);
      WIDTH += LETTER->WIDTH;
    }
  }
  return WIDEST < WIDTH ? WIDTH : WIDEST;
}
