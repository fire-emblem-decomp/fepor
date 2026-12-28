#include "m2c/m2c_prelude.h"
#include "game/proto/text_functions_apart.h"
#include "game/text/font_file.h"

// the file of the font that is set
void *FontGetCurrentFile(void) {
  return CURRENT_FONT->HEADER;
}
