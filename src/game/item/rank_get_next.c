#include "m2c/m2c_prelude.h"
#include "game/proto/item_functions.h"

static inline u8 rank_start(u8 RANK_EXP) {
  u8 START;
  if (RANK_EXP >= WEAPON_RANK_S) {
    START = WEAPON_RANK_S;
  } else if (RANK_EXP >= WEAPON_RANK_A) {
    START = WEAPON_RANK_A;
  } else if (RANK_EXP >= WEAPON_RANK_B) {
    START = WEAPON_RANK_B;
  } else if (RANK_EXP >= WEAPON_RANK_C) {
    START = WEAPON_RANK_C;
  } else if (RANK_EXP >= WEAPON_RANK_D) {
    START = WEAPON_RANK_D;
  } else if (RANK_EXP >= WEAPON_RANK_E) {
    START = WEAPON_RANK_E;
  } else {
    START = 0;
  }
  return START;
}

// the start of the weapon rank above the one a rank value lies in. there is nothing above s, and no way up from no rank
u8 RankGetNext(u8 RANK_EXP) {
  switch ((s32) rank_start(RANK_EXP)) {
  case 0:
    return 0;
  case WEAPON_RANK_S:
    return WEAPON_RANK_S;
  case WEAPON_RANK_E:
    return WEAPON_RANK_D;
  case WEAPON_RANK_D:
    return WEAPON_RANK_C;
  case WEAPON_RANK_C:
    return WEAPON_RANK_B;
  case WEAPON_RANK_B:
    return WEAPON_RANK_A;
  case WEAPON_RANK_A:
    return WEAPON_RANK_S;
  default:
    return 0;
  }
}
