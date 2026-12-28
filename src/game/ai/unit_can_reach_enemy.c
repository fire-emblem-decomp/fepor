#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions.h"
#include "game/proto/ai_functions_apart.h"
#include "game/proto/item_functions.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/army.h"
#include "game/unit/unit_record.h"
#include "game/map/map_grids.h"
#include "game/proto/unit_stats.h"
#pragma use_lmw_stmw on

#if defined(__MWERKS__) || !defined(__cplusplus)
u8 AiMustKeepOffTile(s8 arg0, s8 arg1);
#endif
#ifdef PORT_GAME_SDK
s32 abs(s32);
#endif

static inline Unit802BB9C4 *unit_by_id(u8 ID) {
  return ID ? &lbl_802BB9C4[ID - 1] : NULL;
}

static inline u8 max_range(ItemSlot *SLOT, Unit802BB9C4 *UNIT) {
  return SLOT->ITEM ? ItemGetMaxRangeFor(SLOT->ITEM, UNIT) : 0;
}

static inline u8 min_range(ItemSlot *SLOT) {
  return SLOT->ITEM ? SLOT->ITEM->COMBAT[ITEM_MIN_RANGE] : 0;
}

static inline u8 outside_map(s8 X, s8 Y) {
  u8 RESULT = 0;
  if (X < lbl_802D49F8.MIN_X || lbl_802D49F8.MAX_X - 1 < X || Y < lbl_802D49F8.MIN_Y || lbl_802D49F8.MAX_Y - 1 < Y) {
    RESULT = 1;
  }
  return RESULT;
}

// 1 when the weapon in a unit's hands can reach an enemy in this move. the unit must be free to act
s32 UnitCanReachEnemy(Unit802BB9C4 *UNIT) {
  u8 FACTIONS[8];
  ItemSlot *SLOT;
  Unit802BB9C4 *TARGET;
  s32 DISTANCE;
  s8 TARGET_X;
  s8 UNIT_X;
  Map802D49F8 *TILE;
  s32 ROW_OFFSET;
  Map802D49F8 *ROW;
  Map802D49F8 *TILE_BYTES;
  s32 i;
  s32 Y;
  s32 X;

  if (UNIT->ST.SLEEP || UNIT->ST.PARALYSE || (UNIT->FLAGS & (UNIT_OFF_MAP | UNIT_CARRIED | UNIT_ACTED))) {
    return 0;
  }
  AiMeasureMoves(UNIT, MAP_GRID_MOVE, -1);
  SLOT = UnitGetWeapon(UNIT);
  if (SLOT == NULL || SLOT->ITEM == NULL) {
    return 0;
  }
  FactionMaskForQuery(FACTIONS_HOSTILE, FACTIONS);
  for (i = 1; i <= 0x9F; i++) {
    TARGET = unit_by_id(i);
    if (TARGET->PERSON == NULL) {
      continue;
    }
    if (!FACTIONS[TARGET->GROUP->FACTION]) {
      continue;
    }
    {
      TARGET_X = TARGET->X;
      UNIT_X = UNIT->X;
      DISTANCE = (abs)(UNIT_X - TARGET_X) + (abs)(UNIT->Y - TARGET->Y);
    }
    if (DISTANCE > UnitGetMove(UNIT) + max_range(SLOT, UNIT)) {
      continue;
    }
    if (TARGET->FLAGS & (UNIT_BEATEN | UNIT_OFF_MAP | UNIT_IN_FOG | UNIT_CARRIED)) {
      continue;
    }
    if (outside_map(TARGET->X, TARGET->Y)) {
      continue;
    }
    // the tiles the target can be hit from
    AiMarkStrikeTiles(TARGET->X, TARGET->Y, min_range(SLOT), max_range(SLOT, UNIT), MAP_GRID_COST);
    for (Y = lbl_802D49F8.MIN_Y; Y <= lbl_802D49F8.MAX_Y - 1; Y++) {
      ROW_OFFSET = (s8)Y << 6;
      for (X = lbl_802D49F8.MIN_X, ROW = (Map802D49F8 *)((u8 *)&lbl_802D49F8 + ROW_OFFSET); X <= lbl_802D49F8.MAX_X - 1; X++) {
        // the map seen from this tile on: entry 0 of the halfword grids through TILE, of the byte grids through TILE_BYTES
        TILE = (Map802D49F8 *)((u8 *)&lbl_802D49F8 + ((s8)X + ROW_OFFSET) * 2);
        if (TILE->MOVE_STEPS[0] < 0) continue;
        TILE_BYTES = (Map802D49F8 *)((u8 *)ROW + (s8)X);
        if (TILE_BYTES->NO_STOP[0] != 0) continue;
        if (AiMustKeepOffTile(X, Y)) continue;
        if (TILE->REACH[0] == 0) continue;
        if (TILE_BYTES->units[0] != 0 && TILE_BYTES->units[0] != UNIT->ID) continue;
        return 1;
      }
    }
  }
  return 0;
}
