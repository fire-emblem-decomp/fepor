// the base scroll bar vtable at 0x8028FB10 in .data (two header words, six index slots, the dispose slot), defined in
// gfx_tools.c and stored by its constructor and dispose. the derived table is SOUND_ROOM_BAR_TABLE
#ifndef GAME_SCROLL_BAR_VTBL_H
#define GAME_SCROLL_BAR_VTBL_H

#include "game/gfx/scroll_bar.h"
PORT_C_BEGIN
extern const ScrollBarBaseTable lbl_8028FB10;
PORT_C_END

#endif
