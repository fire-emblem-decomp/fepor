#include "m2c/m2c_prelude.h"
#include "game/proto/ai_search.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/steal_target_filters.h"
#include "game/proto/system_functions.h"
#include "game/proto/map_route.h"
#include "game/proto/ai_danger.h"
#include "game/map/map_grids.h"
#include "game/ai/ai_state.h"
#pragma use_lmw_stmw on

#include "game/unit/unit_record.h"

void AiMeasureMoves(Unit802BB9C4 *arg0, s32 arg1, s32 arg2);
u8 AiMustKeepOffTile(s8 arg0, s8 arg1);
#include "game/system/database_tables.h"

// moves a hurt unit to a free tile that heals within its reach, one with few enemies around and near to it
u8 AiMoveToHealingTile(Unit802BB9C4 *UNIT) {
  Map802D49F8 *MAP;
  s32 FEWEST_ENEMIES;
  u8 NEAREST;
  s16 BEST_X;
  s16 BEST_Y;
  s32 UNIT_Y;
  s32 UNIT_X;
  s8 MOVE;
  s32 X0;
  s32 Y0;
  s32 X1;
  s32 Y1;
  s32 Y;
  s32 X;
  s32 ENEMIES;

  if ((lbl_803353C0.flags & AI_IN_PLACE) || (UNIT->FLAGS2 & UNIT_AI_IN_PLACE)) {
    return 0;
  }
  MAP = &lbl_802D49F8;
  NEAREST = 0xFF;
  FEWEST_ENEMIES = 0x7FFFFFFF;
  AiMeasureMoves(UNIT, MAP_GRID_MOVE, -1);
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
      if (lbl_802D49F8.MOVE_STEPS[(s8)X + ((s8)Y << 6)] >= 0 && lbl_802D49F8.NO_STOP[(s8)X + ((s8)Y << 6)] == 0 && !AiMustKeepOffTile(X, Y) &&
          lbl_802D49F8.units[(s8)X + ((s8)Y << 6)] == 0 && PORT_BPTR(Tbl8037548CStats, TerrainGet(MAP->terrain[(s8)X + ((s8)Y << 6)])->STATS)->g != 0) {
        ENEMIES = AiCountUnitsNear(X, Y, AiTargetIsEnemy);
        if (ENEMIES <= FEWEST_ENEMIES && MAP->TAIL.DIST[(s8)X + ((s8)Y << 6)] < NEAREST) {
          FEWEST_ENEMIES = ENEMIES;
          NEAREST = MAP->TAIL.DIST[(s8)X + ((s8)Y << 6)];
          BEST_X = X;
          BEST_Y = Y;
        }
      }
    }
  }
  if (FEWEST_ENEMIES != 0x7FFFFFFF && MAP->units[(s8)BEST_X + ((s8)BEST_Y << 6)] != UNIT->ID) {
    AiMoveToward(UNIT, BEST_X, BEST_Y, MIND_WAIT, 0xFFFF, 0, 0, -1);
  }
  return lbl_803353C0.done;
}
