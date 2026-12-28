#include "m2c/m2c_prelude.h"
#pragma cplusplus on
#include "game/menu/ui_constructors.h"
#ifdef __MWERKS__
extern "C" s32 UnitCanUseOrConsume(Unit802BB9C4 *UNIT, ItemRec *ITEM);
#else
#include "game/proto/unit_can_use_or_consume.h"
#endif

// whether an item of the bag can be picked. without a filter that is what the unit can use
extern "C" s32 BagCanPick(V8029DCD8 *BAG, void **SLOT) {
  if (BAG->ALLOWS != NULL) {
    return BAG->ALLOWS(SLOT, BAG->ALLOWS_ARGUMENT) != 0;
  }
  return UnitCanUseOrConsume(BAG->UNIT, static_cast<ItemRec *>(*SLOT));
}
