// a function with a header of its own, as other files declare it another way or have types it needs, see tools/proto_apart.tsv
// (kept by tools/proto_regroup.py)
#ifndef INCLUDE_GAME_PROTO_UNIT_TST_SKILL_H
#define INCLUDE_GAME_PROTO_UNIT_TST_SKILL_H
#include "m2c/port.h"
#ifdef __cplusplus
extern "C" {
#endif
u8 UnitTstSkill(void *BITS, u8 SKILL);
#ifdef __cplusplus
}
#endif
#endif
