#include "m2c/m2c_prelude.h"
#include "game/proto/item_kind_get_english_name.h"
#include "game/item/item_strings.h"
#include "game/item/item_ids.h"

// the name of a kind of item in english, for the debug menu. a staff that has power is a light spell
char *ItemKindGetEnglishName(u8 KIND, u8 POWER) {
  switch (KIND) {
  case ITEM_KIND_SWORD:
    return STR_SWORD;
  case ITEM_KIND_LANCE:
    return STR_LANCE;
  case ITEM_KIND_AXE:
    return STR_AXE;
  case ITEM_KIND_BOW:
    return STR_BOW;
  case ITEM_KIND_FLAME:
    return STR_FIRE;
  case ITEM_KIND_THUNDER:
    return STR_THUNDER;
  case ITEM_KIND_WIND:
    return STR_WIND;
  case ITEM_KIND_ROD:
    return POWER ? STR_LIGHT : STR_STAFF;
  case ITEM_KIND_KNIFE:
    return STR_KNIFE;
  case ITEM_KIND_FANG:
    return STR_FANG;
  case ITEM_KIND_ITEM:
    return STR_ITEM;
  case ITEM_KIND_ACC:
    return STR_ACCESSORY;
  default:
    return STR_NO_KIND;
  }
}
