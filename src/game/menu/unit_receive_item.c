#include "m2c/m2c_prelude.h"
#include "game/system/proc_record.h"
#include "game/menu/unit_gets_item_script.h"
#include "game/proto/item.h"
#include "game/proto/proc.h"
#include "game/proto/unit_stats.h"
#include "game/proto/popup.h"
#include "game/menu/full_bag_item.h"
#include "game/menu/full_bag_unit.h"
#include "game/unit/unit_record.h"
#include "game/proto/unit_functions.h"
#include "game/proto/menu_functions.h"

// a unit gets an item and the game says so. when its bag is full, a unit of the player lets the player pick what goes, and
// everyone else gets nothing
void UnitReceiveItem(Unit802BB9C4 *UNIT, ItemSlot *__restrict SLOT, Proc802B0BB8 *PARENT) {
  s32 i;
  ItemSlot *OWNED;
  u8 FACTION;

  SLOT->EQUIPPED = 0;
  SLOT->DROPS = 0;
  // an enemy drops it, unless it drops something already
  if (UNIT->GROUP->FACTION == FACTION_ENEMY) {
    for (i = 0; i < 8; i++) {
      OWNED = UnitGetItemChecked(UNIT, i);
      if (OWNED->ITEM != NULL && OWNED->DROPS) {
        goto done;
      }
    }
    SLOT->DROPS = 1;
  }
done:
  if ((u8)UnitGiveItem(UNIT, SLOT)) {
    if (UNIT->GROUP->FACTION != FACTION_ENEMY) {
      SayItemGot(SLOT, PARENT, UNIT);
    } else {
      SayItemGotByEnemy(SLOT, PARENT, UNIT);
    }
    return;
  }
  // the bag is full
  FACTION = UNIT->GROUP->FACTION;
  if (FACTION == FACTION_PLAYER || FACTION == FACTION_ABSENT) {
    lbl_80375730 = UNIT;
    ItemAssign((ItemSlot *)MENU_TEMP_ITEM, SLOT);
    ProcStartBlocking(lbl_80291328, PARENT);
  }
}
