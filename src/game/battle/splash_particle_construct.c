#include "m2c/m2c_prelude.h"
#include "game/battle/particle_arrays.h"
#include "game/proto/battle_functions.h"

// the constructor of a splash
void SplashParticleConstruct(void *OBJECT) {
  SplashParticle *SPLASH = (SplashParticle *)OBJECT;
  SPLASH->next = NULL;
  SPLASH->prev = NULL;
}
