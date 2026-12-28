#include "m2c/m2c_prelude.h"
#include "game/unit/support_bonus.h"
#include "game/battle/battle_record.h"

u8 PersonGetYellLevel(Battle8033AEACSide *UNIT, s32 INDEX);
u8 UnitGetDistance(Battle8033AEACSide *UNIT, Battle8033AEACSide *OTHER);
void SupportBonusAddAffinity(Battle8033AEACSide *UNIT, u8 LEVEL, Bonus8003BA74 *BONUS);
s8 UnitFindSupportOfPerson(void *UNIT, uptr KEY);
Battle8033AEACSide *UnitGetSupportPartnerUnit(Battle8033AEACSide *UNIT, s32 INDEX);
u8 UnitGetSupportPartnerCount(Battle8033AEACSide *UNIT);
void SupportBonusHalve(Bonus8003BA74 *BONUS);

#define SUPPORT_RANGE 3

static inline void add_both(Battle8033AEACSide *SIDE, Battle8033AEACSide *PARTNER, u8 LEVEL, Bonus8003BA74 *BONUS) {
  SupportBonusAddAffinity(SIDE, LEVEL, BONUS);
  SupportBonusAddAffinity(PARTNER, LEVEL, BONUS);
}

// adds the support bonuses to a side's battle values, by the same rule as UnitGetSupportBonus
void BattleSideAddSupport(Battle8033AEACSide *SIDE) {
  Bonus8003BA74 BONUS;
  Battle8033AEACSide *PARTNER;
  s32 i;

  BONUS.ATTACK = BONUS.DEFENSE = BONUS.HIT = BONUS.AVOID = BONUS.CRITICAL = BONUS.CRITICAL_AVOID = i = 0;
  for (; i < UnitGetSupportPartnerCount(SIDE); i++) {
    PARTNER = UnitGetSupportPartnerUnit(SIDE, i);
    if (PARTNER != NULL && SIDE->unit.GROUP == PARTNER->unit.GROUP && UnitGetDistance(SIDE, PARTNER) <= SUPPORT_RANGE) {
      UnitFindSupportOfPerson(PARTNER, SIDE->unit.KEY);
      add_both(SIDE, PARTNER, PersonGetYellLevel(SIDE, i), &BONUS);
    }
  }
  SupportBonusHalve(&BONUS);
  SIDE->attack += BONUS.ATTACK;
  SIDE->defense += BONUS.DEFENSE;
  SIDE->ACCURACY += BONUS.HIT;
  SIDE->AVOID += BONUS.AVOID;
  SIDE->CRITICAL += BONUS.CRITICAL;
  SIDE->CRITICAL_AVOID += BONUS.CRITICAL_AVOID;
}
