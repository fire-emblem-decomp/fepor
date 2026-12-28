#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"

u32 *UnitGetFlags(Unit802BB9C4 *UNIT) {
  return &UNIT->FLAGS;
}
