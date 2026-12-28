#include "m2c/m2c_prelude.h"
#include "game/proto/text_functions_apart.h"
#include "game/text/wide_letter.h"

// where the second letter of a text begins
u8 *FontNextLetter(u8 *TEXT) {
  return TEXT + (is_wide_letter(TEXT) ? 2 : 1);
}
