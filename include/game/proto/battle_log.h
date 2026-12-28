#ifndef GAME_PROTO_BATTLE_LOG_H
#define GAME_PROTO_BATTLE_LOG_H

#include "game/battle/battle_record.h"

PORT_C_BEGIN
void BattleGiveActionExp(Battle8033AEAC *BATTLE, u8 EXP);
void BattleChangeUserHP(Battle8033AEAC *BATTLE, s32 CHANGE);
void BattleChangeTargetHP(Battle8033AEAC *BATTLE, s8 CHANGE);
PORT_C_END

#endif
