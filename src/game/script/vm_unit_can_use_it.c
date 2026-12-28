#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/proto/unit_stats.h"
#include "game/unit/unit_lookup.h"
s32 UnitCanUseIt(Unit802BB9C4 *, void *);

// script call UnitCanUseIt
u8 vm_UnitCanUseIt(u8 UNIT_ID, s32 SLOT_INDEX) {
  Unit802BB9C4 *UNIT;
  ItemRec *ITEM;

  UNIT = unit_by_id(UNIT_ID);
  if (UNIT == NULL || UNIT->PERSON == NULL) {
    return 0;
  }
  ITEM = UnitGetItemChecked(UNIT, SLOT_INDEX)->ITEM;
  if (ITEM != NULL) {
    return UnitCanUseIt(UNIT, ITEM);
  }
  return 0;
}
