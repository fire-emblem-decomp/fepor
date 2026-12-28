#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/item/item_record.h"

// 1 when the unit can equip or carry the item for use: weapons, staves, tools and accessories
u8 UnitCanEquip(void *UNIT, void *ITEM_RECORD) {
  ItemRec *ITEM = (ItemRec *)ITEM_RECORD;
  if (ITEM->flags & (ITEM_WEAPON | ITEM_STAFF)) {
    return UnitQualifiesForItem((Unit802BB9C4 *)UNIT, ITEM) != 0;
  }
  if (ITEM->flags & (ITEM_TOOL | ITEM_ACCESSORY)) {
    return UnitQualifiesForItem((Unit802BB9C4 *)UNIT, ITEM);
  }
  return 0;
}
