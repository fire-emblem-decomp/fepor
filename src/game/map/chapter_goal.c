#include "m2c/m2c_prelude.h"
#include "game/proto/chapter_goal.h"
#include "game/map/game_state.h"
#include "game/system/database_tables.h"

// the message id of a goal of the chapter, NULL for none. 0 and 1 win it, 2 and 3 lose it
void *ChapterGoal(Tbl803754A4 *CHAPTER, s32 INDEX) {
  void *GOAL = PORT_BPTR(void, CHAPTER->GOALS[INDEX]);

  if (INDEX == 2) {
    return GOAL;
  }
  if (INDEX == 3) {
    INDEX = 2;
  }
  if (lbl_8033A708.DIFFICULTY == DIFFICULTY_HARD) {
    if (PORT_BPTR(void, CHAPTER->GOALS_HARD[INDEX]) != NULL) {
      GOAL = PORT_BPTR(void, CHAPTER->GOALS_HARD[INDEX]);
    }
  } else if (lbl_8033A708.DIFFICULTY == DIFFICULTY_MANIAC) {
    if (PORT_BPTR(void, CHAPTER->GOALS_MANIAC[INDEX]) != NULL) {
      GOAL = PORT_BPTR(void, CHAPTER->GOALS_MANIAC[INDEX]);
    }
  }
  return GOAL;
}
