#ifndef GAME_CP_DECIDE_WORK_H
#define GAME_CP_DECIDE_WORK_H

#include "game/system/proc_view.h"

typedef struct AiDecideWork {
  u8 ACTION_TABLE;
  u8 PASS;
} AiDecideWork;

PROC_VIEW(AiDecideProc, AiDecideWork)

#endif
