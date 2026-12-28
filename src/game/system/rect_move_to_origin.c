#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"

static inline void move(s16 *RECT, s16 X, s16 Y) {
  RECT[0] += X;
  RECT[1] += Y;
  RECT[2] += X;
  RECT[3] += Y;
}

// moves a rectangle (left, top, right, bottom) to 0, 0
void RectMoveToOrigin(s16 *RECT) {
  move(RECT, -RECT[0], -RECT[1]);
}
