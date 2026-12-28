#include "m2c/m2c_prelude.h"
#include "game/proto/unit_can_use_it.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/system_functions.h"

#include "game/item/item_effect.h"
#ifdef __MWERKS__
BattleAction80299298 *ItemGetEffect(void *UNIT);
u8 ItemIsUseful(void *UNIT, void *ITEM);
#else
#include "game/proto/item.h"
#endif

#include "game/item/item_record.h"

static inline u8 allowed_now(Unit802BB9C4 *UNIT, u64 FLAGS_NOW) {
  if (FLAGS_NOW & ITEM_FANG) {
    if (UnitTstSkill(UNIT->SKILLS, SID_LYCANTHROPE)) {
      return 1;
    }
    return 0;
  }
  if (!UNIT->ST.SILENCE) {
    return 1;
  }
  if (FLAGS_NOW & ITEM_MAGIC) {
    return 0;
  }
  if (FLAGS_NOW & ITEM_STAFF) {
    return 0;
  }
  if (FLAGS_NOW & ITEM_MAGSW) {
    return 1;
  }
  return 1;
}

static inline u8 can_wield(u8 *UNIT, ItemRec *ITEM) {
  if (!(ITEM->flags & ITEM_WEAPON)) {
    return 0;
  }
  if (!allowed_now((Unit802BB9C4 *)UNIT, ITEM->flags)) {
    return 0;
  }
  if (!UnitQualifiesForItem((Unit802BB9C4 *)UNIT, ITEM)) {
    return 0;
  }
  return 1;
}

static inline u8 can_cast(u8 *UNIT, ItemRec *ITEM) {
  if (!(ITEM->flags & ITEM_STAFF)) {
    return 0;
  }
  if (!allowed_now((Unit802BB9C4 *)UNIT, ITEM->flags)) {
    return 0;
  }
  if (!UnitQualifiesForItem((Unit802BB9C4 *)UNIT, ITEM)) {
    return 0;
  }
  return 1;
}

static inline u8 can_consume(u8 *UNIT, ItemRec *ITEM) {
  if (!(ITEM->flags & ITEM_TOOL)) {
    return 0;
  }
  if (ITEM->flags & ITEM_INFINITY) {
    return 0;
  }
  return 1;
}

static inline u8 can_wear(u8 *UNIT, ItemRec *ITEM) {
  if (!(ITEM->flags & ITEM_ACCESSORY)) {
    return 0;
  }
  return UnitQualifiesForItem((Unit802BB9C4 *)UNIT, ITEM);
}

static inline u8 can_use_weapon(u8 *UNIT, ItemRec *ITEM) {
  if (ITEM->flags & ITEM_WEAPON) {
    return can_wield(UNIT, ITEM);
  }
  if (ITEM->flags & ITEM_STAFF) {
    return can_cast(UNIT, ITEM);
  }
  return 0;
}

static inline u8 can_use_item(u8 *UNIT, ItemRec *ITEM) {
  if (ITEM->flags & ITEM_TOOL) {
    return can_consume(UNIT, ITEM);
  }
  if (ITEM->flags & ITEM_ACCESSORY) {
    return can_wear(UNIT, ITEM);
  }
  return 0;
}

#ifdef __MWERKS__
static inline u8 usable_on_map(ItemRec *ITEM) {
  BattleAction80299298 *EFFECT = ItemGetEffect(ITEM);
  if (EFFECT == NULL) {
    return 0;
  }
  if (EFFECT->QUERY == 0) {
    return 0;
  }
  return EFFECT->FLAGS[0];
}

static inline u8 usable_at_base(ItemRec *ITEM) {
  BattleAction80299298 *EFFECT = ItemGetEffect(ITEM);
  if (EFFECT == NULL) {
    return 0;
  }
  if (EFFECT->QUERY == 0) {
    return 0;
  }
  return EFFECT->FLAGS[1];
}
#endif

#pragma push
#pragma opt_common_subs off
// 1 when the unit can use the item right here. a consumable also needs an effect that works on the map or at the base
u8 UnitCanUseIt(u8 *UNIT, ItemRec *ITEM) {
  u64 FLAGS = ITEM->flags;
  if (FLAGS & ITEM_TOOL) {
#ifdef __MWERKS__
    if (GameGetNextScene() == 0x10) {
      if (usable_on_map(ITEM) == 0) {
        return 0;
      } else {
        return ItemIsUseful(UNIT, ITEM);
      }
    }
    if (usable_at_base(ITEM) == 0) {
      return 0;
    } else {
      return ItemIsUseful(UNIT, ITEM);
    }
#else
    const u32 FLAG = GameGetNextScene() == 0x10 ? 0 : 1;
    const BattleAction80299298 *EFFECT = (const BattleAction80299298 *)ItemGetEffect(&ITEM->name);
    return port_battle_action_available(EFFECT, FLAG) ? ItemIsUseful(UNIT, &ITEM->name) : 0;
#endif
  }
  if (FLAGS & (ITEM_WEAPON | ITEM_STAFF)) {
    return can_use_weapon(UNIT, ITEM);
  }
  if (FLAGS & (ITEM_TOOL | ITEM_ACCESSORY)) {
    return can_use_item(UNIT, ITEM);
  }
  return 0;
}
#pragma pop
