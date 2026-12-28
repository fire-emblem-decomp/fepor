#ifndef GAME_TERRAIN_INFO_WORK_H
#define GAME_TERRAIN_INFO_WORK_H

#include "game/system/proc_view.h"
#include "game/gfx/texture_palette.h"

typedef struct TerrainInfoWork {
  f32 X;
  f32 Y;
  ResFixHdr *PICTURES;
  u8 F3C; // (inferred)
  u8 ALPHA;
  u8 FRAME;
  u8 TARGET_ALPHA;
  u8 DURATION;
  u8 PAD41;
  u16 SHOOTER_ITEMS[4];
  char *SHOOTER_NAMES[4];
} TerrainInfoWork;

PROC_VIEW(TerrainInfoProc, TerrainInfoWork)

#endif
