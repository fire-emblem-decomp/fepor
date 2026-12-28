#include "m2c/m2c_prelude.h"
#include "game/event/talk_key.h"
#include "game/event/talk_script.h"
#include "game/event/talk_strings.h"
#include "game/event/talk_work.h"
#include "game/proto/event_functions.h"
#include "game/proto/debug_functions.h"
#include "game/proto/text_functions.h"
#include "game/proto/proc.h"
#include "game/event/talk_state.h"
#ifdef PORT_GAME_SDK
char *strncpy(char *, const char *, u32);
#endif

#define GOES_ON_WITH POOL_STRING8027DF90(0x35, lbl_8027DFB8 + 0xd) // "message that is gone on with:%s\n"

// the same without a wait
void TalkContinue(char *KEY) {
  void *TALK;
  void *TEXT;

  DebugPrint(GOES_ON_WITH, KEY);
  TEXT = MessageGet(KEY);
  strncpy(TALK_KEY, KEY, 0x1E);
  TALK = ProcFind(TALK_SCRIPT);
  ((TalkDialogProc *)TALK)->W.TEXT = TEXT;
  TALK_STATE[0] &= ~TALK_HELD;
  ProcGoto(TALK, TALK_AT_SAY);
}
