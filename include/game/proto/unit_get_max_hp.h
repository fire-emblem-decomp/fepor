// a function with a header of its own, as other files declare it another way or have types it needs, see tools/proto_apart.tsv
// (kept by tools/proto_regroup.py)
#ifndef INCLUDE_GAME_PROTO_UNIT_GET_MAX_HP_H
#define INCLUDE_GAME_PROTO_UNIT_GET_MAX_HP_H
#include "m2c/port.h"
#include "game/unit/unit_record.h"
#ifdef __cplusplus
extern "C" {
#endif
s8 UnitGetMaxHP(Unit802BB9C4 *UNIT);
#ifdef __cplusplus
}
#endif
#endif
