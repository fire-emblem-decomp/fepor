#include "m2c/m2c_prelude.h"
#include "game/proto/text_functions.h"
#include "game/text/font_load.h"

extern char lbl_8027CA80[];

// loads the default font and sets it
s32 FontLoadDefault(s32 UNUSED_ARGUMENT) {
  load_font(&DEFAULT_FONT, lbl_8027CA80);
  CURRENT_FONT = &DEFAULT_FONT;
  return 1;
}
