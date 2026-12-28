#include "m2c/m2c_prelude.h"
#include "game/widget_and_panel_vtbl.h"
#include "game/game_new.h"
#include "game/proto/widget_functions_apart.h"

#ifdef __MWERKS__
void __dl__FPv(void *OBJECT);
#endif

#ifndef __MWERKS__
#pragma cplusplus on
#endif
#include "game/widget/layer_functions.h"

// the destructor of a layer
#ifdef __MWERKS__
void *LayerDestroy(void *OBJECT, s32 FLAGS) {
  if (OBJECT != NULL) {
    ((Layer800DC908 *)OBJECT)->BASE.VT = VTABLE_ADDRESS8028EBB8(LAYER_VTABLE);
    WidgetDestroy(OBJECT, 0);
    if ((s16)FLAGS > 0) {
      __dl__FPv(OBJECT);
    }
  }
  return OBJECT;
}
#else
PORT_C_ENTRY void *LayerDestroy(void *OBJECT, s32 FLAGS) {
  Layer800DC908 *LAYER = static_cast<Layer800DC908 *>(OBJECT);
  if ((s16)FLAGS > 0) {
    delete LAYER;
  } else if (LAYER != NULL) {
    LAYER->Layer800DC908::~Layer800DC908();
  }
  return OBJECT;
}
#endif
