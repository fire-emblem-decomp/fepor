#include "m2c/m2c_prelude.h"
#include "game/proto/item_functions.h"

#ifdef PORT_GAME_SDK
s32 strcmp(const char *, const char *);
#endif
#include "game/item/item_strings.h"

// the start of the weapon rank a letter stands for, 0 for every other word
s32 RankParse(char *LETTER) {
  if (LETTER == NULL) {
    return 0;
  }
  if (strcmp(LETTER, STR_RANK_S) == 0) {
    return WEAPON_RANK_S;
  }
  if (strcmp(LETTER, STR_RANK_A) == 0) {
    return WEAPON_RANK_A;
  }
  if (strcmp(LETTER, STR_RANK_B) == 0) {
    return WEAPON_RANK_B;
  }
  if (strcmp(LETTER, STR_RANK_C) == 0) {
    return WEAPON_RANK_C;
  }
  if (strcmp(LETTER, STR_RANK_D) == 0) {
    return WEAPON_RANK_D;
  }
  if (strcmp(LETTER, STR_RANK_E) == 0) {
    return WEAPON_RANK_E;
  }
  return strcmp(LETTER, STR_RANK_FREE) != 0 ? 0 : 0;
}
