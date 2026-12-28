#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/unit/support_bonus.h"
#include "game/proto/battle_functions.h"
#include "game/proto/unit_stats.h"
s32 PersonGetYellLevel(void *UNIT, s32 INDEX);
void SupportBonusAddAffinity(void *UNIT, s32 LEVEL, Bonus8003BA74 *BONUS);
s8 UnitFindSupportOfPerson(void *UNIT, uptr KEY);
void *UnitGetSupportPartnerUnit(void *UNIT, s32 INDEX);
u8 UnitGetSupportPartnerCount(void *UNIT);
void SupportBonusHalve(Bonus8003BA74 *BONUS);

#define SUPPORT_RANGE 3

#pragma use_lmw_stmw on
// adds up what a unit's supports give it: both partners' affinities at the support level, for each partner of its faction
// in range, halved at the end
void UnitGetSupportBonus(void *RECORD, Bonus8003BA74 *BONUS) {
  s32 i;
  void *PARTNER;
  s32 LEVEL;

  BONUS->CRITICAL_AVOID = 0;
  BONUS->CRITICAL = 0;
  BONUS->AVOID = 0;
  BONUS->HIT = 0;
  BONUS->DEFENSE = 0;
  BONUS->ATTACK = 0;
  for (i = 0; i < UnitGetSupportPartnerCount(RECORD); i++) {
    PARTNER = UnitGetSupportPartnerUnit(RECORD, i);
    if (PARTNER != NULL && ((Unit802BB9C4 *)RECORD)->GROUP == ((Unit802BB9C4 *)PARTNER)->GROUP && UnitGetDistance(RECORD, PARTNER) <= SUPPORT_RANGE) {
      UnitFindSupportOfPerson(PARTNER, ((Unit802BB9C4 *)RECORD)->KEY);
      LEVEL = PersonGetYellLevel(RECORD, i);
      SupportBonusAddAffinity(RECORD, LEVEL, BONUS);
      SupportBonusAddAffinity(PARTNER, LEVEL, BONUS);
    }
  }
  SupportBonusHalve(BONUS);
}
