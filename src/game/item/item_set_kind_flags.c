#include "m2c/m2c_prelude.h"
#include "game/proto/item_functions.h"
#include "game/item/item_record.h"

// sets the class flags of an item from its kind. a staff kind item with power is a light spell
void ItemSetKindFlags(u8 *ITEM_DATA) {
  ItemRec *ITEM = (ItemRec *)ITEM_DATA;
  switch (ITEM->TYPE) {
  case ITEM_KIND_SWORD:
  case ITEM_KIND_LANCE:
  case ITEM_KIND_AXE:
  case ITEM_KIND_BOW:
  case ITEM_KIND_KNIFE:
  case ITEM_KIND_FANG:
    ITEM->flags |= ITEM_WEAPON;
    break;
  case ITEM_KIND_FLAME:
  case ITEM_KIND_THUNDER:
  case ITEM_KIND_WIND:
    ITEM->flags |= (ITEM_WEAPON | ITEM_MAGIC);
    break;
  case ITEM_KIND_ROD:
    if (ITEM->COMBAT[ITEM_POWER] != 0) {
      ITEM->flags |= (ITEM_WEAPON | ITEM_MAGIC);
    } else {
      ITEM->flags |= ITEM_STAFF;
    }
    break;
  case ITEM_KIND_ACC:
    ITEM->flags |= ITEM_ACCESSORY;
    break;
  case ITEM_KIND_ITEM:
    ITEM->flags |= ITEM_TOOL;
    break;
  }
}
