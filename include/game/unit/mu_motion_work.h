#ifndef GAME_MU_MOTION_WORK_H
#define GAME_MU_MOTION_WORK_H

#include "game/system/proc_view.h"
#include "game/unit/unit_record.h"
#include "game/gxcolor.h"

typedef struct MuTargetWork {
  Unit802BB9C4 *UNIT;
} MuTargetWork;

PROC_VIEW(MuTargetProc, MuTargetWork)

typedef struct MuBlendWork {
  Unit802BB9C4 *UNIT;
  Unit802BB9C4Spr *SPRITE;
  s32 ANIMATION;
  s32 DURATION;
  s32 TIME;
} MuBlendWork;

PROC_VIEW(MuBlendProc, MuBlendWork)

typedef struct MuRotationWork {
  Unit802BB9C4 *UNIT;
  // the angle the caller asked for. END_ANGLE is the same one, or a full turn more
  f32 ANGLE;
  s32 DURATION;
  s32 TIME;
  f32 START_ANGLE;
  f32 END_ANGLE;
} MuRotationWork;

PROC_VIEW(MuRotationProc, MuRotationWork)

typedef struct MuColourWork {
  Unit802BB9C4 *UNIT;
  GXColor FROM;
  GXColor TO;
  s32 DURATION;
  s32 TIME;
} MuColourWork;

PROC_VIEW(MuColourProc, MuColourWork)

typedef struct MuFlashWork {
  Unit802BB9C4 *UNIT;
  GXColor FROM;
  GXColor TO;
  u8 PAD3C[4];
  s32 DURATION;
  s32 TIME;
} MuFlashWork;

PROC_VIEW(MuFlashProc, MuFlashWork)

typedef struct MuTrajectWork {
  Unit802BB9C4 *UNIT;
  GXColor COLOUR;
  Proc802B0BB8 *EFFECT;
} MuTrajectWork;

PROC_VIEW(MuTrajectProc, MuTrajectWork)

typedef struct MuQuakeWork {
  Unit802BB9C4 *UNIT;
  f32 DELTA;
  s32 DURATION;
  f32 MAGNITUDE;
  s32 TIME;
  f32 PHASE;
} MuQuakeWork;

PROC_VIEW(MuQuakeProc, MuQuakeWork)

typedef struct MuBounceWork {
  Unit802BB9C4 *UNIT;
  f32 X;
  f32 Y;
  f32 HEIGHT;
  f32 VELOCITY;
  f32 GRAVITY;
  f32 TIME;
  f32 BOUNCE;
} MuBounceWork;

PROC_VIEW(MuBounceProc, MuBounceWork)

typedef struct MuDeadWork {
  Unit802BB9C4 *UNIT;
  s32 TIME;
  u8 PAD38[4];
  s32 DURATION;
} MuDeadWork;

PROC_VIEW(MuDeadProc, MuDeadWork)
#endif
