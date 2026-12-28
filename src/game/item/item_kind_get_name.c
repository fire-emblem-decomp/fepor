#include "m2c/m2c_prelude.h"
#include "game/proto/item_kind_get_name.h"
#include "game/proto/text_functions.h"
#include "game/item/item_strings.h"
#include "game/item/item_ids.h"

// the same in the language of the player, but for the last ones, which no window shows
char *ItemKindGetName(u8 KIND, u8 POWER) {
  switch (KIND) {
  case ITEM_KIND_SWORD:
    return MessageGet(STR_MIK_SW);
  case ITEM_KIND_LANCE:
    return MessageGet(STR_MIK_LA);
  case ITEM_KIND_AXE:
    return MessageGet(STR_MIK_AX);
  case ITEM_KIND_BOW:
    return MessageGet(STR_MIK_BW);
  case ITEM_KIND_FLAME:
    return MessageGet(STR_MIK_FL);
  case ITEM_KIND_THUNDER:
    return MessageGet(STR_MIK_TH);
  case ITEM_KIND_WIND:
    return MessageGet(STR_MIK_WD);
  case ITEM_KIND_ROD:
    if (POWER != 0) {
      return MessageGet(STR_MIK_LT);
    }
    return MessageGet(STR_MIK_RD);
  case ITEM_KIND_KNIFE:
    return MessageGet(STR_MIK_KN);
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
