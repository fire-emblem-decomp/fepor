#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/unit/unit_record.h"
#pragma force_active off

static inline u8 partner_count(PortSlot_Unit802BB9C4SupportTable const *SLOT) {
  if (PORT_PTR(Unit802BB9C4SupportTable, *SLOT) == NULL) {
    return 0;
  }
  return PORT_RD32(u32, PORT_PTR(Unit802BB9C4SupportTable, *SLOT)->COUNT);
}

static inline u8 support_points(Unit802BB9C4 *UNIT, u32 i) {
  return UNIT->SUPPORT[i];
}

static inline u8 support_level(Unit802BB9C4SupportTable *TABLE, s32 i, Unit802BB9C4 *UNIT) {
  u8 POINTS;
  Unit802BB9C4SupportEntry *ENTRY = &TABLE->E[i];
  if (ENTRY == NULL) {
    return 0;
  }
  POINTS = support_points(UNIT, i);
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

static inline s32 level_sum(Unit802BB9C4 *UNIT) {
  const Unit802BB9C4Person *PERSON;
  s32 TOTAL;
  s32 i;

  PERSON = UNIT->PERSON;
  if (PORT_PTR(Unit802BB9C4SupportTable, UNIT->PERSON->SUPPORTS) == NULL) {
    return 0;
  }
  TOTAL = 0;
  for (i = 0; i < partner_count(&PERSON->SUPPORTS); i++) {
    Unit802BB9C4SupportTable *TABLE = PORT_PTR(Unit802BB9C4SupportTable, UNIT->PERSON->SUPPORTS);
    if (PORT_RD32(u32, PORT_PTR(Unit802BB9C4SupportTable, UNIT->PERSON->SUPPORTS)->E[i].ID) != 0) {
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

static inline s32 at_threshold(Unit802BB9C4 *UNIT, s32 i) {
  u8 POINTS;
  Unit802BB9C4SupportEntry *ENTRY = &PORT_PTR(Unit802BB9C4SupportTable, UNIT->PERSON->SUPPORTS)->E[i];
  if (ENTRY == NULL) {
    return 0;
  }
  POINTS = support_points(UNIT, i);
  return POINTS == ENTRY->LV[0] || POINTS == ENTRY->LV[1] || POINTS == ENTRY->LV[2];
}

// 1 when a support talk is due: the points stand at a threshold and neither side has used up its five levels
s32 UnitSupportTalkIsDue(Unit802BB9C4 *UNIT, s32 i) {
  Unit802BB9C4Person *PERSON;

  if (PORT_PTR(Unit802BB9C4SupportTable, (PERSON = UNIT->PERSON)->SUPPORTS) == NULL) {
    return 0;
  }
  {
    Unit802BB9C4SupportTable *TABLE = PORT_PTR(Unit802BB9C4SupportTable, PERSON->SUPPORTS);
    if (level_sum(UNIT) >= 5) {
      return 0;
    }
    {
      Unit802BB9C4 *const PARTNER = UnitGetByPerson(PORT_GADDR(Unit802BB9C4Person *, PORT_RD32(u32, TABLE->E[i].ID)));
      if (PARTNER == NULL) {
        return 0;
      }
      if (level_sum(PARTNER) >= 5) {
        return 0;
      }
    }
  }
  return at_threshold(UNIT, i);
}
