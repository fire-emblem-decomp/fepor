#include "m2c/m2c_prelude.h"

typedef struct { u8 KIND; s16 VALUE; } LogEvent;
// the log of a battle with the byte after it, which says whose turn to strike it is
typedef struct {
  s16 POSITION;
  s16 GROUP_FIRST;
  LogEvent EVENTS[0xff];
  // the event a group of events began with, until the length of the group is known
  s32 OPEN_GROUP;
  u8 STRIKER;
} BattleLogAndStriker;

// empties the log of a battle
void BattleLogClear(BattleLogAndStriker *LOG) {
  LogEvent *FIRST;
  LOG->STRIKER = 0;
  LOG->POSITION = 0;
  LOG->GROUP_FIRST = 0;
  LOG->OPEN_GROUP = 0;
  FIRST = &LOG->EVENTS[LOG->POSITION];
  FIRST->KIND = 0;
  FIRST->VALUE = 0;
}
