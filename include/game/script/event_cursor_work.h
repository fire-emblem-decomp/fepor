#ifndef GAME_EVENT_CURSOR_WORK_H
#define GAME_EVENT_CURSOR_WORK_H

#include "game/system/proc_view.h"

typedef struct EventCursorWork {
  s32 X;
  s32 Y;
} EventCursorWork;

PROC_VIEW(EventCursorProc, EventCursorWork)
PORT_LAYOUT(EventCursorWorkLayout,
  PORT_OFFSET(EventCursorProc, W.X) == 0x30 &&
  PORT_OFFSET(EventCursorProc, W.Y) == 0x34)

#endif
