#include "m2c/m2c_prelude.h"
#include "game/ai/steal_target_predicate.h"
#include "game/proto/item_functions.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/unit_get_mpow.h"
#include "game/proto/ai_danger.h"
#include "game/unit/unit_record.h"
#include "game/map/map_grids.h"
#include "game/ai/ai_state.h"
#include "game/battle/battle_record.h"
#include "game/proto/unit_functions.h"
#include "game/item/item_record.h"
#pragma use_lmw_stmw on

#include "game/battle/battle_target.h"

#ifdef __MWERKS__
void MapFillGrid(Map802D49F8 *MAP, s32 GRID, s32 VALUE);
#else
PORT_C_ENTRY void MapFillGrid(struct Map802D49F8 *MAP, u32 GRID, u16 VALUE);
#endif
#ifdef __MWERKS__
void MapUseOwnGrid(Map802D49F8 *MAP, s32 GRID);
#else
PORT_C_ENTRY void MapUseOwnGrid(struct Map802D49F8 *MAP, s32 GRID);
#endif
void AiMeasureMoves(Unit802BB9C4 *UNIT, s32 GRID, s32 LIMIT);
ItemRec **UnitGetItem(Unit802BB9C4 *UNIT, s32 SLOT);
void AiMarkItemReach(Unit802BB9C4 *UNIT, ItemRec **SLOT, s32 VALUE);

// the item flags are one u64, its high word comes first in native memory and second in host memory
#ifdef __MWERKS__
typedef struct { s32 HI; s32 LO; } MaskPair;
#else
typedef struct { s32 LO; s32 HI; } MaskPair;
#endif
MaskPair *ItemGetFlags(ItemRec **SLOT);
void AiMarkStrikeTiles(s32 X, s32 Y, s32 MIN_RANGE, s32 MAX_RANGE, s32 GRID);
u8 AiMustKeepOffTile(s8 X, s8 Y);
s32 AiScoreTerrain(Unit802BB9C4 *UNIT, s32 X, s32 Y);
s32 AiScoreNeighbours(void *UNIT, s32 X, s32 Y);

u8 UnitGetEquipWepI(Unit802BB9C4 *UNIT);
void BattleSetUpSides(Battle8033AEAC *BATTLE, Tgt801A9EB0 *ATTACKER, Tgt801A9EB0 *DEFENDER);
void BattleUseStaff(Battle8033AEAC *BATTLE, s8 SLOT);

void AiSetDecision(u8 MIND, s8 X, s8 Y, void *TARGET, s8 TARGET_X, s8 TARGET_Y, s8 SLOT, u8 VALUE, u8 VALUE2);

// what the search for a tile gives when there is none
#define NO_TILE 0x80000000
// a staff that hits less often isn't worth it
#define LEAST_HIT_RATE 5

static inline Unit802BB9C4 *unit_by_id(u8 ID) { return ID ? &lbl_802BB9C4[ID - 1] : NULL; }

static inline s16 cost_at(Map802D49F8 *MAP, s32 TILE) { return MAP->MOVE_STEPS[TILE]; }

static inline u16 reach_at(Map802D49F8 *MAP, s32 TILE) { return MAP->REACH[TILE]; }

static inline u8 min_range(ItemRec **SLOT) { return *SLOT ? (*SLOT)->COMBAT[ITEM_MIN_RANGE] : 0; }

static inline u8 max_range(ItemRec **SLOT, Unit802BB9C4 *UNIT) {
  return *SLOT ? ItemGetMaxRangeFor(*SLOT, UNIT) : 0;
}

static inline u64 item_flags(ItemRec **P) {
  MaskPair *F = ItemGetFlags(P);
  return ((u64)(u32)F->HI << 32) | (u32)F->LO;
}

// whether a unit carries a tome or a staff it can use
static inline u8 can_cast(Unit802BB9C4 *TARGET) {
  s32 i;
  ItemRec **SLOT;

  for (i = 0; i < 4; i++) {
    SLOT = UnitGetItem(TARGET, i);
    if (*SLOT == NULL) {
      break;
    }
    if ((item_flags(SLOT) & (ITEM_MAGIC | ITEM_STAFF)) && UnitCanWieldOrCast(TARGET, *SLOT)) {
      return 1;
    }
  }
  return 0;
}

static inline Map802D49F8 *search_map(void) { return &lbl_802D49F8; }

// the best tile to cast from: the terrain and the units around it less its danger
static inline s32 best_tile(Unit802BB9C4 *UNIT, Map802D49F8 *MAP, s16 *OUT_X, s16 *OUT_Y) {
  s32 BEST;
  s32 Y;
  s32 X;
  s32 SCORE;
  u8 ID;
  BEST = NO_TILE;
  for (Y = lbl_802D49F8.MIN_Y; Y <= lbl_802D49F8.MAX_Y - 1; Y++) {
    for (X = lbl_802D49F8.MIN_X; X <= lbl_802D49F8.MAX_X - 1; X++) {
      if (cost_at(search_map(), (s8)X + ((s8)Y * 64)) >= 0 && search_map()->NO_STOP[(s8)X + ((s8)Y * 64)] == 0 && !AiMustKeepOffTile(X, Y) && reach_at(MAP, (s8)X + ((s8)Y * 64)) != 0) {
        ID = MAP->units[(s8)X + ((s8)Y * 64)];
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

// an enemy's choice for a silence staff: among the mages it can reach that can still cast, the one with the highest hit rate
// and magic together, if it hits at least 5 percent of the time
u8 AiRodSilence(Unit802BB9C4 *UNIT, s32 STAFF_SLOT, StealTargetPredicate FILTER) {
  Map802D49F8 *MAP;
  ItemRec **STAFF;
  u8 BEST;
  s16 FROM_X;
  s16 FROM_Y;
  s32 UX;
  s32 UY;
  s32 REACH;
  AiState803353C0 *STATE;
  s32 Y0;
  Unit802BB9C4 *TARGET;
  s32 X0;
  s32 X1;
  s32 X;
  s32 Y1;
  u8 ID;
  Unit802BB9C4 *CANDIDATE;
  s32 Y;
  s16 TILE_X;
  s16 TILE_Y;
  s32 RATE;
  Tgt801A9EB0 ATTACKER;
  Tgt801A9EB0 DEFENDER;
  Map802D49F8 *REACH_MAP;

  STATE = &lbl_803353C0;
  MAP = &lbl_802D49F8;
  if ((STATE->flags & AI_IN_PLACE) || (UNIT->FLAGS2 & UNIT_AI_IN_PLACE)) {
    MapFillGrid(MAP, MAP_GRID_MOVE, -1);
    MapUseOwnGrid(MAP, MAP_GRID_MOVE);
    MAP->TAIL.DIST[UNIT->X + (UNIT->Y * 64)] = 0;
  } else {
    AiMeasureMoves(UNIT, MAP_GRID_MOVE, -1);
  }
  STAFF = UnitGetItem(UNIT, STAFF_SLOT);
  AiMarkItemReach(UNIT, STAFF, -1);
  BEST = 0;
  TARGET = NULL;
  // every unit in the square it could reach at most
  UX = UNIT->X;
  UY = UNIT->Y;
  REACH = UnitGetMove(UNIT) + max_range(STAFF, UNIT);
  X0 = UX - REACH;
  if (X0 < lbl_802D49F8.MIN_X) {
    X0 = lbl_802D49F8.MIN_X;
  }
  Y0 = UY - REACH;
  if (Y0 < lbl_802D49F8.MIN_Y) {
    Y0 = lbl_802D49F8.MIN_Y;
  }
  X1 = UX + REACH;
  if (X1 > lbl_802D49F8.MAX_X - 1) {
    X1 = lbl_802D49F8.MAX_X - 1;
  }
  Y1 = UY + REACH;
  if (Y1 > lbl_802D49F8.MAX_Y - 1) {
    Y1 = lbl_802D49F8.MAX_Y - 1;
  }
  for (Y = Y0; Y <= Y1; Y++) {
    for (X = X0; X <= X1; X++) {
      ID = MAP->units[(s8)X + ((s8)Y * 64)];
      if (ID == 0 || ID == UNIT->ID) continue;
      CANDIDATE = unit_by_id(ID);
      if (!(STATE->flags & AI_IDLE) && FILTER && !(u8)FILTER(CANDIDATE)) continue;
      if (CANDIDATE->ST.SILENCE) continue;
      if (!(CANDIDATE->CLASS->KINDS & CLASS_IS_MAGE)) continue;
      if (!can_cast(CANDIDATE)) continue;
      REACH_MAP = &lbl_802D49F8;
      AiMarkStrikeTiles(CANDIDATE->X, CANDIDATE->Y, min_range(STAFF), max_range(STAFF, UNIT), MAP_GRID_COST);
      if (best_tile(UNIT, REACH_MAP, &TILE_X, &TILE_Y) == NO_TILE) continue;
      DEFENDER = lbl_8027CE90;
      DEFENDER.UNIT = CANDIDATE;
      DEFENDER.X = CANDIDATE->X;
      DEFENDER.Y = CANDIDATE->Y;
      DEFENDER.WEAPON_SLOT = UnitGetEquipWepI(CANDIDATE);
      ATTACKER = lbl_8027CE80;
      ATTACKER.UNIT = UNIT;
      ATTACKER.X = TILE_X;
      ATTACKER.Y = TILE_Y;
      BattleSetUpSides(&lbl_8033AEAC, &ATTACKER, &DEFENDER);
      BattleUseStaff(&lbl_8033AEAC, STAFF_SLOT);
      RATE = (s8)UnitGetStaffHitRate(UNIT, CANDIDATE);
      if (RATE < LEAST_HIT_RATE) continue;
      if (BEST > RATE + (s8)UnitGetMpow(CANDIDATE)) continue;
      BEST = RATE + (s32)UnitGetMpow(CANDIDATE);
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
