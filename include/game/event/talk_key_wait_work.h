// a conversation that waits for a button (E_TalkKeyWait2), with a picture that shows it
#ifndef GAME_TALK_KEY_WAIT_WORK_H
#define GAME_TALK_KEY_WAIT_WORK_H

#include "game/system/proc_view.h"

#include "game/event/rect_record.h"
struct T_80109490;

typedef struct TalkKeyWaitWork {
  const char *RECT_NAME;
  s16 X;
  s16 Y;
  struct T_80109490 *RECT;
} TalkKeyWaitWork;

PROC_VIEW(TalkKeyWaitProc, TalkKeyWaitWork)
PORT_LAYOUT(TalkKeyWaitWorkLayout,
  PORT_OFFSET(TalkKeyWaitProc, W.RECT_NAME) == 0x30 &&
  PORT_OFFSET(TalkKeyWaitProc, W.X) == 0x34 &&
  PORT_OFFSET(TalkKeyWaitProc, W.Y) == 0x36 &&
  PORT_OFFSET(TalkKeyWaitProc, W.RECT) == 0x38)

#endif
