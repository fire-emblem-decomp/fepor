// the record the BattleLogReadGrowth family reads and writes (address-based name, moved from the private view in battle_log_read_growth.c as it was)
#ifndef GAME_BATTLE_GAINS_H
#define GAME_BATTLE_GAINS_H
#include "game/unit/unit_record.h"
typedef struct {
  Unit802BB9C4 *u;
  s16 f4;
  s16 f6;
  s8 f8;
  u8 pad9;
  s8 GAINS[10];
} Rec801B9630;
PORT_LAYOUT(Rec801B9630_layout, sizeof(Rec801B9630) == 0x14 && PORT_OFFSET(Rec801B9630, GAINS) == 0xA)
#endif
