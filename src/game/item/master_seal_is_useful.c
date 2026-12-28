#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"

// whether a master seal can change the unit's class
s32 MasterSealIsUseful(Unit802BB9C4 *UNIT) {
  return UnitCanPromote(UNIT);
}
