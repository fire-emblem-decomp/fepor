#include "m2c/m2c_prelude.h"
#include "game/event/rect_record.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/file_cache.h"

// gives the texture of a sprite back when its picture ends
void RectSpriteClose(char *PART) {
  RectSprite80109490 *SPRITE = (RectSprite80109490 *)PART;
  if (SPRITE->FLAGS & SPRITE_LOADED) {
#ifdef __MWERKS__
    TexturesReleaseSlot(&SPRITE->TEXTURE);
#else
    CacheRelease(PORT_BPTR(ResFixHdr, SPRITE->TEXTURE));
    PORT_BSET(ResFixHdr, SPRITE->TEXTURE, NULL);
#endif
    SPRITE->FLAGS &= ~SPRITE_LOADED;
  }
}
