#include "m2c/m2c_prelude.h"
#include "game/proto/text_functions.h"
#include "game/text/font_file.h"

// sets a font, NULL for the default one, and gives the one before
void *FontSetCurrent(void *FONT) {
  void *BEFORE = CURRENT_FONT;
  CURRENT_FONT = FONT != NULL ? FONT : &DEFAULT_FONT;
  return BEFORE;
}
