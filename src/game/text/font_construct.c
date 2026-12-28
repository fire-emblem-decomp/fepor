#include "m2c/m2c_prelude.h"
#include "game/proto/text_functions.h"
#include "game/text/font_file.h"

// the constructor of a font
void *FontConstruct(void *MEMORY) {
  FontCtx *FONT = (FontCtx *)MEMORY;
  FONT->OWNED = 0;
  FONT->HEADER = NULL;
  FONT->COUNT = 0;
  FONT->LETTER = NULL;
  return MEMORY;
}
