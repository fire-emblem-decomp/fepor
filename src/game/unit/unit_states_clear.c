#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions_apart.h"
#include "game/unit/unit_record.h"

// clears everything, pure water and torches too
void UnitStatesClear(Unit802BB9C4Status *STATES) {
  STATES->POISON = 0;
  STATES->SLEEP = 0;
  STATES->SILENCE = 0;
  STATES->SHOCK = 0;
  STATES->PARALYSE = 0;
  STATES->MSHIELD = 0;
  STATES->TORCH = 0;
}
