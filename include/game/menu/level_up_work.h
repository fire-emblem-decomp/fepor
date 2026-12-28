#ifndef GAME_LEVEL_UP_WORK_H
#define GAME_LEVEL_UP_WORK_H

#include "game/system/proc_view.h"

// the steps of the panel, the level up skips the three of the class
typedef enum LevelPanelState {
  LEVEL_PANEL_BEGIN,
  LEVEL_PANEL_DARKEN,
  LEVEL_PANEL_SLIDE_IN,
  LEVEL_PANEL_WAIT = 5,
  LEVEL_PANEL_CLASS_CLOSES,
  LEVEL_PANEL_CLASS_CHANGES,
  // the new level of a level up, or the bar with the new class opening again
  LEVEL_PANEL_LEVEL,
  LEVEL_PANEL_AFTER_LEVEL,
  LEVEL_PANEL_NEXT_GAIN,
  LEVEL_PANEL_SHOW_GAIN = 15,
  LEVEL_PANEL_AFTER_GAIN,
  LEVEL_PANEL_ALL_SHOWN = 19,
  LEVEL_PANEL_SLIDE_OUT,
  LEVEL_PANEL_BRIGHTEN = 25
} LevelPanelState;

// start was pressed, the gains left appear at once
#define LEVEL_PANEL_SKIP 1

// one stat row. SHOWN is set once its gain has been revealed, Y moves the arrow beside it up and down
typedef struct LevelPanelSlot {
  s32 SHOWN;
  u8 PAD4[4];
  f32 X;
  f32 Y;
} LevelPanelSlot;

// the level up and class change panel. the rows are the eight stats in stat order, then build and movement, which only a class
// change shows
typedef struct LevelPanelData {
  u32 FLAGS;
  // a LevelPanelState
  s32 STATE;
  // the place in lbl_802A1AA0, the order the gains appear in
  s32 STAT;
  s32 TIMER;
  s32 CLASS_CHANGE;
  struct Unit802BB9C4 *UNIT;
  struct ResFixHdr *TEXTURE;
  s8 LEVEL;
  // the stats before and what each gains
  s8 BASE[10];
  s8 BONUS[10];
  u8 PAD31[3];
  // the size of the level and of each stat, 2 when it has just changed and shrinking back to 1
  f32 LEVEL_SCALE;
  f32 SCALE[10];
  // counts to 16 over and over, nothing reads it
  s32 F60;
  LevelPanelSlot SLOTS[10];
  // how far the bar with class and level is open, 0 to 1
  f32 BAR_OPEN;
  struct Unit802BB9C4Class *CLASS;
  // which of the two music slots gets quieter: 1 in a battle scene
  u8 SOUND_VARIANT;
  char *PORTRAIT_KEY;
} LevelPanelData;

PORT_LAYOUT(LevelPanelDataSize, sizeof(LevelPanelData) == 0x114)

typedef struct LevelPanelWork {
  LevelPanelData *PANEL;
} LevelPanelWork;

PROC_VIEW(LevelPanelProc, LevelPanelWork)

PORT_C_BEGIN
// the processes of the level up and of the class change
extern ProcWord lbl_802A1AAC[17];
extern ProcWord lbl_802A1AF0[12];
// the place of each row in the panel, x and y
extern s16 lbl_802A1A78[10];
extern s16 lbl_802A1A8C[10];
// the rows in the order their gains appear
extern u8 lbl_802A1AA0[12];
PORT_C_END

#endif
