#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/unit/unit_record.h"
#pragma force_active off

static inline u8 person_base(const Unit802BB9C4Person *PERSON, s32 STAT) {
  return PERSON->BASES[STAT];
}

static inline u8 person_build(const Unit802BB9C4Person *PERSON) {
  return PERSON->UBUILD;
}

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

static inline s32 hp_bonus(Unit802BB9C4 *UNIT) {
  s32 BONUS = 0;
  ItemSlot *SLOT = equipped_weapon(UNIT);
  if (SLOT != NULL) BONUS = SLOT->ITEM->BONUS[STAT_HP];
  SLOT = equipped_accessory(UNIT);
  if (SLOT != NULL) BONUS = (s8)(BONUS + SLOT->ITEM->BONUS[STAT_HP]);
  return BONUS;
}

static inline s8 raw_stat(s32 PERSON, s32 CLASS, s32 GAIN) {
  PERSON += CLASS;
  GAIN = (s8)(GAIN + PERSON);
  return GAIN;
}

static inline s8 max_hp(Unit802BB9C4 *UNIT, s32 BASE, s8 CAP) {
  s32 HP;
  HP = BASE;
  if (HP > CAP) HP = CAP;
  if ((s8)HP < 0) HP = 0;
  return HP + hp_bonus(UNIT);
}

#pragma push
#pragma opt_common_subs off
// cuts the gains back to what the class limits allow, then the hp to the new maximum
void UnitLimitStats(Unit802BB9C4 *UNIT) {
  s8 EXCESS;

  {
    const Unit802BB9C4Class *CLASS = UNIT->CLASS;
    EXCESS = raw_stat(person_base(UNIT->PERSON, 0), CLASS->BASES[STAT_HP], UNIT->GAINS[STAT_HP]);
    EXCESS -= CLASS->UCAPS[STAT_HP];
    if (EXCESS < 0) EXCESS = 0;
    UNIT->GAINS[STAT_HP] -= EXCESS;
  }
  {
    const Unit802BB9C4Class *CLASS = UNIT->CLASS;
    EXCESS = raw_stat(person_base(UNIT->PERSON, 1), CLASS->BASES[STAT_STRENGTH], UNIT->GAINS[STAT_STRENGTH]);
    EXCESS -= CLASS->UCAPS[STAT_STRENGTH];
    if (EXCESS < 0) EXCESS = 0;
    UNIT->GAINS[STAT_STRENGTH] -= EXCESS;
  }
  {
    const Unit802BB9C4Class *CLASS = UNIT->CLASS;
    EXCESS = raw_stat(person_base(UNIT->PERSON, 2), CLASS->BASES[STAT_MAGIC], UNIT->GAINS[STAT_MAGIC]);
    EXCESS -= CLASS->UCAPS[STAT_MAGIC];
    if (EXCESS < 0) EXCESS = 0;
    UNIT->GAINS[STAT_MAGIC] -= EXCESS;
  }
  {
    const Unit802BB9C4Class *CLASS = UNIT->CLASS;
    EXCESS = raw_stat(person_base(UNIT->PERSON, 3), CLASS->BASES[STAT_SKILL], UNIT->GAINS[STAT_SKILL]);
    EXCESS -= CLASS->UCAPS[STAT_SKILL];
    if (EXCESS < 0) EXCESS = 0;
    UNIT->GAINS[STAT_SKILL] -= EXCESS;
  }
  {
    const Unit802BB9C4Class *CLASS = UNIT->CLASS;
    EXCESS = raw_stat(person_base(UNIT->PERSON, 4), CLASS->BASES[STAT_SPEED], UNIT->GAINS[STAT_SPEED]);
    EXCESS -= CLASS->UCAPS[STAT_SPEED];
    if (EXCESS < 0) EXCESS = 0;
    UNIT->GAINS[STAT_SPEED] -= EXCESS;
  }
  {
    const Unit802BB9C4Class *CLASS = UNIT->CLASS;
    EXCESS = raw_stat(person_base(UNIT->PERSON, 5), CLASS->BASES[STAT_LUCK], UNIT->GAINS[STAT_LUCK]);
    EXCESS -= LUCK_CAP;
    if (EXCESS < 0) EXCESS = 0;
    UNIT->GAINS[STAT_LUCK] -= EXCESS;
  }
  {
    const Unit802BB9C4Class *CLASS = UNIT->CLASS;
    EXCESS = raw_stat(person_base(UNIT->PERSON, 6), CLASS->BASES[STAT_DEFENSE], UNIT->GAINS[STAT_DEFENSE]);
    EXCESS -= CLASS->UCAPS[STAT_DEFENSE];
    if (EXCESS < 0) EXCESS = 0;
    UNIT->GAINS[STAT_DEFENSE] -= EXCESS;
  }
  {
    const Unit802BB9C4Class *CLASS = UNIT->CLASS;
    EXCESS = raw_stat(person_base(UNIT->PERSON, 7), CLASS->BASES[STAT_RESISTANCE], UNIT->GAINS[STAT_RESISTANCE]);
    EXCESS -= CLASS->UCAPS[STAT_RESISTANCE];
    if (EXCESS < 0) EXCESS = 0;
    UNIT->GAINS[STAT_RESISTANCE] -= EXCESS;
  }
  EXCESS = raw_stat(person_build(UNIT->PERSON), UNIT->CLASS->BUILD, UNIT->UBUILD_GAIN);
  EXCESS -= BUILD_CAP;
  if (EXCESS < 0) EXCESS = 0;
  UNIT->UBUILD_GAIN -= EXCESS;
  EXCESS = (s8)(UNIT->UMOVE_GAIN + UNIT->CLASS->MOVE);
  EXCESS -= MOVE_CAP;
  if (EXCESS < 0) EXCESS = 0;
  UNIT->UMOVE_GAIN -= EXCESS;
  {
    Unit802BB9C4Class *CLASS;
    Unit802BB9C4Person *PERSON;
    s8 CAP;
    s32 GAIN;
    s32 BASE;
    PERSON = UNIT->PERSON;
    CLASS = UNIT->CLASS;
    GAIN = (s8)UNIT->GAINS[STAT_HP];
    BASE = (s8)(PERSON->BASES[STAT_HP] + CLASS->BASES[STAT_HP] + GAIN);
    CAP = (s8)CLASS->UCAPS[STAT_HP];
    if (UNIT->HP > max_hp(UNIT, BASE, CAP)) {
      BASE = (s8)(PERSON->BASES[STAT_HP] + CLASS->BASES[STAT_HP] + GAIN);
      UNIT->HP = max_hp(UNIT, BASE, CAP);
    }
  }
}
#pragma pop
