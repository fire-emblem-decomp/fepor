#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"

// how far the unit sees in fog: its class's sight and what is left of a torch
s8 UnitGetSight(void *RECORD) {
  const Unit802BB9C4 *UNIT = RECORD;
  return (s8)(UNIT->CLASS->SIGHT + UNIT->ST.TORCH);
}
