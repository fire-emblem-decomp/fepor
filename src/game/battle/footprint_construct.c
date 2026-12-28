#include "m2c/m2c_prelude.h"
#include "game/battle/particle_arrays.h"
#include "game/proto/battle_functions.h"

// the constructor of a footprint
void FootprintConstruct(void *OBJECT) {
  Part *PRINT = (Part *)OBJECT;
  PRINT->next = NULL;
  PRINT->prev = NULL;
}
