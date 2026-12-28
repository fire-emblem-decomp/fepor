// the process "WarRecordProc", the table with the turns and the time of every chapter at the end of the game (finale.c)
#ifndef GAME_CHAPTER_RECORDS_WORK_H
#define GAME_CHAPTER_RECORDS_WORK_H

#include "game/system/proc_view.h"

struct T_80109490;

// a row
typedef struct WarRecordSegment {
  u8 CHAPTER;
  u16 TURNS;
  // seconds
  s32 TIME;
} WarRecordSegment;

typedef struct WarRecordVector {
  u32 CAP;
  u32 SIZE;
  WarRecordSegment *DATA;
} WarRecordVector;

typedef struct WarRecordWork {
  WarRecordVector SEGMENTS;
  // where the title is, from the bottom of the screen upwards
  f32 SCROLL;
  f32 TOTAL;
  // how far it goes in a tick
  f32 STEP;
  s32 TICKS;
  // the picture of the title, NULL once it has left the screen
  struct T_80109490 *WINDOW;
} WarRecordWork;

PROC_VIEW(WarRecordProc, WarRecordWork)
PORT_LAYOUT(WarRecordWorkLayout,
  sizeof(WarRecordSegment) == 8 &&
  PORT_OFFSET(WarRecordProc, W.SEGMENTS.CAP) == 0x30 &&
  PORT_OFFSET(WarRecordProc, W.SEGMENTS.SIZE) == 0x34 &&
  PORT_OFFSET(WarRecordProc, W.SEGMENTS.DATA) == 0x38 &&
  PORT_OFFSET(WarRecordProc, W.SCROLL) == 0x3c &&
  PORT_OFFSET(WarRecordProc, W.TOTAL) == 0x40 &&
  PORT_OFFSET(WarRecordProc, W.STEP) == 0x44 &&
  PORT_OFFSET(WarRecordProc, W.TICKS) == 0x48 &&
  PORT_OFFSET(WarRecordProc, W.WINDOW) == 0x4c)

#endif
