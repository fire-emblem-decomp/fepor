#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/proto/ai_functions_apart.h"
#include "game/map/map_grids.h"
#include "game/ai/ai_attack_functions.h"
#include "game/ai/ai_siege_target.h"
#pragma use_lmw_stmw on
#if defined(__MWERKS__) || !defined(__cplusplus)
u8 AiMustKeepOffTile(s8 arg0, s8 arg1);
#endif

// finds the best tile to attack a target from, among the tiles right next to it
s32 AiFindMeleeTile(Unit802BB9C4 *UNIT, AiSiegeTarget *TARGET) {
  s32 BEST;
  s32 Y;
  s32 X;
  s32 SCORE;
  u8 ID;
  Map802D49F8 *MAP;

  MAP = &lbl_802D49F8;
  BEST = 0x80000000;
  for (Y = lbl_802D49F8.MIN_Y; Y <= lbl_802D49F8.MAX_Y - 1; Y++) {
    for (X = lbl_802D49F8.MIN_X; X <= lbl_802D49F8.MAX_X - 1; X++) {
      if (lbl_802D49F8.MOVE_STEPS[(s8)X + ((s8)Y * 64)] < 0) continue;
      if (MAP->NO_STOP[((s8)Y * 64) + (s8)X] != 0) continue;
      if (AiMustKeepOffTile(X, Y)) continue;
      if (MAP->REACH[(s8)X + ((s8)Y * 64)] == 0) continue;
      if (MAP->PATH_STEPS[(s8)X + ((s8)Y * 64)] > 1) continue;
      ID = lbl_802D49F8.units[(s8)X + ((s8)Y * 64)];
      if (ID != 0 && ID != UNIT->ID) continue;
      SCORE = AiScoreTile(UNIT, X, Y, TARGET);
      if (SCORE > BEST) {
        TARGET->X = X;
        BEST = SCORE;
        TARGET->Y = Y;
      }
    }
  }
  SCORE = 0;
  if (BEST != (s32)0x80000000) {
    SCORE = AiTryOwnWeapon(UNIT, TARGET);
    TARGET->SCORE += BEST;
  }
  return SCORE;
}
