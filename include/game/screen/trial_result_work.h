// the process "E_TrialResult", the page with the ranks after a trial map (trial_maps.c)
#ifndef GAME_TRIAL_RESULT_WORK_H
#define GAME_TRIAL_RESULT_WORK_H

#include "game/system/proc_view.h"

struct ResFixHdr;

typedef struct TrialResultData {
  // 0 until the first look at the buttons, then 1
  s32 STATE;
  // nothing reads it
  s32 SELECTION;
  // how long the map took, in ticks of the console's clock
  s64 TIME;
  struct ResFixHdr *TEXTURE;
} TrialResultData;

typedef struct TrialResultWork {
  TrialResultData *DATA;
  // draws the page on every tick
  Proc802B0BB8 *DRAW;
} TrialResultWork;

PROC_VIEW(TrialResultProc, TrialResultWork)
PORT_LAYOUT(TrialResultWorkLayout,
  PORT_OFFSET(TrialResultProc, W.DATA) == 0x30 &&
  PORT_OFFSET(TrialResultProc, W.DRAW) == 0x34 &&
  PORT_OFFSET(TrialResultData, TEXTURE) == 0x10)

#endif
