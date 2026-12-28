#ifndef GAME_AI_THREATS_H
#define GAME_AI_THREATS_H

#include "game/unit/unit_record.h"

typedef struct BattleEntry803355E0 {
  Unit802BB9C4 *UNIT;
  s8 A;
  s8 B;
  u8 VA;
  u8 VB;
} BattleEntry803355E0;

PORT_C_BEGIN
extern BattleEntry803355E0 AiThreats[];
extern BattleEntry803355E0 *AiThreatNext;
PORT_C_END

#endif
