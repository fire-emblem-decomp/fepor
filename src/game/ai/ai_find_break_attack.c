#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/item_functions.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/ai_danger.h"
#include "game/map/map_grids.h"
#include "game/unit/unit_record.h"
#include "game/proto/unit_stats.h"
#pragma force_active off
#pragma use_lmw_stmw on

void AiMeasureMoves(Unit802BB9C4 *arg0, s32 arg1, s32 arg2);
#ifdef __MWERKS__
void MapFillGrid(Map802D49F8 *, s32, s32);
#else
PORT_C_ENTRY void MapFillGrid(struct Map802D49F8 *MAP, u32 GRID, u16 VALUE);
#endif

void AiMarkStrikeTiles(s32 X, s32 Y, s32 A, s32 R, s32 M);

u8 AiMustKeepOffTile(s8 arg0, s8 arg1);
s32 AiScoreTerrain(Unit802BB9C4 *unit, s32 x, s32 y);
s32 AiScoreNeighbours(Unit802BB9C4 *arg0, s32 arg1, s32 arg2);

static inline s32 tile_score(Unit802BB9C4 *UNIT, s16 X, s16 Y) {
  s32 SCORE = 0;
  SCORE += AiScoreTerrain(UNIT, X, Y);
  SCORE += AiScoreNeighbours(UNIT, X, Y);
  SCORE -= lbl_802D49F8.MOVE_STEPS[(s8)X + ((s8)Y << 6)];
  SCORE -= (AiDangerAt(X, Y) >> 4) & 0xFFF;
  if (SCORE < 0) SCORE = 0;
  return SCORE;
}

static inline u8 min_range(ItemRec *ITEM) {
  return ITEM ? ITEM->COMBAT[ITEM_MIN_RANGE] : 0;
}

static inline u8 max_range(ItemRec *ITEM, Unit802BB9C4 *UNIT) {
  return ITEM ? ItemGetMaxRangeFor(ITEM, UNIT) : 0;
}

#pragma push
#pragma opt_propagation off
// finds a tile and a weapon to break something with this turn: the strongest weapon that reaches it. a tile scores 1 more
// when it is any good
s32 AiFindBreakAttack(Unit802BB9C4 *UNIT, s16 TARGET_X, s16 TARGET_Y, s16 *OUT_X, s16 *OUT_Y, s8 *OUT_SLOT) {
  s16 BEST_X;
  s32 UNIT_X;
  s16 BEST_Y;
  Map802D49F8 *MAP = &lbl_802D49F8;
  s8 BEST_SLOT;
  s32 SCORE;
  s32 BEST;
  s32 UNIT_Y;
  s32 Y0;
  s8 i;
  s8 MOVE;
  s32 X0;
  ItemSlot *SLOT;
  s32 X1;
  s32 Y;
  s32 X;
  s32 Y1;

  AiMeasureMoves(UNIT, MAP_GRID_MOVE, -1);
  BEST = 0x80000000;
  for (i = 0; i < 4; i++) {
    SLOT = UnitGetItem(UNIT, i);
    if (SLOT->ITEM == NULL) {
      break;
    }
    if (!UnitCanWield(UNIT, SLOT->ITEM)) {
      continue;
    }
    MapFillGrid(MAP, MAP_GRID_COST, -1);
    AiMarkStrikeTiles(TARGET_X, TARGET_Y, min_range(SLOT->ITEM), max_range(SLOT->ITEM, UNIT), MAP_GRID_COST);
    UNIT_X = UNIT->X;
    UNIT_Y = UNIT->Y;
    MOVE = UnitGetMove(UNIT);
    X0 = UNIT_X - MOVE;
    if (X0 < lbl_802D49F8.MIN_X) X0 = lbl_802D49F8.MIN_X;
    Y0 = UNIT_Y - MOVE;
    if (Y0 < lbl_802D49F8.MIN_Y) Y0 = lbl_802D49F8.MIN_Y;
    X1 = UNIT_X + MOVE;
    if (X1 > lbl_802D49F8.MAX_X - 1) X1 = lbl_802D49F8.MAX_X - 1;
    Y1 = UNIT_Y + MOVE;
    if (Y1 > lbl_802D49F8.MAX_Y - 1) Y1 = lbl_802D49F8.MAX_Y - 1;
    for (Y = Y0; Y <= Y1; Y++) {
      for (X = X0; X <= X1; X++) {
        if (lbl_802D49F8.MOVE_STEPS[(s8)X + ((s8)Y << 6)] >= 0 && lbl_802D49F8.NO_STOP[((s8)Y << 6) + (s8)X] == 0 &&
            AiMustKeepOffTile(X, Y) == 0 && MAP->REACH[(s8)X + ((s8)Y << 6)] != 0) {
          u8 ID = MAP->units[((s8)Y << 6) + (s8)X];
          if (ID == 0 || ID != UNIT->ID) {
            SCORE = (u8)ItemSlotGetMight(SLOT) + (tile_score(UNIT, X, Y) != 0);
            if (SCORE > BEST) {
              BEST = SCORE;
              BEST_X = X;
              BEST_SLOT = i;
              BEST_Y = Y;
            }
          }
        }
      }
    }
  }
  if (BEST != (s32)0x80000000) {
    *OUT_X = BEST_X;
    *OUT_Y = BEST_Y;
    *OUT_SLOT = BEST_SLOT;
  }
  return BEST != (s32)0x80000000;
}
#pragma pop
