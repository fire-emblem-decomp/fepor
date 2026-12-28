#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/unit/unit_lists.h"
#include "game/unit/unit_ids.h"

// how the factions of two unit lists stand to each other (UnitRelation). the enemy is hostile to everyone, the others are
// allies
u8 ForceGetRelation(void *LIST, void *OTHER) {
  u8 FACTION;
  u8 OTHER_FACTION;

  FACTION = ((UnitList802D4744 *)LIST)->FACTION;
  OTHER_FACTION = ((UnitList802D4744 *)OTHER)->FACTION;
  if (FACTION == OTHER_FACTION) {
    return RELATION_SAME;
  }
  if ((FACTION == FACTION_ENEMY) || (OTHER_FACTION == FACTION_ENEMY)) {
    return RELATION_HOSTILE;
  }
  return RELATION_ALLIED;
}
