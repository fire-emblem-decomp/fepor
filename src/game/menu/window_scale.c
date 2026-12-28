#include "m2c/m2c_prelude.h"
#include "game/menu/window_record.h"
#include "game/proto/window_scale.h"

#ifdef __MWERKS__
inline Win8029C298 *WindowParent(Win8029C298 *WINDOW) { return WINDOW->PARENT; }
#define WINDOW_PARENT(WINDOW) WindowParent(WINDOW)
#else
#define WINDOW_PARENT(WINDOW) ((WINDOW)->PARENT)
#endif
// the scale of a window with those of all the windows around it
f32 WindowScale(Win8029C298 *WINDOW) {
  f32 SCALE = WINDOW->ZOOM;
  if (WINDOW_PARENT(WINDOW)) SCALE *= WindowScale(WINDOW_PARENT(WINDOW));
  return SCALE;
}
