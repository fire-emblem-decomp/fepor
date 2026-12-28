#include "game/byte_pointer_vtbl.h"
#include "game/widget/camera_widget_vtbl.h"
#include "m2c/m2c_prelude.h"
#include "game/widget_and_panel_vtbl.h"
#include "game/game_new.h"
#include "game/proto/widget_functions_apart.h"
#ifndef __MWERKS__
#pragma cplusplus on
#endif
#include "game/widget/camera_widget.h"
#ifdef __MWERKS__
void *__dt__3StrFv(void *STRING, s16 FLAGS);
void __destroy_arr(void *ARRAY, void *(*DESTROY)(void *, s16), u32 SIZE, u32 COUNT);
void __dl__FPv(void *BLOCK);
#endif

// the destructor of the camera widget
PORT_C_ENTRY void *SceneCameraDestroy(void *OBJECT, s16 FLAGS) {
  if (OBJECT != NULL) {
#ifdef __MWERKS__
    Widget800E9CB0 *WIDGET = OBJECT;
    WIDGET->BASE.WIDGET.VT = VTABLE_ADDRESS8028EBB8(lbl_80298260);
    __destroy_arr(WIDGET->NAMES, __dt__3StrFv, 0xC, 3);
    __dt__3StrFv(&WIDGET->NAME, -1);
    if (OBJECT != NULL) {
      WIDGET->BASE.WIDGET.VT = STATIC_VTABLE(SCENE_WIDGET_VTABLE);
      WidgetDestroy(OBJECT, 0);
    }
#else
    Widget800E9CB0 *WIDGET = static_cast<Widget800E9CB0 *>(OBJECT);
    if (FLAGS > 0) {
      delete WIDGET;
    } else {
      WIDGET->~Widget800E9CB0();
    }
    return OBJECT;
#endif
    if (FLAGS > 0) {
      __dl__FPv(OBJECT);
    }
  }
  return OBJECT;
}
