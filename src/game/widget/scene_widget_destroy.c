#include "game/byte_pointer_vtbl.h"
#include "m2c/m2c_prelude.h"
#include "game/game_new.h"
#include "game/proto/widget_functions_apart.h"

#ifdef __MWERKS__
void __dl__FPv(void *OBJECT);
#endif

#ifndef __MWERKS__
#pragma cplusplus on
#endif
#include "game/widget/scene_widget_record.h"

// the destructor of a widget with a place in the scene (scene_widget_record.h)
#ifdef __MWERKS__
void *SceneWidgetDestroy(void *OBJECT, s32 FLAGS) {
  if (OBJECT != NULL) {
    ((SceneWidget800DC430 *)OBJECT)->WIDGET.VT = STATIC_VTABLE(SCENE_WIDGET_VTABLE);
    WidgetDestroy(OBJECT, 0);
    if ((s16)FLAGS > 0) {
      __dl__FPv(OBJECT);
    }
  }
  return OBJECT;
}
#else
PORT_C_ENTRY void *SceneWidgetDestroy(void *OBJECT, s32 FLAGS) {
  SceneWidget800DC430 *WIDGET = static_cast<SceneWidget800DC430 *>(OBJECT);
  if ((s16)FLAGS > 0) {
    delete WIDGET;
  } else if (WIDGET != NULL) {
    WIDGET->SceneWidget800DC430::~SceneWidget800DC430();
  }
  return OBJECT;
}
#endif
