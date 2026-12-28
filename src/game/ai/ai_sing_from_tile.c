// find_rule writes the rule index through INDEX like the native counter, steps_to() takes the map global, locals declared as the allocator needs (BEST, INDEX first)
#include "m2c/m2c_prelude.h"
#include "game/proto/unit_stats.h"
#include "game/proto/ai_functions_apart.h"
#include "game/proto/ai_functions.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/unit_functions.h"
#include "game/unit/unit_record.h"
#include "game/map/map_grids.h"
#include "game/ai/ai_state.h"
#pragma force_active off
#pragma use_lmw_stmw on
typedef struct Unit802BB9C4 Unit802BB9C4;
#include "game/ai/ai_chant_rules.h"
extern s32 lbl_803784F0[2];

#ifdef __MWERKS__
void MapUseOwnGrid(Map802D49F8 *arg0, s32 arg1);
#else
PORT_C_ENTRY void MapUseOwnGrid(struct Map802D49F8 *MAP, s32 GRID);
#endif
#ifdef __MWERKS__
void MapFillGrid(Map802D49F8 *arg0, s32 arg1, s32 arg2);
#else
PORT_C_ENTRY void MapFillGrid(struct Map802D49F8 *MAP, u32 GRID, u16 VALUE);
#endif
void MapAddToDistancesAround(Map802D49F8 *MAP, s8 X, s8 Y, s8 R, s16 V);
#if defined(__MWERKS__) || !defined(__cplusplus)
u8 AiMustKeepOffTile(s8 x, s8 y);
#endif

static inline s16 steps_to(Map802D49F8 *MAP, s8 X, s8 Y) {
  return MAP->TAIL.DIST[X + (Y << 6)];
}

static inline Unit802BB9C4 *unit_by_id(u8 ID) {
  if (ID) return &lbl_802BB9C4[ID - 1];
  return NULL;
}

// the first chant rule that holds for a friend, INDEX is its place in the list
static inline AiRule8027CE28 *find_rule(Unit802BB9C4 *UNIT, Unit802BB9C4 *FRIEND, s8 *INDEX) {
  AiRule8027CE28 *RULE;
  *INDEX = 0;
  for (RULE = lbl_8027CE28; RULE->fn != NULL; RULE++, (*INDEX)++) {
    if (UnitTstSkill(UNIT->SKILLS, RULE->flag) && RULE->fn(UNIT, FRIEND)) break;
  }
  return RULE;
}

// lets a singer that has moved to a tile sing for a friend beside it, the one with the highest level among those the first
// rule fits. the distances here all stay at -1, so it never finds one
u8 AiSingFromTile(Unit802BB9C4 *UNIT, s16 X, s16 Y) {
  s8 BEST;
  s8 INDEX;
  s8 BEST_CHANT;
  Unit802BB9C4 *FRIEND;
  Unit802BB9C4 *BEST_FRIEND;
  s32 X0;
  Map802D49F8 *MAP;
  s32 X1;
  s32 Y1;
  s32 NEAR_Y;
  s32 NEAR_X;
  u8 SINGS;
  s8 CHANT;
  s32 Y0;
  s32 SKILL;
  s32 *SKILL_LIST;

  MAP = &lbl_802D49F8;
  SINGS = 0;
  for (SKILL_LIST = lbl_803784F0; (SKILL = *SKILL_LIST) != -1; SKILL_LIST++) {
    if (UnitTstSkill(UNIT->SKILLS, SKILL)) {
      SINGS = 1;
      break;
    }
  }
  if (!SINGS) {
    return 0;
  }
  MapUseOwnGrid(MAP, MAP_GRID_MOVE);
  MapFillGrid(MAP, MAP_GRID_CURRENT, -1);
  MapAddToDistancesAround(MAP, X, Y, 1, 0);
  BEST = 0x7F;
  X0 = X - 1;
  if (X0 < lbl_802D49F8.MIN_X) X0 = lbl_802D49F8.MIN_X;
  Y0 = Y - 1;
  if (Y0 < lbl_802D49F8.MIN_Y) Y0 = lbl_802D49F8.MIN_Y;
  X1 = X + 1;
  if (X1 > lbl_802D49F8.MAX_X - 1) X1 = lbl_802D49F8.MAX_X - 1;
  Y1 = Y + 1;
  if (Y1 > lbl_802D49F8.MAX_Y - 1) Y1 = lbl_802D49F8.MAX_Y - 1;
  for (NEAR_Y = Y0; NEAR_Y <= Y1; NEAR_Y++) {
    for (NEAR_X = X0; NEAR_X <= X1; NEAR_X++) {
      if (steps_to(&lbl_802D49F8, NEAR_X, NEAR_Y) < 0) continue;
      if (lbl_802D49F8.NO_STOP[((s8)NEAR_Y << 6) + (s8)NEAR_X]) continue;
      if (AiMustKeepOffTile(NEAR_X, NEAR_Y)) continue;
      if (lbl_802D49F8.units[((s8)NEAR_Y << 6) + (s8)NEAR_X] == 0) continue;
      FRIEND = unit_by_id(lbl_802D49F8.units[((s8)NEAR_Y << 6) + (s8)NEAR_X]);
      if (ForceGetRelation(UNIT->GROUP, FRIEND->GROUP)) continue;
      CHANT = find_rule(UNIT, FRIEND, &INDEX)->flag;
      if (CHANT < 0) continue;
      if (INDEX > BEST) continue;
      if (INDEX == BEST && UnitGetFightLevel(FRIEND) < UnitGetFightLevel(BEST_FRIEND)) continue;
      BEST = INDEX;
      BEST_CHANT = CHANT;
      BEST_FRIEND = FRIEND;
    }
  }
  if (BEST != 0x7F) {
    AiSetDecision(MIND_CHANT, X, Y, BEST_FRIEND, BEST_FRIEND->X, BEST_FRIEND->Y, BEST_CHANT - SID_CHANT, 0, 0);
  }
  return lbl_803353C0.done;
}
