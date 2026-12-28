#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions_apart.h"

s32 ForceGetCount(UnitList802D4744 *LIST) {
  Unit802BB9C4 *UNIT;
  s32 COUNT = 0;

  for (UNIT = LIST->first; UNIT != NULL; UNIT = UNIT->NEXT) {
    COUNT++;
  }
  return COUNT;
}
