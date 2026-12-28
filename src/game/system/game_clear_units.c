#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"

// frees every unit and empties the lists of the armies
void GameClearUnits(void) {
  UnitsInitialize();
}
