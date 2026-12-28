#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/unit_functions.h"
#include "game/proto/script_functions.h"

#pragma use_lmw_stmw on

// script call PersonSetYellLevel: sets the support level of two units, 0 to 3 for none, c, b and a. LV has the most points of
// the first three. -1 when the two can't support
s32 vm_PersonSetYellLevel(void *PID, void *PARTNER_PID, s32 LEVEL) {
  Unit802BB9C4 *UNIT;
  Unit802BB9C4 *PARTNER;
  s8 UNIT_ROW;
  s8 PARTNER_ROW;
  u8 POINTS;
  const Unit802BB9C4SupportEntry *ENTRY;
  s32 ROW;

  UNIT = UnitGetByPID(PID);
  PARTNER = UnitGetByPID(PARTNER_PID);
  if (UNIT == NULL || PARTNER == NULL) {
    return -1;
  }
  UNIT_ROW = UnitFindSupportOfUnit(UNIT, PARTNER);
  PARTNER_ROW = UnitFindSupportOfUnit(PARTNER, UNIT);
  if (UNIT_ROW < 0 || PARTNER_ROW < 0) {
    return -1;
  }
  ROW = UNIT_ROW;
  POINTS = UnitGetSupportPoints(UNIT, ROW);
  ENTRY = &PORT_PTR(Unit802BB9C4SupportTable, UNIT->PERSON->SUPPORTS)->E[ROW];
  switch (LEVEL) {
  case 0:
    POINTS = ENTRY->LV[0];
    break;
  case 1:
    POINTS = ENTRY->LV[1];
    break;
  case 2:
    POINTS = ENTRY->LV[2];
    break;
  case 3:
    POINTS = ENTRY->LV[2] + 1;
    break;
  }
  UNIT->SUPPORT[ROW] = POINTS;
  PARTNER->SUPPORT[PARTNER_ROW] = POINTS;
  return (u8)POINTS;
}
