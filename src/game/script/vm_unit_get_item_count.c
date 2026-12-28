#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/unit/unit_record.h"
#include "game/proto/unit_functions.h"

// script call UnitGetItemCount
s32 vm_UnitGetItemCount(u8 UNIT_ID) {
  s32 A;
  Unit802BB9C4 *UNIT;
  s32 B;

  if (UNIT_ID != 0) {
    UNIT = &lbl_802BB9C4[UNIT_ID - 1];
  } else {
    UNIT = NULL;
  }
  if (UNIT == NULL || UNIT->PERSON == NULL) {
    return 0;
  }
  A = UnitGetItemCount((u8 *)UNIT);
  B = UnitGetWeaponCount(UNIT);
  return B + A;
}
