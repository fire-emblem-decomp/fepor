#ifndef GAME_BUILD_ROCK_WORK_H
#define GAME_BUILD_ROCK_WORK_H

#include "game/system/proc_view.h"
#include "game/map/current_map.h"
#include "game/model/node.h"
#include "game/vec3.h"

typedef struct BuildRockMotion {
  Ent8037554C *ENTRY;
  void *FOLLOW;
  s16 F8;
  u8 DIRECTION;
  u8 PATH_INDEX;
  u8 START_X;
  u8 START_Y;
  u8 TILE_X;
  u8 TILE_Y;
  Vec POS;
  f32 VERTICAL_SPEED;
  Vec AXIS;
  f32 SPEED;
  f32 ACCELERATION;
  s32 (*ON_STEP)(s32, s32, sptr);
  f32 ANGLE;
  Mtx MATRIX;
  u8 PATH[0x40];
} BuildRockMotion;

typedef struct BuildRockWork {
  BuildRockMotion *MOTION;
} BuildRockWork;

PROC_VIEW(BuildRockProc, BuildRockWork)
#endif
