#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions_apart.h"
#include "game/unit/unit_record.h"

// how many states a unit is in. pure water and torches don't count
s32 UnitStatesGetCount(Unit802BB9C4Status *STATES) {
  s32 COUNT = 0;

  if (STATES->POISON) COUNT++;
  if (STATES->SLEEP) COUNT++;
  if (STATES->SILENCE) COUNT++;
  if (STATES->SHOCK) COUNT++;
  if (STATES->PARALYSE) COUNT++;
  return COUNT;
}
