#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/map_functions.h"
#include "game/proto/item_functions.h"
#include "game/map/map_grids.h"
#include "game/unit/unit_record.h"
#include "game/proto/unit_stats.h"
#pragma use_lmw_stmw on

#ifdef __MWERKS__
void MapUseOwnGrid(void *MAP, s32 GRID);
void MapFillGrid(void *MAP, s32 GRID, s32 VALUE);
#else
PORT_C_ENTRY void MapUseOwnGrid(struct Map802D49F8 *MAP, s32 GRID);
PORT_C_ENTRY void MapFillGrid(struct Map802D49F8 *MAP, u32 GRID, u16 VALUE);
#endif
void MapMarkWeaponRange(void *MAP, s32 X, s32 Y, s32 MIN_RANGE, s32 MAX_RANGE);

static inline u8 min_range(ItemRec *ITEM) {
  if (ITEM != NULL) {
    return ITEM->COMBAT[ITEM_MIN_RANGE];
  }
  return 0;
}

static inline u8 max_range(ItemRec *ITEM) {
  if (ITEM != NULL) {
    return ItemGetMaxRange(ITEM);
  }
  return 0;
}

// marks the tiles a unit can strike from where it stands, with all the weapons it can use
void UnitMarkStrikesHere(Unit802BB9C4 *UNIT) {
  ItemSlot *SLOT;
  s32 MIN_RANGE;
  s8 NEAREST;
  s8 FURTHEST;
  s32 i;
  s32 MAX_RANGE;

  MapFillGrid(&lbl_802D49F8, MAP_GRID_MOVE, -1);
  MapFillGrid(&lbl_802D49F8, MAP_GRID_REACH, 0);
  MapUseOwnGrid(&lbl_802D49F8, MAP_GRID_COST);
  NEAREST = 100;
  FURTHEST = 0;
  for (i = 0; i < 4; i++) {
    SLOT = UnitGetItem(UNIT, i);
    if (SLOT->ITEM == NULL) {
      break;
    }
    if (UnitCanWield(UNIT, SLOT->ITEM)) {
      MIN_RANGE = min_range(SLOT->ITEM);
      MAX_RANGE = max_range(SLOT->ITEM);
      if (NEAREST > MIN_RANGE || MAX_RANGE > FURTHEST) {
        if (MIN_RANGE < NEAREST) {
          NEAREST = MIN_RANGE;
        }
        if (FURTHEST < MAX_RANGE) {
          FURTHEST = MAX_RANGE;
        }
        MapMarkWeaponRange(&lbl_802D49F8, UNIT->UX, UNIT->UY, MIN_RANGE, MAX_RANGE);
      }
    }
  }
}
