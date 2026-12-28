#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_functions_apart.h"
#include "game/unit/unit_record.h"
#include "game/proto/item_functions.h"
#include "game/proto/unit_stats.h"

// throws the item in a slot away and closes the gap
void UnitDelItem(Unit802BB9C4 *UNIT, s8 SLOT) {
  if (SLOT < 4) {
    ItemSlotClear(UnitGetItem(UNIT, SLOT));
    UnitCloseItemGaps(UNIT);
    return;
  }
  ItemSlotClear(&(&UNIT->ITEMS[4])[SLOT - 4]);
  UnitCloseItemGaps(UNIT);
}
