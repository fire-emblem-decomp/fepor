#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/unit/unit_record.h"

// 1 when a unit is in any state
u8 UnitStatesHasAny(Unit802BB9C4Status *STATES) {
  if (STATES->POISON) {
    return 1;
  }
  if (STATES->SLEEP) {
    return 1;
  }
  if (STATES->SILENCE) {
    return 1;
  }
  if (STATES->SHOCK) {
    return 1;
  }
  return STATES->PARALYSE != 0;
}
