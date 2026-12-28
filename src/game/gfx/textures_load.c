#include "m2c/m2c_prelude.h"
#include "game/proto/gfx_functions.h"
#include "game/gfx/texture_palette.h"

// loads the images of a .tpl file
ResFixHdr *TexturesLoad(char *PATH) {
  ResFixHdr *TEXTURES;

  TEXTURES = NULL;
  TexturesLoadSlotWithFlags(&TEXTURES, PATH, 0);
  return TEXTURES;
}
