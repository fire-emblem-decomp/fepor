#include "m2c/m2c_prelude.h"
#include "game/proto/text_functions.h"
#include "game/text/font_file.h"

// the font that is set
sptr FontGetCurrent(void) {
  return (sptr)CURRENT_FONT;
}
