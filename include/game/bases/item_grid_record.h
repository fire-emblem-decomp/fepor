// flat c view of the Ctor8017B60C window (address-based name): the Win8029C270 base (V8029C298 fields, then the list at 0x3C), then
// the fields set by __ct__12Ctor8017B60CFlllll. SecondhandGridConstruct and ItemListConstruct build derived windows on it and store their own
// vtable pointer by hand
#ifndef GAME_ITEM_GRID_RECORD_H
#define GAME_ITEM_GRID_RECORD_H
#include "game/menu/list_window_record.h"
#include "game/menu/window_point.h"

typedef struct Win8017B60C {
  Win8029C270 BASE;
  s32 F48;
  u8 SHOW_CURSOR, SHOW_MARKED;
  u8 PAD4E[0x7C - 0x4E];
  union {
    struct { s16 F7C, F7E; };
    Pt8014071C CURSOR;
  };
  s16 VISIBLE_ROWS;
  f32 SCROLL_LEFT;
  s16 ITEMS_X, ITEMS_Y, F8C, F8E;
  u8 F90[0xC * 0xB];
  u8 PAD114[8];
  s32 F11C;
  u8 (*F120)(s32 **, sptr);
} Win8017B60C;

PORT_LAYOUT(Win8017B60CSizeCheck, sizeof(Win8017B60C) == 0x124)
#endif
