#include "m2c/m2c_prelude.h"
#include "game/proto/text_functions.h"
#include "game/text/font_file.h"

// the width of a letter's cell
u16 FontCellWidth(void) {
  return CURRENT_FONT->HEADER->CELL_WIDTH;
}
