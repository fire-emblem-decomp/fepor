#include "m2c/m2c_prelude.h"
#include "game/proto/screen_functions.h"
#include "game/proto/army.h"
#include "game/unit/unit_record.h"
#include "game/unit/unit_lists.h"
#include "game/map/game_state.h"
#include "game/system/database_tables.h"
#include "game/unit/unit_ids.h"
#include "game/proto/chapter_get.h"

// a rank is a letter from A to E, or - outside of a trial map. a chapter names the most turns, the most losses and the least wins
// for each

// unit records count from 1
static inline Unit802BB9C4 *unit_at(u8 INDEX) {
  if (INDEX != 0) {
    return &lbl_802BB9C4[INDEX - 1];
  }
  return NULL;
}

static inline s32 tactics_rank(Glb8033A708 *STATE) {
  const Tbl803754A4 *CHAPTER;
  s32 RANK;
  s32 TURN;
  if (STATE->CHAPTER < TRIAL_MAPS) return '-';
  CHAPTER = (const Tbl803754A4 *)ChapterGet(STATE->CHAPTER);
  TURN = STATE->TURN;
  RANK = 'E';
  if (TURN > CHAPTER->RANK_TURNS[3]) goto end;
  RANK = 'D';
  if (TURN > CHAPTER->RANK_TURNS[2]) goto end;
  RANK = 'C';
  if (TURN > CHAPTER->RANK_TURNS[1]) goto end;
  RANK = 'B';
  if (TURN > CHAPTER->RANK_TURNS[0]) goto end;
  RANK = 'A';
end:
  return RANK;
}

static inline s32 rank_of_losses(const Tbl803754A4 *CHAPTER, s32 LOSSES) {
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

static inline s32 survival_rank(Glb8033A708 *STATE) {
  s32 LOSSES;
  Unit802BB9C4 *UNIT;
  u8 CHAPTER = STATE->CHAPTER;
  if (CHAPTER < TRIAL_MAPS) {
    return '-';
  }
  LOSSES = 0;
  UNIT = lbl_802D4744[FACTION_DEAD].first;
  while (UNIT != NULL) {
    u32 FLAGS = UNIT->FLAGS;
    UNIT = UNIT->NEXT;
    if (FLAGS & UNIT_FELL) {
      LOSSES++;
    }
  }
  return rank_of_losses((const Tbl803754A4 *)ChapterGet(CHAPTER), LOSSES);
}

static inline s32 battle_rank(Glb8033A708 *STATE) {
  u8 WANTED[8];
  s32 RANK;
  const Tbl803754A4 *CHAPTER;
  Unit802BB9C4 *UNIT;
  s32 i;
  s32 VALUE;
  s32 WINS;

  if (STATE->CHAPTER < TRIAL_MAPS) {
    return '-';
  }
  WINS = 0;
  FactionMaskForQuery(FACTIONS_PLAYER_ARMY, WANTED);
  for (i = 1; i < 160; i++) {
    UNIT = unit_at(i);
    if (UNIT->PERSON != 0 && WANTED[UNIT->GROUP->FACTION] != 0) {
      VALUE = UNIT->F228.UCHAPTER_KILLS;
      WINS += VALUE;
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

#pragma push
#pragma opt_propagation off
// the total rank of a trial map, the mean of the other three
u8 TrialTotalRank(Glb8033A708 *STATE) {
  s32 POINTS;

  if (STATE->CHAPTER < TRIAL_MAPS) {
    return '-';
  }
  POINTS = 'E' - (u8)tactics_rank(STATE);
  POINTS += 'E' - (u8)survival_rank(STATE);
  POINTS += 'E' - (u8)battle_rank(STATE);
  return 'E' - POINTS / 3;
}
#pragma pop
