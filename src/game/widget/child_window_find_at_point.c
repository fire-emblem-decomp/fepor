#include "m2c/m2c_prelude.h"
#pragma cplusplus on
#include "game/widget/desktop_widget.h"

// slot 18, slot 17 (ChildWindowFindAt) with a point
#ifdef __MWERKS__
extern "C" void ChildWindowFindAtPoint(Win800E4ED4Input *WINDOW, s32 *POINT) {
#else
extern "C" void ChildWindowFindAtPoint(Win800E4ED4 *WINDOW, s32 *POINT) {
#endif
  WINDOW->v17(POINT[0], POINT[1]);
}
