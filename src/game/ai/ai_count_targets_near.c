#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions.h"
#include "game/proto/ai_functions_apart.h"
#include "game/proto/ai_count_targets_near.h"
#include "game/proto/item_functions.h"
#include "game/proto/unit_functions_apart.h"
#include "game/unit/unit_record.h"
#include "game/map/map_grids.h"
#include "game/proto/unit_stats.h"

#pragma push
#pragma use_lmw_stmw on
typedef struct Item Item;

u8 UnitCanWield(Unit802BB9C4 *u, Item *it);

#if defined(__MWERKS__) || !defined(__cplusplus)
u8 AiMustKeepOffTile(s8 x, s8 y);
#endif

static inline Unit802BB9C4 *unit_by_id(u8 ID) {
  return ID ? &lbl_802BB9C4[ID - 1] : NULL;
}

static inline u8 max_range(Item *ITEM, Unit802BB9C4 *UNIT) {
  return ITEM ? ItemGetMaxRangeFor(ITEM, UNIT) : 0;
}

#ifdef __MWERKS__
void *
#else
s32
#endif
// counts the units near one that pass the filter, within SCALE times its movement and the range of the weapon in its hands
// (or of all it can use)
AiCountTargetsNear(StealTargetPredicate FILTER, Unit802BB9C4 *UNIT, u8 WITH_WEAPON, f32 SCALE) {
  s32 REACH;
  s32 i;
  Item **SLOT;
  s32 COUNT;
  s32 UNIT_X;
  s32 X0;
  s32 X1;
  s32 Y1;
  s32 Y;
  s32 UNIT_Y;
  s32 X;
  s32 Y0;

  REACH = UnitGetMove(UNIT);
  REACH *= SCALE;
  if (WITH_WEAPON) {
    SLOT = (Item **)UnitGetWeapon(UNIT);
    if (SLOT != NULL && *SLOT != NULL) {
      REACH += max_range(*SLOT, UNIT);
    } else {
      for (i = 0; i < 4; i++) {
        SLOT = (Item **)UnitGetItem(UNIT, i);
        if (*SLOT == NULL) {
          break;
        }
        if (UnitCanWield(UNIT, *SLOT)) {
          REACH += max_range(*SLOT, UNIT);
        }
      }
    }
  }
  AiMeasureThroughUnits(UNIT, MAP_GRID_COST, REACH);
  UNIT_X = UNIT->X;
  UNIT_Y = UNIT->Y;
  COUNT = 0;
  X0 = UNIT_X - REACH;
  if (X0 < lbl_802D49F8.MIN_X) {
    X0 = lbl_802D49F8.MIN_X;
  }
  Y0 = UNIT_Y - REACH;
  if (Y0 < lbl_802D49F8.MIN_Y) {
    Y0 = lbl_802D49F8.MIN_Y;
  }
  X1 = UNIT_X + REACH;
  if (X1 > lbl_802D49F8.MAX_X - 1) {
    X1 = lbl_802D49F8.MAX_X - 1;
  }
  Y1 = UNIT_Y + REACH;
  if (Y1 > lbl_802D49F8.MAX_Y - 1) {
    Y1 = lbl_802D49F8.MAX_Y - 1;
  }
  for (Y = Y0; Y <= Y1; Y++) {
    for (X = X0; X <= X1; X++) {
      Unit802BB9C4 *OTHER;
      if (lbl_802D49F8.PATH_STEPS[(s8)X + ((s8)Y << 6)] < 0) {
        continue;
      }
      if (lbl_802D49F8.NO_STOP[(s8)X + ((s8)Y << 6)] != 0) {
        continue;
      }
      if (AiMustKeepOffTile(X, Y)) {
        continue;
      }
      if (lbl_802D49F8.units[(s8)X + ((s8)Y << 6)] == 0) {
        continue;
      }
      OTHER = unit_by_id(lbl_802D49F8.units[(s8)X + ((s8)Y << 6)]);
      if (OTHER == UNIT) {
        continue;
      }
      if ((u8)FILTER(OTHER)) {
        COUNT++;
      }
    }
  }
#ifdef __MWERKS__
  return (void *)COUNT;
#else
  return COUNT;
#endif
}
#pragma pop
