#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/item_functions.h"
#include "game/proto/unit_get_str.h"
#include "game/unit/unit_record.h"
#include "game/proto/item.h"

static inline u8 steal_result(void *THIEF, ItemSlot *SLOT) {
  if (SLOT->EQUIPPED) {
    return 2;
  }
  {
    s32 STRENGTH = UnitGetStr(THIEF);
    if (ItemSlotGetWeight(SLOT) >= STRENGTH) {
      return 1;
    }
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

// 1 when the thief can take the item, see UnitGetStealObstacle
s32 UnitCanSteal(void *THIEF, ItemSlot *SLOT) {
  return steal_result(THIEF, SLOT) == 0;
}
