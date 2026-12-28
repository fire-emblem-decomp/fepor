#include "m2c/m2c_prelude.h"
#include "game/proto/item.h"
#include "game/map/mind_record.h"
#include "game/proto/unit_action.h"

// lets the player pick the target of the chosen item. 0 when it needs none
s32 StaffSelectTarget(sptr PARENT) {
  return ItemPickTarget(lbl_802F99A8.UNIT, &MindGetItemSlot(&lbl_802F99A8)->ITEM->name, PARENT);
}
