#include "m2c/m2c_prelude.h"
#include "game/proto/text_functions.h"
#include "game/text/font_file.h"

// the height of a line
s32 FontLineHeight(void) {
  FontHdr *HEADER;

  HEADER = CURRENT_FONT->HEADER;
  return HEADER->BASELINE + HEADER->BELOW;
}
