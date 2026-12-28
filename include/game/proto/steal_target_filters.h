#ifndef GAME_PROTO_STEAL_TARGET_FILTERS_H
#define GAME_PROTO_STEAL_TARGET_FILTERS_H

#include "game/ai/steal_target_predicate.h"

struct StealTargetVisitor;

PORT_C_BEGIN
s32 AiTargetIsOtherClass(Unit802BB9C4 *TARGET);
s32 AiTargetIsRowClass(Unit802BB9C4 *TARGET);
s32 AiTargetIsOtherPerson(Unit802BB9C4 *TARGET);
s32 AiTargetIsRowPerson(Unit802BB9C4 *TARGET);
s32 AiTargetIsUnlisted(Unit802BB9C4 *TARGET);
s32 AiTargetIsListed(Unit802BB9C4 *TARGET);
s32 AiTargetIsEnemy(Unit802BB9C4 *TARGET);
s32 AiTargetIsSameArmy(Unit802BB9C4 *TARGET);
u8 AiStealFromReached(Unit802BB9C4 *THIEF, StealTargetPredicate FILTER);
u8 AiSteal(Unit802BB9C4 *THIEF, StealTargetPredicate FILTER);
void AiStealListTargets(Unit802BB9C4 *UNIT, StealTargetPredicate PREDICATE);
void AiStealVisitUnit(struct StealTargetVisitor *VISITOR, Unit802BB9C4 *TARGET);
void AiStealVisitTile(struct StealTargetVisitor *VISITOR, s8 X, s8 Y);
PORT_C_END

#endif
