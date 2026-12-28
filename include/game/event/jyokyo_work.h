#ifndef GAME_JYOKYO_WORK_H
#define GAME_JYOKYO_WORK_H

#include "game/system/proc_view.h"
#include "game/gfx/texture_palette.h"
#include "game/map/mu_effect_work.h"

struct Unit802BB9C4;

// a line of the list: an army, or the units of one affiliation in it with how many there are
typedef struct JyokyoNode {
  // a JyokyoLine
  s8 TYPE;
  u8 PAD01[3];
  f32 X;
  f32 Y;
  s32 COUNT;
  // a TextColor
  s32 COLOR;
  // the message id
  char NAME[0x18];
  // the leader of the affiliation, the panel shows him
  struct Unit802BB9C4 *UNIT;
  // the light on the leader on the map
  MuEffectProc *MARKER;
  struct JyokyoNode *PREV;
  struct JyokyoNode *NEXT;
} JyokyoNode;

typedef enum JyokyoLine {
  JYOKYO_ROOT = -1,
  // the name of an army
  JYOKYO_HEADING,
  JYOKYO_PLAYER,
  JYOKYO_BROTHER,
  JYOKYO_ENEMY,
  JYOKYO_THIRD
} JyokyoLine;

// the FLAGS: whose units the map shows, and the lights on the leaders
#define JYOKYO_SHOWS_PLAYER 0x1
#define JYOKYO_SHOWS_BROTHER 0x2
#define JYOKYO_SHOWS_ENEMY 0x4
#define JYOKYO_SHOWS_THIRD 0x8
#define JYOKYO_MARKS_LEADERS 0x10

// the STATE of the status screen: the map at the right, or the hand on the list with the panel of a leader there
typedef enum JyokyoState {
  JYOKYO_MAP,
  JYOKYO_OPENS_PANEL,
  JYOKYO_PANEL,
  JYOKYO_CLOSES_PANEL
} JyokyoState;

// the STATE of the map an event shows
#define JYOKYO_MAP_FADES_IN 0
#define JYOKYO_MAP_SHOWN 5
#define JYOKYO_MAP_FADES_OUT 10

// the work of the status screen (E_Jyokyo) and of the map in an event (E_JyokyoMap)
typedef struct JyokyoWork {
  u32 FLAGS;
  u8 CLEANED_UP;
  s8 STATE;
  s16 TIMER;
  // window/jyokyo.cms
  ResFixHdr *WINDOW;
  JyokyoNode *FIRST;
  JyokyoNode *SELECTED;
  // the hand on its way between two lines
  s32 MOVE_FRAMES;
  s16 X;
  s16 Y;
  s16 START_X;
  s16 START_Y;
  s16 TARGET_X;
  s16 TARGET_Y;
  void *PORTRAIT;
  // the whole screen, the panel, and the squares of the units, which go up and down all the time
  u8 MAP_ALPHA;
  u8 MENU_ALPHA;
  u8 MARKER_ALPHA;
  s8 ALPHA_STEP;
  // how far the panel still is to the right
  f32 SLIDE;
  void *DRAW_TASK;
} JyokyoWork;

PROC_VIEW(JyokyoProc, JyokyoWork)
#endif
