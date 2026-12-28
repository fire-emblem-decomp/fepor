// the item picker window read by BagOutfitSetUnit, BagShopSetUnit, BagSetUnit and the slot searches: the selected slot,
// the unit whose inventory it shows, the mode and a mask of the two slot rows that can be picked. it is the
// window class V8029DCD8, the mwcc c units read it through a record with the same member names
#ifndef GAME_BAG_MENU_H
#define GAME_BAG_MENU_H
#include "game/unit/unit_record.h"
#ifdef __MWERKS__
typedef struct ItemMenu80164998 {
  u8 pad0[0x4C];
  s16 SELECTED;
  u8 pad4E[0xA];
  Unit802BB9C4 *UNIT;
  s32 TAKES_EMPTY;
  s32 HALVES;
} ItemMenu80164998;
#else
struct V8029DCD8;
typedef struct V8029DCD8 ItemMenu80164998;
#endif
#endif
