#include "m2c/m2c_prelude.h"
#include "game/proto/unit_can_use_or_consume.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_tst_skill.h"
#include "game/item/item_slot.h"
#include "game/unit/unit_record.h"
#pragma force_active off

static inline u8 can_use_hand(Unit802BB9C4 *UNIT, ItemRec *ITEM, u64 FLAGS, u64 MASK) {
  u8 OK;
  if (!(FLAGS & MASK)) {
    return 0;
  }
  OK = 1;
  if (FLAGS & ITEM_FANG) {
    if ((u8)UnitTstSkill(UNIT->SKILLS, SID_LYCANTHROPE)) {
      OK = 1;
    } else {
      OK = 0;
    }
  } else if (!UNIT->ST.SILENCE) {
    OK = 1;
  } else if (FLAGS & ITEM_MAGIC) {
    OK = 0;
  } else if (FLAGS & ITEM_STAFF) {
    OK = 0;
  } else if (FLAGS & ITEM_MAGSW) {
    OK = 1;
  }
  if (!OK) {
    return 0;
  }
  if (!UnitQualifiesForItem(UNIT, ITEM)) {
    return 0;
  }
  return 1;
}

static inline u8 can_consume(u64 FLAGS) {
  if (!(FLAGS & ITEM_TOOL)) return 0;
  if (FLAGS & ITEM_INFINITY) return 0;
  return 1;
}
static inline u8 can_wear(Unit802BB9C4 *UNIT, ItemRec *ITEM, u64 FLAGS) {
  if (FLAGS & ITEM_ACCESSORY) return UnitQualifiesForItem(UNIT, ITEM);
  return 0;
}

typedef struct { u8 VALUE; } PermissionDecision;

#pragma push
#pragma opt_common_subs off
// 1 when the unit can wield, cast or wear the item in its present state. a tool always counts, whether it has an effect or not
u8 UnitCanUseOrConsume(Unit802BB9C4 *UNIT, ItemRec *ITEM) {
  u64 FLAGS = ITEM->flags;
  PermissionDecision DECISION;
  if (FLAGS & ITEM_TOOL) {
    return 1;
  }
  DECISION.VALUE = 0;
  if (FLAGS & (ITEM_WEAPON | ITEM_STAFF)) {
    if (FLAGS & ITEM_WEAPON) {
      DECISION.VALUE = can_use_hand(UNIT, ITEM, FLAGS, 1);
    } else if (FLAGS & ITEM_STAFF) {
      DECISION.VALUE = can_use_hand(UNIT, ITEM, FLAGS, 4);
    }
    return DECISION.VALUE;
  }
  if (FLAGS & (ITEM_TOOL | ITEM_ACCESSORY)) {
    if (FLAGS & ITEM_TOOL) {
      DECISION.VALUE = can_consume(FLAGS);
    } else if (FLAGS & ITEM_ACCESSORY) {
      DECISION.VALUE = can_wear(UNIT, ITEM, FLAGS);
    }
    return DECISION.VALUE;
  }
  return 0;
}
#pragma pop
