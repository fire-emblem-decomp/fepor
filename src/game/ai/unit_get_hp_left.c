#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/proto/ai_functions.h"

// the hp the unit has left
u8 UnitGetHPLeft(Unit802BB9C4 *UNIT) {
  return UNIT->UHP;
}
