#include "m2c/m2c_prelude.h"
#include "game/proto/event_functions.h"
#include "game/proto/proc.h"
#include "game/system/proc_record.h"
#include "game/system/game_flags.h"
#include "game/event/talk_state.h"

// one tick of a pause
void TalkPauseUpdate(Proc802B0BB8 *PROC) {
  TalkCheckSkip(TALK_STATE);
  TalkPageAsked();
  if ((TALK_STATE[0] & TALK_PAGE_ASKED) || (lbl_803753B0 & EVENT_SILENT)) {
    ProcWake(PROC);
  }
}
