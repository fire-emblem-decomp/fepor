// the process "IndividualWarRecordProc", what each unit has done at the end of the game: a list that rolls by and then the five
// best one after the other (finale.c)
#ifndef GAME_UNIT_RECORDS_WORK_H
#define GAME_UNIT_RECORDS_WORK_H

#include "game/system/proc_view.h"
#include "game/unit/unit_record.h"

struct GNode;
struct ResFixHdr;
struct T_80109490;

// a row: the unit and an actor of its own for the figure beside it
typedef struct WarRecordUnit {
  Unit802BB9C4 *UNIT;
  struct GNode *ACTOR;
} WarRecordUnit;

typedef struct WarRecordNode {
  struct WarRecordNode *PREV;
  struct WarRecordNode *NEXT;
  WarRecordUnit VALUE;
} WarRecordNode;

// the end of the list, a node without a value: NEXT is the first row and PREV the last
typedef struct WarRecordEnd {
  WarRecordNode *PREV;
  WarRecordNode *NEXT;
} WarRecordEnd;

typedef struct IndividualWarRecordList {
  u32 COUNT;
  WarRecordEnd END;
} IndividualWarRecordList;

// an iterator
typedef struct WarRecordPlace {
  WarRecordNode *NODE;
} WarRecordPlace;

// 1 when the first one goes in front of the second
typedef u8 (*WarRecordLess)(WarRecordUnit *, WarRecordUnit *);

typedef struct IndividualWarRecordPair {
  struct T_80109490 *PORTRAIT;
  struct T_80109490 *RANK;
} IndividualWarRecordPair;

// how many are shown on their own
#define WAR_RECORD_RANKS 5

typedef struct IndividualWarRecordWork {
  IndividualWarRecordList LIST;
  // where the title is, from the bottom of the screen upwards
  f32 SCROLL;
  f32 TOTAL;
  // how far it goes in a tick
  f32 STEP;
  s32 TICKS;
  // the picture of the title, NULL once it has left the screen
  struct T_80109490 *WINDOW;
  struct ResFixHdr *TEXTURE;
  // the one that is shown now, from 5 to 1
  s8 RANK;
  u8 PAD55[0x3];
  // its pictures and those of the one before it, by the lowest bit of the rank
  IndividualWarRecordPair PAIRS[2];
} IndividualWarRecordWork;

PROC_VIEW(IndividualWarRecordProc, IndividualWarRecordWork)
PORT_LAYOUT(IndividualWarRecordWorkLayout,
  sizeof(WarRecordNode) == 0x10 &&
  PORT_OFFSET(IndividualWarRecordProc, W.LIST.COUNT) == 0x30 &&
  PORT_OFFSET(IndividualWarRecordProc, W.LIST.END) == 0x34 &&
  PORT_OFFSET(IndividualWarRecordProc, W.LIST.END.NEXT) == 0x38 &&
  PORT_OFFSET(IndividualWarRecordProc, W.SCROLL) == 0x3c &&
  PORT_OFFSET(IndividualWarRecordProc, W.TOTAL) == 0x40 &&
  PORT_OFFSET(IndividualWarRecordProc, W.STEP) == 0x44 &&
  PORT_OFFSET(IndividualWarRecordProc, W.TICKS) == 0x48 &&
  PORT_OFFSET(IndividualWarRecordProc, W.WINDOW) == 0x4c &&
  PORT_OFFSET(IndividualWarRecordProc, W.TEXTURE) == 0x50 &&
  PORT_OFFSET(IndividualWarRecordProc, W.RANK) == 0x54 &&
  PORT_OFFSET(IndividualWarRecordProc, W.PAIRS) == 0x58)

static inline WarRecordNode *war_record_end(IndividualWarRecordList *LIST) {
  return (WarRecordNode *)&LIST->END;
}

#endif
