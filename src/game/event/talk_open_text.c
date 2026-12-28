#include "m2c/m2c_prelude.h"
#include "game/event/talk_open.h"
#include "game/proto/script_functions.h"

// the same with the text itself
void TalkOpenText(sptr TEXT, Proc802B0BB8 *PARENT) {
  void *TALK;

  TalkStateReset(TALK_STATE);
  TALK = ProcStartUnder(TALK_SCRIPT, (uptr)PARENT);
  clear_talk(TALK, (char *)TEXT);
  TalkCheckSkip(TALK_STATE);
  if (lbl_803753B0 & EVENT_SKIPPED) {
    TalkSkip(TALK);
    if (!(TALK_STATE[0] & TALK_HELD)) {
      ProcEnd(TALK);
    }
  } else {
    VmYield();
  }
}
