#include "m2c/m2c_prelude.h"
#include "game/event/talk_key.h"
#include "game/event/talk_strings.h"
#include "game/proto/debug_functions.h"
#include "game/proto/text_functions.h"
#include "game/event/talk_script.h"
#include "game/event/talk_work.h"
#include "game/proto/script_functions.h"
#include "game/proto/event_functions.h"
#include "game/proto/proc.h"
#include "game/system/game_flags.h"
#include "game/event/talk_state.h"
#ifdef PORT_GAME_SDK
char *strncpy(char *, const char *, u32);
#endif

#define GOES_ON_WITH POOL_STRING8027DF90(0x35, lbl_8027DFB8 + 0xd) // "message that is gone on with:%s\n"

// the talk that runs goes on with the message of a key
void TalkContinueForScript(const char *KEY) {
  u8 *TALK;
  void *TEXT;
  DebugPrint(GOES_ON_WITH, KEY);
  TEXT = MessageGet((char *)KEY);
  strncpy(TALK_KEY, KEY, 0x1E);
  TALK = (u8 *)ProcFind(TALK_SCRIPT);
  TalkStateGoOn(TALK_STATE);
  ProcHoldParent((Proc802B0BB8 *)TALK);
  ((TalkDialogProc *)TALK)->W.TEXT = TEXT;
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
