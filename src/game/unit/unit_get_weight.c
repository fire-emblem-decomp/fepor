#include "m2c/m2c_prelude.h"
#include "game/proto/unit_get_weight.h"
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
// weight: person, class, gains and equipped items together. carrying and shoving compare it
s8 UnitGetWeight(Unit802BB9C4 *UNIT) {
  s32 WEIGHT = UNIT->PERSON->WEIGHT + UNIT->CLASS->WEIGHT;
  WEIGHT = (UNIT->BUILD_GAIN + (s8)item_bonus(UNIT)) + WEIGHT;
  if (WEIGHT > BUILD_CAP) WEIGHT = BUILD_CAP;
  return WEIGHT;
}
