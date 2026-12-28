// a function with a header of its own, as other files declare it another way or have types it needs, see tools/proto_apart.tsv
// (kept by tools/proto_regroup.py)
#ifndef INCLUDE_GAME_PROTO_UNIT_CAN_USE_IT_H
#define INCLUDE_GAME_PROTO_UNIT_CAN_USE_IT_H
#include "m2c/port.h"
#include "game/item/item_record.h"
#ifdef __cplusplus
extern "C" {
#endif
u8 UnitCanUseIt(u8 *UNIT, ItemRec *ITEM);
#ifdef __cplusplus
}
#endif
#endif
