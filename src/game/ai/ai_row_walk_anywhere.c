#include "m2c/m2c_prelude.h"
#include "game/ai/ai_row.h"
#include "game/unit/unit_record.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/system_functions_apart.h"
#include "game/map/map_grids.h"
#include "game/ai/ai_state.h"
#pragma use_lmw_stmw on

void AiMeasureMoves(Unit802BB9C4 *arg0, s32 arg1, s32 arg2);
u8 AiMustKeepOffTile(s8 arg0, s8 arg1);

void AiSetDecision(u8 arg0, s8 arg1, s8 arg2, void *arg3, s8 arg4, s8 arg5, s8 arg6, u8 arg7, u8 arg8);

// row 210: moves to a random free tile in reach
void AiRowWalkAnywhere(Unit802BB9C4 *UNIT) {
  int UNIT_Y;
  s16 BEST_X;
  s16 BEST_Y;
  s16 BEST;
  int X0;
  int X1;
  int Y1;
  int Y;
  int X;
  int UNIT_X;
  s8 MOVE;
  int Y0;
  int ROLL;

  if (!(lbl_803353C0.flags & AI_IN_PLACE) && !(UNIT->FLAGS2 & UNIT_AI_IN_PLACE)) {
    AiMeasureMoves(UNIT, MAP_GRID_MOVE, -1);
    UNIT_X = UNIT->X;
    UNIT_Y = UNIT->Y;
    BEST = -1;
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
            AiMustKeepOffTile(X, Y) == 0 && lbl_802D49F8.units[((s8)Y << 6) + (s8)X] == 0) {
          ROLL = (s16)GetRnd(0x7FFF);
          if (ROLL >= BEST) {
            BEST = ROLL;
            BEST_X = X;
            BEST_Y = Y;
          }
        }
      }
    }
    if (BEST != -1) {
      AiSetDecision(MIND_WAIT, BEST_X, BEST_Y, 0, BEST_X, BEST_Y, -1, 0, 0);
    }
  }
  next_row(UNIT);
}
