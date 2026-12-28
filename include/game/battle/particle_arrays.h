#ifndef GAME_PARTICLE_ARRAYS_H
#define GAME_PARTICLE_ARRAYS_H

#include "game/model/node.h"
#include "game/pool.h"
#include "game/vec3.h"

typedef struct SplashParticle {
  struct SplashParticle *next;
  struct SplashParticle *prev;
  GNode body;
} SplashParticle;

typedef struct SplashParticlePool {
  SplashParticle *arr;
  SplashParticle **ptrs;
  SplashParticle **free;
  SplashParticle *head;
  SplashParticle *tail;
  s32 count;
  s32 capacity;
} SplashParticlePool;

// a footprint, LIFE in ticks
typedef struct PartState {
  Vec pos;
  f32 ang;
  s16 life;
} PartState;

typedef struct Part {
  struct Part *next;
  struct Part *prev;
  PartState STATE;
} Part;
#endif
