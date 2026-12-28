#include "m2c/m2c_prelude.h"
#ifdef __MWERKS__
#include "game/visitor_and_preview_vtbl.h"

#ifdef __MWERKS__
extern u8 lbl_80296518[];
#endif
#include "game/menu/map_menu_items.h"

void DebugNoneSetUp(void) {
  lbl_80375A60 = VTABLE_ADDRESS_8028EBE0(lbl_80296518);
}

#else
#pragma cplusplus on
#include "game/menu/menu_model.h"

// a row of the debug menu that says "None"
PORT_C_BEGIN
char *DebugNoneLabel(void);
s32 DebugNonePick(void);
PORT_C_END

class Item80296518 : public Item8028E4B4 {
public:
  char *v1() MENU_OVERRIDE { return DebugNoneLabel(); }
  s32 v9(MenuProc *, MenuItemProc *) MENU_OVERRIDE { return DebugNonePick(); }
};

PORT_C_BEGIN
Item80296518 lbl_80375A60;
PORT_C_END

PORT_C_ENTRY void DebugNoneSetUp(void) {}
#endif

// its .ctors entry belongs to this unit
PORT_CTOR_ENTRY static void *const DebugNoneSetUp__ctor = (void *)DebugNoneSetUp;
