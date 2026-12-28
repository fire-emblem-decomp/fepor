#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"
#include "game/system/database_tables.h"

// what an affinity gives to support partners (DivineData), by its row
void *AffinityGet(u8 AFFINITY) {
  return &lbl_803754AC[AFFINITY];
}
