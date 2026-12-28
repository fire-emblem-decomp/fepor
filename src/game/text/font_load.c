#include "m2c/m2c_prelude.h"
#include "game/text/font_load.h"

// loads a font from a file of the disc
FontHdr *FontLoad(FontCtx *FONT, void *PATH, s32 UNUSED_ARGUMENT) {
  return load_font(FONT, PATH);
}
