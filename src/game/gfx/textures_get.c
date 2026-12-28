#include "m2c/m2c_prelude.h"
#include "game/proto/gfx_functions.h"
#include "game/gfx/texture_palette.h"

// the sdk's TEXGet: the descriptor of an image in a loaded texture palette
ResFixPair *TexturesGet(ResFixHdr *TEXTURES, s32 INDEX) {
  return PORT_PTR(ResFixPair, TEXTURES->pairs) + INDEX;
}
