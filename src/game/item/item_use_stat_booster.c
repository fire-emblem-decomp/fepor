#include "m2c/m2c_prelude.h"
#include "game/battle/battle_ids.h"
#include "game/map/mind_record.h"
#include "game/battle/battle_record.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_action.h"
#include "game/proto/popup.h"

// uses an item that raises a stat, the seraph robe and its like. PARENT waits for the message
s32 ItemUseStatBooster(Proc802B0BB8 *PARENT) {
  ItemRec *ITEM = MindGetItemSlot(&lbl_802F99A8)->ITEM;
  UnitAddStats(lbl_802F99A8.UNIT, ITEM->BONUS);
  UnitSpendItemUse(lbl_802F99A8.UNIT, lbl_802F99A8.SSLOT);
  lbl_8033AEAC.flags |= BATTLE_CLASS_CHANGE;
  SayStatRaised(ITEM, PARENT);
  return 1;
}
