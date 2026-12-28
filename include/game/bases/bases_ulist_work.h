#ifndef GAME_BASES_ULIST_WORK_H
#define GAME_BASES_ULIST_WORK_H

#include "game/system/proc_view.h"

typedef struct BasesUlistWork {
  void *SELECTION;
} BasesUlistWork;

PROC_VIEW(BasesUlistProc, BasesUlistWork)

#endif
