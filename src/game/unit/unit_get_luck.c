#include "m2c/m2c_prelude.h"
#include "game/proto/unit_get_luck.h"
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
ITEM_BONUS(item_bonus, BONUS[STAT_LUCK], s8)
static inline s8 base_stat(Unit802BB9C4 *UNIT) {
  s8 STAT = UNIT->PERSON->BASES[STAT_LUCK] + UNIT->GAINS[STAT_LUCK];
  if (STAT > LUCK_CAP) STAT = LUCK_CAP;
  if (STAT < 0) STAT = 0;
  return STAT;
}
static inline s8 with_bonus(s8 STAT, Unit802BB9C4 *UNIT) {
  STAT += item_bonus(UNIT);
  if (STAT < 0) STAT = 0;
  return STAT;
}
// effective luck: the base stat and equipped items
s8 UnitGetLuck(Unit802BB9C4 *UNIT) { return with_bonus(base_stat(UNIT), UNIT); }
