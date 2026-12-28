#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/proto/unit_functions.h"
#include "game/unit/unit_lookup.h"
#include "game/proto/unit_map_model.h"

// script call UnitTransferToForce: moves a unit to another faction and gives it the affiliation of a unit there
s32 vm_UnitTransferToForce(u8 UNIT_ID, s32 FACTION) {
  Unit802BB9C4 *UNIT = unit_by_id(UNIT_ID);
  u8 *OTHER;
  if (UNIT == NULL || UNIT->PERSON == NULL) {
    return 0;
  }
  OTHER = ForceGetFirstPerson(FACTION);
  if (OTHER != NULL) {
    UnitSetAffiliation(UNIT, ((Unit802BB9C4 *)OTHER)->AFFILIATION);
  }
  UnitTransferToForce(UNIT, FACTION);
  UnitUpdateArmyColor(UNIT);
  return 1;
}
