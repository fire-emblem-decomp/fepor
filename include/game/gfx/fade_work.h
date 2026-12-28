#ifndef GAME_FADE_WORK_H
#define GAME_FADE_WORK_H

#include "game/system/proc_view.h"
#include "game/gxcolor.h"

typedef struct ScreenFadeWork {
  u8 MODE;
  u16 FLAGS;
  u16 ELAPSED;
  u16 DURATION;
  f32 FROM;
  f32 TO;
  union {
    GXColor COLOR;
    PORT_BE32(u32) RGBA;
  } TINT;
  u8 PAD44[4];
  u8 *IMAGE;
#ifdef PORT_GAME_SDK
  u8 TEXTURE[0x20];
#else
  GXTexObj TEXTURE[1];
#endif
} ScreenFadeWork;
#ifdef PORT_AURORA
PORT_DISC_CHECK(sizeof(((ScreenFadeWork *)0)->TEXTURE) == sizeof(GXTexObj))
#endif

PROC_VIEW(ScreenFadeProc, ScreenFadeWork)

#endif
