#include "m2c/m2c_prelude.h"
#include "game/event/talk_key.h"
#include "game/event/talk_strings.h"
#include "game/proto/debug_functions.h"
#include "game/proto/text_functions.h"
#include "game/event/talk_open.h"
#include "game/proto/event_functions_apart_2.h"
#include "game/proto/script_functions.h"
#ifdef PORT_GAME_SDK
char *strncpy(char *dst, const char *src, u32 n);
#endif

#define SAYS POOL_STRING8027DF90(0x52, lbl_8027DFB8 + 0x2a) // "message that is played:%s\n"

// opens a conversation with the message of a key. the script that asks for it waits, or gets it at once while a scene is skipped
void TalkOpen(char *KEY, Proc802B0BB8 *PARENT) {
  void *TEXT;
  void *TALK;

  DebugPrint(SAYS, KEY);
  TEXT = MessageGet(KEY);
  strncpy(TALK_KEY, KEY, 0x1E);
  TalkStateReset(TALK_STATE);
  TALK = ProcStartUnder(TALK_SCRIPT, (uptr)PARENT);
  clear_talk(TALK, TEXT);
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
