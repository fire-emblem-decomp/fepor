#include "m2c/m2c_prelude.h"
#include "game/proto/gfx_functions.h"

// lets go of the images of a .tpl file
void TexturesRelease(ResFixHdr *TEXTURES) {
  ResFixHdr *SLOT;

  SLOT = TEXTURES;
  TexturesReleaseSlot(&SLOT);
}
