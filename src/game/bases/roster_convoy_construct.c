#include "game/byte_pointer_vtbl.h"
#include "game/bases/bases_window_vtbl.h"
#include "m2c/m2c_prelude.h"
#include "game/proto/bases_functions.h"
#pragma cplusplus on

#include "game/vslots.h"

#include "game/bases/roster_convoy_view.h"

#ifdef __MWERKS__
extern "C" {
void __ct__12Ctor8016A5D8Fllll(void *);

// the constructor of the roster with the convoy row, one row shown. the base takes the same place and size
Rec8016A580 *RosterConvoyConstruct(Rec8016A580 *WINDOW, s32 X, s32 Y, s32 HEIGHT, s32 LAYER) {
  __ct__12Ctor8016A5D8Fllll(WINDOW);
  WINDOW->VT = STATIC_VTABLE(lbl_8029BAD0);
  WINDOW->XD4 = 1;
  ((VSlots9 *)WINDOW)->v8();
  return WINDOW;
}
}
#endif
