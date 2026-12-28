#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions_apart.h"
#include "game/unit/unit_lists.h"

// empties a list and gives it its faction
void ForceInit(void *FORCE, s32 FACTION) {
  UnitList802D4744 *LIST = FORCE;
  LIST->first = 0;
  LIST->last = 0;
  LIST->kind = FACTION;
}
