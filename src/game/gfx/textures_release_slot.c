#include "m2c/m2c_prelude.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/file_cache.h"

// lets go of the images of a .tpl file and empties the slot they were in
void TexturesReleaseSlot(ResFixHdr **SLOT) {
  CacheRelease(*SLOT);
  *SLOT = NULL;
}
