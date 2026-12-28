#ifndef GAME_EVENT_CALLER_WORK_H
#define GAME_EVENT_CALLER_WORK_H

#include "game/system/proc_view.h"
#include "game/script/vm_record.h"

typedef struct EventCallerWork {
  VmFunc *NEXT;
  // an EventKind
  s32 EVENT_KIND;
  union {
    s32 (*WORD)(VmFunc *);
    u8 (*BYTE)(VmFunc *);
  } PREDICATE;
} EventCallerWork;

PROC_VIEW(EventCallerProc, EventCallerWork)

#endif
