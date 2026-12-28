// a row of the guide's menu: a lesson of TUT_DATA (tut_data.bin), or one of the headings between two groups of them
#ifndef GAME_TUTORIAL_ENTRIES_H
#define GAME_TUTORIAL_ENTRIES_H
#include "m2c/port.h"

#define TUTORIAL_HEADING -1

// the file is big-endian, so its slots are read through PORT_BPTR and PORT_BWORD
typedef struct TutorialEntry {
  // the number of the lesson, or TUTORIAL_HEADING
  s8 LESSON;
  // the three things the rows can be grouped by. their names are in TUT_CATEGORY, TUT_CHAPTER and TUT_INITIAL
  s8 CATEGORY;
  s8 CHAPTER;
  // the place of the lesson in the order of the alphabet
  s8 ORDER;
  s8 INITIAL;
  // for each difficulty, whether the lesson is there from the start (BMNewGame)
  u8 FLAGS[4];
  u8 PAD9[3];
  PORT_BP32(char) TITLE;
  // the event script of the lesson and the function in it
  PORT_BP32(void) SCRIPT;
  PORT_BP32(void) FUNCTION;
} TutorialEntry;
PORT_DISC_CHECK(sizeof(TutorialEntry) == 0x18 && PORT_OFFSET(TutorialEntry, TITLE) == 0xC)

PORT_C_BEGIN
extern TutorialEntry TUTORIAL_HEADINGS[24];
PORT_C_END
#endif
