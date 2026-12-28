#include "m2c/m2c_prelude.h"
#include "game/window_and_item_vtbl.h"
#include "game/game_new.h"
#include "game/proto/child_window.h"
#ifndef __MWERKS__
#pragma cplusplus on
#endif
#include "game/widget/caption_widget.h"

#ifdef __MWERKS__
void __dt__3StrFv(StrRaw *STRING, s32 FLAGS);
void __dl__FPv(void *OBJECT);
#endif

// the destructor of a caption
PORT_C_ENTRY void *CaptionDestroy(void *OBJECT, s16 FLAGS) {
#ifdef __MWERKS__
  Widget800DBB84 *CAPTION = OBJECT;
  if (OBJECT != NULL) {
    CAPTION->BASE.BASE.BASE.VT = VTABLE_ADDRESS_8028E1BC(CAPTION_VTABLE);
    __dt__3StrFv(&CAPTION->TEXT, -1);
    ChildWindowDestroy(OBJECT, 0);
    if (FLAGS > 0) {
      __dl__FPv(OBJECT);
    }
  }
#else
  Widget800DBB84 *CAPTION = static_cast<Widget800DBB84 *>(OBJECT);
  if (FLAGS > 0) {
    delete CAPTION;
  } else if (CAPTION != NULL) {
    CAPTION->~Widget800DBB84();
  }
#endif
  return OBJECT;
}
