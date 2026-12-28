#ifndef GAME_PORT_MAP_MENU_H
#define GAME_PORT_MAP_MENU_H

#include "game/menu/menu_model.h"

// the map menu's PC Settings entry, after Options. the page opens over the menu, which waits behind it on the same entry

#ifdef FEPOR_RUNTIME
// the menu's items: ORIGINAL, a list that ends in null, or a copy of it with the entry when the menus show PC Settings
extern "C" Item8028E4B4 *const *fepor_map_menu_items(Item8028E4B4 *const *ORIGINAL);
#define PORT_MAP_MENU_ITEMS(LIST) fepor_map_menu_items(LIST)
#else
#define PORT_MAP_MENU_ITEMS(LIST) LIST
#endif

#endif
