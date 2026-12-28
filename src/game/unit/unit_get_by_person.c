#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/unit/unit_lookup.h"

// the unit of a person, wherever it is
Unit802BB9C4 *UnitGetByPerson(Unit802BB9C4Person *PERSON) {
  s32 i;
  if (PERSON == NULL) {
    return NULL;
  }
  for (i = 0; i < UNIT_IDS; i++) {
    Unit802BB9C4Person *OTHER = lbl_802BB9C4[i].PERSON;
    if (OTHER != NULL && OTHER == PERSON) {
      return &lbl_802BB9C4[i];
    }
  }
  return NULL;
}
