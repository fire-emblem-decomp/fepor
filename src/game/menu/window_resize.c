#include "m2c/m2c_prelude.h"
#pragma cplusplus on
#ifdef __MWERKS__
#pragma opt_propagation off
struct Size { s16 x, y; };
struct Window {
  virtual ~Window();
};
typedef void (Window::*SizeSetter)(const Size &SIZE);
// the size comes back through a pointer, its class has a copy constructor
struct SizeReturn : Size {
  SizeReturn(const SizeReturn &OTHER) { x = OTHER.x; y = OTHER.y; }
};
typedef SizeReturn (Window::*SizeGetter)();
struct Change;
extern "C" Change *WindowSizeProcStart(void *OWNER, Window *WINDOW, const Size &END, SizeSetter SET, SizeGetter GET, u8 BLOCKING);
// WindowEdgesSetSize and WindowEdgesGetSize
extern "C" SizeSetter lbl_8029C340;
extern "C" SizeGetter lbl_8029C34C;
static inline SizeSetter size_setter() { return lbl_8029C340; }
static inline SizeGetter size_getter() { return lbl_8029C34C; }
#pragma optimization_level 3
// starts to give a window another size. BLOCKING holds the owner until it is done
extern "C" void WindowResize(void *OWNER, Window *WINDOW, const Size &END, u8 BLOCKING) {
  WindowSizeProcStart(OWNER, WINDOW, END, size_setter(), size_getter(), BLOCKING);
}
#else
#include "game/menu/window_size_work.h"

PORT_C_ENTRY void WindowResize(Proc802B0BB8 *OWNER, V8029C298 *WINDOW, const BasesWindowSizePoint &END, u8 BLOCKING) {
  WindowSizeProcStart(OWNER, WINDOW, END, BLOCKING);
}
#endif
