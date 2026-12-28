#include "m2c/m2c_prelude.h"
#include "game/proto/popup.h"
#include "game/menu/full_bag_item.h"
#include "game/menu/full_bag_unit.h"

// says which item the unit got
void FullBagSayItemGot(Proc802B0BB8 *PARENT) {
  SayItemGot((ItemSlot *)MENU_TEMP_ITEM, PARENT, lbl_80375730);
}
