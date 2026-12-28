#include "m2c/m2c_prelude.h"
#include "game/visitor_and_preview_vtbl.h"
#include "game/proto/bases_functions_apart.h"

#ifdef __MWERKS__
void *__ct__9V8029B814Flllll(void *WINDOW, s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 LAYER);

// the constructor of the window with the families of the forge
void **ForgeFamiliesNew(void **WINDOW, s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 LAYER) {
  __ct__9V8029B814Flllll(WINDOW, X, Y, WIDTH, HEIGHT, LAYER);
  *WINDOW = VTABLE_ADDRESS_8028EBE0(lbl_8029B7D8);
  return WINDOW;
}
#endif
