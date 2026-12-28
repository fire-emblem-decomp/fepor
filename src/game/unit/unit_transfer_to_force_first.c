#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_functions_apart.h"
#include "game/unit/unit_lists.h"

// moves the unit to the front of a faction's list, otherwise the same as UnitTransferToForce
void UnitTransferToForceFirst(Unit802BB9C4 *UNIT, s32 FACTION) {
  switch (FACTION) {
  case FACTION_PLAYER:
  case FACTION_THIRD:
  case FACTION_BROTHER:
    UnitClearDrops(UNIT);
    break;
  }
  ForceRemoveUnit(UNIT->GROUP, UNIT);
  ForceAddUnitFirst(&lbl_802D4744[FACTION], UNIT);
}
