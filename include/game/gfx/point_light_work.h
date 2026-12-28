#ifndef GAME_POINT_LIGHT_WORK_H
#define GAME_POINT_LIGHT_WORK_H

#include "game/system/proc_view.h"

#include "game/gfx/light_fog.h"
#include "game/gxcolor.h"

typedef struct PointLightWork {
  s8 SLOT;
  u8 MODE;
  s8 STEP;
  u8 PAD33[0x1];
  s16 DURATION;
  s16 ELAPSED;
  GXColor COLOR;
  Vec POSITION;
  f32 RADIUS;
  Light80067370 *LIGHT;
} PointLightWork;

PROC_VIEW(PointLightProc, PointLightWork)
PORT_LAYOUT(PointLightWorkLayout,
  PORT_OFFSET(PointLightProc, W.SLOT) == 0x30 &&
  PORT_OFFSET(PointLightProc, W.MODE) == 0x31 &&
  PORT_OFFSET(PointLightProc, W.STEP) == 0x32 &&
  PORT_OFFSET(PointLightProc, W.DURATION) == 0x34 &&
  PORT_OFFSET(PointLightProc, W.ELAPSED) == 0x36 &&
  PORT_OFFSET(PointLightProc, W.COLOR.r) == 0x38 &&
  PORT_OFFSET(PointLightProc, W.COLOR.g) == 0x39 &&
  PORT_OFFSET(PointLightProc, W.COLOR.b) == 0x3a &&
  PORT_OFFSET(PointLightProc, W.COLOR.a) == 0x3b &&
  PORT_OFFSET(PointLightProc, W.POSITION.x) == 0x3c &&
  PORT_OFFSET(PointLightProc, W.POSITION.y) == 0x40 &&
  PORT_OFFSET(PointLightProc, W.POSITION.z) == 0x44 &&
  PORT_OFFSET(PointLightProc, W.RADIUS) == 0x48 &&
  PORT_OFFSET(PointLightProc, W.LIGHT) == 0x4c)

#endif
