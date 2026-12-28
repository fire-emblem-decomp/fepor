// what the unit window (E_Xinfo) shows and where it is: made by UnitStatusInit, moved by the ticks of unit_status.c, drawn by
// UnitStatusDrawHead and the three pages, and led by the buttons in UnitStatusHelpInput and UnitStatusPageInput
#ifndef GAME_UNIT_STATUS_DISPLAY_H
#define GAME_UNIT_STATUS_DISPLAY_H

#include "game/unit/unit_record.h"
#include "game/event/face_work.h"
#include "game/model/node.h"
#include "game/system/database_tables.h"

// the flag of X0: the units of the player that are not on the map count too when the player goes to the next one
#define XINFO_WHOLE_ARMY 0x01000000

// the icons of the states in STATE_ICONS, pictures of lbl_802FA7E8
typedef enum StateIcon {
  STATE_ICON_POISON = 27,
  STATE_ICON_SLEEP,
  STATE_ICON_SILENCE,
  STATE_ICON_SHOCK,
  STATE_ICON_PARALYSE
} StateIcon;

typedef struct Disp8008A00C {
  // XINFO_WHOLE_ARMY or 0
  s32 FLAGS;
  // 0 while the player looks at the pages, 1 while the help is open
  s16 MODE;
  // how many frames the window or the page still slides
  s16 FRAMES_LEFT;
  // how solid the upper part of the window is, which stays the same on all pages
  u8 HEAD_ALPHA;
  // the page, 0 to 2, kept in lbl_8033A708.XINFO_PAGE for the next time
  union {
    u8 PAGE;
    s8 SPAGE;
  };
  // how solid the page is
  u8 PAGE_ALPHA;
  u8 PADB;
  // where the upper part is
  f32 HEAD_X;
  f32 HEAD_Y;
  // where the page is
  f32 PAGE_X;
  f32 PAGE_Y;
  // the place of the hand while the help is open, an index into the page of lbl_80293038
  s32 PLACE;
  // where the player goes: 1 the next page or unit, -1 the one before, 0 the unit it carries or is carried by
  s32 STEP;
  // the icons of its states, -1 for none, and how many turns each still lasts
  s16 STATE_ICONS[5];
  s16 STATE_TURNS[5];
  // the skills UnitStatusFindSkills picks for the unit: two of the class first, then its own
  Tbl80375488 *SKILLS[8];
  Unit802BB9C4 *UNIT;
  FaceProc *FACE;
  GNode *MODEL;
  // how far the player has turned the model, in degrees
  f32 TURN;
} Disp8008A00C;

// the window process: the work area starts with the object and the unit it shows
typedef struct ProcDisp8008A00C {
  u8 PAD0[0x30];
  Disp8008A00C *DISP;
  Unit802BB9C4 *UNIT;
  s32 X38;
} ProcDisp8008A00C;

#define DISP8008A00C_OFF(F) PORT_OFFSET(Disp8008A00C, F)
PORT_LAYOUT(Disp8008A00CSizeCheck,
  (sizeof(Disp8008A00C) == 0x68 && DISP8008A00C_OFF(HEAD_X) == 0xC && DISP8008A00C_OFF(PLACE) == 0x1C &&
  DISP8008A00C_OFF(STATE_ICONS) == 0x24 && DISP8008A00C_OFF(SKILLS) == 0x38 && DISP8008A00C_OFF(STATE_TURNS) == 0x2E &&
  DISP8008A00C_OFF(UNIT) == 0x58 && DISP8008A00C_OFF(MODEL) == 0x60 && DISP8008A00C_OFF(TURN) == 0x64 &&
  PORT_OFFSET(ProcDisp8008A00C, UNIT) == 0x34))
#endif
