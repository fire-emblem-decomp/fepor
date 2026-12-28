#include "m2c/m2c_prelude.h"
#include "game/proto/ai_staff_functions.h"
PORT_C_BEGIN
#include "game/proto/ai_heal_staves.h"
#include "game/proto/item_functions.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/unit_get_max_hp.h"
#include "game/proto/ai_danger.h"
#include "game/unit/unit_record.h"
#include "game/proto/unit_stats.h"
#pragma force_active off

/* tu file AiRodReblow */
#pragma push
#include "game/map/map_grids.h"
#include "game/ai/ai_state.h"
#pragma use_lmw_stmw on

#ifdef __MWERKS__
void MapFillGrid(Map802D49F8 *ARG0, s32 ARG1, s32 ARG2);
#else
PORT_C_ENTRY void MapFillGrid(struct Map802D49F8 *MAP, u32 GRID, u16 VALUE);
#endif
#ifdef __MWERKS__
void MapUseOwnGrid(Map802D49F8 *ARG0, s32 ARG1);
#else
PORT_C_ENTRY void MapUseOwnGrid(struct Map802D49F8 *MAP, s32 GRID);
#endif
void AiMeasureMoves(Unit802BB9C4 *ARG0, s32 ARG1, s32 ARG2);

void AiMarkStrikeTiles(s32 X, s32 Y, s32 A, s32 R, s32 M);
u8 AiMustKeepOffTile(s8 X, s8 Y);
s32 AiScoreTerrain(Unit802BB9C4 *unit, s32 x, s32 y);
s32 AiScoreNeighbours(void *ARG0, s32 X, s32 Y);

void AiSetDecision(u8 arg0, s8 arg1, s8 arg2, void *arg3, s8 arg4, s8 arg5, s8 arg6, u8 arg7, u8 arg8);

static inline s16 steps_to(s32 X, s32 Y) {
  return lbl_802D49F8.MOVE_STEPS[(s8)X + (s8)Y * 64];
}

static inline s8 is_blocked(s32 X, s32 Y) {
  return lbl_802D49F8.NO_STOP[(s8)X + (s8)Y * 64];
}

static inline u8 unit_at(Map802D49F8 *MAP, s32 X, s32 Y) {
  return MAP->units[(s8)X + (s8)Y * 64];
}

static inline u16 reach_at(Map802D49F8 *MAP, s32 X, s32 Y) {
  return MAP->REACH[(s8)X + (s8)Y * 64];
}

static inline void stay_put(Map802D49F8 *MAP, Unit802BB9C4 *UNIT) {
  MapFillGrid(MAP, MAP_GRID_MOVE, -1);
  MapUseOwnGrid(MAP, MAP_GRID_MOVE);
  MAP->TAIL.DIST[UNIT->X + (UNIT->Y * 64)] = 0;
}

static inline Unit802BB9C4 *unit_by_id(u8 ID) { return ID ? &lbl_802BB9C4[ID - 1] : NULL; }

static inline u8 max_range(ItemSlot *SLOT, Unit802BB9C4 *UNIT) {
  return SLOT->ITEM ? ItemGetMaxRangeFor(SLOT->ITEM, UNIT) : 0;
}

static inline u8 min_range(ItemSlot *SLOT) {
  return SLOT->ITEM ? SLOT->ITEM->COMBAT[ITEM_MIN_RANGE] : 0;
}

// marks the tiles from which the staff reaches the target
static inline Map802D49F8 *mark_reach(Unit802BB9C4 *UNIT, Unit802BB9C4 *TARGET, ItemSlot *STAFF) {
  Map802D49F8 *MAP = &lbl_802D49F8;
  AiMarkStrikeTiles(TARGET->X, TARGET->Y, min_range(STAFF), max_range(STAFF, UNIT), MAP_GRID_COST);
  return MAP;
}

// the best of the marked tiles the unit can move to
static inline s32 best_tile(Unit802BB9C4 *UNIT, Map802D49F8 *MAP, s16 *OUT_X, s16 *OUT_Y) {
  s32 BEST;
  s32 Y;
  s32 X;
  s32 SCORE;
  u8 ID;
  BEST = 0x80000000;
  for (Y = lbl_802D49F8.MIN_Y; Y <= lbl_802D49F8.MAX_Y - 1; Y++) {
    for (X = lbl_802D49F8.MIN_X; X <= lbl_802D49F8.MAX_X - 1; X++) {
      if (steps_to(X, Y) >= 0 && is_blocked(X, Y) == 0 && !AiMustKeepOffTile(X, Y) && reach_at(MAP, X, Y) != 0) {
        ID = unit_at(MAP, X, Y);
        if (ID == 0 || ID == UNIT->ID) {
          SCORE = AiScoreTerrain(UNIT, X, Y);
          SCORE += AiScoreNeighbours(UNIT, X, Y);
          SCORE -= (AiDangerAt(X, Y) >> 4) & 0xFFF;
          if (BEST < SCORE) {
            BEST = SCORE;
            *OUT_X = X;
            *OUT_Y = Y;
          }
        }
      }
    }
  }
  return BEST;
}

static inline u8 hp_percent(Unit802BB9C4 *UNIT, s8 MAX_HP) { return (100.0f) * UNIT->HP / MAX_HP; }

#pragma opt_dead_assignments off
#pragma force_active on
// an enemy's choice for a physic: the hurt friend in reach with the smallest share of its hp left
u8 AiRodReblow(Unit802BB9C4 *UNIT, s32 STAFF_SLOT, StealTargetPredicate FILTER) {
  Map802D49F8 *MAP;
  ItemSlot *STAFF;
  u8 BEST;
  s16 FROM_X;
  s16 FROM_Y;
  Unit802BB9C4 *TARGET;
  s32 UNIT_X;
  s32 UNIT_Y;
  s32 REACH;
  s32 X0;
  s32 Y0;
  s32 X1;
  s32 Y1;
  s32 X;
  s32 Y;
  u8 ID;
  Unit802BB9C4 *CANDIDATE;
  s16 TILE_X;
  s16 TILE_Y;
  u8 PERCENT;

  MAP = &lbl_802D49F8;
  if ((lbl_803353C0.flags & AI_IN_PLACE) || (UNIT->FLAGS2 & UNIT_AI_IN_PLACE)) {
    stay_put(MAP, UNIT);
  } else {
    AiMeasureMoves(UNIT, MAP_GRID_MOVE, -1);
  }
  BEST = 100;
  TARGET = NULL;
  STAFF = UnitGetItem(UNIT, STAFF_SLOT);
  UNIT_X = UNIT->X;
  UNIT_Y = UNIT->Y;
  REACH = UnitGetMove(UNIT) + max_range(STAFF, UNIT);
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
      ID = unit_at(&lbl_802D49F8, X, Y);
      if (ID == 0) continue;
      CANDIDATE = unit_by_id(ID);
      if (CANDIDATE == UNIT) continue;
      if (!(lbl_803353C0.flags & AI_IDLE) && FILTER && (u8)FILTER(CANDIDATE)) continue;
      if (!(CANDIDATE->FLAGS2 & UNIT_AI_HURT)) continue;
      if (best_tile(UNIT, mark_reach(UNIT, CANDIDATE, STAFF), &TILE_X, &TILE_Y) == 0x80000000) continue;
      PERCENT = hp_percent(CANDIDATE, UnitGetMaxHP(CANDIDATE));
      if (PERCENT > BEST) continue;
      BEST = PERCENT;
      FROM_X = TILE_X;
      FROM_Y = TILE_Y;
      TARGET = CANDIDATE;
    }
  }
  if (TARGET) {
    AiSetDecision(MIND_STAFF, FROM_X, FROM_Y, TARGET, TARGET->X, TARGET->Y, STAFF_SLOT, 0, 0);
  }
  return TARGET != NULL;
}
#pragma pop

/* tu file AiRodRecover */
#pragma push
#pragma force_active on
// recover
PORT_C_ENTRY u8 AiRodRecover(Unit802BB9C4 *UNIT, s32 INDEX, StealTargetPredicate FILTER) {
  return AiRodLive(UNIT, INDEX, FILTER);
}
#pragma pop

/* tu file AiRodRelive */
#pragma push
#pragma force_active on
// mend
PORT_C_ENTRY u8 AiRodRelive(Unit802BB9C4 *UNIT, s32 INDEX, StealTargetPredicate FILTER) {
  return AiRodLive(UNIT, INDEX, FILTER);
}
#pragma pop

/* tu file AiRodLive */
#pragma push
#pragma use_lmw_stmw on
PORT_C_END
#pragma cplusplus on

#include "game/ai/ai_directions.h"
typedef struct { s16 Y; s16 X; } Cell;

typedef struct { void *ITEM; u8 PAD[4]; } Slot;

extern "C" {
void AiMarkItemReach(Unit802BB9C4 *ARG0, Slot *ARG1, s32 ARG2);
}

// goes through the four directions of lbl_8027CE70
struct DirectionIt {
  Direction8027CE70 *DIRECTION;
  DirectionIt(Direction8027CE70 *FIRST) : DIRECTION(FIRST) {}
  void next() { ++DIRECTION; }
  s16 getX() const { return DIRECTION->dx; }
  s16 getY() const { return DIRECTION->dy; }
};

static inline Unit802BB9C4 *unit_by_id__3(u8 ID) { return ID ? &lbl_802BB9C4[ID - 1] : 0; }

static inline s16 steps_to__3(Map802D49F8 *MAP, s32 CELL) { return MAP->TAIL.DIST[CELL]; }

// the best of the four tiles around a target that the unit can move to: terrain and units around it less the danger
static inline s32 best_tile_beside(Unit802BB9C4 *UNIT, s16 TARGET_X, s16 TARGET_Y, Cell *CELL) {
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
  DirectionIt DIR(lbl_8027CE70);
  for (i = 0; i < 4; i++, DIR.next()) {
    X = FROM_X + DIR.getX();
    Y = FROM_Y + DIR.getY();
    if (steps_to__3(MAP, (s8)X + ((s8)Y * 64)) >= 0 && MAP->NO_STOP[(s8)X + ((s8)Y * 64)] == 0) {
      ID = MAP->units[(s8)X + ((s8)Y * 64)];
      if (ID == 0 || ID == UNIT->ID) {
        SCORE += AiScoreTerrain(UNIT, X, Y);
        SCORE += AiScoreNeighbours(UNIT, X, Y);
        SCORE -= (AiDangerAt(X, Y) >> 4) & 0xFFF;
        if (BEST < SCORE) {
          CELL->X = X;
          CELL->Y = Y;
          BEST = SCORE;
        }
      }
    }
    SCORE = 0;
  }
  return BEST != 0x80000000;
}

static inline u8 max_range__3(Unit802BB9C4 *UNIT, s32 SLOT) {
  void *ITEM = ((Slot *)UnitGetItem(UNIT, SLOT))->ITEM;
  return ITEM ? ItemGetMaxRangeFor(ITEM, UNIT) : 0;
}

static inline u8 percent_of(s8 HP, s8 MAX_HP, s32 *FULL) {
  *FULL = 100.0f * HP / MAX_HP;
  return (u8)*FULL;
}

#pragma force_active on
// an enemy's choice for a heal staff: the hurt friend with the smallest share of its hp left that it can get beside
extern "C" u8 AiRodLive(Unit802BB9C4 *UNIT, s32 STAFF_SLOT, StealTargetPredicate FILTER) {
  Map802D49F8 *MAP;
  s16 FROM_X;
  s16 FROM_Y;
  s32 UNIT_X;
  s32 UNIT_Y;
  u32 BEST;
  u8 PERCENT;
  Cell TILE;
  Unit802BB9C4 *TARGET;
  s32 REACH;
  AiState803353C0 *STATE;
  s32 Y0;
  s32 X0;
  s32 X1;
  s32 Y1;
  s32 X;
  s32 RAW_PERCENT;
  u8 ID;
  Unit802BB9C4 *CANDIDATE;
  s32 Y;
  s16 TARGET_Y;

  STATE = &lbl_803353C0;
  MAP = &lbl_802D49F8;
  if ((STATE->flags & AI_IN_PLACE) || (UNIT->FLAGS2 & UNIT_AI_IN_PLACE)) {
    MapFillGrid(MAP, MAP_GRID_MOVE, -1);
    MapUseOwnGrid(MAP, MAP_GRID_MOVE);
    MAP->TAIL.DIST[UNIT->X + (UNIT->Y * 64)] = 0;
  } else {
    AiMeasureMoves(UNIT, MAP_GRID_MOVE, -1);
  }
  AiMarkItemReach(UNIT, (Slot *)UnitGetItem(UNIT, STAFF_SLOT), -1);
  UNIT_X = UNIT->X;
  UNIT_Y = UNIT->Y;
  BEST = 100;
  TARGET = 0;
  REACH = UnitGetMove(UNIT) + max_range__3(UNIT, STAFF_SLOT);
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
      ID = MAP->units[(s8)X + ((s8)Y * 64)];
      if (ID == 0 || ID == UNIT->ID) continue;
      CANDIDATE = unit_by_id__3(ID);
      if (!(STATE->flags & AI_IDLE) && FILTER && (u8)FILTER(CANDIDATE)) continue;
      if (!(CANDIDATE->FLAGS2 & UNIT_AI_HURT)) continue;
      PERCENT = percent_of(CANDIDATE->HP, UnitGetMaxHP(CANDIDATE), &RAW_PERCENT);
      if (PERCENT > (u8)BEST) continue;
      if (best_tile_beside(UNIT, X, TARGET_Y, &TILE)) {
        BEST = RAW_PERCENT;
        FROM_X = TILE.X;
        FROM_Y = TILE.Y;
        TARGET = CANDIDATE;
      }
    }
  }
  if (TARGET) {
    AiSetDecision(MIND_STAFF, FROM_X, FROM_Y, TARGET, TARGET->X, TARGET->Y, STAFF_SLOT, 0, 0);
  }
  return TARGET != 0;
}
#pragma pop
