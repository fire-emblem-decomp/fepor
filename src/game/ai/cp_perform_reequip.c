#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions.h"
#include "game/proto/unit_equip_weapon.h"
#include "game/proto/unit_functions.h"
#include "game/item/item_slot.h"
#include "game/unit/unit_record.h"
#include "game/map/mind_record.h"
#include "game/ai/ai_state.h"
#include "game/proto/unit_stats.h"
#pragma use_lmw_stmw on

u8 ItemGetMaxRangeFor(void *arg0, Unit802BB9C4 *arg1);
u8 ItemSlotGetMight(void **);

static inline u8 may_change_weapon(void *UNIT) {
  if (lbl_802F99A8.GOES_ON != 0) {
    return 0;
  }
  if (lbl_803353C0.flags & AI_IDLE) {
    return 0;
  }
  if ((((Unit802BB9C4 *)(UNIT))->FLAGS) & (UNIT_DEAD | 0x10)) {
    return 0;
  }
  switch (lbl_802F99A8.MODE) {
  case MIND_ATTACK:
  case MIND_GAMBLE:
  case 0x16:
    return 0;
  }
  return 1;
}

static inline u8 min_range(void *ITEM) {
  if (ITEM != NULL) {
    return ((const ItemRec *)ITEM)->COMBAT[ITEM_MIN_RANGE];
  }
  return 0;
}

static inline u8 max_range(void *ITEM, void *UNIT) {
  if (ITEM != NULL) {
    return (s32)ItemGetMaxRangeFor(ITEM, UNIT);
  }
  return 0;
}

// after an action that was no attack the unit takes the strongest weapon in hand that answers both from the next tile and
// from further off, or the first one it can use
void CpPerformReequip(void) {
  void *UNIT = lbl_802F99A8.UNIT;
  s8 CHOICE;
  s8 BEST;
  s8 i;
  void **SLOT;

  if (may_change_weapon(UNIT)) {
    CHOICE = -1;
    BEST = -0x80;
    for (i = 0; i < 4; i++) {
      SLOT = (void **)UnitGetItem(UNIT, i);
      if (*SLOT == NULL) {
        break;
      }
      if (UnitCanWield(UNIT, *SLOT)) {
        if (min_range(*SLOT) <= 1 && max_range(*SLOT, UNIT) > 1 && BEST < ItemSlotGetMight(SLOT)) {
          BEST = ItemSlotGetMight(SLOT);
          CHOICE = i;
        }
      }
    }
    UnitEquipWeapon(UNIT, CHOICE);
  }
}
