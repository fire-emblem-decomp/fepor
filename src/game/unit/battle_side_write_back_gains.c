#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_stats.h"

// writes what a side earned in the fight back to its unit: level and experience for the player's units, stat gains and
// growth counters for all
void BattleSideWriteBackGains(Battle8033AEACSide *SIDE) {
  Unit802BB9C4 *UNIT = (Unit802BB9C4 *)SIDE->original;
  u8 FACTION = UNIT->GROUP->FACTION;
  if (FACTION == FACTION_PLAYER || FACTION == FACTION_ABSENT) {
    UNIT->LEVEL = SIDE->unit.LEVEL;
    UnitSetEXP(SIDE->original, UnitGetExp(&SIDE->unit));
  }
  UnitAddStats(SIDE->original, SIDE->LV);
  UNIT = (Unit802BB9C4 *)SIDE->original;
  UNIT->GROW[STAT_HP] = SIDE->unit.GROW[STAT_HP];
  UNIT->GROW[STAT_STRENGTH] = SIDE->unit.GROW[STAT_STRENGTH];
  UNIT->GROW[STAT_MAGIC] = SIDE->unit.GROW[STAT_MAGIC];
  UNIT->GROW[STAT_SKILL] = SIDE->unit.GROW[STAT_SKILL];
  UNIT->GROW[STAT_SPEED] = SIDE->unit.GROW[STAT_SPEED];
  UNIT->GROW[STAT_LUCK] = SIDE->unit.GROW[STAT_LUCK];
  UNIT->GROW[STAT_DEFENSE] = SIDE->unit.GROW[STAT_DEFENSE];
  UNIT->GROW[STAT_RESISTANCE] = SIDE->unit.GROW[STAT_RESISTANCE];
}
