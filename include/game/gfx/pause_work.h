#ifndef GAME_PAUSE_WORK_H
#define GAME_PAUSE_WORK_H

#include "game/system/proc_view.h"

typedef struct SnapshotFadeWork {
  u8 MODE;
  u8 PAD31[3];
  u16 ALPHA;
  s16 F36;
  f32 FROM;
  f32 TO;
  u8 PAD40[8];
  u8 *IMAGE;
#ifdef PORT_GAME_SDK
  u8 TEXTURE[0x20];
#else
  GXTexObj TEXTURE[1];
#endif
} SnapshotFadeWork;
#ifdef PORT_AURORA
PORT_DISC_CHECK(sizeof(((SnapshotFadeWork *)0)->TEXTURE) == sizeof(GXTexObj))
#endif

PROC_VIEW(SnapshotFadeProc, SnapshotFadeWork)

#endif
