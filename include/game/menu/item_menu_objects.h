#ifndef GAME_ITEM_MENU_OBJECTS_H
#define GAME_ITEM_MENU_OBJECTS_H

// 8 byte static object in .sbss: a name or table pointer and a vtable pointer that the
// constructor chain overwrites step by step
#include "game/menu/vt_obj.h"
#if !defined(__MWERKS__) && defined(__cplusplus)
#include "game/menu/item_menu_class_functions.h"
#endif

#if !defined(__MWERKS__) && !defined(__cplusplus)
typedef struct Menu80290490 Menu80290490;
typedef struct Menu802903B0 Menu802903B0;
#endif

PORT_C_BEGIN
#if defined(__MWERKS__) || !defined(__cplusplus)
extern VtObj lbl_803756DC;
#else
// the command menu is an object of the class of its native table
extern Menu80292014 lbl_803756DC;
#endif
#ifndef __MWERKS__
extern Menu80290490 lbl_8031C600;
extern Menu802903B0 lbl_8031C630;
#if defined(__cplusplus)
extern Menu80291B0C lbl_8031C640;
#else
extern VtObj lbl_8031C640;
#endif
#endif
#if defined(__MWERKS__) || !defined(__cplusplus)
extern VtObj lbl_80375704;
#else
extern Menu802905FC lbl_80375704;
#endif
PORT_C_END

#endif
