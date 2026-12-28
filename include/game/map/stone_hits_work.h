#ifndef GAME_STONE_HITS_WORK_H
#define GAME_STONE_HITS_WORK_H

#include "game/system/proc_view.h"

#include "game/unit/unit_record.h"

// the stone of an onager and all it hits (E_STONE)
typedef struct StoneWork {
  // who fired it, and the values of the shot
  Unit802BB9C4 *UNIT;
  s16 ATTACK;
  s16 ACCURACY;
  s16 CRITICAL;
  // the most that one of the targets gives
  u8 EXP;
  u8 DID_DAMAGE;
} StoneWork;

PROC_VIEW(StoneProc, StoneWork)
PORT_LAYOUT(StoneWorkLayout,
  PORT_OFFSET(StoneProc, W.UNIT) == 0x30 &&
  PORT_OFFSET(StoneProc, W.ATTACK) == 0x34 &&
  PORT_OFFSET(StoneProc, W.ACCURACY) == 0x36 &&
  PORT_OFFSET(StoneProc, W.CRITICAL) == 0x38 &&
  PORT_OFFSET(StoneProc, W.EXP) == 0x3a &&
  PORT_OFFSET(StoneProc, W.DID_DAMAGE) == 0x3b)

#endif
