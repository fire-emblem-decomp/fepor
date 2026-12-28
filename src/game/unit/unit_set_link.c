#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"

// the unit it carries or that carries it, NULL for none
void UnitSetLink(Unit802BB9C4 *UNIT, Unit802BB9C4 *LINKED) {
  UNIT->LINK = LINKED;
}
