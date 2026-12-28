// flat c view of the V8029B91C window scroll bar of window_scrollbar.h (address-based name), for the units that build
// one through its constructor function and set its style word. the units that read these objects store the vtable
// pointer by hand, so this is not the class
#ifndef GAME_SKILL_SCROLL_BAR_H
#define GAME_SKILL_SCROLL_BAR_H
#include "game/menu/window_record.h"

typedef struct Win8029B91C {
  Win8029C298 BASE;
  s16 F3C, F3E, F40;
  s32 F44, STYLE;
  u8 F4C[0x28], F74[0x28];
} Win8029B91C;

PORT_LAYOUT(Win8029B91CSizeCheck, sizeof(Win8029B91C) == 0x9C)
PORT_LAYOUT(Win8029B91CStyle, PORT_OFFSET(Win8029B91C, STYLE) == 0x48)
#endif
