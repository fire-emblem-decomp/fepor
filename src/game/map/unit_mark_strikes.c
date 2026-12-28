#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/item_functions.h"
#include "game/proto/map_route.h"
#include "game/map/map_grids.h"
#include "game/unit/unit_record.h"
#include "game/proto/unit_stats.h"
#include "game/proto/unit_functions.h"
#pragma use_lmw_stmw on

static inline u8 min_range(ItemRec *ITEM) {
  return ITEM ? ITEM->COMBAT[ITEM_MIN_RANGE] : 0;
}

static inline u8 max_range(ItemRec *ITEM) {
  return ITEM ? (u8)ItemGetMaxRange(ITEM) : 0;
}

// from each tile the unit can stop on
static inline void mark_from_all(s8 MIN_RANGE, s8 MAX_RANGE) {
  s8 Y;
  s8 X;
  for (Y = 0; Y < lbl_802D49F8.H; Y++) {
    for (X = 0; X < lbl_802D49F8.W; X++) {
      if (lbl_802D49F8.MOVE_STEPS[X + Y * 64] >= 0 && lbl_802D49F8.NO_STOP[X + Y * 64] == 0 && lbl_802D49F8.units[X + Y * 64] == 0) {
        MapMarkWeaponRange(&lbl_802D49F8, X, Y, MIN_RANGE, MAX_RANGE);
      }
    }
  }
}

// marks the tiles a unit can strike this turn: from where it can go, with the weapons it can use and with vortex
void UnitMarkStrikes(Unit802BB9C4 *UNIT) {
  s8 NEAREST;
  s8 FURTHEST;
  s32 i;
  ItemSlot *SLOT;
  u8 ID;

  NEAREST = 100;
  FURTHEST = 0;
  ID = lbl_802D49F8.units[UNIT->X + (UNIT->Y << 6)];
  lbl_802D49F8.units[UNIT->X + (UNIT->Y << 6)] = 0;
  for (i = 0; i < 4; i++) {
    u8 MIN_RANGE;
    u8 MAX_RANGE;
    SLOT = UnitGetItem(UNIT, i);
    if (SLOT->ITEM == NULL) {
      break;
    }
    if (!UnitCanWield(UNIT, SLOT->ITEM)) {
      continue;
    }
    MIN_RANGE = min_range(SLOT->ITEM);
    MAX_RANGE = max_range(SLOT->ITEM);
    // only a weapon that reaches nearer or further than the ones before
    if (NEAREST > MIN_RANGE || MAX_RANGE > FURTHEST) {
      if (MIN_RANGE < NEAREST) {
        NEAREST = MIN_RANGE;
      }
      if (FURTHEST < MAX_RANGE) {
        FURTHEST = MAX_RANGE;
      }
      mark_from_all(MIN_RANGE, MAX_RANGE);
    }
  }
  if (UnitTstSkill((u32 *)UNIT->SKILLS, SID_FLUTTER)) {
    mark_from_all(1, 2);
  }
  lbl_802D49F8.units[UNIT->X + (UNIT->Y << 6)] = ID;
}
