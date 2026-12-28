#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/unit/unit_record.h"

static inline u8 entry_count(Unit802BB9C4SupportTable *TABLE) {
  return PORT_RD32(u32, TABLE->COUNT);
}

static inline u8 partner_count(Unit802BB9C4Person *PERSON) {
  if (PORT_PTR(Unit802BB9C4SupportTable, PERSON->SUPPORTS) == NULL) {
    return 0;
  }
  return entry_count(PORT_PTR(Unit802BB9C4SupportTable, PERSON->SUPPORTS));
}

static inline Unit802BB9C4SupportEntry *partner_entry(Unit802BB9C4Person *PERSON, s32 i) {
  return &PORT_PTR(Unit802BB9C4SupportTable, PERSON->SUPPORTS)->E[i];
}
static inline s8 find_partner(Unit802BB9C4 *UNIT, u32 PERSON_ID) {
  Unit802BB9C4SupportEntry *ENTRY;
  s32 i;
  for (i = 0; i < partner_count(UNIT->PERSON); i++) {
    ENTRY = partner_entry(UNIT->PERSON, i);
    if (PORT_RD32(u32, ENTRY->ID) == PERSON_ID) {
      return i;
    }
  }
  return -1;
}
// the row of a unit in another unit's support table, -1 when they can't support
s8 UnitFindSupportOfUnit(Unit802BB9C4 *UNIT, Unit802BB9C4 *PARTNER) {
  return find_partner(UNIT, (u32)PORT_ADDR32(PARTNER->PERSON));
}
