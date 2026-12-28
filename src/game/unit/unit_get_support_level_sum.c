// the unit pointer is read again in each pass, support_level is a call that could change it
#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/unit/unit_record.h"

static inline u8 partner_count(Unit802BB9C4SupportTable *TABLE) {
    if (TABLE == NULL) {
        return 0;
    }
    return PORT_RD32(u32, TABLE->COUNT);
}

static inline u8 support_level(Unit802BB9C4SupportTable *TABLE, s32 i, Unit802BB9C4 *UNIT) {
    u8 POINTS;
    Unit802BB9C4SupportEntry *ENTRY = &TABLE->E[i];
    if (ENTRY == NULL) {
        return 0;
    }
    POINTS = UNIT->SUPPORT[i];
    if (POINTS <= ENTRY->LV[0]) {
        return 0;
    }
    if (POINTS <= ENTRY->LV[1]) {
        return 1;
    }
    if (POINTS <= ENTRY->LV[2]) {
        return 2;
    }
    return 3;
}

// the support levels of a unit added up over all its partners
s32 UnitGetSupportLevelSum(Unit802BB9C4 *UNIT) {
  Unit802BB9C4Person *PERSON;
  s32 TOTAL;
  s32 i;

  PERSON = UNIT->PERSON;
  if (PORT_PTR(Unit802BB9C4SupportTable, PERSON->SUPPORTS) == NULL) {
    return 0;
  }
  TOTAL = 0;
  for (i = 0; i < partner_count(PORT_PTR(Unit802BB9C4SupportTable, PERSON->SUPPORTS)); i++) {
    Unit802BB9C4SupportTable *TABLE;
    PERSON = UNIT->PERSON;
    TABLE = PORT_PTR(Unit802BB9C4SupportTable, PERSON->SUPPORTS);
    if (PORT_RD32(u32, TABLE->E[i].ID) != 0) {
      switch (support_level(TABLE, i, UNIT)) {
      case 3:
        TOTAL++;
      case 2:
        TOTAL++;
      case 1:
        TOTAL++;
        break;
      }
    }
  }
  return TOTAL;
}
