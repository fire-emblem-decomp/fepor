#include "m2c/m2c_prelude.h"
#include "game/item/item_slot.h"
#include "game/unit/unit_record.h"
#include "game/proto/item.h"

// copies an item into one of the eight slots
void UnitSetSlot(Unit802BB9C4 *UNIT, u8 SLOT, void *ITEM) {
  if (SLOT < 4) {
    ItemAssign(&UNIT->ITEMS[SLOT], ITEM);
  } else {
    ItemAssign(&(&UNIT->ITEMS[4])[(u8)(SLOT - 4)], ITEM);
  }
}
