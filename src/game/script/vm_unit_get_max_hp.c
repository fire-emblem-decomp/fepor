#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/proto/unit_get_max_hp.h"
#include "game/unit/unit_record.h"

// script call UnitGetMaxHP
s32 vm_UnitGetMaxHP(u8 UNIT_ID) {
  Unit802BB9C4 *UNIT;

  if (UNIT_ID != 0) {
    UNIT = &lbl_802BB9C4[UNIT_ID - 1];
  } else {
    UNIT = NULL;
  }
  if (UNIT == NULL) {
    return 0;
  }
  return UnitGetMaxHP(UNIT);
}
