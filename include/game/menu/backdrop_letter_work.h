#ifndef GAME_BACKDROP_LETTER_WORK_H
#define GAME_BACKDROP_LETTER_WORK_H

#include "game/system/proc_view.h"

#include "game/menu/menu_backdrop_work.h"

typedef struct BackdropPieceWork {
  BackdropProc *PARENT;
  f32 X;
  f32 Y;
  f32 PERIOD;
  f32 TIME;
  s32 TEXTURE_ID;
} BackdropPieceWork;

PROC_VIEW(BackdropPieceProc, BackdropPieceWork)
PORT_LAYOUT(BackdropPieceWorkLayout,
  PORT_OFFSET(BackdropPieceProc, W.PARENT) == 0x30 &&
  PORT_OFFSET(BackdropPieceProc, W.X) == 0x34 &&
  PORT_OFFSET(BackdropPieceProc, W.Y) == 0x38 &&
  PORT_OFFSET(BackdropPieceProc, W.PERIOD) == 0x3c &&
  PORT_OFFSET(BackdropPieceProc, W.TIME) == 0x40 &&
  PORT_OFFSET(BackdropPieceProc, W.TEXTURE_ID) == 0x44)

#endif
