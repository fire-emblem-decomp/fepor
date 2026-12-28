#include "m2c/m2c_prelude.h"
#include "game/proto/bases_functions.h"

void Rect16Set(Rect16 *RECT, s16 X0, s16 Y0, s16 X1, s16 Y1) {
  RECT->x0 = X0;
  RECT->y0 = Y0;
  RECT->x1 = X1;
  RECT->y1 = Y1;
}
