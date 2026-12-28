#ifndef GAME_ACHIEVEMENTS_WORK_H
#define GAME_ACHIEVEMENTS_WORK_H

#include "game/system/proc_view.h"

struct ResFixHdr;
struct Tbl80376504;

#define SHOWN_ACHIEVEMENTS 5

// the achievements of a chapter on the screen, each with its bonus experience, which count up one after the other
typedef struct AchievementsState {
  // 0 at the start, then the number of the line that counts, 6 when all have
  s32 PHASE;
  s32 TICKS;
  struct ResFixHdr *PICTURES;
  struct Tbl80376504 *TABLE;
  // the numbers on the screen so far
  s32 VALUES[SHOWN_ACHIEVEMENTS];
  // of this chapter
  s32 TOTAL;
  // all the player has
  s32 BONUS;
} AchievementsState;

typedef struct AchievementsWork {
  AchievementsState *STATE;
  Proc802B0BB8 *DRAW;
} AchievementsWork;

PROC_VIEW(AchievementsProc, AchievementsWork)

#endif
