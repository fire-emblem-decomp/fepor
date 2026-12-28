#ifndef GAME_EVENT_WORK_H
#define GAME_EVENT_WORK_H

#include "game/system/proc_view.h"
#include "game/script/vm_record.h"

typedef struct EventRunWork {
  VmFunc *FUNCTION;
} EventRunWork;

PROC_VIEW(EventRunProc, EventRunWork)

#endif
