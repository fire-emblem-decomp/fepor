// a window of a conversation that opens or closes, by its alpha
#ifndef GAME_TALK_WINDOW_FADE_WORK_H
#define GAME_TALK_WINDOW_FADE_WORK_H

#include "game/system/proc_view.h"

struct TalkWindowProc;

typedef struct TalkFadeWork {
  struct TalkWindowProc *WINDOW;
  s32 TIME;
  s32 DURATION;
  s32 FROM;
  s32 TO;
} TalkFadeWork;

PROC_VIEW(TalkFadeProc, TalkFadeWork)
PORT_LAYOUT(TalkFadeWorkLayout,
  PORT_OFFSET(TalkFadeProc, W.WINDOW) == 0x30 &&
  PORT_OFFSET(TalkFadeProc, W.TIME) == 0x34 &&
  PORT_OFFSET(TalkFadeProc, W.DURATION) == 0x38 &&
  PORT_OFFSET(TalkFadeProc, W.FROM) == 0x3c &&
  PORT_OFFSET(TalkFadeProc, W.TO) == 0x40)

#endif
