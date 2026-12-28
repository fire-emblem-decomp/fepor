#include "m2c/m2c_prelude.h"
#include "game/menu/full_bag_item.h"
#include "game/proto/item_functions.h"

// the full bag is settled: nothing is left over
void FullBagEnd(void) {
    ItemSlotClear((ItemSlot *)MENU_TEMP_ITEM);
}
