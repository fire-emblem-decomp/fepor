#include "m2c/m2c_prelude.h"
#include "game/proto/window_find.h"
#include "game/system/game_settings.h"
#pragma cplusplus on
#include "game/bases/bases_work.h"
#include "game/proto/menu_functions_apart.h"

// puts the buttons on top, so the pad is theirs
extern "C" void TextEditorGoToButtons(BasesStringEditorProc *PROC) {
  BasesListProc *LIST = BASES_LIST_OF(PROC);
  WindowRaise(LIST, WindowFind(LIST, EDITOR_WINDOW_BUTTONS, 0));
}
