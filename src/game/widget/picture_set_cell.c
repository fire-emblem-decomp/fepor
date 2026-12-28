#include "m2c/m2c_prelude.h"
#include "game/widget/layout_items.h"
#include "game/proto/widget_functions.h"

#ifdef __MWERKS__
// which cell of its texture the picture shows
void PictureSetCell(void *PICTURE, s32 CELL) {
    ((Picture800E2BBC *)PICTURE)->CELL = CELL;
}
#endif
