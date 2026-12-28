#ifndef GAME_DEBUG_PAGE_OBJECTS_H
#define GAME_DEBUG_PAGE_OBJECTS_H

// 8 byte object in .sbss, built by the static initialiser in DebugMenuInit. the second word is a
// vtable pointer (written as a vtable symbol, then replaced), the first word is unknown
#include "game/menu/vt_obj.h"

PORT_C_BEGIN
extern void *lbl_80375D58;
extern void *lbl_80375D5C;
extern void *lbl_80375D60;
extern void *lbl_80375D64;
extern void *lbl_80375D68;
extern void *lbl_80375D6C;
extern void *lbl_80375D70;
extern VtObj lbl_80375D74;
PORT_C_END

#endif
