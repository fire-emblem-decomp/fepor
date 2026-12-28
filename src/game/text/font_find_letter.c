#include "m2c/m2c_prelude.h"
#include "game/text/font_letters.h"
#include "game/proto/text_functions_apart.h"

// the shape of the first letter of a text
FontGlyph *FontFindLetter(const u8 *TEXT) {
  return find_letter(CURRENT_FONT, letter_code((char *)TEXT));
}
