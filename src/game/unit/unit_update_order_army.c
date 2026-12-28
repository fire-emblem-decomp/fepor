#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/proto/unit_functions.h"

// notes again whose orders a unit follows
void UnitUpdateOrderArmy(Unit802BB9C4 *UNIT) {
  UnitNoteOrderArmy(UNIT->ORDER_ARMY, (char *)UNIT);
}
