#include "m2c/m2c_prelude.h"
#include "game/proto/widget_functions.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/tex_db.h"
#include "game/gfx/texture_palette.h"

#include "game/widget/texture_widget.h"

// loads the image of the texture widget
s32 TextureLoadImage(void *OBJECT, void *PATH) {
  Widget800E4084 *WIDGET = (Widget800E4084 *)OBJECT;
  TexturesLoadSlot(&WIDGET->TEX, StrChars((const StrRaw *)PATH));
  return 1;
}
