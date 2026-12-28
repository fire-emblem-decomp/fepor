#ifndef GAME_STEAL_TARGET_PREDICATE_H
#define GAME_STEAL_TARGET_PREDICATE_H

#include "game/unit/unit_record.h"

typedef s32 (*StealTargetPredicate)(Unit802BB9C4 *);

PORT_C_BEGIN
void port_steal_targets(Unit802BB9C4 *UNIT, StealTargetPredicate PREDICATE);
PORT_C_END

#endif
