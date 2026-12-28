#include "m2c/m2c_prelude.h"
#include "game/event/talk_work.h"
#include "game/gfx/fade_modes.h"

#ifdef __MWERKS__
void FadeStart(s32 MODE, s16 MILLISECONDS);
#else
#include "game/proto/fade.h"
#endif

// the talk ends with a fade
void TalkFadeAtEnd(void *TALK) {
  FadeStart(FADE_TO_BLACK, ((TalkDialogProc *)TALK)->W.FADE_TIME);
}
