#include "m2c/m2c_prelude.h"
#include "game/native_vtbl.h"
#include "game/bases/bag_vtables.h"
#include "game/game_new.h"
#include "game/proto/bases_functions.h"
#include "game/proto/menu_functions_apart.h"

#ifdef __MWERKS__
void __dl__FPv(void *);

// destroys the bag of the unit screens
void *BagDestroy(void *OBJECT, s32 DELETES) {
  if (OBJECT != NULL) {
    *(void **)OBJECT = VTABLE_ADDRESS8028EBB8(__vt__9V8029DCD8);
    ListWindowDestroy(OBJECT, 0);
    if ((s16)DELETES > 0) {
      __dl__FPv(OBJECT);
    }
  }
  return OBJECT;
}
#else
#pragma cplusplus on
#include "game/menu/ui_constructors.h"

PORT_C_ENTRY void *BagDestroy(void *OBJECT, s32 DELETES) {
  if (OBJECT != NULL) {
    V8029DCD8 *WINDOW = reinterpret_cast<V8029DCD8 *>(OBJECT);
    if ((s16)DELETES > 0) delete WINDOW;
    else WINDOW->~V8029DCD8();
  }
  return OBJECT;
}
#endif
