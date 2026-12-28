#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"

// what is left of a change to a value that has to stay between 0 and MAX, so healing never goes over the full hp
s32 ClampChange(s32 VALUE, s32 MAX, s32 CHANGE) {
  s32 RESULT;
  s32 LEFT;

  LEFT = CHANGE;
  RESULT = VALUE + LEFT;
  if (RESULT > MAX) {
    return MAX - VALUE;
  }
  if (RESULT < 0) {
    LEFT = -VALUE;
  }
  return LEFT;
}
