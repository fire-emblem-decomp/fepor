#include "m2c/m2c_prelude.h"
#include "game/proto/gfx_functions.h"
#include "game/gfx/texture_palette.h"

// loads the images of a .tpl file, with flags for the cache (CacheFlags)
ResFixHdr *TexturesLoadWithFlags(char *PATH, u16 LOAD) {
  ResFixHdr *TEXTURES;

  TEXTURES = NULL;
  TexturesLoadSlotWithFlags(&TEXTURES, PATH, LOAD);
  return TEXTURES;
}
