#include "m2c/m2c_prelude.h"
#include "game/proto/unit_get_mdef.h"
#include "game/proto/ident_base.h"
#include "game/proto/rhythm_at.h"
#include "game/map/game_state.h"
#include "game/unit/unit_record.h"
#include "game/proto/item.h"
#include "game/unit/rhythm_bonus.h"

#ifdef __MWERKS__
s32 RhythmDay(void *arg0);
void RhythmBonuses(Bonus8016725C *OUT, void *SKILLS);
#else
#include "game/proto/unit_functions.h"
#endif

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

static inline s8 base_stat(Unit802BB9C4 *UNIT) {
  s32 CAP = UNIT->CLASS->CAPS[STAT_RESISTANCE];
  s8 STAT = UNIT->PERSON->BASES[STAT_RESISTANCE] + UNIT->CLASS->BASES[STAT_RESISTANCE] + UNIT->GAINS[STAT_RESISTANCE];
  if (STAT > CAP) STAT = CAP;
  if (STAT < 0) STAT = 0;
  return STAT;
}

static inline s32 item_bonus(Unit802BB9C4 *UNIT) {
  ItemSlot *SLOT;
  s32 BONUS = 0;
  SLOT = equipped_weapon(UNIT);
  if (SLOT) BONUS = (s8)SLOT->ITEM->BONUS[STAT_RESISTANCE];
  SLOT = equipped_accessory(UNIT);
  if (SLOT) {
    BONUS += SLOT->ITEM->BONUS[STAT_RESISTANCE];
    if (*ItemGetFlags(SLOT) & ITEM_HALF_BEAST) {
      Unit802BB9C4Class *HUMAN_CLASS = PORT_PTR(char, UNIT->CLASS->COUNTERPART) ? IdentFind(PORT_PTR(char, UNIT->CLASS->COUNTERPART)) : 0;
      BONUS = (s8)(BONUS - ((s8)UNIT->CLASS->BASES[STAT_RESISTANCE] - (s8)HUMAN_CLASS->BASES[STAT_RESISTANCE]) / 2);
    }
  }
  BONUS = (s8)(BONUS + UNIT->ST.MSHIELD);
  {
    s32 TURN = RhythmDay(&lbl_8033A708.F3C0);
    Unit802BB9C4Person *PERSON = UNIT->PERSON;
#ifdef __MWERKS__
    RhythmAt(TURN, PERSON->RHYTHM_PHASE, UNIT->F228.URHYTHM, PERSON->RHYTHM_PERIOD);
  }
  {
#endif
    Bonus8016725C RHYTHM_OUT;
    Bonus8016725C RHYTHM;
#ifdef __MWERKS__
    RhythmBonuses(&RHYTHM_OUT, UNIT->SKILLS);
#else
    RhythmBonuses((s8 *)RHYTHM_OUT.b, UNIT->SKILLS, RhythmAt(TURN, PERSON->RHYTHM_PHASE, UNIT->F228.URHYTHM, PERSON->RHYTHM_PERIOD));
#endif
    RHYTHM = RHYTHM_OUT;
    BONUS += RHYTHM.b[1];
  }
  return BONUS;
}

static inline s8 with_bonus(s8 STAT, Unit802BB9C4 *UNIT) {
  STAT += item_bonus(UNIT);
  if (STAT < 0) STAT = 0;
  return STAT;
}

#pragma opt_lifetimes off
// effective resistance: the base stat, equipped items, what is left of pure water and the biorhythm
s8 UnitGetMdef(Unit802BB9C4 *UNIT) {
  return with_bonus(base_stat(UNIT), UNIT);
}
