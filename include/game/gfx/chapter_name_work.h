#ifndef GAME_CHAPTER_NAME_WORK_H
#define GAME_CHAPTER_NAME_WORK_H

#include "game/system/proc_view.h"

struct ResFixHdr;

// the name of a chapter over its movie (E_ChapterNamePlay)
typedef struct ChapterBannerWork {
  s32 CHAPTER;
  struct ResFixHdr *TEXTURE;
  s32 ELAPSED;
  u8 PAD3C[0x4];
  s16 X;
  s16 Y;
  char PATH[0x20];
  u8 ALPHA;
  // always 8, nothing reads it
  u8 F65;
} ChapterBannerWork;

PROC_VIEW(ChapterBannerProc, ChapterBannerWork)
PORT_LAYOUT(ChapterBannerWorkLayout,
  PORT_OFFSET(ChapterBannerProc, W.CHAPTER) == 0x30 &&
  PORT_OFFSET(ChapterBannerProc, W.TEXTURE) == 0x34 &&
  PORT_OFFSET(ChapterBannerProc, W.ELAPSED) == 0x38 &&
  PORT_OFFSET(ChapterBannerProc, W.X) == 0x40 &&
  PORT_OFFSET(ChapterBannerProc, W.Y) == 0x42 &&
  PORT_OFFSET(ChapterBannerProc, W.PATH) == 0x44 &&
  PORT_OFFSET(ChapterBannerProc, W.ALPHA) == 0x64 &&
  PORT_OFFSET(ChapterBannerProc, W.F65) == 0x65)

#endif
