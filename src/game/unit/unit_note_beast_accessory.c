#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/item.h"
#include "game/proto/unit_stats.h"
#include "game/unit/unit_record.h"
#pragma cplusplus on
extern "C" {

static inline bool has_beast_accessory(Unit802BB9C4 *UNIT) {
  ItemSlot *SLOT = UnitGetAccessory(UNIT);
  if (SLOT == NULL || SLOT->ITEM == NULL) {
    return false;
  }
  return (*ItemGetFlags(SLOT) & ITEM_BEASTSAMUL) != 0;
}

// notes whether the accessory of a unit gives it its beast form
void UnitNoteBeastAccessory(void *RECORD) {
  Unit802BB9C4 *UNIT = (Unit802BB9C4 *)RECORD;
  if (has_beast_accessory(UNIT)) {
    UNIT->FLAGS |= UNIT_BEAST_ACCESSORY;
    return;
  }
  UNIT->FLAGS &= ~UNIT_BEAST_ACCESSORY;
}
}
