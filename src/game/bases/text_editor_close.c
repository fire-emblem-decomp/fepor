#include "m2c/m2c_prelude.h"
#include "game/proto/window_find.h"
#include "game/system/game_settings.h"
#pragma cplusplus on
#include "game/bases/bases_work.h"
#include "game/proto/menu_functions.h"

// closes the windows, the script waits for the last one
extern "C" void TextEditorClose(BasesStringEditorProc *PROC) {
  BasesListProc *LIST = BASES_LIST_OF(PROC);
  WindowFadeOut(PROC, WindowFind(LIST, EDITOR_WINDOW_BACK, 0), NULL);
  WindowFadeOut(PROC, WindowFind(LIST, EDITOR_WINDOW_KEYBOARD, 0), NULL);
  WindowFadeOut(PROC, WindowFind(LIST, EDITOR_WINDOW_TEXT, 0), NULL);
  WindowFadeOut(PROC, WindowFind(LIST, EDITOR_WINDOW_BUTTONS, 0), reinterpret_cast<void *>(1));
}
