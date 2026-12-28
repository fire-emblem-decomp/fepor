#include "m2c/m2c_prelude.h"
#include "game/event/rect_record.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/file_cache.h"

#ifdef __MWERKS__
static inline void load_texture(RectSprite80109490 *SPRITE) {
  TexturesLoadSlot(&SPRITE->TEXTURE, SPRITE->NAME);
}
#else
static inline ResFixHdr *load_texture(RectSprite80109490 *SPRITE) {
  ResFixHdr *TEXTURE;
  TexturesLoadSlot(&TEXTURE, PORT_BPTR(char, SPRITE->NAME));
  PORT_BSET(ResFixHdr, SPRITE->TEXTURE, TEXTURE);
  return TEXTURE;
}
#endif

// loads the texture of a sprite when its picture opens
void RectSpriteOpen(char *PART) {
  RectSprite80109490 *SPRITE = (RectSprite80109490 *)PART;
  if (!(SPRITE->FLAGS & SPRITE_LOADED)) {
#ifdef __MWERKS__
    load_texture(SPRITE);
#else
    ResFixHdr *TEXTURE = load_texture(SPRITE);
#endif
    if (SPRITE->FLAGS & SPRITE_KEPT) {
      CacheAddFlags(PORT_BPTR(char, SPRITE->NAME), 4);
    }
#ifdef __MWERKS__
    if (TexturesHasPalette(SPRITE->TEXTURE, SPRITE->PALETTE) != 0) {
#else
    if (TexturesHasPalette(TEXTURE, SPRITE->PALETTE) != 0) {
#endif
      SPRITE->FLAGS |= SPRITE_CELL;
      SPRITE->FRAME = 0;
    }
    SPRITE->FLAGS |= SPRITE_LOADED;
  }
}
