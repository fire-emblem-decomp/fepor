#ifndef INCLUDE_GAME_PROTO_SKILL_CAN_LEARN_H
#define INCLUDE_GAME_PROTO_SKILL_CAN_LEARN_H

#include "game/unit/unit_record.h"
#include "game/system/database_tables.h"

PORT_C_BEGIN
s32 SkillCanLearn(Tbl80375488 *SKILL, Unit802BB9C4 *UNIT);
PORT_C_END

#endif
