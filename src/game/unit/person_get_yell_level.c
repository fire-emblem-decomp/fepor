#include "m2c/m2c_prelude.h"
#include "game/proto/person_get_yell_level.h"
#include "game/unit/unit_record.h"

// the support level with a partner, 0 to 3 (none, c, b and a). a point total on a threshold still counts for the level below
s32 PersonGetYellLevel(Unit802BB9C4 *UNIT, s32 PARTNER) {
  Unit802BB9C4SupportEntry *ENTRY;
  u8 POINTS;

  ENTRY = &PORT_PTR(Unit802BB9C4SupportTable, UNIT->PERSON->SUPPORTS)->E[PARTNER];
  if (ENTRY == NULL) {
    return 0;
  }
  POINTS = UNIT->SUPPORT[PARTNER];
  if (POINTS <= ENTRY->LV[0]) {
    return 0;
  }
  if (POINTS <= ENTRY->LV[1]) {
    return 1;
  }
  return POINTS <= ENTRY->LV[2] ? 2 : 3;
}
