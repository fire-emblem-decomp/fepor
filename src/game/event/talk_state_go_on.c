#include "m2c/m2c_prelude.h"
#include "game/proto/event_functions.h"
#include "game/event/talk_state.h"

// the talk goes on
void TalkStateGoOn(u16 *STATE) {
  *STATE &= ~(TALK_HELD | TALK_TEXT_ENDED | TALK_FREED_PARENT);
}
