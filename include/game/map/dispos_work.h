#ifndef GAME_DISPOS_WORK_H
#define GAME_DISPOS_WORK_H

#include "game/system/proc_view.h"
#include "game/map/dispos_move.h"

typedef struct DisposScriptWork {
  char NAME[0x30];
  u8 MODE;
  u8 DONE;
  u8 START;
  u8 COUNT;
  u8 DIRECTION;
  u8 WAIT_COUNT;
  Move801066E4 *MOVES;
} DisposScriptWork;

PROC_VIEW(DisposScriptProc, DisposScriptWork)

#endif
