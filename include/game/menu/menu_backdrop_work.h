#ifndef GAME_MENU_BACKDROP_WORK_H
#define GAME_MENU_BACKDROP_WORK_H

#include "game/system/proc_view.h"

#include "game/proto/file_cache.h"
struct ResFixHdr;

typedef struct BackdropWork {
  struct ResFixHdr *TEXTURE;
  s32 PHASE;
} BackdropWork;

PROC_VIEW(BackdropProc, BackdropWork)
PORT_LAYOUT(BackdropWorkLayout,
  PORT_OFFSET(BackdropProc, W.TEXTURE) == 0x30 &&
  PORT_OFFSET(BackdropProc, W.PHASE) == 0x34)

#endif
