// the functions of src/game/item that have a file of their own and are called from others (kept by tools/proto_regroup.py)
// not in item_functions.h because some file declares one another way or has other types, see tools/proto_apart.tsv
#ifndef INCLUDE_GAME_PROTO_ITEM_FUNCTIONS_APART_H
#define INCLUDE_GAME_PROTO_ITEM_FUNCTIONS_APART_H
#include "m2c/port.h"
#include "game/item/item_slot.h"
#ifdef __cplusplus
extern "C" {
#endif
s32 ItemSlotSetItem(ItemSlot *SLOT, void *ITEM);
s32 ConvoyGetCount(ItemSlot *CONVOY);
#ifdef __cplusplus
}
#endif
#endif
