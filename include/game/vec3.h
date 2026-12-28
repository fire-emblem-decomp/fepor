// three floats, the layout of dolphin's Vec
#ifndef GAME_VEC3_H
#define GAME_VEC3_H
#ifdef PORT_GAME_SDK
typedef struct Vec {
  f32 x, y, z;
} Vec;
#endif
#endif
