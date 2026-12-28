#include "m2c/m2c_prelude.h"
#include "game/battle/hp_gauge_vtbl.h"
#include "game/widget_and_panel_vtbl.h"
#include "game/game_new.h"
#include "game/proto/widget_functions_apart.h"
#ifndef __MWERKS__
#pragma cplusplus on
#endif
#include "game/battle/hp_gauge_widget.h"
void __dt__3StrFv(void *p, s32 a);

#ifdef __MWERKS__
void __dl__FPv(void *p);
#endif

// the destructor of a gauge
PORT_C_ENTRY void *GaugeDestroy(void *OBJECT, s16 FLAGS) {
  Gauge8019A5DC *GAUGE = (Gauge8019A5DC *)OBJECT;
#ifdef __MWERKS__
  if (OBJECT != NULL) {
    GAUGE->BASE.BASE.VT = VTABLE_ADDRESS8028EBB8(lbl_802A08A0);
    __dt__3StrFv(&GAUGE->TEXNAME, -1);
    if (OBJECT != NULL) {
      GAUGE->BASE.BASE.VT = VTABLE_ADDRESS8028EBB8(lbl_80298040);
      WidgetDestroy(OBJECT, 0);
    }
    if (FLAGS > 0) {
      __dl__FPv(OBJECT);
    }
  }
#else
  if (FLAGS > 0) {
    delete GAUGE;
  } else if (GAUGE != NULL) {
    GAUGE->~Gauge8019A5DC();
  }
#endif
  return OBJECT;
}
