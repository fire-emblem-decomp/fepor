#ifndef GAME_BLESS_WORK_H
#define GAME_BLESS_WORK_H

#include "game/system/proc_view.h"
#include "game/unit/unit_record.h"

// what KINDS says
#define BLESS_HEALS 1
#define BLESS_CURES 2

// the units whose blessing or boon works at the start of a phase (E_Bless)
typedef struct BlessWork {
  Unit802BB9C4 *UNITS[12];
  u8 KINDS[12];
  s16 COUNT;
  s16 INDEX;
} BlessWork;

PROC_VIEW(BlessProc, BlessWork)

#endif
