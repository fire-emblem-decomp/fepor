#ifndef GAME_SEPIA_WORK_H
#define GAME_SEPIA_WORK_H

#include "game/system/proc_view.h"

typedef struct SepiaWork {
  u8 *TEXTURE;
} SepiaWork;

PROC_VIEW(SepiaProc, SepiaWork)
PORT_LAYOUT(SepiaTextureOffset, PORT_OFFSET(SepiaProc, W.TEXTURE) == 0x30)

#endif
