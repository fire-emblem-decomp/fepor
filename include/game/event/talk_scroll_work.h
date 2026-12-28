// a window of a conversation that scrolls by a line or by a whole page
#ifndef GAME_TALK_SCROLL_WORK_H
#define GAME_TALK_SCROLL_WORK_H

#include "game/event/talk_window_work.h"

typedef struct TalkAdvanceWork {
  TalkWindowProc *WINDOW;
  s32 DISTANCE;
  s32 DURATION;
  // the page is over, all lines are emptied then
  s32 RESET_ALL;
} TalkAdvanceWork;

PROC_VIEW(TalkAdvanceProc, TalkAdvanceWork)
PORT_LAYOUT(TalkAdvanceWorkLayout, PORT_OFFSET(TalkAdvanceProc, W.WINDOW) == 0x30 &&
  PORT_OFFSET(TalkAdvanceProc, W.RESET_ALL) == 0x3C)

#endif
