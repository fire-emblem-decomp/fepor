#include "m2c/m2c_prelude.h"
#include "game/proto/item_functions.h"
#include "game/item/item_strings.h"

// the letter of the weapon rank a rank value lies in, "-" for none
char *RankGetLetter(u8 RANK_EXP) {
  if (RANK_EXP >= WEAPON_RANK_S) {
    return STR_RANK_S;
  }
  if (RANK_EXP >= WEAPON_RANK_A) {
    return STR_RANK_A;
  }
  if (RANK_EXP >= WEAPON_RANK_B) {
    return STR_RANK_B;
  }
  if (RANK_EXP >= WEAPON_RANK_C) {
    return STR_RANK_C;
  }
  if (RANK_EXP >= WEAPON_RANK_D) {
    return STR_RANK_D;
  }
  if (RANK_EXP >= WEAPON_RANK_E) {
    return STR_RANK_E;
  }
  return STR_RANK_NONE;
}
