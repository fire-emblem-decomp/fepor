#ifndef GAME_SALLY_JUMP_WORK_H
#define GAME_SALLY_JUMP_WORK_H

#include "game/system/proc_view.h"
#include "game/unit/unit_record.h"
#include "game/vec3.h"

typedef struct SallyMoveWork {
  Unit802BB9C4 *UNIT;
  Vec FROM;
  Vec CONTROL;
  Vec TO;
  // the target tile, the move end reads it unsigned
  union { s8 TARGET_X; u8 UTARGET_X; };
  union { s8 TARGET_Y; u8 UTARGET_Y; };
  s16 FRAME;
  s16 DURATION;
} SallyMoveWork;

PROC_VIEW(SallyMoveProc, SallyMoveWork)

#endif
