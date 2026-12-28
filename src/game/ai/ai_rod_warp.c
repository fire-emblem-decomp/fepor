#include "m2c/m2c_prelude.h"
#include "game/ai/steal_target_predicate.h"
#include "game/proto/ai_functions.h"
#include "game/proto/item_functions.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/ai_danger.h"
#include "game/unit/unit_record.h"
#include "game/map/map_neighbors.h"
#include "game/ai/ai_state.h"
#pragma use_lmw_stmw on

#include "game/ai/ai_directions.h"

#ifdef __MWERKS__
void MapFillGrid(Map802D49F8 *arg0, s32 arg1, s32 arg2);
#else
PORT_C_ENTRY void MapFillGrid(struct Map802D49F8 *MAP, u32 GRID, u16 VALUE);
#endif
#ifdef __MWERKS__
void MapUseOwnGrid(Map802D49F8 *arg0, s32 arg1);
#else
PORT_C_ENTRY void MapUseOwnGrid(struct Map802D49F8 *MAP, s32 GRID);
#endif
void AiMeasureMoves(Unit802BB9C4 *arg0, s32 arg1, s32 arg2);
void **UnitGetItem(Unit802BB9C4 *arg0, s32 arg1);
void AiMarkItemReach(Unit802BB9C4 *arg0, void *arg1, s32 arg2);

u8 UnitGetFightLevel(Unit802BB9C4 *);
s32 AiScoreTerrain(Unit802BB9C4 *unit, s32 x, s32 y);
s32 AiScoreNeighbours(void *arg0, s32 x, s32 y);

void AiSetDecision(u8 arg0, s8 arg1, s8 arg2, void *arg3, s8 arg4, s8 arg5, s8 arg6, u8 arg7, u8 arg8);

static inline Unit802BB9C4 *unit_by_id(u8 ID) { return ID ? &lbl_802BB9C4[ID - 1] : NULL; }

static inline s16 steps_to(Map802D49F8 *MAP, s32 CELL) { return map_neighbor_distance(MAP, CELL); }

// the best of the four tiles around a target that the unit can move to: terrain and units around it less the danger
static inline s32 best_tile_beside(Unit802BB9C4 *UNIT, s16 TARGET_X, s16 TARGET_Y, s16 *OUT_X, s16 *OUT_Y) {
  Map802D49F8 *MAP;
  s16 FROM_X;
  s16 FROM_Y;
  s16 X;
  s16 Y;
  s32 BEST;
  s32 SCORE;
  s32 i;
  u8 ID;

  MAP = &lbl_802D49F8;
  FROM_X = TARGET_X;
  FROM_Y = TARGET_Y;
  BEST = 0x80000000;
  SCORE = 0;
  for (i = 0; i < 4; i++) {
    X = FROM_X + lbl_8027CE70[i].dx;
    Y = FROM_Y + lbl_8027CE70[i].dy;
    if (steps_to(MAP, (s8)X + MAP_NEIGHBOR_ROW(Y)) >= 0 && MAP->NO_STOP[(s8)X + MAP_NEIGHBOR_ROW(Y)] == 0) {
      ID = MAP->units[(s8)X + MAP_NEIGHBOR_ROW(Y)];
      if (ID == 0 || ID == UNIT->ID) {
        SCORE += AiScoreTerrain(UNIT, X, Y);
        SCORE += AiScoreNeighbours(UNIT, X, Y);
        SCORE -= (AiDangerAt(X, Y) >> 4) & 0xFFF;
        if (BEST < SCORE) {
          *OUT_X = X;
          *OUT_Y = Y;
          BEST = SCORE;
        }
      }
    }
    SCORE = 0;
  }
  return BEST != 0x80000000;
}

static inline u8 max_range(Unit802BB9C4 *UNIT, s32 SLOT) {
  void *ITEM = *UnitGetItem(UNIT, SLOT);
  return ITEM ? ItemGetMaxRangeFor(ITEM, UNIT) : 0;
}

// an enemy's choice for a warp staff: the friend with the highest level that is not hurt, not on its way off the map and
// can still act. AiFindWarpTile finds the place to send it to
u8 AiRodWarp(Unit802BB9C4 *UNIT, s32 STAFF_SLOT, StealTargetPredicate FILTER) {
  Map802D49F8 *MAP;
  s16 FROM_X;
  s16 FROM_Y;
  Unit802BB9C4 *TARGET;
  u8 BEST;
  s16 TILE_X;
  s16 TILE_Y;
  s32 UNIT_X;
  s32 REACH;
  AiState803353C0 *STATE;
  s32 Y0;
  s32 X0;
  s32 X1;
  s32 Y1;
  s32 X;
  u8 ID;
  Unit802BB9C4 *CANDIDATE;
  s32 Y;
  s16 TARGET_Y;
  s32 UNIT_Y;

  MAP = &lbl_802D49F8;
  STATE = &lbl_803353C0;
  if ((STATE->flags & AI_IN_PLACE) || (UNIT->FLAGS2 & UNIT_AI_IN_PLACE)) {
    MapFillGrid(MAP, MAP_GRID_MOVE, -1);
    MapUseOwnGrid(MAP, MAP_GRID_MOVE);
    MAP->TAIL.DIST[UNIT->X + (UNIT->Y << 6)] = 0;
  } else {
    AiMeasureMoves(UNIT, MAP_GRID_MOVE, -1);
  }
  AiMarkItemReach(UNIT, UnitGetItem(UNIT, STAFF_SLOT), -1);
  UNIT_X = UNIT->X;
  UNIT_Y = UNIT->Y;
  BEST = 0;
  TARGET = NULL;
  REACH = UnitGetMove(UNIT) + max_range(UNIT, STAFF_SLOT);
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
    TARGET_Y = Y;
    for (X = X0; X <= X1; X++) {
      ID = MAP->units[(s8)X + ((s8)Y << 6)];
      if (ID == 0 || ID == UNIT->ID) continue;
      CANDIDATE = unit_by_id(ID);
      if (CANDIDATE->FLAGS & UNIT_ACTED) continue;
      if (!(STATE->flags & AI_IDLE) && FILTER && (u8)FILTER(CANDIDATE)) continue;
      if (CANDIDATE->FLAGS2 & (UNIT_AI_HURT | UNIT_AI_LEAVING)) continue;
      if (BEST > UnitGetFightLevel(CANDIDATE)) continue;
      if (best_tile_beside(UNIT, X, TARGET_Y, &TILE_X, &TILE_Y)) {
        BEST = UnitGetFightLevel(CANDIDATE);
        FROM_X = TILE_X;
        FROM_Y = TILE_Y;
        TARGET = CANDIDATE;
      }
    }
  }
  if (TARGET) {
    if (AiFindWarpTile(UNIT, TARGET, &TILE_X, &TILE_Y) == 1) {
      AiSetDecision(MIND_STAFF, FROM_X, FROM_Y, TARGET, TARGET->X, TARGET->Y, STAFF_SLOT, TILE_X, TILE_Y);
    } else {
      TARGET = NULL;
    }
  }
  return TARGET != NULL;
}
