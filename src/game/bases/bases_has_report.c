#include "m2c/m2c_prelude.h"
#include "game/map/game_state.h"
#include "game/proto/army.h"
#include "game/unit/unit_ids.h"
#include "game/unit/unit_lookup.h"

// the marks of the last chapter on the player's units
static inline void clear_units(void) {
  u8 FACTIONS[8];
  s32 i;
  Unit802BB9C4 *UNIT;
  FactionMaskSet(1, 0, 0, 0, 0, 1, 1, 1, FACTIONS);
  for (i = 1; i <= UNIT_IDS; i++) {
    UNIT = unit_by_id(i);
    if (UNIT->PERSON != NULL && FACTIONS[UNIT->GROUP->FACTION] != 0) {
      UNIT->FLAGS &= ~(UNIT_JOINED | UNIT_FELL);
      UNIT->F228.CHAPTER_KILLS = 0;
    }
  }
}

// whether the base has a report, which it does from chapter 10 on. before that the numbers for it are cleared
u32 BasesHasReport(void) {
  u32 HAS_REPORT;

  HAS_REPORT = lbl_8033A708.CHAPTER >= 10;
  if (HAS_REPORT == 0) {
    lbl_8033A708.REPO_LOSS = 0;
    lbl_8033A708.REPO_PROFIT = 0;
    lbl_8033A708.REPO_EXP = 0;
    lbl_8033A708.REPO_SCORE = 0;
    clear_units();
  }
  return HAS_REPORT;
}
