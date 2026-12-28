#include "m2c/m2c_prelude.h"
#include "game/proto/item_functions.h"
#include "game/map/mind_ids.h"

// what opens everything opens chests and doors
void KeyOpensAll(u8 *OPENS) {
  u8 KIND = *OPENS;
  if (KIND & OPENS_ALL) {
    *OPENS = KIND | (OPENS_CHESTS | OPENS_DOORS);
  }
}
