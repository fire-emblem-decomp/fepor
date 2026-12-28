#ifndef GAME_MU_WARP_WORK_H
#define GAME_MU_WARP_WORK_H

#include "game/system/proc_view.h"
#include "game/unit/unit_record.h"
#include "game/map/mu_effect_work.h"

// the FLAGS of a warp. without one of the first two the unit goes and comes back at X and Y
#define WARP_ARRIVES 0x1
#define WARP_LEAVES 0x4
#define WARP_ENDS (WARP_ARRIVES | WARP_LEAVES)
#define WARP_CURSOR 0x10
// with the light of the rescue staff
#define WARP_RESCUE 0x20

typedef struct MuWarpWork {
  Unit802BB9C4 *UNIT;
  MuEffectProc *EFFECT;
  union {
    u16 FLAGS;
    s16 FLAGS_S;
  };
  u8 PAD3A[0x2];
  s32 X;
  s32 Y;
} MuWarpWork;

PROC_VIEW(MuWarpProc, MuWarpWork)
#endif
