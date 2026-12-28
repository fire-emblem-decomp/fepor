#include "m2c/m2c_prelude.h"
#include "game/ai/steal_target_predicate.h"
#include "game/proto/ai_functions.h"
#include "game/proto/item_functions.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/ai_danger.h"
#include "game/unit/unit_record.h"
#include "game/map/map_grids.h"
#include "game/ai/ai_state.h"
#include "game/proto/unit_stats.h"
#pragma use_lmw_stmw on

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

u8 AiMustKeepOffTile(s8 arg0, s8 arg1);

s32 AiScoreTerrain(Unit802BB9C4 *unit, s32 x, s32 y);
s32 AiScoreNeighbours(void *arg0, s32 x, s32 y);

void AiSetDecision(u8 arg0, s8 arg1, s8 arg2, void *arg3, s8 arg4, s8 arg5, s8 arg6, u8 arg7, u8 arg8);

static inline Unit802BB9C4 *unit_by_id(u8 ID) { return ID ? &lbl_802BB9C4[ID - 1] : NULL; }

// terrain and units around a tile less the danger on it
static inline s32 tile_score(Unit802BB9C4 *UNIT, s16 X, s16 Y) {
  s32 SCORE = AiScoreTerrain(UNIT, X, Y);
  SCORE += AiScoreNeighbours(UNIT, X, Y);
  SCORE -= (AiDangerAt(X, Y) >> 4) & 0xFFF;
  return SCORE;
}

static inline u8 max_range(void **SLOT, Unit802BB9C4 *UNIT) {
  return *SLOT ? ItemGetMaxRangeFor(*SLOT, UNIT) : 0;
}

// the hurt friends on the whole map
static inline s32 hurt_friends(Unit802BB9C4 *UNIT) {
  s32 COUNT;
  s32 Y;
  s32 X;
  u8 ID;
  Unit802BB9C4 *OTHER;
  COUNT = 0;
  for (Y = lbl_802D49F8.MIN_Y; Y <= lbl_802D49F8.MAX_Y - 1; Y++) {
    for (X = lbl_802D49F8.MIN_X; X <= lbl_802D49F8.MAX_X - 1; X++) {
      ID = lbl_802D49F8.units[(s8)X + ((s8)Y << 6)];
      if (ID != 0) {
        OTHER = unit_by_id(ID);
        if (ForceGetRelation(UNIT->GROUP, OTHER->GROUP) != RELATION_HOSTILE && (OTHER->FLAGS2 & UNIT_AI_HURT)) {
          COUNT++;
        }
      }
    }
  }
  return COUNT;
}

// an enemy's choice for a fortify staff, once three friends are hurt: the tile from which it heals the most of them, and
// the better tile of two that are equal
u8 AiRodReserve(Unit802BB9C4 *UNIT, s32 STAFF_SLOT, StealTargetPredicate FILTER) {
  Map802D49F8 *MAP;
  s32 MOST;
  s16 FROM_X;
  s16 FROM_Y;
  s32 X1;
  s32 Y;
  s32 X;
  void **STAFF;
  s32 UNIT_X;
  s32 UNIT_Y;
  s32 MOVE;
  s32 X0;
  s32 Y0;
  s32 Y1;
  s32 HEALED;
  u8 ID;

  MAP = &lbl_802D49F8;
  if (lbl_803353C0.flags & AI_IDLE) {
    return 0;
  }
  if (hurt_friends(UNIT) < 3) {
    return 0;
  }
  if ((lbl_803353C0.flags & AI_IN_PLACE) || (UNIT->FLAGS2 & UNIT_AI_IN_PLACE)) {
    MapFillGrid(MAP, MAP_GRID_MOVE, -1);
    MapUseOwnGrid(MAP, MAP_GRID_MOVE);
    MAP->TAIL.DIST[UNIT->X + (UNIT->Y << 6)] = 0;
  } else {
    AiMeasureMoves(UNIT, MAP_GRID_MOVE, -1);
  }
  MOST = -1;
  FROM_X = -1;
  STAFF = (void **)UnitGetItem(UNIT, STAFF_SLOT);
  UNIT_X = UNIT->X;
  UNIT_Y = UNIT->Y;
  MOVE = UnitGetMove(UNIT);
  X0 = UNIT_X - MOVE;
  if (X0 < lbl_802D49F8.MIN_X) {
    X0 = lbl_802D49F8.MIN_X;
  }
  Y0 = UNIT_Y - MOVE;
  if (Y0 < lbl_802D49F8.MIN_Y) {
    Y0 = lbl_802D49F8.MIN_Y;
  }
  X1 = UNIT_X + MOVE;
  if (X1 > lbl_802D49F8.MAX_X - 1) {
    X1 = lbl_802D49F8.MAX_X - 1;
  }
  Y1 = UNIT_Y + MOVE;
  if (Y1 > lbl_802D49F8.MAX_Y - 1) {
    Y1 = lbl_802D49F8.MAX_Y - 1;
  }
  for (Y = Y0; Y <= Y1; Y++) {
    for (X = X0; X <= X1; X++) {
      if (lbl_802D49F8.MOVE_STEPS[(s8)X + ((s8)Y << 6)] < 0) continue;
      if (lbl_802D49F8.NO_STOP[(s8)X + ((s8)Y << 6)] != 0) continue;
      if (AiMustKeepOffTile(X, Y)) continue;
      ID = MAP->units[(s8)X + ((s8)Y << 6)];
      if (ID != 0 && ID != UNIT->ID) continue;
      HEALED = AiCountHurtInRange(UNIT, X, Y, 1, max_range(STAFF, UNIT));
      if (HEALED != 0 && HEALED > MOST) {
        MOST = HEALED;
        FROM_X = X;
        FROM_Y = Y;
      } else if (HEALED == MOST) {
        s32 OLD_SCORE = tile_score(UNIT, FROM_X, FROM_Y);
        s32 NEW_SCORE = tile_score(UNIT, X, Y);
        if (OLD_SCORE < NEW_SCORE) {
          FROM_X = X;
          FROM_Y = Y;
        }
      }
    }
  }
  if (MOST != -1) {
    AiSetDecision(MIND_STAFF, FROM_X, FROM_Y, NULL, FROM_X, FROM_Y, STAFF_SLOT, 0, 0);
  }
  return MOST != -1;
}
