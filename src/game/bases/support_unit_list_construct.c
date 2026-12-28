#include "m2c/m2c_prelude.h"
#include "game/bases/bases_window_vtbl.h"
#include "game/window_and_item_vtbl.h"
#include "game/proto/bases_functions.h"
#pragma cplusplus on
#include "game/proto/bases_functions.h"

#include "game/vslots.h"
#ifdef __MWERKS__
#include "game/bases/roster_window.h"

extern "C" {
void __ct__12Ctor8016A5D8Fllll(void *);

// the constructor of the unit list with map models (SupportUnitWindow on a host). the four numbers are still in their registers for
// the constructor of the roster
VSlots9 *SupportUnitListConstruct(VSlots9 *WINDOW, s32 X, s32 Y, s32 HEIGHT, s32 LAYER) {
  __ct__12Ctor8016A5D8Fllll(WINDOW);
  ((ModelMenuNative *)WINDOW)->BASE.BASE.VT = VTABLE_ADDRESS_8028E1BC(lbl_8029BA7C);
  WINDOW->v8();
  return WINDOW;
}
}
#endif
