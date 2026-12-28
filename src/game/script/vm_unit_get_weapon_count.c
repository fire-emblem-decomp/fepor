#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/script_functions.h"
#include "game/unit/unit_record.h"

// script call UnitGetWeaponCount
u8 vm_UnitGetWeaponCount(u8 UNIT_ID) {
  Unit802BB9C4 *UNIT;

  if (UNIT_ID != 0) {
    UNIT = &lbl_802BB9C4[UNIT_ID - 1];
  } else {
    UNIT = NULL;
  }
  if (UNIT == NULL || UNIT->KEY == 0) {
    return 0;
  }
  return (s32)UnitGetWeaponCount(UNIT);
}
