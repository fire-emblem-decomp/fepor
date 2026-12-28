#include "m2c/m2c_prelude.h"
#include "game/map/stone_hits_script.h"
#include "game/proto/map_functions.h"
#include "game/proto/proc.h"

// the stone of an onager hits its tile and the ones around it
void StoneOpen(void *PARENT) {
  ProcStartBlocking(STONE_SCRIPT, PARENT);
}
