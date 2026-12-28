#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/unit/unit_record.h"

static inline u8 support_level(u8 *RECORD, s32 PARTNER) {
  const Unit802BB9C4 *UNIT = (const Unit802BB9C4 *)RECORD;
  Unit802BB9C4SupportTable *TABLE = PORT_PTR(Unit802BB9C4SupportTable, UNIT->PERSON->SUPPORTS);
  Unit802BB9C4SupportEntry *ENTRY = &TABLE->E[PARTNER];
  u8 POINTS;
  if (ENTRY == NULL) return 0;
  POINTS = RECORD[PORT_OFFSET(Unit802BB9C4, SUPPORT) + PARTNER];
  if (POINTS <= ENTRY->LV[0]) return 0;
  if (POINTS <= ENTRY->LV[1]) return 1;
  if (POINTS <= ENTRY->LV[2]) return 2;
  return 3;
}

// the level the next support talk leads to, 1 to 3
s32 UnitGetNextSupportLevel(u8 *RECORD, s32 PARTNER) {
  s32 NEXT_LEVEL = 3;
  switch (support_level(RECORD, PARTNER)) {
  case 0:
    NEXT_LEVEL = 1;
    break;
  case 1:
    NEXT_LEVEL = 2;
    break;
  case 2:
    NEXT_LEVEL = 3;
    break;
  }
  return NEXT_LEVEL;
}
