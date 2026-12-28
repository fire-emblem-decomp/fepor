#ifndef GAME_UNIT_HELP_PLACES_H
#define GAME_UNIT_HELP_PLACES_H

// what the help of the unit window is about at one of its places
typedef enum XinfoHelpKind {
  XINFO_HELP_TEXT,
  // the eight items, the five states and the eight skills each have a kind of their own
  XINFO_HELP_ITEM = 2,
  XINFO_HELP_STATE = 10,
  XINFO_HELP_SKILL = 15,
  // the weapon ranks, or the gauge of a laguz
  XINFO_HELP_RANKS = 23,
  XINFO_HELP_PERSON,
  XINFO_HELP_CLASS
} XinfoHelpKind;

#define XINFO_ITEMS 8
#define XINFO_STATES 5
#define XINFO_SKILLS 8

// the ways out of a place, the index into NEIGHBOURS
typedef enum XinfoWay {
  XINFO_UP,
  XINFO_DOWN,
  XINFO_LEFT,
  XINFO_RIGHT
} XinfoWay;

// a place the hand can stand at while the window shows help: 37 for each of the three pages at 0x80293038
typedef struct Ent80293038 {
  f32 X;
  f32 Y;
  // the place in each direction, -1 for none
  s8 NEIGHBOURS[4];
  // where the hand starts instead when there is nothing here
  s8 INSTEAD;
  // XinfoHelpKind
  u8 KIND;
  u8 padE[2];
  // the key of the help text for XINFO_HELP_TEXT
  char *KEY;
} Ent80293038;

typedef struct Page80293038 {
  Ent80293038 PLACES[37];
} Page80293038;

extern Page80293038 lbl_80293038[3];
#endif
