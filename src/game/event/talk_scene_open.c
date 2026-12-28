#include "m2c/m2c_prelude.h"
#include "game/event/talk_script.h"
#include "game/event/talk_work.h"
#include "game/event/talk_window_work.h"
#include "game/event/rect_record.h"
#include "game/proto/proc.h"
#include "game/proto/talk_window.h"
#include "game/proto/rect.h"
#include "game/proto/event_functions.h"
#include "game/event/talk_state.h"

// opens a window at the next free place
static inline TalkWindowProc *add_window(TalkDialogProc *TALK) {
  TalkWindowProc *WINDOW = NULL;
  s32 i;
  for (i = 0; i < 4; i++) {
    if (TALK->W.WINS[i] == NULL) {
      TALK->W.WINS[i] = TalkWindowOpen(TALK);
      WINDOW = TalkWindowInit(TALK->W.WINS[i]);
      TALK->W.WINDOW = TALK->W.WINS[i];
      break;
    }
  }
  return WINDOW;
}

// a scene ($R) has a window for the talk that runs: it opens as the scene's file says, and the background of the scene fades in
// unless the whole talk begins with a fade
void TalkSceneOpen(RectDesc80109490 *PART) {
  TalkDialogProc *TALK = (TalkDialogProc *)ProcFind(TALK_SCRIPT);
  TalkWindowProc *WINDOW = add_window(TALK);
  TalkWindowSetFrame(WINDOW, (u32)PORT_BWORD(PART->NAME));
  TalkWindowMove(WINDOW, PORT_RD16(s16, PART->X), PORT_RD16(s16, PART->Y));
  TalkWindowSetWidth(WINDOW, PORT_RD16(s16, PART->WIDTH));
  TalkWindowSetFont(WINDOW, PART->SIZE, PART->FONT);
  TalkWindowSetLineHeight(WINDOW, PART->LINE_HEIGHT);
  TalkWindowSetLineCount(WINDOW, PART->LINE_COUNT);
  TalkWindowSetStep(WINDOW, PART->STEP);
  WINDOW->W.SLOT = PART->PLACE;
  TalkWindowSetPrompt(WINDOW, PORT_RD32(s32, PART->RECT_KEY), PORT_RD16(s16, PART->RECT_X), PORT_RD16(s16, PART->RECT_Y));
  WINDOW->W.FITS_TEXT = PART->FITS_TEXT;
  TALK_SCENE_BACKGROUND = (void *)PORT_BPTR(char, PART->NEXT);
  TALK->W.FADES = PART->FADES != 0;
  if (PART->FADES == 0 && PORT_BPTR(char, PART->NEXT) != 0) {
    RectFadeIn(RectOpen((sptr)PORT_BPTR(char, PART->NEXT), TALK), TALK->W.FADE_TIME);
  }
}
