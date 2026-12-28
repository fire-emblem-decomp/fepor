#include "m2c/m2c_prelude.h"
#include "game/window_and_item_vtbl.h"
#include "game/game_new.h"
#include "game/proto/widget_functions_apart.h"
#include "game/proto/gfx_functions.h"

#ifdef __MWERKS__
void __dl__FPv(void *BLOCK);

#include "game/widget/texture_widget.h"

// the destructor of the texture widget
u8 *TextureDestroy(u8 *OBJECT, s16 FLAGS) {
  Widget800E4084 *TEXTURE = (Widget800E4084 *)OBJECT;
  if (OBJECT != NULL) {
    TEXTURE->BASE.VT = lbl_80298078;
    TexturesReleaseSlot(&TEXTURE->TEX);
    WidgetDestroy(OBJECT, 0);
    if (FLAGS > 0) {
      __dl__FPv(OBJECT);
    }
  }
  return OBJECT;
}
#else
#pragma cplusplus on
#include "game/widget/texture_widget.h"

PORT_C_ENTRY u8 *TextureDestroy(u8 *OBJECT, s16 FLAGS) {
  Widget800E4084 *TEXTURE = static_cast<Widget800E4084 *>(static_cast<void *>(OBJECT));
  if (FLAGS > 0) {
    delete TEXTURE;
  } else if (TEXTURE != NULL) {
    TEXTURE->~Widget800E4084();
  }
  return OBJECT;
}
#endif
