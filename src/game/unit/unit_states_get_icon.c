#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/unit/unit_record.h"
// the icon of one of the states a unit is in, INDEX counts only those
s32 UnitStatesGetIcon(Unit802BB9C4Status *STATES, s32 INDEX) {
  s32 COUNT = 0;

  if (STATES->POISON) {
    COUNT = 1;
  }
  if (INDEX + 1 == COUNT) {
    return 0x1B;
  }
  if (STATES->SLEEP) {
    COUNT++;
  }
  if (INDEX + 1 == COUNT) {
    return 0x1C;
  }
  if (STATES->SILENCE) {
    COUNT++;
  }
  if (INDEX + 1 == COUNT) {
    return 0x1D;
  }
  if (STATES->SHOCK) {
    COUNT++;
  }
  if (INDEX + 1 == COUNT) {
    return 0x1E;
  }
  if (STATES->PARALYSE) {
    COUNT++;
  }
  if (INDEX + 1 == COUNT) {
    return 0x1F;
  }
  return 0;
}
