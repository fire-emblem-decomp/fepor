#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions_apart.h"
#include "game/unit/unit_lists.h"
#include "game/proto/unit_functions.h"

// the same, but in front of the first one
void ForceAddUnitFirst(void *FORCE, void *MEMBER) {
  UnitList802D4744 *LIST;
  Unit802BB9C4 *UNIT;
  u8 FACTION;
  Unit802BB9C4 *FIRST;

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
  FIRST = LIST->first;
  if (FIRST == NULL) {
    LIST->first = UNIT;
    LIST->last = UNIT;
    return;
  }
  FIRST->PREV = UNIT;
  UNIT->NEXT = FIRST;
  LIST->first = UNIT;
}
