#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions_apart.h"
#include "game/unit/unit_lists.h"
#include "game/proto/unit_functions.h"

// puts a unit behind the last one of a list. it is benched when the list is that of the units off the map, and dead in that of
// the dead
void ForceAddUnit(void *FORCE, void *MEMBER) {
  UnitList802D4744 *LIST;
  Unit802BB9C4 *UNIT;
  u8 FACTION;
  Unit802BB9C4 *LAST;

  UnitSetGroup(MEMBER, FORCE);
  UNIT = MEMBER;
  LIST = FORCE;
  FACTION = LIST->kind;
  switch ((s32) FACTION) {
  case FACTION_PLAYER:
  case FACTION_ENEMY:
  case FACTION_THIRD:
  case FACTION_BROTHER:
  case FACTION_FREE:
    UNIT->FLAGS = (s32) (UNIT->FLAGS & ~(UNIT_BENCHED | UNIT_DEAD));
    break;
  case FACTION_ABSENT:
    UNIT->FLAGS = (s32) (UNIT->FLAGS | (UNIT_BENCHED | UNIT_DEAD));
    UNIT->FLAGS = (s32) (UNIT->FLAGS & ~UNIT_DEAD);
    break;
  case FACTION_DEAD:
    UNIT->FLAGS = (s32) (UNIT->FLAGS | UNIT_DEAD);
    break;
  case FACTION_FEIGNED_DEATH:
    break;
  }
  LAST = LIST->last;
  if (LAST == NULL) {
    LIST->first = UNIT;
    LIST->last = UNIT;
    return;
  }
  LAST->NEXT = UNIT;
  UNIT->PREV = LAST;
  LIST->last = UNIT;
}
