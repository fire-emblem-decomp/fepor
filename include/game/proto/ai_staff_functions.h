#ifndef GAME_PROTO_AI_STAFF_FUNCTIONS_H
#define GAME_PROTO_AI_STAFF_FUNCTIONS_H
#include "game/ai/steal_target_predicate.h"

#include "game/unit/unit_record.h"

PORT_C_BEGIN
u8 AiRodLive(Unit802BB9C4 *UNIT, s32 STAFF_SLOT, StealTargetPredicate FILTER);
u8 AiRodRelive(Unit802BB9C4 *UNIT, s32 INDEX, StealTargetPredicate FILTER);
u8 AiRodRecover(Unit802BB9C4 *UNIT, s32 INDEX, StealTargetPredicate FILTER);
u8 AiRodRest(Unit802BB9C4 *UNIT, s32 STAFF_SLOT, StealTargetPredicate FILTER);
u8 AiRodSilence(Unit802BB9C4 *UNIT, s32 STAFF_SLOT, StealTargetPredicate FILTER);
u8 AiRodBerserk(Unit802BB9C4 *UNIT, s32 INDEX, StealTargetPredicate FILTER);
u8 AiRodWarp(Unit802BB9C4 *UNIT, s32 STAFF_SLOT, StealTargetPredicate FILTER);
u8 AiRodRescue(Unit802BB9C4 *UNIT, s32 INDEX, StealTargetPredicate FILTER);
u8 AiRodMshield(Unit802BB9C4 *UNIT, s32 STAFF_SLOT, StealTargetPredicate FILTER);
PORT_C_END

#endif
