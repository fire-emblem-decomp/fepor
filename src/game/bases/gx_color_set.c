#include "m2c/m2c_prelude.h"
#include "game/proto/bases_functions.h"

void GXColorSet(GXColor *COLOR, u8 RED, u8 GREEN, u8 BLUE, u8 ALPHA) {
  COLOR->r = RED;
  COLOR->g = GREEN;
  COLOR->b = BLUE;
  COLOR->a = ALPHA;
}
