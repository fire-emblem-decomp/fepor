#include "m2c/m2c_prelude.h"
#include "game/proto/event_functions.h"
#include "game/event/talk_pause_script.h"
#include "game/proto/proc.h"
#include "game/map/game_state.h"
#include "game/system/game_flags.h"
#include "game/event/talk_state.h"
#include "game/port_options.h"

// a pause in a talk ($w). there is none for the rest of a page the player has asked for, nor at the fastest text speed
void TalkPause(TalkWindowProc *WINDOW, void *TALK, s16 TICKS) {
  if (TALK_STATE[0] & TALK_PAGE_ASKED) return;
  switch (lbl_803753B0 & EVENT_SILENT) {
  case 0:
    if ((lbl_803753B0 & EVENT_FINALE) || PORT_TEXT_SPEED(lbl_8033A708.OPT.F.TEXT_SPEED) != 3) {
      ProcStartBlocking(TALK_PAUSE_SCRIPT, (Proc802B0BB8 *)TALK)->TIMER = TICKS;
    }
    break;
  }
}
