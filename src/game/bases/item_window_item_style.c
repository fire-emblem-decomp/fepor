#include "m2c/m2c_prelude.h"
#include "game/item/item_slot.h"
#include "game/unit/unit_record.h"
#ifndef __MWERKS__
#include "game/proto/unit_can_use_or_consume.h"
#endif
#pragma cplusplus on
#include "game/menu/ui_constructors.h"

#ifdef __MWERKS__
// the original hands the word on as it comes
extern "C" s32 UnitCanUseOrConsume(Unit802BB9C4 *UNIT, ItemRec *ITEM);
#endif

// how the item is drawn in the window, gray when the unit can't use it
extern "C" s32 ItemWindowItemStyle(V802A0384 *WINDOW, const ItemSlot *SLOT) {
  Unit802BB9C4 *UNIT = WINDOW->UNIT;
  if (UNIT != NULL) {
    return UnitCanUseOrConsume(UNIT, SLOT->ITEM);
  }
  return 1;
}
