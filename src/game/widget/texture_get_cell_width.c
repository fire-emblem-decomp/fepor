#include "m2c/m2c_prelude.h"
#include "game/widget/texture_widget.h"

#include "game/proto/widget_functions.h"

// how wide one cell of the texture is
s32 TextureGetCellWidth(void *OBJECT) {
#ifndef __MWERKS__
  if (OBJECT == NULL) return 0;
#endif
  return ((Widget800E4084 *)OBJECT)->CELLW;
}
