#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_stats.h"

// takes the drop mark off every item
void UnitClearDrops(Unit802BB9C4 *UNIT) {
  s32 i;
  ItemSlot *SLOT;

  for (i = 0; i < 8; i++) {
    SLOT = UnitGetItemChecked(UNIT, i);
    if (SLOT != NULL && SLOT->ITEM != NULL) {
      SLOT->DROPS = 0;
    }
  }
}
