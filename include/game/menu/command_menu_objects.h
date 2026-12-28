#ifndef GAME_COMMAND_MENU_OBJECTS_H
#define GAME_COMMAND_MENU_OBJECTS_H

#include "m2c/m2c_prelude.h"
#ifndef __MWERKS__
#include "game/menu/vt_obj.h"
#ifdef __cplusplus
#include "game/menu/menu_model.h"
#endif
#endif

PORT_C_BEGIN
#ifdef __MWERKS__
extern uptr lbl_8031C64C[3];
#elif defined(__cplusplus)
// the seize menu is an object of the class of its native table
extern Menu80291980 lbl_8031C64C;
#else
extern VtObj lbl_8031C64C;
#endif
#ifdef __MWERKS__
extern uptr lbl_8031C658[3];
extern uptr lbl_8031C664[3];
extern uptr lbl_8031C670[3];
extern uptr lbl_8031C6B4[3];
#endif
PORT_C_END

#endif
