#ifndef GAME_BUILD_TBOX_WORK_H
#define GAME_BUILD_TBOX_WORK_H

#include "game/system/proc_view.h"

struct Ent8037554C;

typedef struct BuildTBoxWork {
  struct Ent8037554C *POSITION;
} BuildTBoxWork;

PROC_VIEW(BuildTBoxProc, BuildTBoxWork)
#endif
