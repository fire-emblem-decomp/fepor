#include "m2c/m2c_prelude.h"
#include "game/map/onager_stone_script.h"
#include "game/proto/map_functions.h"
#include "game/proto/proc.h"

// an onager throws its stone, the script E_Stone
void OnagerStoneOpen(void *PARENT) {
  ProcStartBlocking(OnagerStoneScript, PARENT);
}
