#include "m2c/m2c_prelude.h"
#include "game/proto/difficulty.h"
#include "game/map/game_state.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
static void tu_pool_lbl_80289678(const char **P) {
  P[0] = "\202\310\202\265";
  P[1] = "\203v\203\214\203C\203\204\201[";
  P[2] = "\202b\202o";
  P[3] = "GameData";
}

/* tu file DifficultyGetCritBonus */
#pragma push
u8 (*IdentFind(char *))[4];

#pragma force_active on
// the numbers the difficulty changes, each a row of GameData with one byte per difficulty
// the critical rate that SID_CRITRISE adds
u8 DifficultyGetCritBonus(void) {
  u8 (*ROWS)[4] = IdentFind("GameData");
  s8 DIFFICULTY_ROW;
  switch (lbl_8033A708.DIFFICULTY) {
  case 3:
    DIFFICULTY_ROW = 3;
    break;
  case 0:
    DIFFICULTY_ROW = 0;
    break;
  case 1:
    DIFFICULTY_ROW = 1;
    break;
  case 2:
    DIFFICULTY_ROW = 2;
    break;
  default:
    DIFFICULTY_ROW = 0;
    break;
  }
  return ROWS[6][DIFFICULTY_ROW];
}
#pragma pop

/* tu file DifficultyGetPromotedLevels */
#pragma push
#pragma force_active on
// the levels a promoted enemy got before its promotion
u8 DifficultyGetPromotedLevels(void) {
  u8 (*ROWS)[4] = IdentFind("GameData");
  s8 DIFFICULTY_ROW;
  switch (lbl_8033A708.DIFFICULTY) {
  case 3:
    DIFFICULTY_ROW = 3;
    break;
  case 0:
    DIFFICULTY_ROW = 0;
    break;
  case 1:
    DIFFICULTY_ROW = 1;
    break;
  case 2:
    DIFFICULTY_ROW = 2;
    break;
  default:
    DIFFICULTY_ROW = 0;
    break;
  }
  return ROWS[5][DIFFICULTY_ROW];
}
#pragma pop

/* tu file DifficultyGetThiefExp */
#pragma push
#pragma force_active on
// experience for beating a unit that can steal
u8 DifficultyGetThiefExp(void) {
  u8 (*ROWS)[4] = IdentFind("GameData");
  s8 DIFFICULTY_ROW;
  switch (lbl_8033A708.DIFFICULTY) {
  case 3:
    DIFFICULTY_ROW = 3;
    break;
  case 0:
    DIFFICULTY_ROW = 0;
    break;
  case 1:
    DIFFICULTY_ROW = 1;
    break;
  case 2:
    DIFFICULTY_ROW = 2;
    break;
  default:
    DIFFICULTY_ROW = 0;
    break;
  }
  return ROWS[4][DIFFICULTY_ROW];
}
#pragma pop

/* tu file DifficultyGetBossExp */
#pragma push
#pragma force_active on
// experience for beating a boss
u8 DifficultyGetBossExp(void) {
  u8 (*ROWS)[4] = IdentFind("GameData");
  s8 DIFFICULTY_ROW;
  switch (lbl_8033A708.DIFFICULTY) {
  case 3:
    DIFFICULTY_ROW = 3;
    break;
  case 0:
    DIFFICULTY_ROW = 0;
    break;
  case 1:
    DIFFICULTY_ROW = 1;
    break;
  case 2:
    DIFFICULTY_ROW = 2;
    break;
  default:
    DIFFICULTY_ROW = 0;
    break;
  }
  return ROWS[3][DIFFICULTY_ROW];
}
#pragma pop

/* tu file DifficultyGetPromotedExp */
#pragma push
#pragma force_active on
// experience for beating a promoted unit
u8 DifficultyGetPromotedExp(void) {
  u8 (*ROWS)[4] = IdentFind("GameData");
  s8 DIFFICULTY_ROW;
  switch (lbl_8033A708.DIFFICULTY) {
  case 3:
    DIFFICULTY_ROW = 3;
    break;
  case 0:
    DIFFICULTY_ROW = 0;
    break;
  case 1:
    DIFFICULTY_ROW = 1;
    break;
  case 2:
    DIFFICULTY_ROW = 2;
    break;
  default:
    DIFFICULTY_ROW = 0;
    break;
  }
  return ROWS[2][DIFFICULTY_ROW];
}
#pragma pop

/* tu file DifficultyGetFightExp */
#pragma push
#pragma force_active on
// experience for any fight
u8 DifficultyGetFightExp(void) {
  u8 (*ROWS)[4] = IdentFind("GameData");
  s8 DIFFICULTY_ROW;
  switch (lbl_8033A708.DIFFICULTY) {
  case 3:
    DIFFICULTY_ROW = 3;
    break;
  case 0:
    DIFFICULTY_ROW = 0;
    break;
  case 1:
    DIFFICULTY_ROW = 1;
    break;
  case 2:
    DIFFICULTY_ROW = 2;
    break;
  default:
    DIFFICULTY_ROW = 0;
    break;
  }
  return ROWS[1][DIFFICULTY_ROW];
}
#pragma pop

/* tu file DifficultyGetKillExp */
#pragma push
#pragma force_active on
// experience for beating a unit
u8 DifficultyGetKillExp(void) {
  u8 *p;
  s8 i;

  p = (*(u8 *(*)(char *))&IdentFind)("GameData");
  switch (lbl_8033A708.DIFFICULTY) {
  case 3:
    i = 3;
    break;
  case 0:
    i = 0;
    break;
  case 1:
    i = 1;
    break;
  case 2:
    i = 2;
    break;
  default:
    i = 0;
    break;
  }
  return p[i];
}
#pragma pop
