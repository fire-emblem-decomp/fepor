#ifndef GAME_ROC_DAM_WORK_H
#define GAME_ROC_DAM_WORK_H

#include "game/system/proc_view.h"
#include "game/unit/unit_record.h"

typedef struct RocDamWork {
  Unit802BB9C4 *UNIT;
} RocDamWork;

PROC_VIEW(RocDamProc, RocDamWork)

#endif
