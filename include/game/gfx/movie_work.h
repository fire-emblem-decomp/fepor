#ifndef GAME_MOVIE_WORK_H
#define GAME_MOVIE_WORK_H

#include "game/system/proc_view.h"

// a movie that plays (E_THPP)
typedef struct ThpPlayerWork {
  s32 X;
  s32 Y;
  // what the player reads and decodes into
  u8 *BUFFER;
  // the sdk's THPVideoInfo
  s32 WIDTH;
  s32 HEIGHT;
  u8 PAD44[0x4];
  // and its THPAudioInfo
  u8 AUDIO_INFO[0x10];
  s32 AUDIO_TRACK;
  u8 LOOPS;
  u8 PAD5D[0x3];
  char *PATH;
} ThpPlayerWork;

PROC_VIEW(ThpPlayerProc, ThpPlayerWork)
PORT_LAYOUT(ThpPlayerWorkLayout,
  PORT_OFFSET(ThpPlayerProc, W.X) == 0x30 &&
  PORT_OFFSET(ThpPlayerProc, W.Y) == 0x34 &&
  PORT_OFFSET(ThpPlayerProc, W.BUFFER) == 0x38 &&
  PORT_OFFSET(ThpPlayerProc, W.WIDTH) == 0x3c &&
  PORT_OFFSET(ThpPlayerProc, W.HEIGHT) == 0x40 &&
  PORT_OFFSET(ThpPlayerProc, W.AUDIO_INFO) == 0x48 &&
  PORT_OFFSET(ThpPlayerProc, W.AUDIO_TRACK) == 0x58 &&
  PORT_OFFSET(ThpPlayerProc, W.LOOPS) == 0x5c &&
  PORT_OFFSET(ThpPlayerProc, W.PATH) == 0x60)

#endif
