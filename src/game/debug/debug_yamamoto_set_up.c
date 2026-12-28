// sets up a row of the debug menu, the menu it opens and the one row of that menu, the face test
#include "m2c/m2c_prelude.h"
#ifdef __MWERKS__
#include "game/debug/menu_options.h"
#include "game/visitor_and_preview_vtbl.h"
#include "game/menu/menu_vtables.h"
#include "game/debug/debug_yamamoto_object.h"

extern u8 lbl_80296568[];
extern u8 lbl_802965BC[];
#include "game/debug/debug_yamamoto_items.h"
extern void *lbl_80375A68;
extern void *lbl_80375A74;

void DebugYamamotoSetUp(void) {
  lbl_80375A68 = VTABLE_ADDRESS_8028EBE0(lbl_802965BC);
  lbl_80375A6C.vt = MENU_VTABLE8028E500(__vt__9V8028E500);
  lbl_80375A6C.name = lbl_803750C8;
  lbl_80375A74 = VTABLE_ADDRESS_8028EBE0(lbl_80296568);
}
#else
#pragma cplusplus on
#include "game/debug/menu_options.h"
#include "game/debug/debug_menu_items.h"
#include "game/debug/debug_yamamoto_items.h"

PORT_C_BEGIN
u8 *DebugYamamotoLabel(void);
s32 DebugYamamotoPick(struct Item80296568 *SELF, Proc802B0BB8 *MENU);
char *DebugFaceTestLabel(void);
s32 DebugFaceTestPick(struct Item802965BC *SELF, Proc802B0BB8 *MENU);
PORT_C_END

class Item80296568 : public Item802905A8 {
public:
  char *v1() override { return reinterpret_cast<char *>(DebugYamamotoLabel()); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugYamamotoPick(this, process_of(CTL)); }
};

class Item802965BC : public Item8028E4B4 {
public:
  char *v1() override { return DebugFaceTestLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugFaceTestPick(this, process_of(CTL)); }
};

PORT_C_BEGIN
Item802965BC lbl_80375A68;
Item80296568 lbl_80375A74;
Menu8028E500 lbl_80375A6C;
PORT_C_END

PORT_C_ENTRY void DebugYamamotoSetUp(void) {
  lbl_80375A6C.LIST = lbl_803750C8;
}

PORT_C_ENTRY void port_open_face_menu(Proc802B0BB8 *PARENT) {
  port_menu_open(&lbl_80375A6C, PARENT, 0);
}
#endif

// its .ctors entry belongs to this unit
PORT_CTOR_ENTRY static void *const DebugYamamotoSetUp__ctor = (void *)DebugYamamotoSetUp;
