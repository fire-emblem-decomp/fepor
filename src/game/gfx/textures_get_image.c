#include "m2c/m2c_prelude.h"
#include "game/proto/gfx_functions.h"
#include "game/gfx/texture_palette.h"

// the size and the picture of an image in a .tpl file, by its number. the palette is in TexturesGet
void *TexturesGetImage(void *TEXTURES, s32 INDEX) {
  return PORT_PTR(ResFixA, (PORT_PTR(ResFixPair, ((ResFixHdr *)TEXTURES)->pairs) + INDEX)->a);
}
