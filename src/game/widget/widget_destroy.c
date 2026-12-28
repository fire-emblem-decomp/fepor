#include "game/byte_pointer_vtbl.h"
#include "m2c/m2c_prelude.h"
#include "game/game_new.h"
#ifndef __MWERKS__
#pragma cplusplus on
#include "game/str_lifecycle.h"
#endif
#include "game/widget/widget_record.h"
#include "game/proto/widget_functions_apart.h"
#ifdef __MWERKS__
void __dt__3StrFv(void *TEXT, s32 FLAGS);
void __dl__FPv(void *OBJECT);
#endif

// the destructor of a widget
#ifdef __MWERKS__
void *WidgetDestroy(void *OBJECT, s16 FLAGS) {
  Widget800DFFEC *WIDGET = OBJECT;
  if (OBJECT != NULL) {
    WIDGET->VT = STATIC_VTABLE(WIDGET_VTABLE);
    __dt__3StrFv(&WIDGET->LAYERNAME, -1);
    __dt__3StrFv(&WIDGET->NAME, -1);
    __dt__3StrFv(&WIDGET->CLASS, -1);
    if (FLAGS > 0) {
      __dl__FPv(OBJECT);
    }
  }
  return OBJECT;
}
#else
PORT_C_ENTRY void *WidgetDestroy(void *OBJECT, s16 FLAGS) {
  Widget800DFFEC *WIDGET = static_cast<Widget800DFFEC *>(OBJECT);
  if (FLAGS > 0) {
    delete WIDGET;
  } else if (WIDGET != NULL) {
    WIDGET->Widget800DFFEC::~Widget800DFFEC();
  }
  return OBJECT;
}
#endif
