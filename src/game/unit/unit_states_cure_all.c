#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/unit/unit_record.h"

// cures every state, pure water and torches stay
void UnitStatesCureAll(Unit802BB9C4Status *STATES) {
  STATES->POISON = 0;
  STATES->SLEEP = 0;
  STATES->SILENCE = 0;
  STATES->SHOCK = 0;
  STATES->PARALYSE = 0;
}
