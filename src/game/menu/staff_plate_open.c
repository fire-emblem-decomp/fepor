#include "m2c/m2c_prelude.h"
#include "game/proto/unit_action.h"
#include "game/proto/popup.h"
#include "game/map/mind_record.h"
#include "game/proto/item_functions.h"

// the plate with the name of the chosen staff
void StaffPlateOpen(void) {
  CommandPlateOpen(ItemSlotGetName(MindGetItemSlot(&lbl_802F99A8)));
}
