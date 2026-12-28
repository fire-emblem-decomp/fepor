#ifndef GAME_UNIT_MOTION_TABLES_H
#define GAME_UNIT_MOTION_TABLES_H

#include "game/vec3.h"

typedef struct {
  f32 v[4];
} EffectAngles802828F0;

typedef struct {
  u16 ANIMATIONS[14];
  EffectAngles802828F0 ang;
  Vec axis;
  Vec dir;
} EffectData802828F0;

PORT_C_BEGIN
extern char *lbl_80282880[28];
extern EffectData802828F0 lbl_802828F0;
extern char lbl_8028293C[5];
extern char lbl_80282941[11];
extern char lbl_8028294C[5];
PORT_C_END

#endif
