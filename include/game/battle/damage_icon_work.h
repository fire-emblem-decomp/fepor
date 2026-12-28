#ifndef GAME_DAMAGE_ICON_WORK_H
#define GAME_DAMAGE_ICON_WORK_H

#include "game/system/proc_view.h"

// the process E_DamageIcon, a number over a unit

typedef struct DamageIconWork {
  void *TARGET;
  struct ResFixHdr *TEXTURE;
  s32 TIMER;
  // below 0 for damage, above for healing
  s32 DAMAGE;
  f32 Y_OFFSET;
  s32 ALPHA;
} DamageIconWork;

PROC_VIEW(DamageIconProc, DamageIconWork)
#endif
