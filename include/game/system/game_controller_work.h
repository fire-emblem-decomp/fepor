#ifndef GAME_GAME_CONTROLLER_WORK_H
#define GAME_GAME_CONTROLLER_WORK_H

#include "game/system/proc_view.h"

typedef struct GameControllerWork {
  u8 PAD30[0x30];
  s32 SCRIPT_LABEL; // GameScene, where the script goes on after this part
  s32 TRIAL_MAP;    // the one the player picked
} GameControllerWork;

PROC_VIEW(GameControllerProc, GameControllerWork)
#endif
