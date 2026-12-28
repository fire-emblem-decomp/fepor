#include "m2c/m2c_prelude.h"
#include "game/text/disc_message_font.h"
#include "game/proto/text_functions.h"

// how high a message about the disc is
s32 DiscMessageHeight(const char *TEXT) {
  s32 HEIGHT;
  const char *CURSOR;

  if (*TEXT == 0) return 0;
  CURSOR = TEXT;
  HEIGHT = ROM_FONT_SIZE;
  while (*CURSOR != 0) {
    if (*CURSOR == '\n') {
      HEIGHT += ROM_FONT_SIZE;
      CURSOR++;
    } else if (OSGetFontEncode() != ROM_FONT_SJIS) {
      CURSOR++;
    } else if (!is_wide_rom_letter((const u8 *)CURSOR)) {
      CURSOR++;
    } else {
      CURSOR += 2;
    }
  }
  return HEIGHT;
}
