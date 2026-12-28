#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"

#include "game/map/game_state.h"
#include "game/system/database_tables.h"

// the levels a generic enemy gets on top of its own
u8 ChapterBonusLevel(const Tbl803754A4 *CHAPTER) {
  switch (lbl_8033A708.DIFFICULTY) {
  case DIFFICULTY_NORMAL:
    return CHAPTER->BONUS_LEVEL[DIFFICULTY_NORMAL];
  case DIFFICULTY_HARD:
    return CHAPTER->BONUS_LEVEL[DIFFICULTY_HARD];
  case DIFFICULTY_MANIAC:
    return CHAPTER->BONUS_LEVEL[DIFFICULTY_MANIAC];
  case DIFFICULTY_EASY:
    return CHAPTER->BONUS_LEVEL[DIFFICULTY_EASY];
  }
  return 0;
}
