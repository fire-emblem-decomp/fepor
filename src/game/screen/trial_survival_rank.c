#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/unit/unit_ids.h"
#include "game/proto/screen_functions.h"
#include "game/proto/chapter_get.h"
#include "game/unit/unit_lists.h"
#include "game/system/database_tables.h"

static inline s32 rank_of(const Tbl803754A4 *CHAPTER, s32 LOSSES) {
  s32 RANK = 'E';
  if (LOSSES <= CHAPTER->RANK_LOSSES[3]) {
    RANK = 'D';
    if (LOSSES <= CHAPTER->RANK_LOSSES[2]) {
      RANK = 'C';
      if (LOSSES <= CHAPTER->RANK_LOSSES[1]) {
        RANK = 'B';
        if (LOSSES <= CHAPTER->RANK_LOSSES[0]) {
          RANK = 'A';
        }
      }
    }
  }
  return RANK;
}

// the letter for how many of the player's units fell on a trial map, a line for any other chapter
s32 TrialSurvivalRank(Glb8033A708 *STATE) {
  s32 LOSSES;
  Unit802BB9C4 *UNIT;
  u8 CHAPTER = STATE->CHAPTER;
  if (CHAPTER < TRIAL_MAPS) {
    return '-';
  }
  LOSSES = 0;
  UNIT = (Unit802BB9C4 *)lbl_802D4744[FACTION_DEAD].first;
  while (UNIT != NULL) {
    u32 FLAGS = UNIT->FLAGS;
    UNIT = UNIT->NEXT;
    if (FLAGS & UNIT_FELL) {
      LOSSES++;
    }
  }
  return rank_of((const Tbl803754A4 *)ChapterGet(CHAPTER), LOSSES);
}
