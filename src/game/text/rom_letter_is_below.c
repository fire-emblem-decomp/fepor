#include "m2c/m2c_prelude.h"
#include "game/text/disc_message_font.h"

// for the binary search in the letters
u8 RomLetterIsBelow(const Glyph *LETTER, u16 CODE) {
  return LETTER->CODE < CODE;
}
