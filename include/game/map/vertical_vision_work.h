#ifndef GAME_VERTICAL_VISION_WORK_H
#define GAME_VERTICAL_VISION_WORK_H

#include "game/system/proc_view.h"

typedef struct VerticalVisionWork {
#ifdef PORT_AURORA
  GXTexObj TEXTURE;
#else
  u32 TEXTURE[8];
#endif
  u8 *IMAGE;
} VerticalVisionWork;
#ifdef PORT_AURORA
PORT_DISC_CHECK(sizeof(((VerticalVisionWork *)0)->TEXTURE) == sizeof(GXTexObj))
#endif

PROC_VIEW(VerticalVisionProc, VerticalVisionWork)
#endif
