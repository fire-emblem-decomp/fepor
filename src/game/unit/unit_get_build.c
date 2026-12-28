#include "m2c/m2c_prelude.h"
#include "game/proto/unit_get_build.h"
#include "game/unit/unit_record.h"
static inline s8 weapon_index(Unit802BB9C4 *UNIT) {
  s32 i;
  for (i = 0; i < 4; i++) {
    if (UNIT->ITEMS[i].EQUIPPED && UNIT->ITEMS[i].ITEM) return i;
  }
  return -1;
}

static inline s8 accessory_index(Unit802BB9C4 *UNIT) {
  s32 i;
  for (i = 0; i < 4; i++) {
    if ((&UNIT->ITEMS[4])[i].EQUIPPED && (&UNIT->ITEMS[4])[i].ITEM) return i;
  }
  return -1;
}

static inline ItemSlot *equipped_weapon(Unit802BB9C4 *UNIT) {
  s8 i = weapon_index(UNIT);
  if (i < 0) return NULL;
  return &UNIT->ITEMS[i];
}

static inline ItemSlot *equipped_accessory(Unit802BB9C4 *UNIT) {
  s8 i = accessory_index(UNIT);
  if (i < 0) return NULL;
  return &(&UNIT->ITEMS[4])[i];
}

#define ITEM_BONUS(NAME, F, T) \
  static inline s32 NAME(Unit802BB9C4 *UNIT) { \
    ItemSlot *SLOT; \
    s32 BONUS = 0; \
    SLOT = equipped_weapon(UNIT); \
    if (SLOT) BONUS = (T)SLOT->ITEM->F; \
    SLOT = equipped_accessory(UNIT); \
    if (SLOT) BONUS = (s8)(BONUS + SLOT->ITEM->F); \
    return BONUS; \
  }
ITEM_BONUS(item_bonus, BONUS[ITEM_BONUS_BUILD], s8)

static inline s8 clamp_build(s32 TOTAL) {
  if (TOTAL > BUILD_CAP) TOTAL = BUILD_CAP;
  if (TOTAL < 0) TOTAL = 0;
  return TOTAL;
}
static inline s8 total_build(Unit802BB9C4 *UNIT) {
  s32 TOTAL = UNIT->PERSON->BUILD;
  TOTAL += UNIT->CLASS->BUILD;
  TOTAL += UNIT->BUILD_GAIN;
  TOTAL += (s8)item_bonus(UNIT);
  return clamp_build(TOTAL);
}

// build: person, class, gains and equipped items together
s8 UnitGetBuild(Unit802BB9C4 *UNIT) {
  return total_build(UNIT);
}
