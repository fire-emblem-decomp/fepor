#include "m2c/m2c_prelude.h"
#include "game/proto/item_functions.h"
#include "game/proto/save_functions.h"

// reads the weapon ranks of a unit from a save
void RanksLoad(sptr RANKS, sptr SAVE) {
  StreamGetBytes((void *)SAVE, 8, (void *)RANKS);
}
