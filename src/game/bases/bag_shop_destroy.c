#include "m2c/m2c_prelude.h"
#include "game/native_vtbl.h"
#include "game/bases/bag_vtables.h"
#include "game/visitor_and_preview_vtbl.h"
#include "game/game_new.h"
#include "game/proto/menu_functions_apart.h"

#ifdef __MWERKS__
void __dl__FPv(void *);

// destroys the bag of the shops
void *BagShopDestroy(u8 *OBJECT, s16 DELETES) {
  Win8029C270 *WINDOW = (Win8029C270 *)OBJECT;
  if (WINDOW) {
    WINDOW->BASE.VT = VTABLE_ADDRESS_8028EBE0(__vt__12Ctor80195C0C);
    if (OBJECT) {
      WINDOW->BASE.VT = VTABLE_ADDRESS8028EBB8(__vt__9V8029DCD8);
      ListWindowDestroy(WINDOW, 0);
    }
    if (DELETES > 0) {
      __dl__FPv(OBJECT);
    }
  }
  return OBJECT;
}
#else
#pragma cplusplus on
#include "game/menu/ui_constructors.h"

PORT_C_ENTRY void *BagShopDestroy(u8 *OBJECT, s16 DELETES) {
  if (OBJECT != NULL) {
    Ctor80195C0C *WINDOW = reinterpret_cast<Ctor80195C0C *>(OBJECT);
    if ((s16)DELETES > 0) delete WINDOW;
    else WINDOW->~Ctor80195C0C();
  }
  return OBJECT;
}
#endif
