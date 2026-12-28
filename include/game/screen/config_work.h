#ifndef GAME_CONFIG_WORK_H
#define GAME_CONFIG_WORK_H

#include "game/system/proc_view.h"
#include "game/gfx/texture_palette.h"

// one row of the Options list (ConfigRows)
typedef struct ConfigEntry {
  u8 ENABLED;
  u8 F1;
  u16 F2;
  char *NAME;
  char *HELP;
} ConfigEntry;

typedef struct ConfigModeWork {
  u8 DRAW_FLAGS;
  u8 ITEM_COUNT;
  s16 STATE;
  s16 F34;
  u8 TOP;
  f32 SCROLL;
  u8 SELECTION;
  u8 HAND_TICKS_LEFT;
  f32 PHASE;
  s16 X;
  s16 Y;
  s16 X0;
  s16 Y0;
  s16 X1;
  s16 Y1;
  ResFixHdr *TEXTURES;
  void *UP;
  void *DOWN;
  u16 FLAGS;
  u8 ANIMATION;
  u8 GAME_SPEED;
  u8 TEXT_SPEED;
  u8 GRID;
  u8 COMBAT_WINDOW;
  u8 CONTROL_INFO;
  u8 PAD64[2];
  u8 SOUND_OUTPUT;
  u8 MUSIC_VOLUME;
  u8 EFFECT_VOLUME;
  u8 CLEANED;  // (inferred)
  Proc802B0BB8 *DRAW_PROC;
} ConfigModeWork;

PROC_VIEW(ConfigModeProc, ConfigModeWork)

#endif
