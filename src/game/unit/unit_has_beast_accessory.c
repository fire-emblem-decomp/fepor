#include "m2c/m2c_prelude.h"
#include "game/proto/unit_has_beast_accessory.h"
#include "game/proto/item.h"
#include "game/proto/unit_stats.h"

// 1 when the unit wears the accessory that keeps a laguz in beast form
s32 UnitHasBeastAccessory(Unit802BB9C4 *UNIT) {
  ItemSlot *ACCESSORY = UnitGetAccessory(UNIT);
  if (ACCESSORY == NULL || ACCESSORY->ITEM == NULL) {
    return 0;
  }
  return (*ItemGetFlags(ACCESSORY) & ITEM_BEASTSAMUL) != 0;
}
