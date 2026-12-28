#ifndef GAME_BUILD_ANIM_WORK_H
#define GAME_BUILD_ANIM_WORK_H

#include "game/system/proc_view.h"

struct Ent8037554C;
struct GNode;

typedef struct AnimateEntityWork {
  struct Ent8037554C *ENTITY;
  struct GNode *NODE;
  f32 X;
  f32 Z;
  f32 Y;
  s32 MODE;
  u8 FINISHED;
} AnimateEntityWork;

PROC_VIEW(AnimateEntityProc, AnimateEntityWork)
PORT_LAYOUT(AnimateEntityWorkLayout,
  PORT_OFFSET(AnimateEntityProc, W.ENTITY) == 0x30 &&
  PORT_OFFSET(AnimateEntityProc, W.NODE) == 0x34 &&
  PORT_OFFSET(AnimateEntityProc, W.X) == 0x38 &&
  PORT_OFFSET(AnimateEntityProc, W.Z) == 0x3c &&
  PORT_OFFSET(AnimateEntityProc, W.Y) == 0x40 &&
  PORT_OFFSET(AnimateEntityProc, W.MODE) == 0x44 &&
  PORT_OFFSET(AnimateEntityProc, W.FINISHED) == 0x48)

#endif
