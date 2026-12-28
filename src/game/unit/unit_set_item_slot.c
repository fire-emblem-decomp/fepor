#include "m2c/m2c_prelude.h"
#include "game/proto/item.h"
#include "game/proto/unit_functions.h"

// puts an item into one of the last four slots of a unit
void UnitSetItemSlot(Unit802BB9C4 *UNIT, u8 SLOT, ItemSlot *ITEM) {
  ItemAssign(&UNIT->ITEMS[4] + SLOT, ITEM);
}
