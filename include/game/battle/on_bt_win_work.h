// on_bt_win is the window of one unit in a fight on the map (E_OnBtWinProc), on_bt_window has both of them
#ifndef GAME_ON_BT_WIN_WORK_H
#define GAME_ON_BT_WIN_WORK_H

#include "game/system/proc_view.h"
#include "game/battle/battle_scene_entry_name.h"

// the process E_OnBtWinProc, the window with the hp of a unit in a fight on the map
typedef struct OnBtWinWork {
  f32 X;
  f32 Y;
  // the unit
  BattleSceneEntry *TARGET;
  void *TEXTURE;
  u8 ALPHA;
  // ticks. nothing that shows comes from the first two
  u8 BOUNCE_TICK;
  u8 BOUNCE_LENGTH;
  // set to 0 and 2, never read
  u8 F43;
  u8 FLASH_TICK;
  u8 FLASH_LENGTH;
} OnBtWinWork;

PROC_VIEW(OnBtWinProc, OnBtWinWork)
#endif
