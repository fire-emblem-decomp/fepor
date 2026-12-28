#include "m2c/m2c_prelude.h"
#include "game/ai/ai_threats.h"
#include "game/unit/unit_record.h"
#include "game/map/game_state.h"
#include "game/item/item_ids.h"
#include "game/item/item_record.h"
#include "game/map/map_grids.h"
#include "game/unit/unit_ids.h"
#include "game/proto/item_functions.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/unit_get_mpow.h"
#include "game/proto/unit_get_str.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/item.h"
#include "game/proto/map_route.h"
#include "game/proto/unit_stats.h"
#include "game/proto/arena.h"
#include "game/proto/ai_danger.h"
#pragma cplusplus on
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off

// how dangerous each tile of the map is, for the game's units

// the strings of the file and those before it, in the original's order. the function itself is stripped
static void tu_pool_lbl_8027C4F0(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "\202\310\202\265";
  P[5] = "\203v\203\214\203C\203\204\201[";
  P[6] = "\202b\202o";
}

extern "C" {
#ifdef PORT_GAME_SDK
void DCZeroRange(void *MEMORY, u32 BYTES);
#endif
void AiMarkItemReach(Unit802BB9C4 *UNIT, ItemSlot *SLOT, s32 REST);

// the original passes the tile as words
#ifdef __MWERKS__
#define SEARCH(MAP, X, Y, LIMIT, FLIES, WALKS) \
  (*(void (*)(void *, s32, s32, u16, s32, s32))&MapMeasureSteps)(MAP, X, Y, LIMIT, FLIES, WALKS)
#define SEARCH_BYTES(MAP, X, Y, LIMIT, FLIES, WALKS) \
  ((void (*)(Map802D49F8 *, s8, s8, s32, u8, u8))MapMeasureSteps)(MAP, X, Y, LIMIT, FLIES, WALKS)
#else
#define SEARCH MapMeasureSteps
#define SEARCH_BYTES MapMeasureSteps
#endif

#define MOST_DANGER 0xFF

#pragma force_active on
#pragma defer_codegen on
#pragma use_lmw_stmw on
// for the helpers of the two long functions
#pragma inline_max_size(2000)

static inline const u8 *larger(const u8 *A, const u8 *B) {
  return *A < *B ? B : A;
}

// the tiles a unit can walk to, into one of the grids
static inline void search_moves(Unit802BB9C4 *UNIT, s32 GRID) {
  Map802D49F8 *MAP = &lbl_802D49F8;
  s32 X;
  s32 Y;
  s32 FLIES_THROUGH;
  s32 WALKS_THROUGH;

  FLIES_THROUGH = UnitTstSkill(UNIT->SKILLS, SID_FLYTHRU) != 0;
  WALKS_THROUGH = UnitTstSkill(UNIT->SKILLS, SID_WALKTHRU) != 0;
  MapUseOwnGrid(&lbl_802D49F8, GRID);
  MapSetClassCosts(&lbl_802D49F8, UNIT->CLASS);
  MapSetBlockingArmies(&lbl_802D49F8, UNIT->GROUP);
  if (UNIT->FLAGS2 & UNIT_AI_KNOWS_HOLES) {
    MapSetTerrainCost(MAP, TERRAIN_BRIDGE_COVER, 48);
  }
  Y = (u8)UNIT->Y;
  X = (u8)UNIT->X;
  SEARCH(MAP, X, Y, (s32)UnitGetMove(UNIT), FLIES_THROUGH, WALKS_THROUGH);
}

static inline u8 terrain_at(s8 X, s8 Y) { return lbl_802D49F8.terrain[(Y << 6) + X]; }
static inline bool is_goal(u8 TERRAIN) {
  return TERRAIN == TERRAIN_SEIZE || TERRAIN == TERRAIN_ARRIVE || TERRAIN == TERRAIN_ESCAPE || TERRAIN == TERRAIN_VISIT;
}

// the third army doesn't stop on a tile the player needs for a goal
static inline bool is_kept_free(s8 X, s8 Y) {
  if (lbl_8033A708.PHASE != FACTION_THIRD) {
    return false;
  }
  return is_goal(terrain_at(X, Y));
}

static inline void add_danger(Map802D49F8 *MAP, uptr ROW, s32 X, s32 Y) {
  u8 DANGER = *(u8 *)(X + ROW);
  if (DANGER != 0) {
    u32 SUM = DANGER + MAP->danger[(s8)X + ((s8)Y * 64)];
    if (SUM > MOST_DANGER) SUM = MOST_DANGER;
    MAP->danger[(s8)X + ((s8)Y * 64)] = SUM;
    *(u8 *)(X + ROW) = 0;
  }
}

#define CAN_STOP_AT(X, Y) \
  (lbl_802D49F8.PATH_STEPS[(s8)X + ((s8)Y << 6)] >= 0 && lbl_802D49F8.NO_STOP[((s8)Y << 6) + (s8)X] == 0 && !is_kept_free(X, Y))

// the part of the map a unit can get to at all, which the loops look through
#define SET_BOUNDS(MIDDLE_X, MIDDLE_Y, DISTANCE) \
  LEFT = MIDDLE_X - DISTANCE; \
  if (LEFT < lbl_802D49F8.MIN_X) LEFT = lbl_802D49F8.MIN_X; \
  TOP = MIDDLE_Y - DISTANCE; \
  if (TOP < lbl_802D49F8.MIN_Y) TOP = lbl_802D49F8.MIN_Y; \
  RIGHT = MIDDLE_X + DISTANCE; \
  if (RIGHT > lbl_802D49F8.MAX_X - 1) RIGHT = lbl_802D49F8.MAX_X - 1; \
  BOTTOM = MIDDLE_Y + DISTANCE; \
  if (BOTTOM > lbl_802D49F8.MAX_Y - 1) BOTTOM = lbl_802D49F8.MAX_Y - 1;

// keeps the larger damage for each tile the enemy can hit
#define MARK_HITS(WEAPON, SLOT, DAMAGE, DAMAGE_OF_SLOT, X, Y) \
  if (SLOT >= 0) { \
    WEAPON = UnitGetItem(ENEMY, SLOT); \
    DAMAGE = DAMAGE_OF_SLOT; \
    AiMarkItemReach(ENEMY, WEAPON, 0); \
    SET_BOUNDS(UNIT_X, UNIT_Y, MOVE) \
    for (Y = TOP; Y <= BOTTOM; Y++) { \
      for (X = LEFT; X <= RIGHT; X++) { \
        if (CAN_STOP_AT(X, Y)) { \
          if (MAP->REACH[(s8)X + ((s8)Y << 6)] != 0 && MAP->danger[(s8)X + ((s8)Y << 6)] < MOST_DANGER) { \
            u8 *BEST; \
            u8 VALUE; \
            s32 INDEX = X + Y * lbl_802D49F8.W; \
            if (DAMAGE > MOST_DANGER) DAMAGE = MOST_DANGER; \
            VALUE = DAMAGE; \
            BEST = &HITS[INDEX]; \
            *BEST = *larger(BEST, &VALUE); \
            IS_HIT = 1; \
          } \
        } \
      } \
    } \
  }

// fills the danger grid for one unit from the list of AiListThreats, with the damage each enemy is expected to do to it, for up to
// MOST enemies. 1 when the list is through, else the next call goes on with it
#pragma push
#pragma opt_propagation off
bool AiFillUnitDanger(Unit802BB9C4 *UNIT, u8 MOST) {
  Unit802BB9C4 *ENEMY;
  s32 UNIT_X;
  s32 UNIT_Y;
  s32 BYTES;
  u8 *HITS;
  s32 MOVE;
  u8 IS_HIT;
  BattleEntry803355E0 *ENTRY;
  s32 LEFT;
  s32 TOP;
  s32 RIGHT;
  u16 DAMAGE;
  s32 BOTTOM;
  s32 Y;
  s32 X;
  Map802D49F8 *MAP = &lbl_802D49F8;
  ItemSlot *WEAPON;
  s32 RANGED_Y;
  s32 RANGED_X;
  s32 SUM_Y;
  s32 SUM_X;

  BYTES = ((s16)(MAP->W * MAP->H) + 0x1F) & ~0x1F;
  HITS = (u8 *)ArenaAlloc(BYTES, "", 0);
  DCZeroRange(HITS, BYTES);
  UNIT_X = UNIT->X;
  UNIT_Y = UNIT->Y;
  MOVE = UnitGetMove(UNIT);
  IS_HIT = 0;
  search_moves(UNIT, MAP_GRID_COST);
  ENTRY = AiThreatNext;
  while ((ENEMY = ENTRY->UNIT) != NULL && MOST != 0) {
    search_moves(ENEMY, MAP_GRID_MOVE);
    MARK_HITS(WEAPON, ENTRY->A, DAMAGE, ENTRY->VA, X, Y)
    MARK_HITS(WEAPON, ENTRY->B, DAMAGE, ENTRY->VB, RANGED_X, RANGED_Y)
    if (IS_HIT) {
      SET_BOUNDS(UNIT_X, UNIT_Y, MOVE)
      for (SUM_Y = TOP; SUM_Y <= BOTTOM; SUM_Y++) {
        for (SUM_X = LEFT; SUM_X <= RIGHT; SUM_X++) {
          if (CAN_STOP_AT(SUM_X, SUM_Y)) {
            s32 OFFSET = SUM_Y * lbl_802D49F8.W;
            uptr ROW = OFFSET + (uptr)HITS;
            add_danger(MAP, ROW, SUM_X, SUM_Y);
          }
        }
      }
      IS_HIT = 0;
    }
    ENTRY++;
    MOST--;
  }
  ArenaFree(HITS);
  AiThreatNext = ENTRY;
  return ENTRY->UNIT == 0;
}
#pragma pop

// the danger of a tile for the army the grid was last filled for
u32 AiDangerAt(s8 X, s8 Y) {
  return lbl_802D49F8.danger[X + Y * 64];
}

static inline u8 max_range(ItemSlot *SLOT, Unit802BB9C4 *UNIT) {
  return SLOT->ITEM ? ItemGetMaxRangeFor(SLOT->ITEM, UNIT) : 0;
}

static inline void write_range(ItemSlot *SLOT, Unit802BB9C4 *UNIT, u8 *RANGE) {
  *RANGE = SLOT->ITEM ? ItemGetMaxRangeFor(SLOT->ITEM, UNIT) : 0;
}

static inline void begin_row(Map802D49F8 *MAP, s32 Y, s32 *X, Map802D49F8 **ROW) {
  s32 OFFSET = (s8)Y * 64;
  *X = MAP->MIN_X;
  *ROW = (Map802D49F8 *)((u8 *)MAP + OFFSET);
}

static inline void walk_moves(Unit802BB9C4 *UNIT) {
  s32 FLIES_THROUGH;
  s8 X;
  s32 WALKS_THROUGH;
  s8 Y;
  Map802D49F8 *MAP;
  MAP = &lbl_802D49F8;
  FLIES_THROUGH = (u8)UnitTstSkill(UNIT->SKILLS, SID_FLYTHRU) != 0;
  WALKS_THROUGH = (u8)UnitTstSkill(UNIT->SKILLS, SID_WALKTHRU) != 0;
  MapUseOwnGrid(&lbl_802D49F8, MAP_GRID_MOVE);
  MapSetClassCosts(&lbl_802D49F8, UNIT->CLASS);
  MapSetBlockingArmies(&lbl_802D49F8, UNIT->GROUP);
  if (UNIT->FLAGS2 & UNIT_AI_KNOWS_HOLES) {
    MapSetTerrainCost(MAP, TERRAIN_BRIDGE_COVER, 48);
  }
  Y = UNIT->Y;
  X = UNIT->X;
  SEARCH_BYTES(MAP, X, Y, (u16)UnitGetMove(UNIT), FLIES_THROUGH, WALKS_THROUGH);
}

static inline s32 reach_of(Unit802BB9C4 *UNIT, const u8 *RANGE) {
  s32 MOVE = UnitGetMove(UNIT);
  return MOVE + *RANGE;
}

static inline void add_tile(Map802D49F8 *MAP, uptr ROW, s32 X, s32 GRID_ROW, u16 **TILE, u8 *POWER) {
  *POWER = *(u8 *)(X + ROW);
  if (*POWER != 0) {
    u32 SUM;
    *TILE = &MAP->danger[(s8)X + GRID_ROW];
    SUM = *POWER + **TILE;
    if (SUM > MOST_DANGER) SUM = MOST_DANGER;
    **TILE = (u8)SUM;
    *(u8 *)(X + ROW) = 0;
  }
}

static inline void add_powers(Map802D49F8 *MAP, u8 *POWERS, s32 Y, s32 FIRST_X) {
  s32 OFFSET;
  s32 X;
  uptr ROW;
  u16 *TILE;
  u8 POWER;
  s32 GRID_ROW;
  GRID_ROW = (s8)Y * 64;
  for (X = FIRST_X; X <= lbl_802D49F8.MAX_X - 1; X++) {
    OFFSET = Y * lbl_802D49F8.W;
    ROW = OFFSET + (uptr)POWERS;
    add_tile(MAP, ROW, X, GRID_ROW, &TILE, &POWER);
  }
}

static inline Unit802BB9C4 *unit_against(u8 ID, void *ARMY, u8 *IS_ENEMY) {
  Unit802BB9C4 *UNIT = ID != 0 ? &lbl_802BB9C4[ID - 1] : 0;
  *IS_ENEMY = (u8)ForceGetRelation(UNIT->GROUP, ARMY) == RELATION_HOSTILE;
  return UNIT;
}

// keeps the larger power for each tile the unit can hit with a weapon
#define MARK_POWER(WEAPON, POWER, RANGE, REACH_OF_WEAPON, UNIT_X, UNIT_Y, LEFT, TOP, RIGHT, BOTTOM, TILE_X, TILE_Y) \
  if (WEAPON != NULL) { \
    walk_moves(UNIT); \
    POWER = (u8)ItemSlotGetMight(WEAPON); \
    POWER += (*ItemGetFlags(WEAPON) & (ITEM_MAGIC | ITEM_MAGSW)) ? UnitGetMpow(UNIT) : UnitGetStr(UNIT); \
    if (POWER != 0) { \
      AiMarkItemReach(UNIT, WEAPON, 0); \
      UNIT_X = UNIT->X; \
      UNIT_Y = UNIT->Y; \
      write_range(WEAPON, UNIT, &RANGE); \
      REACH_OF_WEAPON = reach_of(UNIT, &RANGE); \
      LEFT = UNIT_X - REACH_OF_WEAPON; \
      if (LEFT < lbl_802D49F8.MIN_X) LEFT = lbl_802D49F8.MIN_X; \
      TOP = UNIT_Y - REACH_OF_WEAPON; \
      if (TOP < lbl_802D49F8.MIN_Y) TOP = lbl_802D49F8.MIN_Y; \
      RIGHT = UNIT_X + REACH_OF_WEAPON; \
      if (RIGHT > (lbl_802D49F8.MAX_X - 1)) RIGHT = (lbl_802D49F8.MAX_X - 1); \
      BOTTOM = UNIT_Y + REACH_OF_WEAPON; \
      if (BOTTOM > lbl_802D49F8.MAX_Y - 1) BOTTOM = lbl_802D49F8.MAX_Y - 1; \
      for (TILE_Y = TOP; TILE_Y <= BOTTOM; TILE_Y++) { \
        for (TILE_X = LEFT; TILE_X <= RIGHT; TILE_X++) { \
          if (MAP->REACH[(s8)TILE_X + (s8)TILE_Y * 64] != 0) { \
            u8 VALUE; \
            s32 INDEX = TILE_X + TILE_Y * lbl_802D49F8.W; \
            if (POWER > MOST_DANGER) POWER = MOST_DANGER; \
            VALUE = POWER; \
            POWERS[INDEX] = *larger(&POWERS[INDEX], &VALUE); \
            IS_MARKED = 1; \
          } \
        } \
      } \
    } \
  }

// fills the danger of every tile for one army: each of its enemies adds the power of its best attack that reaches the tile, up
// to 255 in total. enemies count their best weapon for one tile and their best one for a longer range
#pragma push
#pragma opt_dead_assignments off
void AiFillArmyDanger(void *ARMY) {
  s32 NEAR_TOP;
  Unit802BB9C4 *UNIT;
  s32 FAR_LEFT;
  s32 FAR_TOP;
  u8 *POWERS;
  u8 NEAR_RANGE;
  s32 i;
  Map802D49F8 *MAP;
  s32 NEAR_LEFT;
  s32 NEAR_RIGHT;
  u8 FAR_RANGE;
  s32 FAR_REACH;
  Map802D49F8 *ROW;
  s32 FAR_RIGHT;
  ItemSlot *FAR_WEAPON;
  s32 FAR_BOTTOM;
  s32 NEAR_REACH;
  s32 NEAR_UNIT_X;
  u8 IS_MARKED;
  s32 Y;
  ItemSlot *NEAR_WEAPON;
  s32 FAR_UNIT_X;
  s32 FAR_Y;
  u16 FAR_POWER;
  s32 FAR_X;
  s32 NEAR_BOTTOM;
  s32 NEAR_Y;
  s32 NEAR_X;
  u32 BYTES;
  s32 FAR_UNIT_Y;
  s32 NEAR_UNIT_Y;
  u8 ID;
  ItemSlot *SLOT;
  u16 NEAR_POWER;
  s32 X;
  s32 SUM_Y;

  MAP = &lbl_802D49F8;
  MapFillGrid(MAP, MAP_GRID_DANGER, 0);
  BYTES = ((s16)(lbl_802D49F8.W * lbl_802D49F8.H) + 0x1F) & ~0x1F;
  POWERS = (u8 *)ArenaAlloc(BYTES, "", 0);
  DCZeroRange(POWERS, BYTES);
  IS_MARKED = 0;
  for (Y = lbl_802D49F8.MIN_Y; Y <= lbl_802D49F8.MAX_Y - 1; Y++) {
    begin_row(&lbl_802D49F8, Y, &X, &ROW);
    for (; X <= lbl_802D49F8.MAX_X - 1; X++) {
      ID = ROW->units[(s8)X];
      if (ID == 0) continue;
      { u8 IS_ENEMY; UNIT = unit_against(ID, ARMY, &IS_ENEMY); if (!IS_ENEMY) continue; }
      if (UNIT->FLAGS & (UNIT_OFF_MAP | UNIT_CARRIED | UNIT_ACTED)) continue;
      // its best weapon for the next tile and for a longer way
      NEAR_WEAPON = 0;
      FAR_WEAPON = 0;
      for (i = 0; i < 4; i++) {
        SLOT = UnitGetItem(UNIT, i);
        if (SLOT->ITEM == 0) break;
        if ((u8)UnitCanWield(UNIT, SLOT->ITEM)) {
          if (max_range(SLOT, UNIT) > 1) {
            if (FAR_WEAPON == NULL || max_range(SLOT, UNIT) > max_range(FAR_WEAPON, UNIT) ||
                (max_range(SLOT, UNIT) == max_range(FAR_WEAPON, UNIT) && (u8)ItemSlotGetMight(SLOT) > (u8)ItemSlotGetMight(FAR_WEAPON))) {
              FAR_WEAPON = SLOT;
            }
          } else if (NEAR_WEAPON == NULL || (u8)ItemSlotGetMight(SLOT) > (u8)ItemSlotGetMight(NEAR_WEAPON)) {
            NEAR_WEAPON = SLOT;
          }
        }
      }
      if (NEAR_WEAPON == NULL && FAR_WEAPON == NULL) continue;
      MARK_POWER(NEAR_WEAPON, NEAR_POWER, NEAR_RANGE, NEAR_REACH, NEAR_UNIT_X, NEAR_UNIT_Y,
        NEAR_LEFT, NEAR_TOP, NEAR_RIGHT, NEAR_BOTTOM, NEAR_X, NEAR_Y)
      MARK_POWER(FAR_WEAPON, FAR_POWER, FAR_RANGE, FAR_REACH, FAR_UNIT_X, FAR_UNIT_Y,
        FAR_LEFT, FAR_TOP, FAR_RIGHT, FAR_BOTTOM, FAR_X, FAR_Y)
      if (IS_MARKED) {
        for (SUM_Y = lbl_802D49F8.MIN_Y; SUM_Y <= lbl_802D49F8.MAX_Y - 1; SUM_Y++) {
          add_powers(MAP, POWERS, SUM_Y, lbl_802D49F8.MIN_X);
        }
        IS_MARKED = 0;
      }
    }
  }
  ArenaFree(POWERS);
}
#pragma pop
}
