#include "m2c/m2c_prelude.h"
#include "game/proto/event_functions.h"
#include "game/proto/rect.h"

// gives the window its frame, a picture by its key
void TalkWindowSetFrame(TalkWindowProc *WINDOW, u32 KEY) {
  if (KEY != 0) {
    WINDOW->W.RECT = (struct T_80109490 *)RectOpen((sptr)PORT_GWORD(KEY), WINDOW);
    return;
  }
  WINDOW->W.RECT = NULL;
}
