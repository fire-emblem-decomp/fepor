#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/item/item_ids.h"
#include "game/item/item_record.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/unit_get_build.h"

// whether boots or a body ring are of use, not when movement or build are at their highest. OBJECT is a unit, RECORD an item
s32 BootsAreUseful(sptr OBJECT, void *RECORD) {
  s8 MOVE;
  s8 BUILD;
  s8 NEW_MOVE;
  s8 NEW_BUILD;

  MOVE = UnitGetMove((Unit802BB9C4 *)OBJECT);
  BUILD = UnitGetBuild((Unit802BB9C4 *)OBJECT);
  NEW_MOVE = MOVE + ((const ItemRec *)RECORD)->BONUS[ITEM_BONUS_MOVE];
  NEW_BUILD = BUILD + ((const ItemRec *)RECORD)->BONUS[ITEM_BONUS_BUILD];
  if (NEW_MOVE > MOVE_CAP) {
    NEW_MOVE = MOVE_CAP;
  }
  if (NEW_BUILD > BUILD_CAP) {
    NEW_BUILD = BUILD_CAP;
  }
  if (NEW_MOVE == MOVE && NEW_BUILD == BUILD) {
    return 0;
  }
  return 1;
}
