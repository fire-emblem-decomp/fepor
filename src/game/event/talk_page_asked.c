#include "m2c/m2c_prelude.h"
#include "game/proto/event_functions.h"
#include "game/system/pad_record.h"
#include "game/system/game_flags.h"
#include "game/event/talk_state.h"

// whether the player wants the rest of the page: a, or a held together with down for one page after the other. b does it too in a
// talk that can't be skipped
u8 TalkPageAsked() {
  u16 STATE;
  u32 HELD;
  u32 TRIG;

  STATE = TALK_STATE[0] & ~TALK_FAST;
  TALK_STATE[0] = STATE;
  HELD = PLAYER_PAD->held;
  TRIG = HELD & (PLAYER_PAD->prev ^ HELD);
  if (!(TRIG & PAD_KEY_A)) {
    if (!(HELD & PAD_ANY_DOWN) || !(HELD & PAD_KEY_A)) {
      if (TALK_STATE[0] & TALK_NO_SKIP) {
        if (!(TRIG & PAD_KEY_B)) {
          return 0;
        }
      } else {
        return (lbl_803753B0 & EVENT_SILENT) != 0;
      }
    } else {
      TALK_STATE[0] = STATE | TALK_FAST;
    }
  }
  TALK_STATE[0] |= TALK_PAGE_ASKED;
  return 1;
}
