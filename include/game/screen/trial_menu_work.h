// the process "E_TrialMenu", the list of the trial maps (trial_maps.c)
#ifndef GAME_TRIAL_MENU_WORK_H
#define GAME_TRIAL_MENU_WORK_H

#include "game/system/proc_view.h"

struct ResFixHdr;

#define TRIAL_MAP_COUNT 6
#define TRIAL_CURSOR_TICKS 4

// the hands: one on the list, one on the answers of the question
enum {
  TRIAL_CURSOR_MAPS,
  TRIAL_CURSOR_ANSWER
};

typedef struct TrialMenuEntry {
  u8 VISIBLE;
  // the hand moves and its bar glows
  u8 MOVING;
  s16 SELECTED;
  s16 X;
  s16 Y;
  // the way to a new place, TRIAL_CURSOR_TICKS long
  s16 MOVE_TICKS;
  s16 FROM_X;
  s16 FROM_Y;
  s16 TO_X;
  s16 TO_Y;
} TrialMenuEntry;

typedef struct TrialMenuData {
  struct ResFixHdr *PICTURES;
  TrialMenuEntry CURSORS[2];
  // the line with the buttons
  char HINTS[0x60];
  // the window of a map with the question is open
  u8 ASKING;
  // the map whose picture is shown, and the one before it, which stays until the new one is solid. -1 for none
  s8 PICTURE;
  s8 OLD_PICTURE;
  u8 pad8B;
  s16 PICTURE_ALPHA;
  // how dark the list is behind the window
  s16 SHADE;
  // of the window, up to 1
  f32 SCALE;
  u8 COUNT;
  u8 LINE_COUNT;
  u8 pad96[2];
  // for each map in the list: the message keys of its name and its description, and its number from 0
  char *NAMES[TRIAL_MAP_COUNT];
  char *DESCRIPTIONS[TRIAL_MAP_COUNT];
  u8 MAPS[TRIAL_MAP_COUNT];
  // the description, a line each
  char LINES[5][0x40];
} TrialMenuData;

typedef struct TrialMenuWork {
  TrialMenuData *DATA;
} TrialMenuWork;

PROC_VIEW(TrialMenuProc, TrialMenuWork)
PORT_LAYOUT(TrialMenuWorkLayout,
  PORT_OFFSET(TrialMenuProc, W.DATA) == 0x30 &&
  sizeof(TrialMenuData) == 0x210 &&
  PORT_OFFSET(TrialMenuData, CURSORS) == 0x4 &&
  PORT_OFFSET(TrialMenuData, HINTS) == 0x28 &&
  PORT_OFFSET(TrialMenuData, ASKING) == 0x88 &&
  PORT_OFFSET(TrialMenuData, NAMES) == 0x98 &&
  PORT_OFFSET(TrialMenuData, DESCRIPTIONS) == 0xb0 &&
  PORT_OFFSET(TrialMenuData, MAPS) == 0xc8 &&
  PORT_OFFSET(TrialMenuData, LINES) == 0xce)

#endif
