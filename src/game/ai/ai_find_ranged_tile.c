#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/proto/ai_functions_apart.h"
#include "game/map/map_grids.h"
#pragma use_lmw_stmw on
#pragma opt_strength_reduction off
#pragma opt_common_subs off
#include "game/ai/ai_attack_functions.h"
#if defined(__MWERKS__) || !defined(__cplusplus)
u8 AiMustKeepOffTile(s8 arg0, s8 arg1);
#endif

#ifdef __MWERKS__
// finds the best tile to attack a target from, among the tiles at least two steps away from it
s32 AiFindRangedTile(Unit802BB9C4 *UNIT, AiSiegeTarget *TARGET) {
  s32 XX;
  Map802D49F8 *M = &lbl_802D49F8;
  s32 YOFF;
  u8 *ROW;
  s32 BEST = 0x80000000;
  s32 SCORE;
  s32 Y;
  s32 X;
  u8 ID;
  s32 OFF;

  for (Y = M->MIN_Y; Y <= M->MAX_Y - 1; Y++) {
    YOFF = (s8)Y << 6;
    X = M->MIN_X;
    ROW = (u8 *)M + YOFF;
    for (; X <= M->MAX_X - 1; X++) {
      XX = (s8)X;
      OFF = (XX + YOFF) * 2;
      if (*(s16 *)((u8 *)M->MOVE_STEPS + OFF) < 0) continue;
      if ((s8)ROW[XX + 0xE18E] != 0) continue;
      if (AiMustKeepOffTile(XX, Y) != 0) continue;
      {
        Map802D49F8 *Q = (Map802D49F8 *)((u8 *)M + OFF);
        if (Q->REACH[0] == 0) continue;
        if (Q->PATH_STEPS[0] <= 1) continue;
      }
      ID = ROW[XX + 0xD];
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
#else
s32 AiFindRangedTile(Unit802BB9C4 *UNIT, AiSiegeTarget *TARGET) {
  s32 XX;
  Map802D49F8 *M = &lbl_802D49F8;
  s32 YOFF;
  s32 BEST = 0x80000000;
  s32 SCORE;
  s32 Y;
  s32 X;
  u8 ID;
  s32 OFF;

  for (Y = M->MIN_Y; Y <= M->MAX_Y - 1; Y++) {
    YOFF = (s8)Y * 64;
    X = M->MIN_X;
    for (; X <= M->MAX_X - 1; X++) {
      XX = (s8)X;
      OFF = XX + YOFF;
      if (M->MOVE_STEPS[OFF] < 0) continue;
      if (M->NO_STOP[OFF] != 0) continue;
      if (AiMustKeepOffTile(XX, Y) != 0) continue;
      if (M->REACH[OFF] == 0 || M->PATH_STEPS[OFF] <= 1) continue;
      ID = M->units[OFF];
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
#endif
