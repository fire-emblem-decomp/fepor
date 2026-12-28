#include "m2c/m2c_prelude.h"
#include "game/proto/event_functions.h"
#include "game/system/game_flags.h"

// a new talk
void TalkStateReset(u16 *STATE) {
  s16 *VALUES = (s16 *)STATE;
  VALUES[0] = 0;
  VALUES[1] = 0;
  lbl_803753B0 &= ~TALK_SKIPPED;
}
