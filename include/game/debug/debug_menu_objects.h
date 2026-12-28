#ifndef GAME_DEBUG_MENU_OBJECTS_H
#define GAME_DEBUG_MENU_OBJECTS_H

// 8-byte objects built by the V8028E500 constructor chains in DebugMenuSetUp: name pointer, then vtable.
// the objects declared here are all 8-byte .sbss slots
#include "game/menu/vt_obj.h"

PORT_LAYOUT(OptionMenuNativeLayout, sizeof(VtObj) == 8 &&
  PORT_OFFSET(VtObj, name) == 0 && PORT_OFFSET(VtObj, vt) == 4)

#ifdef __MWERKS__
PORT_C_BEGIN
extern VtObj lbl_80375A50;
extern VtObj lbl_803757E0;
PORT_C_END
PORT_C_BEGIN
extern VtObj lbl_803757F0;
PORT_C_END
PORT_C_BEGIN
extern VtObj lbl_80375818;
PORT_C_END
PORT_C_BEGIN
extern VtObj lbl_8037582C;
PORT_C_END
PORT_C_BEGIN
extern VtObj lbl_80375844;
PORT_C_END
PORT_C_BEGIN
extern VtObj lbl_80375850;
PORT_C_END
PORT_C_BEGIN
extern VtObj lbl_80375898;
PORT_C_END
PORT_C_BEGIN
extern VtObj lbl_803758A0;
PORT_C_END
PORT_C_BEGIN
extern VtObj lbl_803758AC;
PORT_C_END
PORT_C_BEGIN
extern VtObj lbl_803758B4;
PORT_C_END
PORT_C_BEGIN
extern VtObj lbl_803758C4;
PORT_C_END
PORT_C_BEGIN
extern VtObj lbl_803758D4;
PORT_C_END
PORT_C_BEGIN
extern VtObj lbl_803758E0;
PORT_C_END
PORT_C_BEGIN
extern VtObj lbl_803758F0;
PORT_C_END
PORT_C_BEGIN
extern VtObj lbl_80375928;
PORT_C_END
PORT_C_BEGIN
extern VtObj lbl_80375938;
PORT_C_END
PORT_C_BEGIN
extern VtObj lbl_8037596C;
PORT_C_END
PORT_C_BEGIN
extern VtObj lbl_8037599C;
PORT_C_END
PORT_C_BEGIN
extern VtObj lbl_803759C0;
PORT_C_END
PORT_C_BEGIN
extern VtObj lbl_80375A04;
PORT_C_END
#else
#include "game/debug/menu_options.h"
#endif
#endif
