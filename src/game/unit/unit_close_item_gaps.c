#include "m2c/m2c_prelude.h"
#include "game/proto/item.h"
#include "game/map/game_state.h"
#include "game/item/item_slot.h"
#include "game/proto/item_functions.h"
#include "game/proto/unit_stats.h"
#include "game/unit/unit_record.h"

#pragma use_lmw_stmw on
// closes the gaps in both halves of the unit's slots
void UnitCloseItemGaps(Unit802BB9C4 *UNIT) {
  ItemSlot WEAPONS[4];
  ItemSlot ITEMS_COPY[4];
  s32 i;
  u8 COUNT;

  ItemSlotConstruct(&WEAPONS[0]);
  ItemSlotConstruct(&WEAPONS[1]);
  ItemSlotConstruct(&WEAPONS[2]);
  ItemSlotConstruct(&WEAPONS[3]);
  ItemSlotConstruct(&ITEMS_COPY[0]);
  ItemSlotConstruct(&ITEMS_COPY[1]);
  ItemSlotConstruct(&ITEMS_COPY[2]);
  ItemSlotConstruct(&ITEMS_COPY[3]);
  for (i = 0; i < 4; i++) {
    ItemAssign(&WEAPONS[i], UnitGetItem(UNIT, i));
    ItemSlotClear(UnitGetItem(UNIT, i));
    ItemAssign(&ITEMS_COPY[i], &(&UNIT->ITEMS[4])[i]);
    ItemSlotClear(&(&UNIT->ITEMS[4])[i]);
  }
  for (i = 0, COUNT = 0; i < 4; i++) {
    if (WEAPONS[i].ITEM != NULL) {
      ItemAssign(&UNIT->ITEMS[COUNT++], &WEAPONS[i]);
    }
  }
  for (COUNT = i = 0; i < 4; i++) {
    if (ITEMS_COPY[i].ITEM != NULL) {
      ItemAssign(&(&UNIT->ITEMS[4])[COUNT++], &ITEMS_COPY[i]);
    }
  }
  ItemSlotDestroy(&ITEMS_COPY[3], -1);
  ItemSlotDestroy(&ITEMS_COPY[2], -1);
  ItemSlotDestroy(&ITEMS_COPY[1], -1);
  ItemSlotDestroy(&ITEMS_COPY[0], -1);
  ItemSlotDestroy(&WEAPONS[3], -1);
  ItemSlotDestroy(&WEAPONS[2], -1);
  ItemSlotDestroy(&WEAPONS[1], -1);
  ItemSlotDestroy(&WEAPONS[0], -1);
}
