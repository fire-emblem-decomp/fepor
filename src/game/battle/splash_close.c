#include "m2c/m2c_prelude.h"
#include "game/battle/splash_work.h"
#include "game/game_new.h"
#include "game/battle/particle_arrays.h"
#include "game/proto/battle_functions.h"
#include "game/proto/GActor.h"
#include "game/proto/arena.h"
#ifdef __MWERKS__
void __dl__FPv(void *BLOCK);
#else
#include "game/msl_array.h"
#endif

#pragma optimization_level 2
#pragma opt_propagation off
// the end of an actor's splashes
void SplashClose(void *OBJECT) {
  SplashEffectProc *PROC = (SplashEffectProc *)OBJECT;
#ifdef __MWERKS__
  SplashParticlePool *POOL;
  s32 i;
  s32 OFFSET;

  i = 0;
  OFFSET = i;
  do {
    ActorDelete(&((SplashParticle *)((u8 *)((SplashParticlePool *)PROC->W.POOL)->arr + OFFSET))->body);
    i++;
    OFFSET += sizeof(SplashParticle);
  } while (i < 16);
  ActorDelete(PROC->W.RENDER_MODEL);
  POOL = (SplashParticlePool *)PROC->W.POOL;
  if (POOL != NULL) {
    if (POOL->arr != NULL) {
      if (POOL->arr != NULL) {
        // rule: bytes the array allocation cookie sits 0x10 below the elements
        ArenaFreeTagged((u8 *)POOL->arr - 0x10);
      }
      POOL->arr = NULL;
    }
    if (POOL->ptrs != NULL) {
      ArenaFreeTagged(POOL->ptrs);
      POOL->ptrs = NULL;
    }
    __dl__FPv(POOL);
  }
  PROC->W.POOL = NULL;
#else
  SplashParticlePool *POOL = (SplashParticlePool *)PROC->W.POOL;
  if (POOL != NULL) {
    for (s32 i = 0; i < POOL->capacity; ++i) {
      ActorDelete(&POOL->arr[i].body);
    }
    ArenaFreeTagged(port_destroy_new_array(POOL->arr, NULL));
    ArenaFreeTagged(POOL->ptrs);
    __dl__FPv(POOL);
    PROC->W.POOL = NULL;
  }
  if (PROC->W.RENDER_MODEL != NULL) {
    ActorDelete(PROC->W.RENDER_MODEL);
    PROC->W.RENDER_MODEL = NULL;
  }
#endif
}
