#include "m2c/m2c_prelude.h"
#include "game/proto/item.h"
#include "game/proto/unit_functions.h"

// puts an item into one of the first four slots of a unit, those for weapons and staves
void UnitSetWeaponSlot(Unit802BB9C4 *UNIT, u8 SLOT, ItemSlot *ITEM) {
  ItemAssign(&UNIT->ITEMS[SLOT], ITEM);
}
