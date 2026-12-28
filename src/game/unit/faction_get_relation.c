#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions_apart.h"
#include "game/unit/unit_ids.h"

// how two factions stand to each other (UnitRelation)
u8 FactionGetRelation(u8 FACTION, u8 OTHER) {
  if (FACTION == OTHER) {
    return RELATION_SAME;
  }
  if ((FACTION == FACTION_ENEMY) || (OTHER == FACTION_ENEMY)) {
    return RELATION_HOSTILE;
  }
  return RELATION_ALLIED;
}
