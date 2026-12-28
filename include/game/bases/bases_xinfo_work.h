#ifndef GAME_BASES_XINFO_WORK_H
#define GAME_BASES_XINFO_WORK_H

#include "game/system/proc_view.h"

typedef struct BasesXinfoWork {
  void *SELECTION;
  s32 OPTIONS; // (inferred)
} BasesXinfoWork;

PROC_VIEW(BasesXinfoProc, BasesXinfoWork)

#endif
