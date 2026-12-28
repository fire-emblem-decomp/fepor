// what the forge changed about a weapon. the 48 records are in FORGE_RECORDS_TABLE, a slot has the number of its record in FORGED,
// counted from 1, and 0 when nothing is changed
#ifndef GAME_FORGE_RECORD_H
#define GAME_FORGE_RECORD_H

#include "game/gxcolor.h"

#define FORGE_RECORDS 48
// the letters of a name with the 0 at its end
#define FORGE_NAME_SIZE 15

typedef struct ForgeRecord {
  u8 USED;
  // empty when the weapon keeps its own name
  char NAME[FORGE_NAME_SIZE];
  // the changes, a step of CRITICAL is 3 percent and one of WEIGHT takes 1 off (ItemGetCritical, ItemGetWeight)
  s8 MIGHT;
  s8 HIT;
  s8 CRITICAL;
  s8 WEIGHT;
  // the light behind the swung weapon, grey when it wasn't picked
  GXColor COLOR;
} ForgeRecord;
PORT_LAYOUT(ForgeRecordLayout, sizeof(ForgeRecord) == 0x18 && PORT_OFFSET(ForgeRecord, MIGHT) == 0x10 &&
  PORT_OFFSET(ForgeRecord, COLOR) == 0x14)

// gives a record back
static inline void forge_reset(ForgeRecord *RECORD) {
  RECORD->USED = 0;
  RECORD->NAME[0] = 0;
  RECORD->WEIGHT = 0;
  RECORD->CRITICAL = 0;
  RECORD->HIT = 0;
  RECORD->MIGHT = 0;
  RECORD->COLOR.b = 0x80;
  RECORD->COLOR.g = 0x80;
  RECORD->COLOR.r = 0x80;
  RECORD->COLOR.a = 0xFF;
}

static inline u8 forge_changes_nothing(const ForgeRecord *RECORD) {
  return RECORD->NAME[0] == 0 && RECORD->MIGHT == 0 && RECORD->HIT == 0 && RECORD->CRITICAL == 0 && RECORD->WEIGHT == 0 &&
      RECORD->COLOR.r == 0x80 && RECORD->COLOR.g == 0x80 && RECORD->COLOR.b == 0x80 && RECORD->COLOR.a == 0xFF;
}

// what a slot keeps in FORGED after its record changed: the number, or 0 when nothing is left of the changes
static inline s32 forge_number_after_change(ForgeRecord *RECORDS, s32 NUMBER) {
  if (forge_changes_nothing(&RECORDS[NUMBER - 1])) {
    forge_reset(&RECORDS[NUMBER - 1]);
    return 0;
  }
  return NUMBER;
}

#endif
