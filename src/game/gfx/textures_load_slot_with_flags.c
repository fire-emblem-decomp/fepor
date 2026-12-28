#include "m2c/m2c_prelude.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/file_cache.h"
#include "game/gfx/texture_palette.h"

// loads the images of a .tpl file into a slot, with flags for the cache (CacheFlags)
void TexturesLoadSlotWithFlags(ResFixHdr **SLOT, char *PATH, u16 LOAD) {
  *SLOT = CacheLoadWithFlags(PATH, LOAD);
  resFixup(*SLOT);
}
