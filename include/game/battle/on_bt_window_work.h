// on_bt_window holds both windows of a fight on the map (E_OnBtWindow), on_bt_win is the one of a unit
#ifndef GAME_ON_BT_WINDOW_WORK_H
#define GAME_ON_BT_WINDOW_WORK_H

#include "game/system/proc_view.h"
#include "game/battle/on_bt_win_work.h"

// where the windows of a fight on the map are
typedef enum OnBtPlace {
  ONBT_AT_UNITS,
  ONBT_AT_TOP,
  ONBT_IN_MIDDLE,
  ONBT_AT_BOTTOM
} OnBtPlace;

// the process E_OnBtWindow, with a window (E_OnBtWinProc) for each unit
typedef struct OnBtWindowWork {
  // an OnBtPlace
  s8 MODE;
  u8 TIMER;
  u8 PAD32[0x2];
  struct ResFixHdr *TEXTURE;
  OnBtWinProc *WINDOWS[2];
  void *TARGETS[2];
} OnBtWindowWork;

PROC_VIEW(OnBtWindowProc, OnBtWindowWork)
#endif
