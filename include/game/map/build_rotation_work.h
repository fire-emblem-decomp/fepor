#ifndef GAME_BUILD_ROTATION_WORK_H
#define GAME_BUILD_ROTATION_WORK_H

#include "game/system/proc_view.h"

struct Ent8037554C;

typedef struct RotateEntityWork {
  struct Ent8037554C *ENTITY;
  u8 PAD34[0x4];
  f32 ANGLE;
  s32 DURATION;
  s32 ELAPSED;
  f32 FROM;
  f32 TO;
} RotateEntityWork;

PROC_VIEW(RotateEntityProc, RotateEntityWork)
PORT_LAYOUT(RotateEntityWorkLayout,
  PORT_OFFSET(RotateEntityProc, W.ENTITY) == 0x30 &&
  PORT_OFFSET(RotateEntityProc, W.ANGLE) == 0x38 &&
  PORT_OFFSET(RotateEntityProc, W.DURATION) == 0x3c &&
  PORT_OFFSET(RotateEntityProc, W.ELAPSED) == 0x40 &&
  PORT_OFFSET(RotateEntityProc, W.FROM) == 0x44 &&
  PORT_OFFSET(RotateEntityProc, W.TO) == 0x48)

#endif
