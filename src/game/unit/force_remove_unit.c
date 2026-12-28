#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions_apart.h"
#include "game/unit/unit_lists.h"

// takes a unit out of its list. it still has the faction of the list until it goes into another one
void ForceRemoveUnit(void *FORCE, void *MEMBER) {
  UnitList802D4744 *LIST = FORCE;
  Unit802BB9C4 *UNIT = MEMBER;
  Unit802BB9C4 *FIRST;
  Unit802BB9C4 *NEXT;
  Unit802BB9C4 *LAST;
  Unit802BB9C4 *PREV;

  NEXT = UNIT->NEXT;
  if (NEXT != NULL) {
    NEXT->PREV = UNIT->PREV;
  } else {
    LIST->last = UNIT->PREV;
    LAST = LIST->last;
    if (LAST != NULL) {
      LAST->NEXT = 0;
    }
  }
  PREV = UNIT->PREV;
  if (PREV != NULL) {
    PREV->NEXT = UNIT->NEXT;
  } else {
    LIST->first = UNIT->NEXT;
    FIRST = LIST->first;
    if (FIRST != NULL) {
      FIRST->PREV = 0;
    }
  }
  UNIT->PREV = NULL;
  UNIT->NEXT = NULL;
}
