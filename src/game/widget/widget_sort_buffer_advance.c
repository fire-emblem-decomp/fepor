#include "m2c/m2c_prelude.h"
#include "game/proto/widget_functions_apart.h"
typedef struct { s32 *p; s32 x; } It_800E2984;
// the place COUNT further in the buffer
void WidgetSortBufferAdvance(It_800E2984 *RESULT, It_800E2984 FROM, s32 COUNT) {
  It_800E2984 PLACE = FROM;
  PLACE.p += COUNT;
  *RESULT = PLACE;
}
