#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_functions_apart.h"
#include "game/unit/unit_lists.h"

// moves the unit to the end of a faction's list. units of the player, the third army or the brothers drop no items
void UnitTransferToForce(Unit802BB9C4 *UNIT, s32 FACTION) {
  switch (FACTION) {
  case FACTION_PLAYER:
  case FACTION_THIRD:
  case FACTION_BROTHER:
    UnitClearDrops(UNIT);
    break;
  }
  ForceRemoveUnit(UNIT->GROUP, UNIT);
  ForceAddUnit(&lbl_802D4744[FACTION], UNIT);
}
