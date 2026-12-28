#ifndef GAME_DEBUG_YAMAMOTO_ITEMS_H
#define GAME_DEBUG_YAMAMOTO_ITEMS_H

#ifdef __MWERKS__
extern u8 lbl_803750C8[8];
#else
#include "game/menu/menu_item_work.h"
PORT_C_BEGIN
extern Item8028E4B4 *lbl_803750C8[2];
PORT_C_END
#endif
#endif
