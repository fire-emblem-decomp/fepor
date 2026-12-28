#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_stats.h"
#include "game/item/item_slot.h"
#include "game/proto/item.h"

// equips a weapon when the unit has none equipped and can use it
s32 UnitEquipIfUnarmed(void *UNIT, ItemSlot *SLOT) {
  if (SLOT == NULL || SLOT->ITEM == NULL) {
    return 0;
  }
  if ((*ItemGetFlags(SLOT) & ITEM_WEAPON) == 0) {
    return 0;
  }
  if (UnitGetEquipWepI(UNIT) >= 0) {
    return 0;
  }
  if (!UnitCanUseNow(UNIT, SLOT->ITEM)) {
    return 0;
  }
  SLOT->EQUIPPED = 1;
  return 1;
}
