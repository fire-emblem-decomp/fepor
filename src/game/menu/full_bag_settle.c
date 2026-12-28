#include "m2c/m2c_prelude.h"
#include "game/proto/unit_equip_weapon.h"
#include "game/proto/unit_functions.h"
#include "game/proto/item_functions.h"
#include "game/proto/unit_stats.h"
#include "game/item/item_slot.h"
#include "game/unit/unit_record.h"
#include "game/menu/full_bag_item.h"
#include "game/menu/full_bag_unit.h"
#include "game/map/game_state.h"
#include "game/map/mind_record.h"
#include "game/item/convoy_items.h"
#include "game/proto/item.h"
u8 BMHasConvoy(void *arg0);

// the four slots of the kind of the new item, and the new item after them
static inline void *picked_slot(s32 INDEX) {
  u64 *FLAGS;
  s32 FIRST;
  if (INDEX == 4) {
    return MENU_TEMP_ITEM;
  }
  FLAGS = ItemGetFlags((ItemSlot *)MENU_TEMP_ITEM);
  FIRST = (*FLAGS & (ITEM_WEAPON | ITEM_STAFF)) ? 0 : 4;
  return UnitGetItemChecked(lbl_80375730, FIRST + INDEX);
}

// what the player picked in the menu of the full bag goes to the convoy, or away before there is one. 4 is the new item
// itself, anything else makes room for it
void FullBagSettle(void) {
  s32 PICKED;
  void *SLOT;

  PICKED = lbl_802F99A8.SSLOT;
  if (PICKED == 4) {
    if (BMHasConvoy(&lbl_8033A708)) {
      ConvoyAddOrReplace(CONVOY_ITEMS, MENU_TEMP_ITEM);
    }
    return;
  }
  SLOT = picked_slot(PICKED);
  if (BMHasConvoy(&lbl_8033A708)) {
    ConvoyAddOrReplace(CONVOY_ITEMS, SLOT);
  }
  ItemSlotClear(SLOT);
  UnitCloseItemGaps(lbl_80375730);
  if (UnitGetEquipWepI(lbl_80375730) < 0) {
    UnitEquipWeapon(lbl_80375730, -1);
  }
  UnitGiveItem(lbl_80375730, (ItemSlot *)MENU_TEMP_ITEM);
}
