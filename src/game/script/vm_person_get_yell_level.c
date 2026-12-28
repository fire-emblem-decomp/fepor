#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/person_get_yell_level.h"
#include "game/proto/unit_functions.h"
#include "game/proto/script_functions.h"

// script call PersonGetYellLevel: the support level of two units, 0 to 3 for none, c, b and a, -1 when they can't support
s32 vm_PersonGetYellLevel(sptr PID, sptr PARTNER_PID) {
  Unit802BB9C4 *UNIT;
  Unit802BB9C4 *PARTNER;
  s8 UNIT_ROW;
  s8 PARTNER_ROW;

  UNIT = UnitGetByPID((const char *)PID);
  PARTNER = UnitGetByPID((const char *)PARTNER_PID);
  if (UNIT == NULL || PARTNER == NULL) {
    return -1;
  }
  UNIT_ROW = UnitFindSupportOfUnit(UNIT, PARTNER);
  PARTNER_ROW = UnitFindSupportOfUnit(PARTNER, UNIT);
  if (UNIT_ROW < 0 || PARTNER_ROW < 0) {
    return -1;
  }
  UnitGetSupportPoints(UNIT, UNIT_ROW);
  return (u8)PersonGetYellLevel(UNIT, UNIT_ROW);
}
