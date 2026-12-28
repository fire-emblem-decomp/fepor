#ifndef GAME_AI_SKILL_ACTIONS_H
#define GAME_AI_SKILL_ACTIONS_H
#include "game/ai/steal_target_predicate.h"
#include "game/unit/unit_record.h"

// the skills a unit that decides on its own can use as an action, with what it does then. fn is NULL in the last one
typedef struct AiSkillEntry802A13A0 {
  s32 id;
  u8 (*fn)(Unit802BB9C4 *, StealTargetPredicate);
} AiSkillEntry802A13A0;

PORT_C_BEGIN
extern AiSkillEntry802A13A0 AiSkillActions[];
PORT_C_END
#endif
