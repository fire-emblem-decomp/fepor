#include "m2c/m2c_prelude.h"
#include "game/event/talk_script.h"
#include "game/event/talk_work.h"
#include "game/proto/event_functions.h"
#include "game/proto/proc.h"
#include "game/event/talk_state.h"

// a talk that held at $H goes on
void TalkResumeAtOnce(void) {
  u8 *TALK;

  TALK = (u8 *)ProcFind(TALK_SCRIPT);
  TalkStateGoOn(TALK_STATE);
  ((TalkDialogProc *)TALK)->W.TEXT += 2;
  TALK_STATE[0] &= ~TALK_HELD;
  ProcGoto((Proc802B0BB8 *)TALK, TALK_AT_SAY);
}
