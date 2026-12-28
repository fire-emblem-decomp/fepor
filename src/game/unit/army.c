#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/proto/army.h"
#include "game/proto/text_functions.h"
#include "game/proto/unit_functions.h"
#include "game/map/game_state.h"
#include "game/unit/unit_lists.h"
#include "game/proto/bm_state.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
static void tu_pool_lbl_80270D90(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "\202\310\202\265";
  P[5] = "\203v\203\214\203C\203\204\201[";
  P[6] = "\202b\202o";
  P[7] = "\201|\201|";
  P[8] = "MM_DN";
  P[9] = "MM_OE";
  P[10] = "MM_DE";
  P[11] = "MM_OF";
  P[12] = "MM_DF";
  P[13] = "MM_OM";
  P[14] = "MM_DM";
  P[15] = "MM_OS";
  P[16] = "MM_DS";
  P[17] = "Player";
  P[18] = "Enemy";
  P[19] = "Third";
  P[20] = "Brother";
  P[21] = "Absent";
  P[22] = "Dead";
  P[23] = "All";
  P[24] = "Unknown";
}

/* tu file ArmyOrderDescribe */
#pragma push
#pragma force_active on
// the text of the order an army follows (halt, roam or rally, target, avoid). the player's own units and the partner army
// each have their words
char *ArmyOrderDescribe(u8 *ORDER) {
    u8 OWN_UNITS;

    switch (ORDER[1]) {
    case 0:
        OWN_UNITS = 1;
        break;
    case 3:
        OWN_UNITS = 0;
        break;
    default:
        return "\201|\201|";
    }
    switch (ORDER[0]) {
    case 0:
        return MessageGet(OWN_UNITS ? "\201|\201|" : "MM_DN");
    case 1:
        return MessageGet(OWN_UNITS ? "MM_OE" : "MM_DE");
    case 2:
        return MessageGet(OWN_UNITS ? "MM_OF" : "MM_DF");
    case 3:
        return MessageGet(OWN_UNITS ? "MM_OM" : "MM_DM");
    case 4:
        return MessageGet(OWN_UNITS ? "MM_OS" : "MM_DS");
    }
    return "\201|\201|";
}
#pragma pop

/* tu file ArmyOrderIsAllowed */
#pragma push
static inline s32 count(s32 FACTION) {
  s32 COUNT = 0;
  Unit802BB9C4 *UNIT;
  for (UNIT = lbl_802D4744[FACTION].first; UNIT != NULL; UNIT = UNIT->NEXT) {
    COUNT++;
  }
  return COUNT;
}

#pragma force_active on
// 1 when an army can be given orders: the partner army with a unit on the map, or the player's with someone besides its
// leader
u8 ArmyOrderIsAllowed(u8 *ORDER) {
  if (!(u8)BMHasOrders(&lbl_8033A708)) {
    return 0;
  }
  switch (ORDER[1]) {
  case FACTION_PLAYER:
    return count(ORDER[1]) > 1;
  case FACTION_BROTHER:
    return count(ORDER[1]) > 0;
  }
  return 0;
}
#pragma pop

/* tu file ArmyOrderInit */
#pragma push
#pragma force_active on
// starts an army without a target. the partner army roams, the player's units halt
void ArmyOrderInit(void *ORDER, u8 FACTION) {
    Selection800152E8 *SELECTION = ORDER;
    SELECTION->FACTION = FACTION;
    SELECTION->ORDER = (u8) (FACTION == FACTION_BROTHER);
    SELECTION->X = -1;
    SELECTION->Y = -1;
}
#pragma pop

/* tu file ArmyRaiseSupports */
#pragma push
#pragma force_active on
#ifdef __MWERKS__
// gives every pair of units in a list one more support point on both sides, which happens when a chapter begins. a unit that
// has used up its five levels gets none
void ArmyRaiseSupports(void **LIST_DATA) {
  Unit802BB9C4 *PARTNER;
  Unit802BB9C4 *UNIT;
  s32 i;

  for (UNIT = *LIST_DATA; UNIT != NULL; UNIT = UNIT->NEXT) {
    if (UNIT->PERSON != NULL) {
      for (i = 0; i < UnitGetSupportPartnerCount(UNIT); i++) {
        PARTNER = UnitGetSupportPartnerUnit(UNIT, i);
        if (PARTNER != NULL && PARTNER->GROUP == UNIT->GROUP && UnitGetSupportLevelSum(UNIT) < 5 && UnitGetSupportLevelSum(PARTNER) < 5) {
          UnitRaiseSupport(UNIT, i);
        }
      }
    }
  }
}
#else
void ArmyRaiseSupports(UnitList802D4744 *LIST) {
  for (Unit802BB9C4 *UNIT = (Unit802BB9C4 *)LIST->first; UNIT != NULL; UNIT = UNIT->NEXT) {
    if (UNIT->PERSON != NULL) {
      for (s32 i = 0; i < UnitGetSupportPartnerCount(UNIT); i++) {
        Unit802BB9C4 *PARTNER = (Unit802BB9C4 *)UnitGetSupportPartnerUnit(UNIT, i);
        if (PARTNER != NULL && PARTNER->GROUP == UNIT->GROUP &&
            UnitGetSupportLevelSum(UNIT) < 5 && UnitGetSupportLevelSum(PARTNER) < 5) {
          UnitRaiseSupport(UNIT, i);
        }
      }
    }
  }
}
#endif
#pragma pop

/* tu file FactionMaskSet */
#pragma push
#pragma force_active on
// fills a mask with one flag for each faction
void FactionMaskSet(s32 PLAYER, s32 ENEMY, s32 THIRD, s32 BROTHER, s32 FREE, s32 ABSENT, s32 DEAD, s32 FEIGNED_DEATH, void *MASK_DATA) {
    u8 *MASK = MASK_DATA;
    MASK[FACTION_PLAYER] = PLAYER;
    MASK[FACTION_ENEMY] = ENEMY;
    MASK[FACTION_THIRD] = THIRD;
    MASK[FACTION_BROTHER] = BROTHER;
    MASK[FACTION_FREE] = FREE;
    MASK[FACTION_ABSENT] = ABSENT;
    MASK[FACTION_DEAD] = DEAD;
    MASK[FACTION_FEIGNED_DEATH] = FEIGNED_DEATH;
}
#pragma pop

/* tu file FactionMaskForQuery */
#pragma push
static inline u8 relation_of(u8 FACTION, u8 OTHER) {
  u8 RESULT;
  if (FACTION == OTHER) {
    RESULT = RELATION_SAME;
  } else if (FACTION == FACTION_ENEMY || OTHER == FACTION_ENEMY) {
    RESULT = RELATION_HOSTILE;
  } else {
    RESULT = RELATION_ALLIED;
  }
  return RESULT;
}

#pragma force_active on
// fills a mask with a 1 for each faction a query wants
void FactionMaskForQuery(u8 QUERY, u8 *MASK) {
  u8 PHASE;

  MASK[FACTION_PLAYER] = 0;
  MASK[FACTION_ENEMY] = 0;
  MASK[FACTION_THIRD] = 0;
  MASK[FACTION_BROTHER] = 0;
  MASK[FACTION_FREE] = 0;
  MASK[FACTION_ABSENT] = 0;
  MASK[FACTION_DEAD] = 0;
  MASK[FACTION_FEIGNED_DEATH] = 0;
  PHASE = lbl_8033A708.PHASE;
  switch (QUERY) {
  case FACTIONS_OF_PHASE:
    MASK[PHASE] = 1;
    break;
  case FACTIONS_HOSTILE:
    if (relation_of(FACTION_PLAYER, PHASE) == RELATION_HOSTILE) {
      MASK[FACTION_PLAYER] = 1;
    }
    if (relation_of(FACTION_ENEMY, PHASE) == RELATION_HOSTILE) {
      MASK[FACTION_ENEMY] = 1;
    }
    if (relation_of(FACTION_THIRD, PHASE) == RELATION_HOSTILE) {
      MASK[FACTION_THIRD] = 1;
    }
    if (relation_of(FACTION_BROTHER, PHASE) == RELATION_HOSTILE) {
      MASK[FACTION_BROTHER] = 1;
    }
    break;
  case FACTIONS_FRIENDLY:
    if (relation_of(FACTION_PLAYER, PHASE) != RELATION_HOSTILE) {
      MASK[FACTION_PLAYER] = 1;
    }
    if (relation_of(FACTION_ENEMY, PHASE) != RELATION_HOSTILE) {
      MASK[FACTION_ENEMY] = 1;
    }
    if (relation_of(FACTION_THIRD, PHASE) != RELATION_HOSTILE) {
      MASK[FACTION_THIRD] = 1;
    }
    if (relation_of(FACTION_BROTHER, PHASE) != RELATION_HOSTILE) {
      MASK[FACTION_BROTHER] = 1;
    }
    break;
  case FACTIONS_ON_MAP:
    MASK[FACTION_PLAYER] = 1;
    MASK[FACTION_ENEMY] = 1;
    MASK[FACTION_THIRD] = 1;
    MASK[FACTION_BROTHER] = 1;
    break;
  case FACTIONS_PLAYER_ARMY:
    MASK[FACTION_PLAYER] = 1;
    MASK[FACTION_ABSENT] = 1;
    break;
  case FACTIONS_ALL:
    MASK[FACTION_PLAYER] = 1;
    MASK[FACTION_ENEMY] = 1;
    MASK[FACTION_THIRD] = 1;
    MASK[FACTION_BROTHER] = 1;
    MASK[FACTION_FREE] = 1;
    MASK[FACTION_ABSENT] = 1;
    MASK[FACTION_DEAD] = 1;
    MASK[FACTION_FEIGNED_DEATH] = 1;
    break;
  }
}
#pragma pop

/* tu file FactionGetName */
#pragma push
#pragma force_active on
// the name of a faction for debug texts
char *FactionGetName(s32 FACTION) {
  switch (FACTION) {
  case FACTION_PLAYER:
    return "Player";
  case FACTION_ENEMY:
    return "Enemy";
  case FACTION_THIRD:
    return "Third";
  case FACTION_BROTHER:
    return "Brother";
  case FACTION_ABSENT:
    return "Absent";
  case FACTION_DEAD:
    return "Dead";
  }
  if (FACTION < 0) {
    return "All";
  }
  return "Unknown";
}
#pragma pop
