#include "m2c/m2c_prelude.h"
#include "game/proto/unit_stats.h"
#include "game/proto/ai_functions.h"
#include "game/ai/steal_target_predicate.h"
#include "game/unit/unit_record.h"
#include "game/proto/kouho_selector.h"
#include "game/map/map_grids.h"
#include "game/map/mind_record.h"
#include "game/map/target_list.h"
#include "game/ai/ai_state.h"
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

void AiSetDecision(u8 arg0, s8 arg1, s8 arg2, void *arg3, s8 arg4, s8 arg5, s8 arg6, u8 arg7, u8 arg8);

#pragma use_lmw_stmw on
#pragma push
#pragma opt_propagation off
// picks the enemy with the lowest level that a shove would throw into a pitfall
u8 AiShoveIntoPitfall(StealTargetPredicate FILTER, s32 MODE) {
  Unit802BB9C4 *UNIT;
  s32 LOWEST;
  Unit802BB9C4 *VICTIM;
  u8 FROM_X;
  u8 FROM_Y;
  Unit802BB9C4 *TARGET;
  u8 BEST_X;
  u8 BEST_Y;
  Map802D49F8 *MAP;
  s32 i;
  Pos802F99C0 *PLACE;
  s32 LEVEL;
  u8 TARGET_Y;

  VICTIM = NULL;
  lbl_802F99A8.MODE = MODE;
  MAP = &lbl_802D49F8;
  LOWEST = 0x7FFFFFFF;
  UNIT = lbl_802F99A8.UNIT;
  if ((lbl_803353C0.flags & AI_IN_PLACE) || (UNIT->FLAGS2 & UNIT_AI_IN_PLACE)) {
    MapFillGrid(MAP, MAP_GRID_MOVE, -1);
    MapUseOwnGrid(MAP, MAP_GRID_MOVE);
    MAP->TAIL.DIST[UNIT->X + (UNIT->Y << 6)] = 0;
  } else {
    AiMeasureMoves(UNIT, MAP_GRID_MOVE, -1);
  }
  AiListShoveTiles(UNIT, FILTER);
  if (lbl_802F99C0.count != 0) {
    for (i = 0; i < lbl_802F99C0.count; i++) {
      PLACE = KouhoListGet(&lbl_802F99C0, i);
      FROM_X = PLACE->x;
      FROM_Y = PLACE->y;
      TARGET = KouhoGetUnit(PLACE);
      TARGET_Y = (u8)TARGET->Y;
      // the tile behind the target, seen from where the unit would stand
      if (MAP->HIDDEN[(s8)((s8)((u8)TARGET->X - FROM_X) - (-(u8)TARGET->X)) + ((s8)((s8)(TARGET_Y - FROM_Y) - (-TARGET_Y)) << 6)] & HIDDEN_PITFALL) {
        LEVEL = UnitGetFightLevel(TARGET);
        if (LEVEL < LOWEST) {
          BEST_X = FROM_X;
          BEST_Y = FROM_Y;
          VICTIM = TARGET;
          LOWEST = LEVEL;
        }
      }
    }
    if (LOWEST != 0x7FFFFFFF) {
      AiSetDecision(lbl_802F99A8.MODE, (s8)BEST_X, (s8)BEST_Y, (void *)(sptr)VICTIM, VICTIM->X, VICTIM->Y, -1, 0, 0);
    }
  }
  return (u8)lbl_803353C0.done;
}
#pragma pop
