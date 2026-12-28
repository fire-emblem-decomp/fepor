#include "m2c/m2c_prelude.h"
#include "game/proto/unit_get_max_hp.h"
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

static inline s32 item_bonus(Unit802BB9C4 *UNIT) {
  ItemSlot *SLOT;
  s32 BONUS = 0;
  SLOT = equipped_weapon(UNIT);
  if (SLOT) BONUS = (u8)SLOT->ITEM->BONUS[STAT_HP];
  SLOT = equipped_accessory(UNIT);
  if (SLOT) BONUS = (s8)(BONUS + SLOT->ITEM->BONUS[STAT_HP]);
  return BONUS;
}

static inline s8 base_stat(Unit802BB9C4 *UNIT) {
  s32 CAP = UNIT->CLASS->CAPS[STAT_HP];
  s8 STAT = UNIT->PERSON->BASES[STAT_HP] + UNIT->CLASS->BASES[STAT_HP] + UNIT->GAINS[STAT_HP];
  if (STAT > CAP) STAT = CAP;
  if (STAT < 0) STAT = 0;
  return STAT;
}

static inline s8 with_bonus(s8 STAT, Unit802BB9C4 *UNIT) {
  STAT += item_bonus(UNIT);
  return STAT;
}

// the most hp the unit can have: the base stat and equipped items
s8 UnitGetMaxHP(Unit802BB9C4 *UNIT) {
  return with_bonus(base_stat(UNIT), UNIT);
}
