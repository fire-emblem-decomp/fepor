#include "m2c/m2c_prelude.h"

#include "game/gfx/fade_modes.h"
#ifdef __MWERKS__
void FadeStart(s32 MODE, s32 MILLISECONDS);
#else
#include "game/proto/fade.h"
#endif

// the screen comes back after a talk that ended with a fade
void TalkFadeBack(void) {
  FadeStart(FADE_FROM_BLACK, 267);
}
