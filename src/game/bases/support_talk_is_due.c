#include "m2c/m2c_prelude.h"
#include "game/proto/bases_functions.h"
#include "game/proto/unit_functions.h"
#include "game/unit/unit_ids.h"
#include "game/unit/unit_record.h"
#include "game/unit/unit_lists.h"

// whether a support talk of the unit is due with a partner who is in the army
static inline u8 has_talk(Unit802BB9C4 *UNIT) {
  u8 COUNT = UnitGetSupportPartnerCount(UNIT);
  s32 i;
  Unit802BB9C4 *PARTNER;
  for (i = 0; i < COUNT; i++) {
    PARTNER = UnitGetSupportPartnerUnit(UNIT, i);
    if (PARTNER != NULL) {
      switch (PARTNER->GROUP->FACTION) {
      case FACTION_PLAYER:
      case FACTION_ABSENT:
        if ((u8)UnitSupportTalkIsDue(UNIT, i)) {
          return 1;
        }
      }
    }
  }
  return 0;
}

// the same with a wider counter, which the code for the second list has
static inline u8 has_talk_wide(Unit802BB9C4 *UNIT) {
  s32 i;
  Unit802BB9C4 *PARTNER;
  s32 COUNT;
  COUNT = UnitGetSupportPartnerCount(UNIT);
  for (i = 0; i < COUNT; i++) {
    PARTNER = UnitGetSupportPartnerUnit(UNIT, i);
    if (PARTNER != NULL) {
      switch (PARTNER->GROUP->FACTION) {
      case FACTION_PLAYER:
      case FACTION_ABSENT:
        if ((u8)UnitSupportTalkIsDue(UNIT, i)) {
          return 1;
        }
      }
    }
  }
  return 0;
}

static inline u8 any_talk(Unit802BB9C4 *UNIT, Unit802BB9C4 **NEXT) {
  for (; UNIT != NULL; UNIT = *NEXT) {
    *NEXT = UNIT->NEXT;
    if (has_talk(UNIT)) {
      return 1;
    }
  }
  return 0;
}

static inline u8 any_talk_wide(Unit802BB9C4 *UNIT, Unit802BB9C4 **NEXT) {
  for (; UNIT != NULL; UNIT = *NEXT) {
    *NEXT = UNIT->NEXT;
    if (has_talk_wide(UNIT)) {
      return 1;
    }
  }
  return 0;
}

// whether any support talk is due in the army. the bases menu marks its row with it
s32 SupportTalkIsDue(void) {
  Unit802BB9C4 *NEXT;

  return any_talk(lbl_802D4744[FACTION_PLAYER].first, &NEXT) || any_talk_wide(lbl_802D4744[FACTION_ABSENT].first, &NEXT);
}
