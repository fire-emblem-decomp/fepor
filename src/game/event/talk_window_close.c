#include "m2c/m2c_prelude.h"
#include "game/proto/event_functions.h"
#include "game/event/talk_window_fade_script.h"
#include "game/event/talk_window_fade_work.h"
#include "game/proto/proc.h"
#include "game/system/game_flags.h"

// closes a window. its lines are emptied at the end of the fade
void TalkWindowClose(TalkWindowProc *WINDOW, void *PARENT) {
  TalkFadeProc *FADE;
  if (lbl_803753B0 & EVENT_SILENT) {
    WINDOW->W.ALPHA = 0;
    return;
  }
  FADE = PROC_VIEW_OF(TalkFadeProc, ProcStartUnder(TALK_WINDOW_FADE_SCRIPT, (uptr)PARENT));
  FADE->W.WINDOW = WINDOW;
  FADE->W.FROM = WINDOW->W.ALPHA;
  FADE->W.TO = 0;
  FADE->W.TIME = 0;
  FADE->W.DURATION = 8;
}
