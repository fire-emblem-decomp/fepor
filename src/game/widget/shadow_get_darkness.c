#include "m2c/m2c_prelude.h"
#include "game/proto/widget_functions.h"
#include "game/proto/GCamera.h"

// how dark the shadow of an actor is, from the two colours of light 0 and 192 at most
u8 ShadowGetDarkness(void) {
  const Light80067370 *LIGHT;
  s32 DARKNESS;

  LIGHT = (const Light80067370 *)LightGet(0);
  DARKNESS = ((LIGHT->DIFFUSE.r + LIGHT->DIFFUSE.g + LIGHT->DIFFUSE.b) / 3) * (0xFF - (LIGHT->AMBIENT.r + LIGHT->AMBIENT.g + LIGHT->AMBIENT.b) / 3) / 255;
  if (DARKNESS < 0) {
    DARKNESS = 0;
  }
  if (DARKNESS > 0xC0) {
    DARKNESS = 0xC0;
  }
  return DARKNESS;
}
