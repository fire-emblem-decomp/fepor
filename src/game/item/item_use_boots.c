#include "m2c/m2c_prelude.h"
#include "game/battle/battle_ids.h"
#include "game/system/proc_record.h"
#include "game/map/mind_record.h"
#include "game/battle/battle_record.h"
#include "game/item/item_ids.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_action.h"
#include "game/proto/popup.h"

// ends the use of boots or a body ring: raises the stat, uses the item up and says so. PARENT waits for the message
s32 ItemUseBoots(Proc802B0BB8 *PARENT) {
  void *UNIT = lbl_802F99A8.UNIT;
  ItemRec *ITEM = MindGetItemSlot(&lbl_802F99A8)->ITEM;

  UnitAddBuildAndMove(UNIT, ITEM->BONUS[ITEM_BONUS_BUILD], ITEM->BONUS[ITEM_BONUS_MOVE]);
  UnitSpendItemUse(UNIT, lbl_802F99A8.SSLOT);
  lbl_8033AEAC.flagsS |= BATTLE_CLASS_CHANGE;
  SayStatRaised(ITEM, PARENT);
  return 1;
}
