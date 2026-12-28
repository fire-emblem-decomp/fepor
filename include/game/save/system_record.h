// the system record: what the game keeps for all saves of a card together. SYSTEM_RECORD is the one in use, every save on a card
// has a copy of it behind its header. most of the game only reads the language
#ifndef GAME_SYSTEM_RECORD_H
#define GAME_SYSTEM_RECORD_H
#include "game/port_wire.h"
// lang
typedef enum Language {
  LANGUAGE_JAPANESE,
  LANGUAGE_ENGLISH,
  LANGUAGE_GERMAN,
  LANGUAGE_FRENCH,
  LANGUAGE_SPANISH,
  LANGUAGE_ITALIAN,
  LANGUAGE_DUTCH
} Language;

// magic and version, "SYSF" and a date
#define SYSTEM_MAGIC 0x53595346
#define SYSTEM_FORMAT 0x20050201

// what the player has opened. a game that is finished on easy sets the first, on normal the first two and on hard all three
#define SYSTEM_FINISHED 0x1
#define SYSTEM_FINISHED_NORMAL 0x2
#define SYSTEM_FINISHED_HARD 0x4
// a link with an older game on a game boy advance opens its art and a trial map
#define SYSTEM_ART_BINDING_BLADE 0x8
#define SYSTEM_ART_BLAZING_SWORD 0x10
#define SYSTEM_ART_SACRED_STONES 0x20

// how many finished games there is room for, and how many persons have a bit
#define FINISHED_GAMES 30
#define SYSTEM_PERSONS 0x80
// SCREEN_BRIGHTNESS until the player changes it
#define SYSTEM_BRIGHTNESS 64

// an id that goes with every card, for the test maps of the debug menu
#define SYSTEM_ID_ANY 0x0123456789ABCDEFULL

typedef struct {
  u32 magic;
  u32 version;
  // tells one card from another, so nothing is written to a card that was put in later
  u64 id;
  u16 FLAGS;
  // the ids of the finished games in their order, 0 behind the last one
  u8 FINISHED[0x1E];
  // a bit for each person that has been in a chapter, for the pictures in the extras
  u32 PERSONS[4];
  // where the picture is on the screen and how bright it is, from the options
  s8 SCREEN_X;
  s8 SCREEN_Y;
  s8 SCREEN_BRIGHTNESS;
  s8 F43;
  // the language byte is read as both u8 and s8
  union {
    u8 lang;
    s8 langS;
  };
  u8 f45[2];
  // the place in the file menu that was used last
  u8 LAST_FILE;
} Sys8033BFB8;
PORT_LAYOUT(Sys8033BFB8_layout, sizeof(Sys8033BFB8) == 0x48)

// the same record in a block of a card, where the words keep the bytes of a card the original wrote
typedef struct {
  PORT_BE32(u32) magic;
  PORT_BE32(u32) version;
  PORT_WIRE64(u64) id;
  PORT_BE16(u16) FLAGS;
  u8 FINISHED[0x1E];
  PORT_BE32(u32) PERSONS[4];
  s8 SCREEN_X;
  s8 SCREEN_Y;
  s8 SCREEN_BRIGHTNESS;
  s8 F43;
  u8 lang;
  u8 f45[2];
  u8 LAST_FILE;
} Sys8033BFB8Wire;
PORT_LAYOUT(Sys8033BFB8Wire_layout, sizeof(Sys8033BFB8Wire) == 0x48 && PORT_OFFSET(Sys8033BFB8Wire, id) == 8 &&
  PORT_OFFSET(Sys8033BFB8Wire, PERSONS) == 0x30 && PORT_OFFSET(Sys8033BFB8Wire, lang) == 0x44)

PORT_C_BEGIN
extern Sys8033BFB8 SYSTEM_RECORD;
PORT_C_END
#endif
