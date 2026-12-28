#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions_apart.h"
#include "game/proto/ai_try_new_weapon.h"
#include "game/map/map_grids.h"
#pragma use_lmw_stmw on

#if defined(__MWERKS__) || !defined(__cplusplus)
u8 AiMustKeepOffTile(s8 arg0, s8 arg1);
#endif

#pragma opt_strength_reduction off
#pragma opt_common_subs off
#ifdef __MWERKS__
// finds the best tile to attack a target from with a weapon the unit doesn't carry
s32 AiFindNewWeaponTile(Unit802BB9C4 *UNIT, AiSiegeTarget *ATTACK) {
  Map802D49F8 *MAP = &lbl_802D49F8;
  s32 ROW_OFFSET;
  u8 *ROW;
  s32 BEST = 0x80000000;
  s32 RESULT;
  s32 SCORE;
  s32 Y;
  s32 X;
  u8 ID;
  s32 COLUMN;
  s32 OFFSET;

  for (Y = MAP->MIN_Y; Y <= MAP->MAX_Y - 1; Y++) {
    ROW_OFFSET = (s8)Y << 6;
    X = MAP->MIN_X;
    ROW = (u8 *)MAP + ROW_OFFSET;
    for (; X <= MAP->MAX_X - 1; X++) {
      COLUMN = (s8)X;
      OFFSET = (COLUMN + ROW_OFFSET) * 2;
      if (*(s16 *)((u8 *)MAP->MOVE_STEPS + OFFSET) < 0) continue;
      if ((s8)ROW[COLUMN + 0xE18E] != 0) continue;
      if (AiMustKeepOffTile(COLUMN, Y) != 0) continue;
      if (*(u16 *)((u8 *)MAP + OFFSET + 0xC18E) == 0) continue;
      ID = ROW[COLUMN + 0xD];
      if (ID != 0 && ID != UNIT->ID) continue;
      SCORE = AiScoreTile(UNIT, X, Y, ATTACK);
      if (SCORE > BEST) {
        ATTACK->X = X;
        BEST = SCORE;
        ATTACK->Y = Y;
      }
    }
  }
  RESULT = 0;
  if (BEST != (s32)0x80000000) {
    RESULT = AiTryNewWeapon(UNIT, ATTACK);
    ATTACK->SCORE += BEST;
  }
  return RESULT;
}
#else
s32 AiFindNewWeaponTile(Unit802BB9C4 *UNIT, AiSiegeTarget *ATTACK) {
  Map802D49F8 *MAP = &lbl_802D49F8;
  s32 ROW_OFFSET;
  s32 BEST = 0x80000000;
  s32 RESULT;
  s32 SCORE;
  s32 Y;
  s32 X;
  u8 ID;
  s32 COLUMN;
  s32 OFFSET;

  for (Y = MAP->MIN_Y; Y <= MAP->MAX_Y - 1; Y++) {
    ROW_OFFSET = (s8)Y * 64;
    X = MAP->MIN_X;
    for (; X <= MAP->MAX_X - 1; X++) {
      COLUMN = (s8)X;
      OFFSET = COLUMN + ROW_OFFSET;
      if (MAP->MOVE_STEPS[OFFSET] < 0) continue;
      if (MAP->NO_STOP[OFFSET] != 0) continue;
      if (AiMustKeepOffTile(COLUMN, Y) != 0) continue;
      if (MAP->REACH[OFFSET] == 0) continue;
      ID = MAP->units[OFFSET];
      if (ID != 0 && ID != UNIT->ID) continue;
      SCORE = AiScoreTile(UNIT, X, Y, ATTACK);
      if (SCORE > BEST) {
        ATTACK->X = X;
        BEST = SCORE;
        ATTACK->Y = Y;
      }
    }
  }
  RESULT = 0;
  if (BEST != (s32)0x80000000) {
    RESULT = AiTryNewWeapon(UNIT, ATTACK);
    ATTACK->SCORE += BEST;
  }
  return RESULT;
}
#endif
