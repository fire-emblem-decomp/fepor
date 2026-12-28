#ifndef GAME_STAFF_POSE_WORK_H
#define GAME_STAFF_POSE_WORK_H

#include "game/system/proc_view.h"
#include "game/unit/unit_record.h"

// a unit that uses a staff. STATE is 1 from the moment the staff works, FLAG_CLEARED after the unit's animation plays on again
typedef struct MuRodWork {
  Unit802BB9C4 *UNIT;
  u8 STATE;
  u8 FLAG_CLEARED;
} MuRodWork;

PROC_VIEW(MuRodProc, MuRodWork)
#endif
