#include "m2c/m2c_prelude.h"
#include "game/proto/gfx_functions.h"
#include "game/gfx/texture_palette.h"

// whether an image of a .tpl file has a palette
u8 TexturesHasPalette(void *TEXTURES, s32 INDEX) {
  return *(s32 *)&(PORT_PTR(ResFixPair, ((ResFixHdr *)TEXTURES)->pairs) + INDEX)->b != 0;
}
