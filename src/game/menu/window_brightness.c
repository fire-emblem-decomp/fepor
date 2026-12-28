#include "m2c/m2c_prelude.h"
#include "game/proto/window_brightness.h"
#pragma force_active off

/* tu file WindowBrightness */
#pragma push
// WindowParent has to be defined here, so that the calls inside the recursion are written out eight deep and then call it

#pragma cplusplus on
#include "game/menu/ui_constructors.h"

#ifdef __MWERKS__
extern "C" PORT_WEAK V8029C298 *WindowParent(V8029C298 *WINDOW) {
  return WINDOW->PARENT;
}
#define WINDOW_PARENT(WINDOW) WindowParent(WINDOW)
#else
#define WINDOW_PARENT(WINDOW) ((WINDOW)->PARENT)
#endif

#pragma force_active on
// how bright a window is with everything it hangs in, 0 to 1
extern "C" f32 WindowBrightness(V8029C298 *WINDOW) {
  f32 PRODUCT = WINDOW->BRIGHTNESS;
  if (WINDOW_PARENT(WINDOW) != NULL) {
    PRODUCT *= WindowBrightness(WINDOW_PARENT(WINDOW));
  }
  return PRODUCT;
}
#pragma pop
