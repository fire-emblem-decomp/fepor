#ifndef GAME_ON_BT_GAIN_WORK_H
#define GAME_ON_BT_GAIN_WORK_H

#include "game/system/proc_view.h"
#include "game/battle/battle_scene_entry_name.h"

// the process E_OnBtGain, the hp in a window on their way to a new value

typedef struct OnBtGainWork {
  Rec8017FB4C *TARGET;
  s32 TIMER;
  s32 DURATION;
  u8 PAD3C[0x4];
  f32 FROM;
  f32 TO;
} OnBtGainWork;

PROC_VIEW(OnBtGainProc, OnBtGainWork)
#endif
