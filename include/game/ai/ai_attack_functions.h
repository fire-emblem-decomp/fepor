#ifndef GAME_AI_ATTACK_FUNCTIONS_H
#define GAME_AI_ATTACK_FUNCTIONS_H
#include "game/ai/steal_target_predicate.h"

#include "game/ai/ai_siege_target.h"

PORT_C_BEGIN
s32 AiSiegeTry(Unit802BB9C4 *UNIT, AiSiegeTarget *TARGET);
s32 AiSiegeScore(Unit802BB9C4 *UNIT, AiSiegeTarget *TARGET);
void AiScoreShooter(Unit802BB9C4 *UNIT, AiSiegeTarget *TARGET);
s32 AiTryOwnWeapon(Unit802BB9C4 *UNIT, AiSiegeTarget *TARGET);
s32 AiScoreTile(Unit802BB9C4 *UNIT, s32 X, s32 Y, AiSiegeTarget *TARGET);
s32 AiFindNewWeaponTile(Unit802BB9C4 *UNIT, AiSiegeTarget *TARGET);
s32 AiFindRangedTile(Unit802BB9C4 *UNIT, AiSiegeTarget *TARGET);
s32 AiFindMeleeTile(Unit802BB9C4 *UNIT, AiSiegeTarget *TARGET);
s32 AiFindAttackTile(Unit802BB9C4 *UNIT, AiSiegeTarget *TARGET);
s32 AiTryFromTile(Unit802BB9C4 *UNIT, s32 X, s32 Y, AiSiegeTarget *TARGET);
void AiScoreOwnWeapon(Unit802BB9C4 *UNIT, AiSiegeTarget *TARGET);
void AiScoreNewWeapon(Unit802BB9C4 *UNIT, AiSiegeTarget *TARGET);
#ifndef __MWERKS__
u8 AiFindNewWeaponAttack(StealTargetPredicate FILTER, char *NAME, AiSiegeTarget *BEST, s32 FLAG);
#endif
PORT_C_END

#endif
