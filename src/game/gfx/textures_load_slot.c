#include "m2c/m2c_prelude.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/file_cache.h"
#include "game/gfx/texture_palette.h"

// the same without flags
void TexturesLoadSlot(ResFixHdr **SLOT, char *PATH) {
  *SLOT = CacheLoad(PATH);
  resFixup(*SLOT);
}
