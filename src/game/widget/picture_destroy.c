#include "m2c/m2c_prelude.h"
#include "game/widget_and_panel_vtbl.h"
#include "game/game_new.h"
#include "game/proto/widget_functions_apart.h"
#include "game/widget/strwin.h"
void __dt__3StrFv(void *STRING, s32 FLAGS);

#ifdef __MWERKS__
void __dl__FPv(StrWin *BLOCK);

// the destructor of the picture widget
StrWin *PictureDestroy(StrWin *PICTURE, s16 FLAGS) {
  if (PICTURE != NULL) {
    PICTURE->vt = VTABLE_ADDRESS8028EBB8(PICTURE_VTABLE);
    __dt__3StrFv(PICTURE->f54, -1);
    if (PICTURE != NULL) {
      PICTURE->vt = VTABLE_ADDRESS8028EBB8(lbl_80298040);
      WidgetDestroy(PICTURE, 0);
    }
    if (FLAGS > 0) {
      __dl__FPv(PICTURE);
    }
  }
  return PICTURE;
}
#else
#pragma cplusplus on
#include "game/widget/layout_items.h"

PORT_C_ENTRY StrWin *PictureDestroy(StrWin *OBJECT, s16 FLAGS) {
  Picture800E2BBC *PICTURE = static_cast<Picture800E2BBC *>(static_cast<void *>(OBJECT));
  if (FLAGS > 0) {
    delete PICTURE;
  } else if (PICTURE != NULL) {
    PICTURE->~Picture800E2BBC();
  }
  return OBJECT;
}
#endif
