#include "m2c/m2c_prelude.h"
#include "game/proto/popup.h"
#include "game/map/mind_record.h"
#include "game/proto/item_functions.h"
#include "game/proto/unit_stats.h"

// the plate with the name of the chosen weapon
void WeaponPlateOpen(void) {
  CommandPlateOpen(ItemSlotGetName(UnitGetWeapon(lbl_802F99A8.UNIT)));
}
