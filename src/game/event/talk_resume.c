#include "m2c/m2c_prelude.h"
#include "game/event/talk_script.h"
#include "game/event/talk_work.h"
#include "game/proto/script_functions.h"
#include "game/proto/event_functions.h"
#include "game/proto/proc.h"
#include "game/system/game_flags.h"
#include "game/event/talk_state.h"

// the same for a script, which waits for it. all of it is said at once while a scene is skipped
void TalkResume(void) {
  u8 *TALK = (u8 *)ProcFind(TALK_SCRIPT);
  TalkStateGoOn(TALK_STATE);
  ProcHoldParent((Proc802B0BB8 *)TALK);
  ((TalkDialogProc *)TALK)->W.TEXT += 2;
  TALK_STATE[0] &= ~TALK_HELD;
  ProcGoto((Proc802B0BB8 *)TALK, TALK_AT_SAY);
  TalkCheckSkip(TALK_STATE);
  if (lbl_803753B0 & EVENT_SILENT) {
    TalkSkip((TalkDialogProc *)TALK);
    if (!(TALK_STATE[0] & TALK_HELD)) {
      ProcEnd((Proc802B0BB8 *)TALK);
    }
  } else {
    VmYield();
  }
}
