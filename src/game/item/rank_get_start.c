#include "m2c/m2c_prelude.h"
#include "game/proto/item_functions.h"

// the start of the weapon rank a rank value lies in, 0 for none
u8 RankGetStart(u8 RANK_EXP) {
  if (RANK_EXP >= WEAPON_RANK_S) {
    return WEAPON_RANK_S;
  }
  if (RANK_EXP >= WEAPON_RANK_A) {
    return WEAPON_RANK_A;
  }
  if (RANK_EXP >= WEAPON_RANK_B) {
    return WEAPON_RANK_B;
  }
  if (RANK_EXP >= WEAPON_RANK_C) {
    return WEAPON_RANK_C;
  }
  if (RANK_EXP >= WEAPON_RANK_D) {
    return WEAPON_RANK_D;
  }
  return RANK_EXP >= WEAPON_RANK_E;
}
