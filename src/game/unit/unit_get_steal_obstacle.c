#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/item_functions.h"
#include "game/proto/unit_get_str.h"
#include "game/proto/item.h"

// why a thief can't take an item: 1 too heavy for its strength, 2 equipped, 3 no free slot of that kind. 0 when it can
s32 UnitGetStealObstacle(void *THIEF, void *SLOT) {
  s32 STRENGTH;

  if (((const ItemSlot *)SLOT)->EQUIPPED) {
    return 2;
  }
  STRENGTH = UnitGetStr(THIEF);
  if (ItemSlotGetWeight(SLOT) >= STRENGTH) {
    return 1;
  }
  if (*ItemGetFlags(SLOT) & (ITEM_WEAPON | ITEM_STAFF)) {
    if (UnitFindFreeWeaponSlot((sptr)THIEF) < 0) {
      return 3;
    }
  } else {
    if (UnitFindFreeItemSlot(THIEF) < 0) {
      return 3;
    }
  }
  return 0;
}
