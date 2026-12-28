#ifndef GAME_SIMPLE_CLASS_CHANGE_WORK_H
#define GAME_SIMPLE_CLASS_CHANGE_WORK_H

#include "game/system/proc_view.h"
#include "game/unit/unit_record.h"

typedef struct {
  Unit802BB9C4 *UNIT;
} ItemClassChangeWork;

PROC_VIEW(ItemClassChangeProc, ItemClassChangeWork)

#endif
