#include "m2c/m2c_prelude.h"
#include "game/event/talk_work.h"
#include "game/gfx/fade_modes.h"

#ifdef __MWERKS__
void FadeStart(s32 MODE, s16 MILLISECONDS);
#else
#include "game/proto/fade.h"
#endif
u16 FadeGetFlags(void);

// the talk begins with a fade. on a screen that is black or white already it only notes which fade brings the picture back
void TalkFadeAtStart(void *TALK) {
  if (FadeGetFlags() & FADE_DONE) {
    if (FadeGetFlags() & FADE_IS_BLACK) {
      ((TalkDialogProc *)TALK)->W.FADE_KIND = FADE_FROM_BLACK;
      return;
    }
    if (FadeGetFlags() & FADE_IS_WHITE) {
      ((TalkDialogProc *)TALK)->W.FADE_KIND = FADE_FROM_WHITE;
      return;
    }
    goto fade;
  }
fade:
  FadeStart(FADE_TO_BLACK, ((TalkDialogProc *)TALK)->W.FADE_TIME);
  ((TalkDialogProc *)TALK)->W.FADE_KIND = FADE_FROM_BLACK;
}
