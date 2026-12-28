#include "m2c/m2c_prelude.h"
#include "game/proto/event_functions.h"
#include "game/system/game_flags.h"

// three ticks after the menu of a lesson has opened the player's own presses count
void LessonTakePad(void) {
  lbl_803753B0 &= ~EVENT_RECORDED_PAD;
}
