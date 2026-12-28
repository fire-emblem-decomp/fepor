#include "m2c/m2c_prelude.h"
#include "game/event/talk_script.h"
#include "game/event/talk_work.h"
#include "game/proto/script_functions.h"
#include "game/proto/event_functions.h"
#include "game/proto/proc.h"
#include "game/system/game_flags.h"
#include "game/event/talk_state.h"

// the talk that runs goes on with another text
void TalkContinueText(sptr TEXT) {
  void *TALK;

  TALK = ProcFind(TALK_SCRIPT);
  TalkStateGoOn(TALK_STATE);
  ProcHoldParent(TALK);
  ((TalkDialogProc *)TALK)->W.TEXT = (char *)TEXT;
  TALK_STATE[0] &= ~TALK_HELD;
  ProcGoto(TALK, TALK_AT_SAY);
  TalkCheckSkip(TALK_STATE);
  if (lbl_803753B0 & EVENT_SILENT) {
    TalkSkip(TALK);
    if (!(TALK_STATE[0] & TALK_HELD)) {
      ProcEnd(TALK);
    }
  } else {
    VmYield();
  }
}
