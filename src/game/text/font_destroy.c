#include "m2c/m2c_prelude.h"
#include "game/game_new.h"
#include "game/proto/text_functions.h"
#include "game/proto/file_cache.h"
#include "game/proto/arena.h"
#include "game/text/font_file.h"

#ifdef __MWERKS__
void __dl__FPv(void *);
#endif

// the destructor of a font, FREE above 0 gives its memory back too
FontCtx *FontDestroy(FontCtx *FONT, s16 FREE) {
  if (FONT != NULL) {
    if (FONT->OWNED != 0 && FONT->HEADER != NULL) {
      ArenaFree((u8 *)FONT->HEADER);
      FONT->HEADER = NULL;
    } else if (FONT->HEADER != NULL) {
      CacheRelease(FONT->HEADER);
    }
    FONT->HEADER = NULL;
    FONT->OWNED = 0;
    FONT->COUNT = 0;
    FONT->LETTER = NULL;
    if (FREE > 0) __dl__FPv(FONT);
  }
  return FONT;
}
