#include "m2c/m2c_prelude.h"
#include "game/proto/item_functions.h"
#include "game/proto/system_functions.h"
#include "game/item/item_strings.h"
#include "game/map/mind_ids.h"

// what a key opens, 0 for every other item. the robbers' key is one for both, KeyOpensAll adds that
void KeyGetKind(u8 *OPENS, uptr ITEM) {
  s32 KIND;

  KIND = 0;
  if (ITEM == (uptr)ItemGetByIID(STR_IID_TREASUREKEY)) {
    KIND |= OPENS_CHESTS;
  } else if (ITEM == (uptr)ItemGetByIID(STR_IID_DOORKEY)) {
    KIND |= OPENS_DOORS;
  } else if (ITEM == (uptr)ItemGetByIID(STR_IID_ROBBERSKEY)) {
    KIND |= OPENS_ALL;
  }
  *OPENS = KIND;
}
