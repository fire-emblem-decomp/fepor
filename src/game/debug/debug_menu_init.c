#include "m2c/m2c_prelude.h"
#include "game/menu/menu_vtables.h"
#include "game/debug/debug_menu_items.h"
#ifdef __MWERKS__
#include "game/debug/debug_page_objects.h"
#include "game/debug/menu_options.h"
extern u8 lbl_8029B428[];
extern u8 lbl_8029B448[];
extern u8 lbl_8029B49C[];
extern u8 lbl_8029B524[];
extern u8 lbl_8029B570[];
extern u8 lbl_8029B5BC[];
extern u8 lbl_8029B608[];
extern u8 lbl_8029B654[];
extern u8 lbl_8029B6A0[];
extern u8 lbl_8029B6EC[];
#include "game/menu/map_menu_items.h"
#else
#pragma cplusplus on
#include "game/menu/menu_model.h"
PORT_C_BEGIN
u8 *DebugTestLabel(void);
u8 *DebugTestHelp(void);
s32 DebugTestState(void);
s32 DebugTestPick(void);
u8 *DebugPlaceNameLabel(void);
u8 *DebugPlaceNameHelp(void);
s32 DebugPlaceNameState(void);
s32 DebugPlaceNamePick(void);
u8 *DebugThreeItemDialogLabel(void);
u8 *DebugThreeItemDialogHelp(void);
s32 DebugThreeItemDialogState(void);
s32 DebugThreeItemDialogPick(void);
u8 *DebugTwoItemDialogLabel(void);
u8 *DebugTwoItemDialogHelp(void);
s32 DebugTwoItemDialogState(void);
s32 DebugTwoItemDialogPick(void);
u8 *DebugTutorialDialogLabel(void);
u8 *DebugTutorialDialogHelp(void);
s32 DebugTutorialDialogState(void);
s32 DebugTutorialDialogPick(void);
u8 *DebugGlossaryLabel(void);
u8 *DebugGlossaryHelp(void);
s32 DebugGlossaryState(void);
s32 DebugGlossaryPick(void);
u8 *DebugExtraFlagsLabel(void);
u8 *DebugExtraFlagsHelp(void);
s32 DebugExtraFlagsState(void);
s32 DebugSetExtraFlags(void);
u8 *DebugMurakamiLabel(void);
u8 *DebugMurakamiHelp(void);
s32 DebugMenuOpen(void *, Proc802B0BB8 *);
PORT_C_END

template<u8 *(*LABEL)(), u8 *(*HELP)(), s32 (*STATE)(), s32 (*ACTION)()>
class DebugItem : public Item8028E4B4 {
public:
  char *v1() MENU_OVERRIDE { return reinterpret_cast<char *>(LABEL()); }
  char *v2() MENU_OVERRIDE { return reinterpret_cast<char *>(HELP()); }
  s32 v6() MENU_OVERRIDE { return STATE(); }
  s32 v9(MenuProc *, MenuItemProc *) MENU_OVERRIDE { return ACTION(); }
};

typedef DebugItem<DebugExtraFlagsLabel, DebugExtraFlagsHelp, DebugExtraFlagsState, DebugSetExtraFlags> Item8029B6EC;
typedef DebugItem<DebugGlossaryLabel, DebugGlossaryHelp, DebugGlossaryState, DebugGlossaryPick> Item8029B6A0;
typedef DebugItem<DebugTutorialDialogLabel, DebugTutorialDialogHelp, DebugTutorialDialogState, DebugTutorialDialogPick> Item8029B654;
typedef DebugItem<DebugTwoItemDialogLabel, DebugTwoItemDialogHelp, DebugTwoItemDialogState, DebugTwoItemDialogPick> Item8029B608;
typedef DebugItem<DebugThreeItemDialogLabel, DebugThreeItemDialogHelp, DebugThreeItemDialogState, DebugThreeItemDialogPick> Item8029B5BC;
typedef DebugItem<DebugPlaceNameLabel, DebugPlaceNameHelp, DebugPlaceNameState, DebugPlaceNamePick> Item8029B570;
typedef DebugItem<DebugTestLabel, DebugTestHelp, DebugTestState, DebugTestPick> Item8029B524;
PORT_LAYOUT(DebugItemSize, sizeof(Item8029B524) == 4)

class Item8029B448 : public Item802905A8 {
public:
  char *v1() MENU_OVERRIDE { return reinterpret_cast<char *>(DebugMurakamiLabel()); }
  char *v2() MENU_OVERRIDE { return reinterpret_cast<char *>(DebugMurakamiHelp()); }
  s32 v9(MenuProc *MENU, MenuItemProc *) MENU_OVERRIDE {
    return DebugMenuOpen(this, process_of(MENU));
  }
};
PORT_C_BEGIN
Item8029B6EC lbl_80375D58;
Item8029B6A0 lbl_80375D5C;
Item8029B654 lbl_80375D60;
Item8029B608 lbl_80375D64;
Item8029B5BC lbl_80375D68;
Item8029B570 lbl_80375D6C;
Item8029B524 lbl_80375D70;
Menu8028E500 lbl_80375D74;
Item8029B448 lbl_80375D7C;
PORT_C_END
#endif

// makes the debug menu "Murakami" and its items: turn on all extra flags, glossary, the three dialogs, location name and
// test
PORT_C_ENTRY void DebugMenuInit(void) {
#ifdef __MWERKS__
  lbl_80375D58 = MENU_VTABLE8028E500(lbl_8029B6EC);
  lbl_80375D5C = MENU_VTABLE8028E500(lbl_8029B6A0);
  lbl_80375D60 = MENU_VTABLE8028E500(lbl_8029B654);
  lbl_80375D64 = MENU_VTABLE8028E500(lbl_8029B608);
  lbl_80375D68 = MENU_VTABLE8028E500(lbl_8029B5BC);
  lbl_80375D6C = MENU_VTABLE8028E500(lbl_8029B570);
  lbl_80375D70 = MENU_VTABLE8028E500(lbl_8029B524);
  lbl_80375D74.vt = MENU_VTABLE8028E500(__vt__9V8028E500);
  lbl_80375D74.name = lbl_8029B428;
  lbl_80375D74.vt = MENU_VTABLE8028E500(lbl_8029B49C);
  lbl_80375D7C = MENU_VTABLE8028E500(lbl_8029B448);
#else
  lbl_80375D74.LIST = lbl_8029B428;
#endif
}

// its .ctors entry belongs to this unit
PORT_CTOR_ENTRY static void *const DebugMenuInit__ctor = (void *)DebugMenuInit;
