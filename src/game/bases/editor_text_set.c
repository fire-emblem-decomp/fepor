#include "m2c/m2c_prelude.h"
#pragma cplusplus on
#include "game/proto/bases_functions_apart.h"
#include "game/proto/text_draw.h"
#include "game/bases/string_editor_windows.h"
extern "C" {
#ifdef PORT_GAME_SDK
void *memset(void *, s32, u32);
#endif
}

static inline u8 is_shift_jis(const u8 *TEXT) {
  if (((TEXT[0] >= 0x81 && TEXT[0] <= 0x9F) || (TEXT[0] >= 0xE0 && TEXT[0] <= 0xFC)) &&
      ((TEXT[1] >= 0x40 && TEXT[1] <= 0x7E) || (TEXT[1] >= 0x80 && TEXT[1] <= 0xFC))) {
    return 1;
  }
  return 0;
}

// puts TEXT into the cells, without its codes, and the cursor on the first letter
extern "C" void EditorTextSet(Menu801D05F0 *WINDOW, const char *TEXT) {
  const char *NEXT;
  Char802A28F0 *CELL;
  u32 i;

  NEXT = TEXT;
  CELL = WINDOW->CHARS;
  memset(CELL, 0, sizeof(WINDOW->CHARS));
  for (i = 0; *NEXT != 0 && i < TEXT_LETTERS; i++) {
    NEXT += TextCodeLength(NEXT);
    // the volatile read makes the test below load the byte again, as the original does
    if (*(volatile const s8 *)NEXT == 0) {
      break;
    }
    if (is_shift_jis((const u8 *)NEXT)) {
      CELL->C[0] = NEXT[0];
      CELL->C[1] = NEXT[1];
      NEXT += 2;
      CELL++;
    } else {
      CELL->C[0] = *NEXT++;
      CELL++;
    }
  }
  WINDOW->CURSOR = 0;
  WINDOW->CURSOR_X = -1;
  WINDOW->CURSOR_Y = -1;
}
