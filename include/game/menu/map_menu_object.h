// the 8-byte object at MapMenuModel: a data pointer and a vtable pointer, built by MapMenuStaticInit.
// the sibling objects lbl_80375650 and lbl_80375658 have the same layout
#ifndef GAME_MAP_MENU_OBJECT_H
#define GAME_MAP_MENU_OBJECT_H
#ifdef __MWERKS__
#include "game/menu/vt_obj.h"

PORT_C_BEGIN
extern VtObj MapMenuModel;
PORT_C_END
#else
#include "game/menu/menu_model.h"

// the system menu of the map is an object of the class of its native table
PORT_C_BEGIN
extern Menu8029051C MapMenuModel;
PORT_C_END
#endif
#endif
