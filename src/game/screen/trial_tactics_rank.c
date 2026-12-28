#include "m2c/m2c_prelude.h"
#include "game/proto/screen_functions.h"
#include "game/proto/chapter_get.h"

#include "game/map/game_state.h"
#include "game/system/database_tables.h"

// the letter for how many turns a trial map took, a line for any other chapter
u8 TrialTacticsRank(Glb8033A708 *STATE) {
  const Tbl803754A4 *CHAPTER;
  u8 RANK;
  if (STATE->CHAPTER < TRIAL_MAPS) return '-';
  CHAPTER = (const Tbl803754A4 *)ChapterGet(STATE->CHAPTER);
  RANK = 'E';
  if (STATE->TURN > CHAPTER->RANK_TURNS[3]) goto end;
  RANK = 'D';
  if (STATE->TURN > CHAPTER->RANK_TURNS[2]) goto end;
  RANK = 'C';
  if (STATE->TURN > CHAPTER->RANK_TURNS[1]) goto end;
  RANK = 'B';
  if (STATE->TURN > CHAPTER->RANK_TURNS[0]) goto end;
  RANK = 'A';
end:
  return RANK;
}
