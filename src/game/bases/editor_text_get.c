#include "m2c/m2c_prelude.h"
#pragma cplusplus on
#include "game/proto/bases_functions_apart.h"
#include "game/bases/string_editor_windows.h"

extern "C" {
#ifdef PORT_GAME_SDK
u32 strlen(const char *);
char *strcat(char *, const char *);
#endif
}

// writes the text of the window to TEXT
extern "C" void EditorTextGet(Menu801D05F0 *WINDOW, char *TEXT) {
  Char802A28F0 *CELL = WINDOW->CHARS;
  *TEXT = 0;
  while (CELL->W != 0) {
    strlen((const char *)CELL->C);
    strcat(TEXT, (const char *)CELL->C);
    CELL++;
  }
}
