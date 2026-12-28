#include "m2c/m2c_prelude.h"
#include "game/bases/bases_work.h"
#include "game/bases/text_editor_script.h"
#include "game/proto/menu_functions_apart.h"
#include "game/proto/bases_functions.h"
#include "game/proto/proc.h"
#include "game/proto/tex_db.h"
#include "game/system/game_settings.h"

#ifdef PORT_GAME_SDK
u32 strlen(const char *);
#endif

// opens the screen where the player enters a text. the new text goes to TEXT, which has the one to start with
BasesStringEditorProc *TextEditorOpen(char *TEXT, const char *DEFAULT, void *PARENT) {
  BasesStringEditorProc *PROC = PROC_VIEW_OF(BasesStringEditorProc, ProcStartBlocking(TEXT_EDITOR_SCRIPT, (Proc802B0BB8 *)PARENT));
  if (PROC != NULL) {
    WindowListInit(BASES_LIST_OF(PROC));
    PROC->W.WINDOWS[EDITOR_WINDOW_BUTTONS] = 0;
    PROC->W.WINDOWS[EDITOR_WINDOW_TEXT] = 0;
    PROC->W.ICON = 0;
    PROC->W.TEXT = 0;
    PROC->W.DEFAULT.size = 0;
    PROC->W.DEFAULT.cap = 0;
    PROC->W.DEFAULT.data = 0;
    PROC->W.DEFAULT.cap = 0;
    PROC->W.WINDOWS[EDITOR_WINDOW_KEYBOARD] = 0;
  }
  PROC->W.ICON = 0;
  PROC->W.TEXT = TEXT;
  StrAssignChars(&PROC->W.DEFAULT, (sptr)DEFAULT, strlen(DEFAULT));
  return PROC;
}
