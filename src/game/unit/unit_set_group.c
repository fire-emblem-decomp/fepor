#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/proto/unit_functions.h"

// puts a unit under a faction and notes whose orders it follows then. the lists of units stay as they are
void UnitSetGroup(Unit802BB9C4 *UNIT, void *GROUP) {
  UNIT->GROUP = GROUP;
  UnitNoteOrderArmy(UNIT->ORDER_ARMY, (char *)UNIT);
}
