#include "m2c/m2c_prelude.h"
#include "game/proto/bases_functions.h"
#include "game/unit/unit_lists.h"
#include "game/item/convoy_items.h"
#include "game/item/item_ids.h"
#include "game/bases/shop_gold_window.h"
#include "game/unit/unit_ids.h"
#include "game/proto/unit_stats.h"
#pragma use_lmw_stmw on

#define CONVOY_SLOTS 200

static inline Unit802BB9C4 *next_unit(Unit802BB9C4 *UNIT) {
  return UNIT->NEXT;
}

// how many of an item a unit has. weapons and staves are in the first four slots, everything else in the last four
static inline s32 count_on_unit(Unit802BB9C4 *UNIT, const ItemRec *ITEM) {
  s32 COUNT = 0;
  s32 i;
  ItemSlot *SLOT;

  if (ITEM->flags & (ITEM_WEAPON | ITEM_STAFF)) {
    for (i = 0; i < 4; i++) {
      SLOT = UnitGetItem(UNIT, i);
      if (SLOT->ITEM == NULL) {
        break;
      }
      if (SLOT->FORGED == 0 && ITEM == SLOT->ITEM) {
        COUNT++;
      }
    }
  } else {
    for (i = 0; i < 4; i++) {
      SLOT = &UNIT->ITEMS[4] + i;
      if (SLOT->ITEM == NULL) {
        break;
      }
      if (SLOT->FORGED == 0 && ITEM == SLOT->ITEM) {
        COUNT++;
      }
    }
  }
  return COUNT;
}

// how many of the item that is selected in a shop the army has, on units and in the convoy. forged ones are left out
s32 ShopGoldWindowCount(const Rec80191F14 *WINDOW) {
  s32 COUNT;
  s32 i;
  Unit802BB9C4 *UNIT;
  Unit802BB9C4 *NEXT;
  ItemRec *ITEM;
  Unit802BB9C4 *ABSENT;

  ITEM = shop_stock_item(WINDOW);
  COUNT = 0;
  if (ITEM == NULL) {
    return 0;
  }
  for (UNIT = lbl_802D4744[FACTION_PLAYER].first; UNIT != NULL; UNIT = NEXT) {
    NEXT = next_unit(UNIT);
    COUNT += count_on_unit(UNIT, ITEM);
  }
  ITEM = shop_stock_item(WINDOW);
  for (ABSENT = lbl_802D4744[FACTION_ABSENT].first; ABSENT != NULL; ABSENT = NEXT) {
    NEXT = next_unit(ABSENT);
    COUNT += count_on_unit(ABSENT, ITEM);
  }
  for (i = 0; i < CONVOY_SLOTS; i++) {
    if (CONVOY_ITEMS[i].ITEM != NULL && CONVOY_ITEMS[i].FORGED == 0 && shop_stock_item(WINDOW) == CONVOY_ITEMS[i].ITEM) {
      COUNT++;
    }
  }
  return COUNT;
}
