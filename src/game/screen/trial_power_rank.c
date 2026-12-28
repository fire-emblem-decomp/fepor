#include "m2c/m2c_prelude.h"
#include "game/proto/screen_functions.h"
#include "game/proto/chapter_get.h"
#include "game/proto/army.h"
#include "game/unit/unit_record.h"
#include "game/unit/unit_ids.h"
#include "game/map/game_state.h"
#include "game/system/database_tables.h"

static inline Unit802BB9C4 *unit_at(u8 INDEX) {
  if (INDEX != 0) {
    return &lbl_802BB9C4[INDEX - 1];
  }
  return NULL;
}

// the letter for how many battles the player's units have won on a trial map, a line for any other chapter
s32 TrialPowerRank(void *GLOBAL) {
  const Glb8033A708 *STATE = (const Glb8033A708 *)GLOBAL;
  u8 WANTED[0x10];
  s32 WINS;
  s32 i;
  Unit802BB9C4 *UNIT;
  const Tbl803754A4 *CHAPTER;
  s32 RANK;

  if (STATE->CHAPTER < TRIAL_MAPS) {
    return '-';
  }
  WINS = 0;
  FactionMaskForQuery(FACTIONS_PLAYER_ARMY, WANTED);
  for (i = 1; i < 160; i++) {
    UNIT = unit_at(i);
    if (UNIT->KEY != 0 && WANTED[UNIT->GROUP->FACTION] != 0) {
      WINS += UNIT->F228.UCHAPTER_KILLS;
    }
  }
  CHAPTER = (const Tbl803754A4 *)ChapterGet(STATE->CHAPTER);
  RANK = 'E';
  if (WINS >= CHAPTER->RANK_WINS[3]) {
    RANK = 'D';
    if (WINS >= CHAPTER->RANK_WINS[2]) {
      RANK = 'C';
      if (WINS >= CHAPTER->RANK_WINS[1]) {
        RANK = 'B';
        if (WINS >= CHAPTER->RANK_WINS[0]) {
          RANK = 'A';
        }
      }
    }
  }
  return RANK;
}
