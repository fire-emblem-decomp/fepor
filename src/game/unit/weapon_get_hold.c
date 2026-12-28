#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/item_functions.h"
#include "game/item/item_record.h"
#include "game/item/item_ids.h"
#include "game/unit/unit_model_data.h"
#include "game/proto/item.h"

static inline u8 range_of(ItemSlot *SLOT) {
  return SLOT->ITEM != NULL ? (u8)ItemGetMaxRange(SLOT->ITEM) : 0;
}

static inline u8 kind_of(ItemSlot *SLOT) {
  return SLOT->ITEM != NULL ? SLOT->ITEM->TYPE : ITEM_KIND_NONE;
}

// how a unit holds its weapon (WeaponHold). a lance or an axe that can be thrown has a hold of its own, but not CLOSE to
// the target or when it strikes with magic
s32 WeaponGetHold(void *WEAPON, u8 CLOSE) {
  ItemSlot *SLOT = (ItemSlot *)WEAPON;
  if (WEAPON != 0) {
    if (!CLOSE && range_of(SLOT) > 1 && !(*ItemGetFlags(SLOT) & ITEM_MAGSW)) {
      switch (kind_of(SLOT)) {
      case ITEM_KIND_LANCE:
        return HOLD_JAVELIN;
      case ITEM_KIND_AXE:
        return HOLD_HAND_AXE;
      }
    }
    switch (kind_of(SLOT)) {
    case ITEM_KIND_SWORD:
      return HOLD_SWORD;
    case ITEM_KIND_LANCE:
      return HOLD_LANCE;
    case ITEM_KIND_AXE:
      return HOLD_AXE;
    case ITEM_KIND_BOW:
      return HOLD_BOW;
    case ITEM_KIND_KNIFE:
      return HOLD_NONE;
    }
  }
  return HOLD_NONE;
}
