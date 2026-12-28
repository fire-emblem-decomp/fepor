#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/unit/unit_lists.h"

// the list of the units of a faction
UnitList802D4744 *ForceGet(s32 FACTION) {
  return &lbl_802D4744[FACTION];
}
