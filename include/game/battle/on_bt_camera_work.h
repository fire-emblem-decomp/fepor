#ifndef GAME_ON_BT_CAMERA_WORK_H
#define GAME_ON_BT_CAMERA_WORK_H

#include "game/system/proc_view.h"

// field names follow use where known (inferred). the battle camera process saves the map camera's target pitch and
// zoom at start and puts them back at the end

typedef struct Proc80293B50Work {
  f32 SAVED_PITCH;
  u8 PAD34[0x2C];
  s32 SAVED_ZOOM;
} Proc80293B50Work;

PROC_VIEW(Proc80293B50Proc, Proc80293B50Work)
#endif
