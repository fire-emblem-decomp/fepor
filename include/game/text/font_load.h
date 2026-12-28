// how a font file is loaded. for the two units that do it
#ifndef GAME_FONT_LOAD_H
#define GAME_FONT_LOAD_H

#include "game/text/font_file.h"
#include "game/proto/file_cache.h"

static inline FontHdr *load_font(FontCtx *FONT, void *PATH) {
  FontHdr *HEADER;
  FontGlyph *LAST;
  FONT->HEADER = CacheLoad(PATH);
#ifndef __MWERKS__
  // the cache's fixed-up flag keeps a cached font from being swapped twice
  if (!(CacheGetFlags((char *)PATH) & 0x4000)) {
    port_swap_font(FONT->HEADER);
    CacheMarkUnpacked((char *)PATH);
  }
#endif
  HEADER = FONT->HEADER;
  HEADER->HEIGHT = HEADER->HEIGHT2 = HEADER->BASELINE + HEADER->BELOW;
  // the space for the letters may end with empty ones
  FONT->COUNT = (HEADER->PAGES_AT - HEADER->LETTERS_AT) >> 4;
  LAST = (FontGlyph *)((u8 *)FONT->HEADER + HEADER->LETTERS_AT) + (FONT->COUNT - 1);
  while (LAST->CODE == 0) {
    LAST--;
    FONT->COUNT--;
  }
  FONT->LETTER = (FontGlyph *)((u8 *)FONT->HEADER + HEADER->LETTERS_AT);
  return FONT->HEADER;
}

#endif
