#include "m2c/m2c_prelude.h"
#include "game/menu/menu_model_cxx.h"
#include "game/proto/unit_action.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_get_max_hp.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/unit_motion.h"
#include "game/proto/popup.h"
#include "game/proto/item.h"
#include "game/proto/item_functions.h"
#include "game/proto/unit_functions_apart.h"
#include "game/bases/item_list_last_tab.h"
#include "game/menu/framed_menu_vtbl.h"
#include "game/bases/help_line_vtbl.h"
#include "game/native_vtbl.h"
#include "game/menu/menu_item_at.h"
#include "game/proto/window_find.h"
#pragma push
#pragma cplusplus on
#include "game/menu/menu_prompts.h"
#pragma pop
#include "game/proto/window_slides.h"
#ifndef __MWERKS__
#include "game/proto/icon_sheet.h"
#include "game/bases/bases_menu_port.h"
#endif
#include "game/proto/unit_can_use_item.h"
#ifndef __MWERKS__
#include "game/bases/support_unit_window.h"
#endif
#include "game/menu/ref_window_vtbl.h"
#include "game/proto/prompt_new_small.h"
#include "game/system/proc_record.h"
#include "game/unit/unit_record.h"
#include "game/widget_and_panel_vtbl.h"
#include "game/visitor_and_preview_vtbl.h"
#include "game/window_and_item_vtbl.h"
#include "game/menu/menu_vtables.h"
#include "game/menu/framed_menu_classes.h"
#include "game/game_new.h"
#include "game/menu/menu_work.h"
#include "game/menu/menu_item_work.h"
#include "game/bases/bases_work.h"
#include "game/bases/bases_popup_help_work.h"
#include "game/item/item_ids.h"
#include "game/unit/skill_ids.h"
#include "game/unit/unit_ids.h"
#include "game/text/text_colors.h"
#include "game/menu/prompt_menu.h"

#pragma push
#pragma cplusplus on
#include "game/bases/menu_items_bases.h"
#pragma pop

#ifndef __MWERKS__
class Menu8029ED14 : public Menu8029C048 {
public:
  Menu8029ED14(Item8028E4B4 *const *ITEMS);
  void v3(MenuProc *MENU) MENU_OVERRIDE;
  void v4(MenuProc *MENU) MENU_OVERRIDE;
};
class Menu8029EC70 : public Menu8029ED14 {
public:
  Menu8029EC70(Item8028E4B4 *const *ITEMS) : Menu8029ED14(ITEMS) {}
  void v2(MenuProc *MENU) MENU_OVERRIDE;
  void v10(MenuProc *MENU) MENU_OVERRIDE;
};
class Menu8029EE08 : public Menu8029C13C {
public:
  Menu8029EE08(Item8028E4B4 *const *ITEMS);
  void v3(MenuProc *MENU) MENU_OVERRIDE;
  void v4(MenuProc *MENU) MENU_OVERRIDE;
};
class Menu8029F340 : public Menu8029C13C {
public:
  Menu8029F340(Item8028E4B4 *const *ITEMS);
  void v2(MenuProc *MENU) MENU_OVERRIDE;
  void v3(MenuProc *MENU) MENU_OVERRIDE;
  void v5(MenuProc *MENU) MENU_OVERRIDE;
  void v10(MenuProc *MENU) MENU_OVERRIDE;
  void v11(MenuProc *MENU) MENU_OVERRIDE;
  char *v26() MENU_OVERRIDE { return NULL; }
  char *v27() MENU_OVERRIDE { return NULL; }
  void v33(MenuProc *MENU) MENU_OVERRIDE;
  s16 v38() MENU_OVERRIDE { return (v18() - v16() * 2) / 3; }
  virtual s32 v39() { return 0x1c; }
};
class Item8029EDB8 : public Item8029C0EC {
public:
  char *v1() MENU_OVERRIDE;
  char *v2() MENU_OVERRIDE;
  void v8(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
};
class Item8029EEAC : public Item8029C0EC {
public:
  char *v1() MENU_OVERRIDE;
  char *v2() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
};
class Item8029EEFC : public Item8029C0EC {
public:
  char *v1() MENU_OVERRIDE;
  char *v2() MENU_OVERRIDE;
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
};
class Item8029EF4C : public Item8029C0EC {
public:
  char *v1() MENU_OVERRIDE;
  char *v2() MENU_OVERRIDE;
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
};
class Item8029EF9C : public Item8029C0EC {
public:
  char *v1() MENU_OVERRIDE;
  char *v2() MENU_OVERRIDE;
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
};
class Item8029EFEC : public Item8029F26C {
public:
  char *v1() MENU_OVERRIDE;
  char *v2() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
};
class Item8029F03C : public Item8029F26C {
public:
  char *v1() MENU_OVERRIDE;
  char *v2() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
};
class Item8029F08C : public Item8029F26C {
public:
  char *v1() MENU_OVERRIDE;
  char *v2() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
};
class Item8029F0DC : public Item8029F26C {
public:
  char *v1() MENU_OVERRIDE;
  char *v2() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
};
class Item8029F17C : public Item8029F26C {
public:
  char *v1() MENU_OVERRIDE;
  char *v2() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
};
class Item8029F1CC : public Item8029F26C {
public:
  char *v1() MENU_OVERRIDE;
  char *v2() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
};
class Item8029F21C : public Item8029F26C {
public:
  char *v1() MENU_OVERRIDE;
  char *v2() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
};
class Item8029F3E8 : public Item8029F488 {
public:
  char *v1() MENU_OVERRIDE;
  char *v2() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
};
PORT_C_BEGIN
Menu8029C048 *OutfitMenuNew(void);
Menu8029C048 *OutfitMenuNewPreparations(void);
PORT_C_END
#endif

#include "game/bases/outfit_ids.h"
PORT_C_BEGIN
#include "game/proto/proc.h"
#include "game/proto/menu.h"
#include "game/proto/outfit.h"
#include "game/proto/help_window.h"
#include "game/proto/bases_functions.h"
#include "game/proto/bm_state.h"
#include "game/proto/text_functions.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_get_max_hp.h"
#include "game/proto/rect.h"
#include "game/proto/sally.h"
#include "game/proto/ident_base.h"
#include "game/proto/unit_action.h"
#include "game/proto/unit_stats.h"
#include "game/proto/menu_frames.h"
#include "game/proto/trade.h"
#include "game/proto/tex_db.h"
#include "game/proto/unit_summary.h"
#include "game/proto/window_opacity.h"
#include "game/proto/roster.h"
#include "game/proto/sound_manager.h"
#include "game/proto/bases_main.h"
#include "game/proto/secondhand_shop.h"
#include "game/proto/forge.h"
#include "game/proto/auxiliary.h"
#include "game/menu/window_names.h"
#include "game/item/item_record.h"
#include "game/bases/bag_menu.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/bases/outfit_grid_vtbl.h"
#include "game/map/game_state.h"
#include "game/map/mind_record.h"
#include "game/system/pad_record.h"
#include "game/system/game_flags.h"
#include "game/save/system_record.h"
#include "game/menu/help_window_record.h"
#include "game/menu/menu_item_vtbl.h"
#include "game/bases/roster_vtbl.h"
#include "game/battle/battle_record.h"
#include "game/unit/unit_lists.h"
#include "game/item/convoy_items.h"
#include "game/proto/menu_functions.h"
#include "game/proto/menu_functions_apart.h"
#include "game/proto/window_list_destroy.h"
#include "game/proto/shop.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
static void tu_pool_strings(const char **P) {
  P[0] = "\223\372\226{\214\352";
  P[1] = "English";
  P[2] = "German";
  P[3] = "French";
  P[4] = "Spanish";
  P[5] = "Italian";
  P[6] = "Dutch";
  P[7] = "";
  P[8] = "D_";
  P[9] = "F_";
  P[10] = "S_";
  P[11] = "I_";
  P[12] = "_D";
  P[13] = "_F";
  P[14] = "_S";
  P[15] = "_I";
  P[16] = "-";
  P[17] = "C";
  P[18] = "B";
  P[19] = "A";
  P[20] = "\202\310\202\265";
  P[21] = "\203v\203\214\203C\203\204\201[";
  P[22] = "\202b\202o";
  P[23] = "Terminate";
  P[24] = "Skip";
  P[25] = "Opened";
  P[26] = "Mine";
  P[27] = "Fragile";
  P[28] = "Unused";
  P[29] = "Torch";
  P[30] = "Shooter";
  P[31] = "Unused2";
  P[32] = "Pit";
  P[33] = "Rock";
  P[34] = "Tmp";
  P[35] = "DoorOpened";
  P[36] = "RoofOpened";
  P[37] = "TBoxOpened";
  P[38] = "VillageVisited";
  P[39] = "VillageDestroyed";
  P[40] = "FalledPit";
  P[41] = "FalledRock";
  P[42] = "Animated";
  P[43] = "Hide";
  P[44] = "E_BasesPopupHelp";
  P[45] = "BasesOutfitProc";
  P[46] = "AmulMetamorDesc";
  P[47] = "AmulMetamorForTradeDesc";
  P[48] = "ISHOP_ITEMS_Cxx";
  P[49] = "ISHOP_ITEMS_C%02d";
  P[50] = "WSHOP_ITEMS_Cxx";
  P[51] = "WSHOP_ITEMS_C%02d";
  P[52] = "MESS_OUTFIT_IDROP_HELP00";
  P[53] = "MH_IDROP_F01";
  P[54] = "MESS_CONFIRM_ITEMDROP";
  P[55] = "MESS_COMMON_HELP00";
  P[56] = "SFX_SYS_SELECT1";
  P[57] = "SFX_SYS_CANCEL1";
  P[58] = "MESS_OUTFIT_HELP01";
  P[59] = "RID_WAREHOUSE_PLATE";
  P[60] = "MH_YUSO_STORE_F01";
  P[61] = "MH_YUSO_STORE_F02";
  P[62] = "MESS_OUTFIT_YUSO_HELP02";
  P[63] = "MH_YUSO_CHECK_F02";
  P[64] = "MESS_OUTFIT_YUSO_HELP01";
  P[65] = "MESS_OUTFIT_YUSO_HELP01N";
  P[66] = "MESS_OUTFIT_YUSO_HELP00";
  P[67] = "MESS_OUTFIT_SELECTUNIT";
  P[68] = "MESS_CONFIRM_ITEMUSE";
  P[69] = "MESS_OUTFIT_IUSE_HELP00";
  P[70] = "MESS_OUTFIT_SELECTIUSE";
  P[71] = "MH_IUSE_F01";
  P[72] = "SFX_SYS_MISS1";
  P[73] = "SFX_SYS_EQUIP_OFF1";
  P[74] = "MESS_OUTFIT_IDEQUIP_HELP00";
  P[75] = "SFX_SYS_EQUIP_ON1";
  P[76] = "MESS_OUTFIT_IEQUIP_HELP00";
  P[77] = "MESS_OUTFIT_ITRADE_HELP01";
  P[78] = "MESS_OUTFIT_ITRADE_HELP01N";
  P[79] = "SFX_SYS_INFO_WINDOW_SELECT1";
  P[80] = "MH_ITRADE_F01";
  P[81] = "MH_ITRADE_F02";
  P[82] = "MESS_OUTFIT_ITRADE_HELP00";
  P[83] = "MESS_OUTFIT_HELP00";
  P[84] = "SFX_SYS_CURSOR_WINDOW_MOVE1";
  P[85] = "DefaultMenu";
  P[86] = "MMM_SHOP";
  P[87] = "MH_BSHOP";
  P[88] = "N/A";
  P[89] = "DefaultMenuItem";
  P[90] = "MESS_OUTFIT_HELP02";
  P[91] = "MMM_FSHOP";
  P[92] = "MH_BFSHOP";
  P[93] = "MH_FSHOP_FORGED_NG";
  P[94] = "MMM_SSHOP";
  P[95] = "MH_BSSHOP";
  P[96] = "MMM_ISHOP";
  P[97] = "MH_BISHOP";
  P[98] = "MMM_WSHOP";
  P[99] = "MH_BWSHOP";
  P[100] = "MMM_IDROP";
  P[101] = "MH_BDROP";
  P[102] = "MH_IDROP_F00";
  P[103] = "MMM_IUSE";
  P[104] = "MH_BUSE";
  P[105] = "MH_IUSE_F00";
  P[106] = "MMM_IDEQUIP";
  P[107] = "MH_BDEQ";
  P[108] = "MH_IDEQUIP_F00";
  P[109] = "MMM_IEQUIP";
  P[110] = "MH_BEQ";
  P[111] = "MH_IEQUIP_F00";
  P[112] = "MMM_STORE_ALL";
  P[113] = "MH_BSTORE_ALL";
  P[114] = "MH_IWAREHOUSE_F00";
  P[115] = "MH_YUSO_STORE_F00";
  P[116] = "MMM_YUSO";
  P[117] = "MH_BYUT";
  P[118] = "MMM_LIST";
  P[119] = "MH_BLTRADE";
  P[120] = "MH_LTRADE_F00";
  P[121] = "MMM_ITRADE";
  P[122] = "MH_BITRADE";
  P[123] = "MH_ITRADE_F00";
  P[124] = "\203w\203\213\203v\203f\203t\203H\203\213\203g\217\356\225\361";
  P[125] = "\201|\201|\201|\201|\201|\201|\201|";
  P[126] = "window/icon.tpl";
  P[127] = "MESS_OUTFIT_CAPACITY";
  P[128] = "#C02%3d#C0c\201^%3d";
  P[129] = "MESS_OUTFIT_NUM";
  P[130] = "SFX_SYS_CURSOR_WINDOW_MOVE2";
  P[131] = "MMM_CHECK";
  P[132] = "MH_BCHECK";
  P[133] = "MH_YUSO_CHECK_F00";
  P[134] = "MMM_STORE";
  P[135] = "MH_BSTORE";
  P[136] = "basic_string::length error.  Resizing out of range\012";
  P[137] = "Memory allocation failure";
}
extern ProcWord lbl_8029E6B8[];
#ifdef __MWERKS__
extern void * lbl_8029E6D8[];
#else
extern Item8028E4B4 *lbl_8029E6D8[3];
#endif
#ifdef __MWERKS__
extern void * lbl_8029E6E4[];
#else
extern Item8028E4B4 *lbl_8029E6E4[5];
#endif
#ifdef __MWERKS__
extern void * lbl_8029E6F8[];
#else
extern Item8028E4B4 *lbl_8029E6F8[7];
#endif
#ifdef __MWERKS__
extern void * lbl_8029E714[];
#else
extern Item8028E4B4 *lbl_8029E714[10];
#endif
extern ProcWord lbl_8029E73C[];
extern ProcWord lbl_8029EC20[];
extern ProcWord lbl_8029EC48[];
extern void * lbl_8029EC70[];
extern void * lbl_8029ED14[];
extern void * lbl_8029EDB8[];
extern void * lbl_8029EE08[];
extern void * lbl_8029EEAC[];
extern void * lbl_8029EEFC[];
extern void * lbl_8029EF4C[];
extern void * lbl_8029EF9C[];
extern void * lbl_8029EFEC[];
extern void * lbl_8029F03C[];
extern void * lbl_8029F08C[];
extern void * lbl_8029F0DC[];
extern void * lbl_8029F12C[];
extern void * lbl_8029F17C[];
extern void * lbl_8029F1CC[];
extern void * lbl_8029F21C[];
extern void * lbl_8029F26C[];
extern void * lbl_8029F2BC[];
extern void * lbl_8029F340[];
extern void * lbl_8029F3E8[];
extern void * lbl_8029F438[];
extern void * lbl_8029F488[];
static void tu_pool_lbl_802819F0(const char **P) {
  P[0] = "\223\372\226{\214\352";
  P[1] = "English";
  P[2] = "German";
  P[3] = "French";
  P[4] = "Spanish";
  P[5] = "Italian";
  P[6] = "Dutch";
  P[7] = "";
  P[8] = "D_";
  P[9] = "F_";
  P[10] = "S_";
  P[11] = "I_";
  P[12] = "_D";
  P[13] = "_F";
  P[14] = "_S";
  P[15] = "_I";
  P[16] = "-";
  P[17] = "C";
  P[18] = "B";
  P[19] = "A";
  P[20] = "\202\310\202\265";
  P[21] = "\203v\203\214\203C\203\204\201[";
  P[22] = "\202b\202o";
  P[23] = "Terminate";
  P[24] = "Skip";
  P[25] = "Opened";
  P[26] = "Mine";
  P[27] = "Fragile";
  P[28] = "Unused";
  P[29] = "Torch";
  P[30] = "Shooter";
  P[31] = "Unused2";
  P[32] = "Pit";
  P[33] = "Rock";
  P[34] = "Tmp";
  P[35] = "DoorOpened";
  P[36] = "RoofOpened";
  P[37] = "TBoxOpened";
  P[38] = "VillageVisited";
  P[39] = "VillageDestroyed";
  P[40] = "FalledPit";
  P[41] = "FalledRock";
  P[42] = "Animated";
  P[43] = "Hide";
}

/* tu file OutfitReopen */
#pragma push
#pragma force_active on
// opens the outfit again after an item that was used on a screen of its own. the menu's cursor is on use
BasesOutfitProc *OutfitReopen(Proc802B0BB8 *PARENT) {
  BasesOutfitProc *PROC;

  if (PARENT != NULL) {
    PROC = PROC_VIEW_OF(BasesOutfitProc, ProcStartBlocking(lbl_8029E73C, PARENT));
  } else {
    PROC = PROC_VIEW_OF(BasesOutfitProc, ProcStart(lbl_8029E73C, PARENT));
  }
  if (PROC != NULL) {
    WindowListInit(BASES_LIST_OF(PROC));
    PROC->W.WINDOWS[OUTFIT_UNITS] = NULL;
    PROC->W.WINDOWS[OUTFIT_SUMMARY] = NULL;
    PROC->W.WINDOWS[OUTFIT_CHOOSE_UNIT] = NULL;
    PROC->W.WINDOWS[OUTFIT_ITEMS] = NULL;
    PROC->W.WINDOWS[OUTFIT_PARTNER_ITEMS] = NULL;
    PROC->W.WINDOWS[OUTFIT_GRID] = NULL;
    PROC->W.WINDOWS[OUTFIT_ITEM_OWNER] = NULL;
    PROC->W.SUBMENU = NULL;
    PROC->W.SELECTION = NULL;
    PROC->W.MENU_CURSOR = -1;
  }
  PROC->W.MENU_CURSOR = 6;
  ProcGoto(PROC_OF(PROC), OUTFIT_AT_USE_REOPEN);
  return PROC;
}
#pragma pop

/* tu file OutfitOpen */
#pragma push
#pragma force_active on
// opens the outfit of the base
BasesOutfitProc *OutfitOpen(Proc802B0BB8 *PARENT) {
  BasesOutfitProc *PROC;

  if (PARENT != 0) {
    PROC = PROC_VIEW_OF(BasesOutfitProc, ProcStartBlocking(lbl_8029E73C, PARENT));
  } else {
    PROC = PROC_VIEW_OF(BasesOutfitProc, ProcStart(lbl_8029E73C, PARENT));
  }
  if (PROC != NULL) {
    WindowListInit(BASES_LIST_OF(PROC));
    PROC->W.WINDOWS[OUTFIT_UNITS] = NULL;
    PROC->W.WINDOWS[OUTFIT_SUMMARY] = NULL;
    PROC->W.WINDOWS[OUTFIT_CHOOSE_UNIT] = NULL;
    PROC->W.WINDOWS[OUTFIT_ITEMS] = NULL;
    PROC->W.WINDOWS[OUTFIT_PARTNER_ITEMS] = NULL;
    PROC->W.WINDOWS[OUTFIT_GRID] = NULL;
    PROC->W.WINDOWS[OUTFIT_ITEM_OWNER] = NULL;
    PROC->W.SUBMENU = NULL;
    PROC->W.SELECTION = NULL;
    PROC->W.MENU_CURSOR = -1;
  }
  return PROC;
}
#pragma pop

/* tu file OutfitClose */
#pragma push
PORT_C_END
#pragma cplusplus on
#include "game/proto/shop.h"
#include "game/proto/bases_functions.h"
#include "game/proto/menu_functions.h"
#include "game/proto/menu_functions_apart.h"
#include "game/proto/window_list_destroy.h"

#include "game/menu/ui_constructors.h"
#include "game/bases/bases_help_window.h"
#include "game/menu/refwin.h"
#ifdef __MWERKS__
#include "game/bases/item_grid_classes.h"

struct Ctor8017B60C : V8029C270 {
  virtual ~Ctor8017B60C();
  virtual void V8();
  virtual void select_tab(s32 TAB);
  virtual s32 selected_tab();
  virtual void restore_tab();  // opens on the tab the last grid was on
  virtual s32 item_tab(ItemSlot *ITEM);
  virtual Pos__10 selection_position();
  s32 SCROLLBAR;
  u8 SHOW_CURSOR, SHOW_MARKED;
  u8 PAD4E[0x7A - 0x4E];
  s16 MARKED_ROW;
  s16 CURSOR_X, CURSOR_Y, VISIBLE_ROWS;
  f32 SCROLL_LEFT;
  s16 ITEMS_X, ITEMS_Y, SLIDE_X, SLIDE_Y;
  u8 LISTS[0xC * 0xB];
  u8 PAD114[8];
  s32 PORTRAIT;
  u8 (*ALLOWS)(s32 **, sptr);
  sptr CALLBACK_CONTEXT;
  Ctor8017B60C(s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 LAYER);
};
#endif

// lets go of a window, who takes the last hold away deletes it
#define RELEASE(F) \
  { \
    V80299D84 *WINDOW = (V80299D84 *)(F); \
    if (WINDOW != 0) { \
      if (--WINDOW->REFERENCES == 0) { \
        delete WINDOW; \
      } \
      F = 0; \
    } \
  }

extern "C" {
#pragma push
#pragma force_active on
// closes the outfit and lets go of its windows
void OutfitClose(BasesOutfitProc *OBJECT) {
  BasesOutfitProc *PROC = OBJECT;
  if (OBJECT != 0) {
    RELEASE(PROC->W.WINDOWS[OUTFIT_UNITS]);
    RELEASE(PROC->W.WINDOWS[OUTFIT_SUMMARY]);
    RELEASE(PROC->W.WINDOWS[OUTFIT_CHOOSE_UNIT]);
    RELEASE(PROC->W.WINDOWS[OUTFIT_ITEMS]);
    RELEASE(PROC->W.WINDOWS[OUTFIT_PARTNER_ITEMS]);
    RELEASE(PROC->W.WINDOWS[OUTFIT_GRID]);
    RELEASE(PROC->W.WINDOWS[OUTFIT_ITEM_OWNER]);
    WindowListDestroy((ElemListObj *)OBJECT, 0);
  }
}
#pragma pop
#pragma force_active off
}
#pragma pop
PORT_C_BEGIN

// while an event plays the pad belongs to its script
static inline u8 event_has_input(void) {
  u8 HAS = 0;
  if ((lbl_803753B0 & 0x10) && !(lbl_803753B0 & 0x20)) HAS = 1;
  return HAS;
}

#ifdef __MWERKS__
#define SUMMARY_SET_UNIT(WINDOW, UNIT) UnitSummarySetUnit(WINDOW, (u8 *)(UNIT))
#else
#define SUMMARY_SET_UNIT(WINDOW, UNIT) UnitSummarySetUnit((V8029BA44 *)(WINDOW), UNIT)
#endif

// the summary of the unit again, after a change
static inline void refresh_outfit_status(BasesOutfitProc *PROC) {
  struct V8029BA44 *WINDOW = (struct V8029BA44 *)PROC->W.WINDOWS[OUTFIT_SUMMARY];
  if (WINDOW != NULL && WINDOW->UNIT != NULL) {
    SUMMARY_SET_UNIT(WINDOW, WINDOW->UNIT);
  }
}

/* tu file OutfitEndNop */
#pragma push
#pragma force_active on
// an empty step before the screen closes
void OutfitEndNop(void) {

}
#pragma pop

/* tu file AmuletTradeDone */
#pragma push
#pragma force_active on
// the last step of a change of form: the unit is shown as it is now
void AmuletTradeDone(Proc802B0BB8 *OWNER) {
  BasesOutfitProc *OUTFIT = PROC_VIEW_OF(BasesOutfitProc, OWNER->PARENT);
  if (lbl_802F99A8.UNIT) {
    MuBlendOpen(lbl_802F99A8.UNIT, 0, 4, 0);
  }
  refresh_outfit_status(OUTFIT);
}
#pragma pop

/* tu file AmuletTradeChangeForm */
#pragma push
#pragma opt_propagation off

u8 UnitHasBeastAccessory(Unit802BB9C4 *);
#include "game/proto/unit_transform.h"

// an amulet keeps its wearer in beast form, without it the unit changes back
static inline void change_back_without_amulet(Unit802BB9C4 *UNIT) {
  if (UNIT != NULL && (UNIT->FLAGS & UNIT_BEAST_ACCESSORY) && !UnitHasBeastAccessory(UNIT)) {
    UnitTransform(UNIT);
  }
}

#pragma force_active on
// the change itself, for both sides of a trade
void AmuletTradeChangeForm(void) {
  void *TARGET;
  void *UNIT;

  UNIT = lbl_802F99A8.UNIT;
  TARGET = lbl_802F99A8.TARGET;
  change_back_without_amulet((Unit802BB9C4 *)UNIT);
  change_back_without_amulet((Unit802BB9C4 *)TARGET);
}
#pragma pop

/* tu file AmuletTradeShow */
#pragma push
#pragma opt_common_subs off

#pragma force_active on
// after a trade: whoever has given its amulet away changes form
void AmuletTradeShow(sptr OWNER) {
  Unit802BB9C4 *PARTNER;
  Unit802BB9C4 *UNIT;

  UNIT = lbl_802F99A8.UNIT;
  PARTNER = lbl_802F99A8.TARGET;

  if (UNIT != NULL && (UNIT->FLAGS & UNIT_BEAST_ACCESSORY) && !UnitHasBeastAccessory(UNIT)) {
    MuTransformOpenHurried(UNIT, (void *)OWNER);
  }
  if (PARTNER != NULL && (PARTNER->FLAGS & UNIT_BEAST_ACCESSORY) && !UnitHasBeastAccessory(PARTNER)) {
    MuTransformOpenHurried(PARTNER, (void *)OWNER);
  }
}
#pragma pop

/* tu file AmuletDone */
#pragma push
#pragma force_active on
// the last step for the unit alone
void AmuletDone(Proc802B0BB8 *OWNER) {
  BasesOutfitProc *OUTFIT = PROC_VIEW_OF(BasesOutfitProc, OWNER->PARENT);
  if (lbl_802F99A8.UNIT) {
    MuBlendOpen(lbl_802F99A8.UNIT, 0, 4, 0);
  }
  refresh_outfit_status(OUTFIT);
}
#pragma pop

/* tu file AmuletChangeForm */
#pragma push
#pragma force_active on
// the change itself
void AmuletChangeForm(void) {
  UnitTransform(lbl_802F99A8.UNIT);
}
#pragma pop

/* tu file AmuletShow */
#pragma push
#pragma opt_propagation off

#pragma force_active on
// after an amulet was put on or taken off: shows the change of form. a laguz that is in beast form already only gets its gauge set
void AmuletShow(Proc802B0BB8 *PROC) {
  Unit802BB9C4 *UNIT = lbl_802F99A8.UNIT;
  // 1 in beast form, 2 wears an amulet
  u8 STATE = 0;

  if (UnitTstSkill(UNIT->SKILLS, SID_LYCANTHROPE)) {
    STATE |= 1;
  }
  if (UnitHasBeastAccessory(UNIT)) {
    STATE |= 2;
  }
  switch (STATE) {
  case 3:
    UnitChangeBack(UNIT);
    ProcGoto(PROC, 0x35);
    break;
  case 2:
  case 1:
  default:
    MuTransformOpenHurried(UNIT, PROC);
    break;
  }
}
#pragma pop

/* tu file OutfitUnitListClosed */
#pragma push
PORT_C_END
#pragma cplusplus on

#include "game/vslots.h"

#include "game/bases/support_unit_window.h"

#pragma push
#pragma force_active on
// back from the unit list: the hand goes to the unit picked there, and its bag and its summary come up
extern "C" void OutfitUnitListClosed(BasesOutfitProc *PROC) {
  Ctor8016A5D8 *UNITS = static_cast<Ctor8016A5D8 *>(PROC->W.WINDOWS[OUTFIT_UNITS]);
  RosterSelectUnit(UNITS, static_cast<const Unit802BB9C4 *>(lbl_8033A708.LIST_UNIT));
  switch (PROC->W.RESUME_LABEL) {
  case OUTFIT_AT_TRADE_CHOOSE_PARTNER:
    static_cast<Ctor8017B830 *>(PROC->W.WINDOWS[OUTFIT_PARTNER_ITEMS])->set_unit(RosterSelectedUnit(UNITS));
    break;
  default:
    static_cast<Ctor8017B830 *>(PROC->W.WINDOWS[OUTFIT_ITEMS])->set_unit(RosterSelectedUnit(UNITS));
    SUMMARY_SET_UNIT(PROC->W.WINDOWS[OUTFIT_SUMMARY], RosterSelectedUnit(UNITS));
    break;
  }
  ProcGoto(PROC_OF(PROC), PROC->W.RESUME_LABEL);
}
#pragma pop
#pragma force_active off
#pragma pop
PORT_C_BEGIN

/* tu file OutfitStatusClosed */
#pragma push
PORT_C_END
#pragma cplusplus on

#pragma push
#pragma force_active on
// back from the status screen, where the player can go on to another unit too
extern "C" void OutfitStatusClosed(BasesOutfitProc *PROC) {
  Ctor8016A5D8 *UNITS = static_cast<Ctor8016A5D8 *>(PROC->W.WINDOWS[OUTFIT_UNITS]);
  RosterSelectUnit(UNITS, static_cast<const Unit802BB9C4 *>(lbl_8033A708.STATUS_UNIT));
  switch (PROC->W.RESUME_LABEL) {
  case OUTFIT_AT_TRADE_CHOOSE_PARTNER:
    static_cast<Ctor8017B830 *>(PROC->W.WINDOWS[OUTFIT_PARTNER_ITEMS])->set_unit(RosterSelectedUnit(UNITS));
    break;
  default:
    static_cast<Ctor8017B830 *>(PROC->W.WINDOWS[OUTFIT_ITEMS])->set_unit(RosterSelectedUnit(UNITS));
    SUMMARY_SET_UNIT(PROC->W.WINDOWS[OUTFIT_SUMMARY], RosterSelectedUnit(UNITS));
    break;
  }
}
#pragma pop
#pragma force_active off
#pragma pop
PORT_C_BEGIN

/* tu file OutfitResume */
#pragma push
#pragma force_active on
// goes on where the status screen was opened
void OutfitResume(BasesOutfitProc *PROC) {
  ProcGoto(PROC_OF(PROC), PROC->W.RESUME_LABEL);
}
#pragma pop

/* tu file OutfitForgeClosed */
#pragma push
#include "game/menu/menu_item_work.h"
PORT_C_ENTRY void MenuRefresh(MenuProc *MENU);

#pragma force_active on
// back from the forge: both menus again, each with its cursor where it was, as the entries that can be picked may have changed
void OutfitForgeClosed(BasesOutfitProc *PROC) {
  MenuProc *SHOPS;
  s32 SHOP_CURSOR;
  s32 MENU_CURSOR;

  ProcUnfreeze((Proc802B0BB8 *)PROC->W.SUBMENU);
  ProcHoldParent((Proc802B0BB8 *)PROC->W.SUBMENU);
  MENU_CURSOR = ((MenuProc *)PROC->W.SUBMENU)->W.CURSOR;
  MenuRefresh((MenuProc *)PROC->W.SUBMENU);
  ((MenuProc *)PROC->W.SUBMENU)->W.CURSOR = MENU_CURSOR;
  SHOPS = (MenuProc *)PROC->W.SELECTION;
  ProcUnhold((Proc802B0BB8 *)SHOPS);
  SHOP_CURSOR = SHOPS->W.CURSOR;
  MenuRefresh(SHOPS);
  SHOPS->W.CURSOR = SHOP_CURSOR;
  WindowsShow(BASES_LIST_OF(PROC));
  WindowRaise(BASES_LIST_OF(PROC), WindowFind(BASES_LIST_OF(PROC), OUTFIT_UNITS_ID, 0));
  ProcWake(PROC_OF(PROC));
}
#pragma pop

/* tu file OutfitOpenForge */
#pragma push
#pragma force_active on
// opens the forge
void OutfitOpenForge(BasesOutfitProc *PROC) {
    ProcFreeze((Proc802B0BB8 *)PROC->W.SUBMENU);
    WindowsHide(BASES_LIST_OF(PROC));
    ForgeOpen(PROC_OF(PROC));
}
#pragma pop

/* tu file OutfitForgeHideMenu */
#pragma push
#pragma force_active on
// the menu of the shops goes before the forge opens
void OutfitForgeHideMenu(BasesOutfitProc *PROC) {
    ProcHold((Proc802B0BB8 *)PROC->W.SELECTION);
    WindowRaise(BASES_LIST_OF(PROC), WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0));
}
#pragma pop

/* tu file OutfitSecondhandClosed */
#pragma push
#pragma force_active on
// back from the secondhand shop, where the unit may have sold something
void OutfitSecondhandClosed(BasesOutfitProc *PROC) {
  s32 MENU_CURSOR;

  ProcUnfreeze((Proc802B0BB8 *)PROC->W.SUBMENU);
  ProcHoldParent((Proc802B0BB8 *)PROC->W.SUBMENU);
  MENU_CURSOR = ((MenuProc *)PROC->W.SUBMENU)->W.CURSOR;
  MenuRefresh((MenuProc *)PROC->W.SUBMENU);
  ((MenuProc *)PROC->W.SUBMENU)->W.CURSOR = MENU_CURSOR;
  ProcUnhold((Proc802B0BB8 *)PROC->W.SELECTION);
  WindowsShow(BASES_LIST_OF(PROC));
  WindowRaise(BASES_LIST_OF(PROC), WindowFind(BASES_LIST_OF(PROC), OUTFIT_UNITS_ID, 0));
  if (lbl_802F99A8.UNIT) {
    MuBlendOpen(lbl_802F99A8.UNIT, 0, 4, 0);
  }
  refresh_outfit_status(PROC);
  ProcWake(PROC_OF(PROC));
}
#pragma pop

/* tu file OutfitOpenSecondhand */
#pragma push
#pragma force_active on
// opens the secondhand shop
void OutfitOpenSecondhand(BasesOutfitProc *PROC) {
    ProcFreeze((Proc802B0BB8 *)PROC->W.SUBMENU);
    WindowsHide(BASES_LIST_OF(PROC));
    SecondhandShopOpen(PROC);
}
#pragma pop

/* tu file OutfitSecondhandHideMenu */
#pragma push
#pragma force_active on
// the menu of the shops goes before the secondhand shop opens
void OutfitSecondhandHideMenu(BasesOutfitProc *PROC) {
    ProcHold((Proc802B0BB8 *)PROC->W.SELECTION);
    WindowRaise(BASES_LIST_OF(PROC), WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0));
}
#pragma pop

/* tu file OutfitItemShopClosed */
#pragma push
#pragma force_active on
// back from the item shop
void OutfitItemShopClosed(BasesOutfitProc *PROC) {
  s32 MENU_CURSOR;
  ProcUnfreeze((Proc802B0BB8 *)PROC->W.SUBMENU);
  ProcHoldParent((Proc802B0BB8 *)PROC->W.SUBMENU);
  MENU_CURSOR = ((MenuProc *)PROC->W.SUBMENU)->W.CURSOR;
  MenuRefresh((MenuProc *)PROC->W.SUBMENU);
  ((MenuProc *)PROC->W.SUBMENU)->W.CURSOR = MENU_CURSOR;
  ProcUnhold((Proc802B0BB8 *)PROC->W.SELECTION);
  WindowsShow(BASES_LIST_OF(PROC));
  WindowRaise(BASES_LIST_OF(PROC), WindowFind(BASES_LIST_OF(PROC), OUTFIT_UNITS_ID, 0));
  ProcWake(PROC_OF(PROC));
}
#pragma pop

/* tu file OutfitOpenItemShop */
#pragma push
#ifdef PORT_GAME_SDK
int sprintf(char *, const char *, ...);
#endif

#ifdef __MWERKS__
#define ITEM_SHOP_CHAPTER_KEY "ISHOP_ITEMS_Cxx"
#define ARMORY_CHAPTER_KEY "WSHOP_ITEMS_Cxx"
#else
static char ITEM_SHOP_CHAPTER_KEY[sizeof("ISHOP_ITEMS_Cxx") + 1] = "ISHOP_ITEMS_Cxx";
static char ARMORY_CHAPTER_KEY[sizeof("WSHOP_ITEMS_Cxx") + 1] = "WSHOP_ITEMS_Cxx";
#endif

#pragma force_active on
// opens the item shop with the chapter's wares
void OutfitOpenItemShop(BasesOutfitProc *PROC) {
  char *KEY;
  ProcFreeze((Proc802B0BB8 *)PROC->W.SUBMENU);
  WindowsHide(BASES_LIST_OF(PROC));
  KEY = ITEM_SHOP_CHAPTER_KEY;
  sprintf(KEY, "ISHOP_ITEMS_C%02d", lbl_8033A708.CHAPTER);
  {
    void *WARES = IdentFind(KEY);
    ItemShopOpen((uptr)PROC, (ShopChapterItemName *)WARES);
  }
}
#pragma pop

/* tu file OutfitItemShopHideMenu */
#pragma push
#pragma force_active on
// the menu of the shops goes before the item shop opens
void OutfitItemShopHideMenu(BasesOutfitProc *PROC) {
    ProcHold((Proc802B0BB8 *)PROC->W.SELECTION);
    WindowRaise(BASES_LIST_OF(PROC), WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0));
}
#pragma pop

/* tu file OutfitArmoryClosed */
#pragma push
#pragma force_active on
// back from the armory
void OutfitArmoryClosed(BasesOutfitProc *PROC) {
  s32 MENU_CURSOR;
  ProcUnfreeze((Proc802B0BB8 *)PROC->W.SUBMENU);
  ProcHoldParent((Proc802B0BB8 *)PROC->W.SUBMENU);
  MENU_CURSOR = ((MenuProc *)PROC->W.SUBMENU)->W.CURSOR;
  MenuRefresh((MenuProc *)PROC->W.SUBMENU);
  ((MenuProc *)PROC->W.SUBMENU)->W.CURSOR = MENU_CURSOR;
  ProcUnhold((Proc802B0BB8 *)PROC->W.SELECTION);
  WindowsShow(BASES_LIST_OF(PROC));
  WindowRaise(BASES_LIST_OF(PROC), WindowFind(BASES_LIST_OF(PROC), OUTFIT_UNITS_ID, 0));
  ProcWake(PROC_OF(PROC));
}
#pragma pop

/* tu file OutfitOpenArmory */
#pragma push
#pragma force_active on
// opens the armory with the chapter's wares
void OutfitOpenArmory(BasesOutfitProc *PROC) {
  char *KEY;
  ProcFreeze((Proc802B0BB8 *)PROC->W.SUBMENU);
  WindowsHide(BASES_LIST_OF(PROC));
  KEY = ARMORY_CHAPTER_KEY;
  sprintf(KEY, "WSHOP_ITEMS_C%02d", lbl_8033A708.CHAPTER);
  {
    void *WARES = IdentFind(KEY);
    ArmoryOpen((uptr)PROC, (ShopChapterItemName *)WARES);
  }
}
#pragma pop

/* tu file OutfitArmoryHideMenu */
#pragma push
#pragma force_active on
// the menu of the shops goes before the armory opens
void OutfitArmoryHideMenu(BasesOutfitProc *PROC) {
    ProcHold((Proc802B0BB8 *)PROC->W.SELECTION);
    WindowRaise(BASES_LIST_OF(PROC), WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0));
}
#pragma pop

/* tu file OutfitDiscardLeave */
#pragma push
#pragma force_active on
// nothing more to discard: the bag is as before, for the menu
void OutfitDiscardLeave(BasesOutfitProc *PROC) {
    struct Ctor8017B830 *ITEMS;

    ITEMS = (struct Ctor8017B830 *)PROC->W.WINDOWS[OUTFIT_ITEMS];
    ITEMS->SHOW_CURSOR = 0;
    ITEMS->HALVES = BAG_WEAPONS | BAG_ITEMS;
    ITEMS->SHADES_HALF = 0;
    ITEMS->ALLOWS = 0;
    ITEMS->ALLOWS_ARGUMENT = 0;
    ITEMS->SELECTED = BagSlotBelow((ItemMenu80164998 *)ITEMS, 0);
    WindowRaise(BASES_LIST_OF(PROC), ITEMS);
}
#pragma pop

/* tu file OutfitDiscardNext */
#pragma push
void UnitEquipWeapon(void *UNIT, s32 SLOT);

#pragma force_active on
// an item is gone: closes the gap, the hand goes to the item before it or else to the first after it. without an item left it is over
void OutfitDiscardNext(BasesOutfitProc *PROC) {
  s16 BEFORE;
  struct Ctor8017B830 *ITEMS;
  s16 SLOT;

  ITEMS = (struct Ctor8017B830 *)PROC->W.WINDOWS[OUTFIT_ITEMS];
  BEFORE = ITEMS->SELECTED + 0;
  BagCloseGaps(ITEMS);
  SLOT = BagSlotAbove((ItemMenu80164998 *)ITEMS, BEFORE);
  if (SLOT < 0) {
    SLOT = BagSlotBelow((ItemMenu80164998 *)ITEMS, BEFORE);
  }
  if (SLOT >= 0) {
    ITEMS->SELECTED = SLOT;
    ProcGoto(PROC_OF(PROC), OUTFIT_AT_DISCARD_CHOOSE);
    return;
  }
  if (UnitGetEquipWepI(lbl_802F99A8.UNIT) < 0) {
    UnitEquipWeapon(lbl_802F99A8.UNIT, -1);
  }
  if (lbl_802F99A8.UNIT != NULL) {
    MuBlendOpen(lbl_802F99A8.UNIT, 0, 4, 0);
  }
  refresh_outfit_status(PROC);
  ProcGoto(PROC_OF(PROC), OUTFIT_AT_DISCARD_LEAVE);
}
#pragma pop

/* tu file OutfitDiscardAnswer */
#pragma push
typedef ItemSlot Item;

#pragma force_active on
// the answer to the question whether to throw the item away. an amulet that was on changes its wearer back
void OutfitDiscardAnswer(BasesOutfitProc *PROC) {
  struct Ctor8017B830 *ITEMS;
  Item *ITEM;
  struct V8029C298 *HELP;

  switch (lbl_802F99A8.MODE) {
  case PROMPT_YES:
    ITEMS = (struct Ctor8017B830 *)PROC->W.WINDOWS[OUTFIT_ITEMS];
    ITEM = BagSelected(ITEMS);
    if (ITEM != NULL) {
      lbl_802F99A8.MODE = 5;
      lbl_802F99A8.TARGET = lbl_802F99A8.UNIT;
      lbl_802F99A8.SSLOT = ITEMS->SELECTED;
      if (ITEM->EQUIPPED) {
        if ((*ItemGetFlags(ITEM) & ITEM_BEASTSAMUL) && (lbl_802F99A8.UNIT->FLAGS & UNIT_BEAST_ACCESSORY)) {
          ITEM->EQUIPPED = 0;
          ProcStartBlocking(lbl_8029EC20, PROC_OF(PROC));
        }
      }
      ItemSlotClear(ITEM);
    }
    break;
  case PROMPT_NO:
    ProcGoto(PROC_OF(PROC), OUTFIT_AT_DISCARD_CHOOSE);
    break;
  }
  HELP = WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0);
  if (HELP != NULL) {
    set_window_message(HELP, "MESS_OUTFIT_IDROP_HELP00");
  }
}
#pragma pop

// the numbers of this file, each named by its value
extern const f32 lbl_80378F18;
#define K_10 lbl_80378F18
#define K_1 lbl_80378F1C
extern const f32 lbl_80378F20;
#define K_0 lbl_80378F20
extern const f32 lbl_80378F24;
#define K_1_5 lbl_80378F24
extern const f32 lbl_80378F28;
#define K_0_5 lbl_80378F28
extern const f32 lbl_80378F2C;
#define K_200 lbl_80378F2C
extern const f32 lbl_80378F30;
#define K_MINUS_1 lbl_80378F30
extern const f32 lbl_80378F34;
#define K_MINUS_1_5 lbl_80378F34
extern const f32 lbl_80378F38;
#define K_190 lbl_80378F38
extern const f32 lbl_80378F3C;
#define K_2 lbl_80378F3C

#pragma push
PORT_C_END
#pragma cplusplus on
#include "game/bases/roster_window.h"
#ifndef __MWERKS__
#include "game/bases/item_grid_classes.h"
#endif
struct Pos : CtorSize {};
#pragma pop
PORT_C_BEGIN

/* tu file OutfitDiscardInput */
#pragma push
PORT_C_END
#pragma cplusplus on

PORT_C_BEGIN
extern "C" void *PromptNewItem(const char *QUESTION);
PORT_C_END
extern "C" void *MenuOpen(void *MODEL, Proc802B0BB8 *PARENT, u8 LAYER);

#pragma force_active on
// where the hand is, for the windows that point at an item. slot 10 of the native class, the host class has another slot there
#ifdef __MWERKS__
typedef Pos__10 ItemPosition;
#define ITEM_POSITION(ITEMS) ((ITEMS)->cursor_position())
#else
typedef CtorSize ItemPosition;
static CtorSize outfit_item_position(const V8029DCD8 &PANEL);
#define ITEM_POSITION(ITEMS) outfit_item_position(*(ITEMS))
#endif

// the hand on the bag to discard something. a asks before it throws the item away, which valuables and the claws of a laguz never
// are, y opens the help on the item, b ends it
extern "C" void OutfitDiscardInput(BasesOutfitProc *PROC) {
  Ctor8017B830 *ITEMS = (Ctor8017B830 *)PROC->W.WINDOWS[OUTFIT_ITEMS];
  ItemSlot *ITEM = BagSelected(ITEMS);
  u32 PRESSED;

  WindowsInput(BASES_LIST_OF(PROC));
  if (ITEM != BagSelected(ITEMS)) {
    ITEM = BagSelected(ITEMS);
    if ((u8)HelpIsOpen(&lbl_8033AD68)) {
      if (ITEM != 0) {
        ItemPosition AT = ITEM_POSITION(ITEMS);
        HelpGoToItem(&lbl_8033AD68, ITEM, (f32)AT.x, (f32)AT.y);
      } else {
        HelpClose(&lbl_8033AD68);
      }
    }
  }
  if (!event_has_input()) {
    PRESSED = PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held);
    if ((PRESSED & PAD_KEY_A) && ITEM != 0 && !(u8)HelpIsOpen(&lbl_8033AD68)) {
      if ((*ItemGetFlags((Item *)ITEM) & ITEM_VALUABLE) || (*ItemGetFlags((Item *)ITEM) & ITEM_FANG)) {
        ItemPosition AT = ITEM_POSITION(ITEMS);
        BasesPopupHelpProc *POPUP = PROC_VIEW_OF(BasesPopupHelpProc, ProcStartBlocking(lbl_8029E6B8, PROC_OF(PROC)));
        POPUP->W.X = AT.x;
        POPUP->W.Y = AT.y;
        POPUP->W.MESSAGE = "MH_IDROP_F01";
      } else {
        struct V8029C298 *HELP;
#ifdef __MWERKS__
        PromptMenu8013CABC *PROMPT = (PromptMenu8013CABC *)PromptNewItem("MESS_CONFIRM_ITEMDROP");
        PROMPT->SHOW_PANEL = 1;
        MenuOpen(PROMPT, PROC_OF(PROC), 0);
#else
        port_open_confirm_prompt(PROC_OF(PROC), "MESS_CONFIRM_ITEMDROP", 0xA8, 0xA0, 0x110, 0x80);
#endif
        HELP = WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0);
        if (HELP != NULL) set_window_message(HELP, "MESS_COMMON_HELP00");
        ProcWake(PROC_OF(PROC));
        SFXPlay("SFX_SYS_SELECT1", 0x64);
      }
    } else if ((PRESSED & PAD_KEY_Y) && !(u8)HelpIsOpen(&lbl_8033AD68) && ITEM != 0) {
      ItemPosition AT = ITEM_POSITION(ITEMS);
      HelpOpenItem(&lbl_8033AD68, PROC_OF(PROC), ITEM, (f32)AT.x, (f32)AT.y);
      lbl_8033AD68.FLAGS |= lbl_803770D4;
    } else if ((PRESSED & (PAD_KEY_Y | PAD_KEY_B)) && (u8)HelpIsOpen(&lbl_8033AD68)) {
      HelpClose(&lbl_8033AD68);
    } else if ((PRESSED & PAD_KEY_B) && !(u8)HelpIsOpen(&lbl_8033AD68)) {
      if (UnitGetEquipWepI(lbl_802F99A8.UNIT) < 0) UnitEquipWeapon(lbl_802F99A8.UNIT, -1);
      if (lbl_802F99A8.UNIT != NULL) MuBlendOpen(lbl_802F99A8.UNIT, 0, 4, 0);
      refresh_outfit_status(PROC);
      ProcGoto(PROC_OF(PROC), OUTFIT_AT_DISCARD_LEAVE);
      SFXPlay("SFX_SYS_CANCEL1", 0x64);
    }
  }
}
#pragma pop
PORT_C_BEGIN

/* tu file OutfitDiscardOpen */
#pragma push
#pragma force_active on
#ifndef __MWERKS__
u8 OutfitCanDiscard(void **SLOT);
static u8 outfit_drop_allowed(void **SLOT, void *) {
  return OutfitCanDiscard(SLOT);
}
#endif

// gives the hand to the bag, with what can't be discarded in grey
void OutfitDiscardOpen(BasesOutfitProc *PROC) {
#ifdef __MWERKS__
  extern u8 OutfitCanDiscard(void **SLOT);
#endif
  struct Ctor8017B830 *ITEMS;
  struct V8029C298 *HELP;

  ITEMS = (struct Ctor8017B830 *)PROC->W.WINDOWS[OUTFIT_ITEMS];
  ITEMS->SHOW_CURSOR = 1;
#ifdef __MWERKS__
  {
    Unit802BB9C4 *UNIT = lbl_802F99A8.UNIT;
    ITEMS->ALLOWS = (u8 (*)(void **, void *))OutfitCanDiscard;
    ITEMS->ALLOWS_ARGUMENT = UNIT;
  }
  ITEMS->SELECTED = BagSlotBelow((ItemMenu80164998 *)ITEMS, 0);
#else
  ITEMS->ALLOWS = outfit_drop_allowed;
  ITEMS->ALLOWS_ARGUMENT = lbl_802F99A8.UNIT;
  ITEMS->set_unit(ITEMS->UNIT);
#endif
  WindowRaise(BASES_LIST_OF(PROC), ITEMS);
  HELP = WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0);
  if (HELP != NULL) {
    set_window_message(HELP, "MESS_OUTFIT_IDROP_HELP00");
  }
}
#pragma pop

/* tu file OutfitCanDiscard */
#pragma push
#pragma opt_propagation off
static inline s32 lacks(void **SLOT, u64 ATTRIBUTE) {
  s64 HAS = *ItemGetFlags((Item *)SLOT) & ATTRIBUTE;
  s32 NONE = 0;
  return HAS == NONE;
}

#pragma force_active on
// whether an item can be discarded
u8 OutfitCanDiscard(void **SLOT) {
  s32 CAN;

  if (SLOT == NULL || *SLOT == NULL) {
    return 0;
  }
  CAN = 0;
  if (lacks(SLOT, ITEM_VALUABLE) && lacks(SLOT, ITEM_FANG)) {
    CAN = 1;
  }
  return CAN;
}
#pragma pop

/* tu file OutfitDiscardNop */
#pragma push
#pragma force_active on
// the menu stays while the player discards
void OutfitDiscardNop(void) {

}
#pragma pop

/* tu file OutfitStoreAllDone */
#pragma push
#pragma force_active on
// everything is in the convoy: the menu again, and the unit without its items
void OutfitStoreAllDone(BasesOutfitProc *PROC) {
  MenuProc *MENU;
  s32 CURSOR;
  struct V8029C298 *HELP;

  MENU = (MenuProc *)((u8 *)PROC->W.SUBMENU);
  ProcUnhold((Proc802B0BB8 *)MENU);
  CURSOR = MENU->W.CURSOR;
  MenuRefresh(MENU);
  MENU->W.CURSOR = CURSOR;
  ProcHoldParent((Proc802B0BB8 *)PROC->W.SUBMENU);
  WindowRaise(BASES_LIST_OF(PROC), PROC->W.WINDOWS[OUTFIT_UNITS]);
  HELP = WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0);
  if (HELP != NULL) {
    set_window_message(HELP, "MESS_OUTFIT_HELP01");
  }
  if (lbl_802F99A8.UNIT != NULL) {
    MuBlendOpen(lbl_802F99A8.UNIT, 0, 4, 0);
  }
  refresh_outfit_status(PROC);
}
#pragma pop

/* tu file OutfitStoreAll */
#pragma push
s32 ConvoyFindFree(ItemSlot *SLOTS);
s32 ConvoyAdd(ItemSlot *SLOTS, ItemSlot *ITEM);

#pragma use_lmw_stmw on
#pragma force_active on
// puts everything the unit has into the convoy but the claws of a laguz, as long as there is room
void OutfitStoreAll(BasesOutfitProc *PROC) {
  Unit802BB9C4 *UNIT;
  struct Ctor8017B830 *ITEMS;
  s8 i;
  ItemSlot *SLOT;

  i = 0;
  ITEMS = (struct Ctor8017B830 *)PROC->W.WINDOWS[OUTFIT_ITEMS];
  UNIT = lbl_802F99A8.UNIT;
  for (; i < 8; i++) {
    SLOT = UnitGetItemChecked(UNIT, i);
    if (SLOT->ITEM != NULL && (*ItemGetFlags(SLOT) & ITEM_FANG) == 0) {
      if ((s16)ConvoyFindFree(CONVOY_ITEMS) < 0) break;
      if ((u8)ConvoyAdd(CONVOY_ITEMS, SLOT)) {
        ItemSlotClear(SLOT);
      }
    }
  }
  BagCloseGaps(ITEMS);
  ITEMS->SELECTED = BagSlotBelow((ItemMenu80164998 *)ITEMS, 0);
  lbl_802F99A8.TARGET = 0;
  ProcStartBlocking(lbl_8029EC48, PROC_OF(PROC));
}
#pragma pop

/* tu file OutfitStoreAllHideMenu */
#pragma push
#pragma force_active on
// the menu goes while the items are put away
void OutfitStoreAllHideMenu(BasesOutfitProc *PROC) {
    ProcHold((Proc802B0BB8 *)PROC->W.SUBMENU);
}
#pragma pop

/* tu file OutfitConvoyLeave */
#pragma push
PORT_C_END
#pragma cplusplus on

struct Place { s16 x; s16 y; Place(s16 X, s16 Y) { x = X; y = Y; } };

static inline void register_outfit_window(BasesOutfitProc *PROC, V80299D84 *WINDOW) {
  WindowAdd(BASES_LIST_OF(PROC), WINDOW);
}

// the slot the hand goes to once the one it is on is empty: the item before it, or else the first after it
static inline s16 convoy_item_cursor(Ctor8017B830 *PANEL) {
  s16 INDEX = BagSlotAbove((ItemMenu80164998 *)PANEL, PANEL->SELECTED);
  if (INDEX < 0) INDEX = BagSlotBelow((ItemMenu80164998 *)PANEL, PANEL->SELECTED);
  return INDEX;
}

#pragma force_active on
extern "C" {
// leaves the convoy: its grid slides out and the roster comes back in
void OutfitConvoyLeave(BasesOutfitProc *PROC) {
  V8029C298 *ROSTER;
  V80299D84 *CONVOY_COUNT;
  Ctor8017B830 *ITEMS = (Ctor8017B830 *)PROC->W.WINDOWS[OUTFIT_ITEMS];
  ITEMS->TITLE = BAG_TITLE_FACE;
  ITEMS->SHOW_FACE = 0;
  ROSTER = (V8029C298 *)PROC->W.WINDOWS[OUTFIT_UNITS];
  register_outfit_window(PROC, ROSTER);
  {
    Place POSITION(ROSTER->LEFT, 0x10);
    WindowSlideIn(PROC, ROSTER, &POSITION, 0);
  }
  {
    Place POSITION(0x260, ((V8029C298 *)PROC->W.WINDOWS[OUTFIT_GRID])->TOP);
    WindowSlideOut(PROC, PROC->W.WINDOWS[OUTFIT_GRID], &POSITION, 1);
  }
  if (PROC->W.WINDOWS[OUTFIT_GRID] != NULL) {
    V8029C298 *GRID = (V8029C298 *)PROC->W.WINDOWS[OUTFIT_GRID];
    if (--GRID->REFERENCES == 0) {
      delete GRID;
    }
    PROC->W.WINDOWS[OUTFIT_GRID] = 0;
  }
  CONVOY_COUNT = (V80299D84 *)WindowFind(BASES_LIST_OF(PROC), OUTFIT_CONVOY_COUNT_ID, 0);
  WindowRemove(BASES_LIST_OF(PROC), CONVOY_COUNT);
  RectKill("RID_WAREHOUSE_PLATE");
}
#pragma force_active off
}
#pragma pop
PORT_C_BEGIN

/* tu file OutfitStoreLeave */
#pragma push
static inline s16 outfit_first_slot(struct Ctor8017B830 *WINDOW) {
  return BagSlotBelow((ItemMenu80164998 *)WINDOW, 0);
}

#pragma force_active on
// no more items to store: the bag is as before, for the menu of the convoy
void OutfitStoreLeave(BasesOutfitProc *PROC) {
  struct Ctor8017B830 *ITEMS;

  if (UnitGetEquipWepI(lbl_802F99A8.UNIT) < 0) {
    UnitEquipWeapon(lbl_802F99A8.UNIT, -1);
  }
  if (lbl_802F99A8.UNIT != NULL) {
    MuBlendOpen(lbl_802F99A8.UNIT, 0, 4, 0);
  }
  refresh_outfit_status(PROC);
  ITEMS = (struct Ctor8017B830 *)PROC->W.WINDOWS[OUTFIT_ITEMS];
  ITEMS->SHOW_CURSOR = 0;
  ITEMS->HALVES = 3;
  ITEMS->SHADES_HALF = 0;
  ITEMS->SELECTED = outfit_first_slot(ITEMS);
}
#pragma pop

/* tu file OutfitStore */
#pragma push
PORT_C_END
#pragma cplusplus on
#pragma use_lmw_stmw on

extern "C" void ItemListAdd(Ctor8017B60C *GRID, void *ITEM, void *UNIT);
extern "C" void ItemListSort(Ctor8017B60C *GRID);
extern "C" void ItemListSelect(Ctor8017B60C *GRID, s16 ROW);
extern "C" s16 ItemListFindRow(Ctor8017B60C *GRID, uptr ITEM);
extern "C" s16 ItemListSelectedRow(Ctor8017B60C *GRID);

#pragma force_active on
extern "C" {
// puts the item the hand is on into the convoy, and shows it in the grid
void OutfitStore(BasesOutfitProc *PROC) {
  s16 FREE;
  ItemSlot *ITEM;
  Ctor8017B60C *GRID;
  Ctor8017B830 *ITEMS;
  s16 SLOT;
  ITEMS = (Ctor8017B830 *)PROC->W.WINDOWS[OUTFIT_ITEMS];
  GRID = (Ctor8017B60C *)PROC->W.WINDOWS[OUTFIT_GRID];
  ITEM = BagSelected(ITEMS);
  FREE = ConvoyFindFree(CONVOY_ITEMS);

  if (!(u8)ConvoyAdd(CONVOY_ITEMS, ITEM)) {
    ItemPosition AT = ITEM_POSITION(ITEMS);
    BasesPopupHelpProc *POPUP = PROC_VIEW_OF(BasesPopupHelpProc, ProcStartBlocking(lbl_8029E6B8, PROC_OF(PROC)));
    POPUP->W.X = AT.x;
    POPUP->W.Y = AT.y;
    POPUP->W.MESSAGE = "MH_YUSO_STORE_F01";
    return;
  }
  SFXPlay("SFX_SYS_SELECT1", 0x64);
  {
    ItemSlot *STORED = CONVOY_ITEMS + FREE;
    ItemListAdd(GRID, STORED, 0);
#ifdef __MWERKS__
    ItemListSort(GRID);
    GRID->select_tab(GRID->item_tab(STORED));
    ItemListSelect(GRID, ItemListFindRow(GRID, (uptr)STORED));
#else
    GRID->sort();
    const s32 TAB = GRID->item_tab(*STORED);
    GRID->select_tab(TAB);
    GRID->select_index(GRID->slot_index(GRID->selected_tab(), STORED));
#endif
  }
  ItemSlotClear((Item *)ITEM);
  BagCloseGaps(ITEMS);
  lbl_802F99A8.TARGET = 0;
  ProcStartBlocking(lbl_8029EC48, PROC_OF(PROC));
  SLOT = convoy_item_cursor(ITEMS);
  if (SLOT >= 0) {
    ITEMS->SELECTED = SLOT;
    return;
  }
  ProcGoto(PROC_OF(PROC), OUTFIT_AT_STORE_LEAVE);
}
#pragma force_active off
}
#pragma pop
PORT_C_BEGIN

/* tu file OutfitStoreInput */
#pragma push
PORT_C_END
#pragma cplusplus on

#pragma force_active on
// the hand on the bag to put something into the convoy. a goes on, y opens the help on the item, b ends it
extern "C" void OutfitStoreInput(BasesOutfitProc *PROC) {
  Ctor8017B830 *ITEMS = (Ctor8017B830 *)PROC->W.WINDOWS[OUTFIT_ITEMS];
  ItemSlot *ITEM = BagSelected(ITEMS);
  u32 PRESSED;

  WindowsInput(BASES_LIST_OF(PROC));
  if (ITEM != BagSelected(ITEMS)) {
    ITEM = BagSelected(ITEMS);
    if ((u8)HelpIsOpen(&lbl_8033AD68)) {
      if (ITEM != 0) {
        ItemPosition AT = ITEM_POSITION(ITEMS);
        HelpGoToItem(&lbl_8033AD68, ITEM, (f32)AT.x, (f32)AT.y);
      } else {
        HelpClose(&lbl_8033AD68);
      }
    }
  }
  if (!event_has_input()) {
    PRESSED = PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held);
    if ((PRESSED & PAD_KEY_A) && ITEM != 0 && !(u8)HelpIsOpen(&lbl_8033AD68)) {
      if (*ItemGetFlags((Item *)ITEM) & ITEM_FANG) {
        ItemPosition AT = ITEM_POSITION(ITEMS);
        BasesPopupHelpProc *POPUP = PROC_VIEW_OF(BasesPopupHelpProc, ProcStartBlocking(lbl_8029E6B8, PROC_OF(PROC)));
        POPUP->W.X = AT.x;
        POPUP->W.Y = AT.y;
        POPUP->W.MESSAGE = "MH_YUSO_STORE_F02";
      } else {
        ProcWake(PROC_OF(PROC));
      }
    } else if ((PRESSED & PAD_KEY_Y) && !(u8)HelpIsOpen(&lbl_8033AD68) && ITEM != 0) {
      ItemPosition AT = ITEM_POSITION(ITEMS);
      HelpOpenItem(&lbl_8033AD68, PROC_OF(PROC), ITEM, AT.x, AT.y);
      lbl_8033AD68.FLAGS |= lbl_803770D4;
    } else if ((PRESSED & (PAD_KEY_Y | PAD_KEY_B)) && (u8)HelpIsOpen(&lbl_8033AD68)) {
      HelpClose(&lbl_8033AD68);
    } else if ((PRESSED & PAD_KEY_B) && !(u8)HelpIsOpen(&lbl_8033AD68)) {
      ProcGoto(PROC_OF(PROC), OUTFIT_AT_STORE_LEAVE);
      SFXPlay("SFX_SYS_CANCEL1", 0x64);
    }
  }
}
#pragma pop
PORT_C_BEGIN

/* tu file OutfitStoreRaiseBag */
#pragma push
#pragma force_active on
// gives the bag the pad
void OutfitStoreRaiseBag(BasesOutfitProc *PROC) {
  struct V8029C298 *HELP;
  WindowRaise(BASES_LIST_OF(PROC), (void *)PROC->W.WINDOWS[OUTFIT_ITEMS]);
  HELP = WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0);
  if (HELP != NULL) {
    set_window_message(HELP, "MESS_OUTFIT_YUSO_HELP02");
  }
}
#pragma pop

/* tu file OutfitStoreShowCursor */
#pragma push
#pragma force_active on
// gives the hand to the bag, to store
void OutfitStoreShowCursor(BasesOutfitProc *PROC) {
    struct Ctor8017B830 *ITEMS;

    ITEMS = (struct Ctor8017B830 *)PROC->W.WINDOWS[OUTFIT_ITEMS];
    ITEMS->SHOW_CURSOR = 1;
    ITEMS->SELECTED = outfit_first_slot(ITEMS);
}
#pragma pop

/* tu file OutfitTakeLeave */
#pragma push
#pragma force_active on
// no more items to take: the hand leaves the grid, and the bag is as before
void OutfitTakeLeave(BasesOutfitProc *PROC) {
  struct Ctor8017B830 *ITEMS;

  if (UnitGetEquipWepI(lbl_802F99A8.UNIT) < 0) {
    UnitEquipWeapon(lbl_802F99A8.UNIT, -1);
  }
  if (lbl_802F99A8.UNIT != NULL) {
    MuBlendOpen(lbl_802F99A8.UNIT, 0, 4, 0);
  }
  refresh_outfit_status(PROC);
  ((struct Ctor8017B60C *)(PROC->W.WINDOWS[OUTFIT_GRID]))->SHOW_CURSOR = 0;
  ITEMS = (struct Ctor8017B830 *)PROC->W.WINDOWS[OUTFIT_ITEMS];
  ITEMS->HALVES = BAG_WEAPONS | BAG_ITEMS;
  ITEMS->SHADES_HALF = 0;
  ITEMS->SELECTED = outfit_first_slot(ITEMS);
}
#pragma pop

/* tu file OutfitTake */
#pragma push
PORT_C_END
#pragma cplusplus on
#pragma use_lmw_stmw on

#pragma force_active on
// takes the item the hand is on out of the convoy. it goes to the first empty slot of its half
extern "C" void OutfitTake(BasesOutfitProc *PROC) {
  Ctor8017B60C *GRID; V8029DCD8 *ITEMS; s16 EMPTY; ItemSlot *ITEM; s16 SLOT;
  GRID = static_cast<Ctor8017B60C *>(PROC->W.WINDOWS[OUTFIT_GRID]);
  ITEMS = ((V8029DCD8 *)PROC->W.WINDOWS[OUTFIT_ITEMS]);
  ITEM = ItemListSelected(GRID)->ITEM;
  if (*ItemGetFlags((Item *)ITEM) & (ITEM_WEAPON | ITEM_STAFF)) {
    EMPTY = BagEmptyWeaponSlot(ITEMS);
    if (!(ITEMS->HALVES & BAG_WEAPONS) || EMPTY < 0) {
      ItemPosition AT = GRID->selection_position();
      BasesPopupHelpProc *POPUP = PROC_VIEW_OF(BasesPopupHelpProc, ProcStartBlocking(lbl_8029E6B8, PROC_OF(PROC)));
      POPUP->W.X = AT.x;
      POPUP->W.Y = AT.y;
      POPUP->W.MESSAGE = "MH_YUSO_CHECK_F02";
      return;
    }
  } else {
    EMPTY = BagEmptyItemSlot(ITEMS);
    if (!(ITEMS->HALVES & BAG_ITEMS) || EMPTY < 0) {
      ItemPosition AT = GRID->selection_position();
      BasesPopupHelpProc *POPUP = PROC_VIEW_OF(BasesPopupHelpProc, ProcStartBlocking(lbl_8029E6B8, PROC_OF(PROC)));
      POPUP->W.X = AT.x;
      POPUP->W.Y = AT.y;
      POPUP->W.MESSAGE = "MH_YUSO_CHECK_F02";
      return;
    }
  }
  SFXPlay("SFX_SYS_SELECT1", 0x64);
  ItemAssign(BagSlot(ITEMS, EMPTY), ITEM);
  BagCloseGaps(ITEMS);
  ItemListRemove(GRID, ITEM);
  ItemListClampSelection(GRID);
  ItemSlotClear((Item *)ITEM);
  SLOT = BagSlotAbove((ItemMenu80164998 *)ITEMS, ITEMS->SELECTED);
  if (SLOT < 0) SLOT = BagSlotBelow((ItemMenu80164998 *)ITEMS, ITEMS->SELECTED);
  if (SLOT >= 0) {
    ITEMS->SELECTED = SLOT;
    return;
  }
  ProcGoto(PROC_OF(PROC), OUTFIT_AT_TAKE_LEAVE);
}
#pragma force_active off
#pragma pop
PORT_C_BEGIN

/* tu file OutfitTakeInput */
#pragma push
PORT_C_END
#pragma cplusplus on

#pragma force_active on
// the hand on the grid of the convoy, to take something. a goes on, y opens the help on the item, b ends it
extern "C" void OutfitTakeInput(BasesOutfitProc *PROC) {
  Ctor8017B60C *GRID = static_cast<Ctor8017B60C *>(PROC->W.WINDOWS[OUTFIT_GRID]);
  ItemGridSelection *SELECTED = ItemListSelected(GRID);
  struct V8029C298 *HELP;
  u32 PRESSED;

  if (SELECTED != NULL) {
    HELP = WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0);
    if (HELP != NULL) set_window_message(HELP, "MESS_OUTFIT_YUSO_HELP01");
  } else {
    HELP = WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0);
    if (HELP != NULL) set_window_message(HELP, "MESS_OUTFIT_YUSO_HELP01N");
  }
  WindowsInput(BASES_LIST_OF(PROC));
  if (SELECTED != ItemListSelected(GRID)) {
    SELECTED = ItemListSelected(GRID);
    if ((u8)HelpIsOpen(&lbl_8033AD68)) {
      if (SELECTED != NULL) {
        ItemPosition AT = GRID->selection_position();
        HelpGoToItem(&lbl_8033AD68, SELECTED->ITEM, AT.x, AT.y);
      } else {
        HelpClose(&lbl_8033AD68);
      }
    }
  }
  if (!event_has_input()) {
    PRESSED = PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held);
    if ((PRESSED & PAD_KEY_A) && SELECTED != NULL && !(u8)HelpIsOpen(&lbl_8033AD68)) {
      ProcWake(PROC_OF(PROC));
    } else if ((PRESSED & PAD_KEY_Y) && !(u8)HelpIsOpen(&lbl_8033AD68) && SELECTED != NULL) {
      ItemPosition AT = GRID->selection_position();
      HelpOpenItem(&lbl_8033AD68, PROC_OF(PROC), SELECTED->ITEM, AT.x, AT.y);
      lbl_8033AD68.FLAGS |= lbl_803770D4;
    } else if ((PRESSED & (PAD_KEY_Y | PAD_KEY_B)) && (u8)HelpIsOpen(&lbl_8033AD68)) {
      HelpClose(&lbl_8033AD68);
    } else if ((PRESSED & PAD_KEY_B) && !(u8)HelpIsOpen(&lbl_8033AD68)) {
      ProcGoto(PROC_OF(PROC), OUTFIT_AT_TAKE_LEAVE);
      SFXPlay("SFX_SYS_CANCEL1", 0x64);
    }
  }
}
#pragma pop
PORT_C_BEGIN

/* tu file OutfitTakeRaiseGrid */
#pragma push
#pragma force_active on
// gives the grid of the convoy the pad
void OutfitTakeRaiseGrid(BasesOutfitProc *PROC) {
  struct V8029C298 *HELP;
  WindowRaise(BASES_LIST_OF(PROC), (void *)PROC->W.WINDOWS[OUTFIT_GRID]);
  HELP = WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0);
  if (HELP != NULL) {
    set_window_message(HELP, "MESS_OUTFIT_YUSO_HELP01");
  }
}
#pragma pop

/* tu file OutfitTakeShowCursor */
#pragma push
#pragma force_active on
// shows the hand on the grid
void OutfitTakeShowCursor(BasesOutfitProc *PROC) {
    ((struct Ctor8017B60C *)(PROC->W.WINDOWS[OUTFIT_GRID]))->SHOW_CURSOR = 1;
}
#pragma pop

/* tu file OutfitConvoyReopenMenu */
#pragma push
#pragma force_active on
// back at the menu of the convoy, to take or to store
void OutfitConvoyReopenMenu(BasesOutfitProc *PROC) {
  MenuProc *MENU;
  s32 CURSOR;
  void *OPEN;
  struct V8029C298 *HELP;

  MENU = (MenuProc *)PROC->W.SUBMENU;
  CURSOR = MENU->W.CURSOR;
  MenuRefresh(MENU);
  MENU->W.CURSOR = CURSOR;
  OPEN = PROC->W.SUBMENU;
  if (!(((Proc802B0BB8 *)OPEN)->FLAGS & 2)) {
    ProcHoldParent((Proc802B0BB8 *)OPEN);
  }
  ProcUnhold((Proc802B0BB8 *)OPEN);
  HELP = WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0);
  if (HELP != NULL) {
    set_window_message(HELP, "MESS_OUTFIT_YUSO_HELP00");
  }
}
#pragma pop

/* tu file OutfitConvoyOpenMenu */
#pragma push
#ifdef __MWERKS__
void *__nw__FUl(s32 SIZE);
#endif
extern s8 lbl_803763E8;
#ifdef __MWERKS__
extern void *lbl_803763EC;
#endif
extern s8 lbl_803763F4;
#ifdef __MWERKS__
extern void *lbl_803763F8;
#endif

#pragma force_active on
#ifdef __MWERKS__
// opens the menu of the convoy: take or store
void OutfitConvoyOpenMenu(BasesOutfitProc *PROC) {
  MenuFontNative *MENU;
  struct V8029C298 *HELP;

  if (lbl_803763E8 == 0) {
    *(void * volatile *)&lbl_803763EC = lbl_8028E4B4;
    *(void * volatile *)&lbl_803763EC = VTABLE_ADDRESS_8028E1BC(lbl_8029C0EC);
    *(void * volatile *)&lbl_803763EC = lbl_8029F488;
    *(void * volatile *)&lbl_803763EC = lbl_8029F438;
    lbl_803763E8 = 1;
  }
  if (lbl_803763F4 == 0) {
    lbl_803763F8 = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029F3E8));
    lbl_803763F4 = 1;
  }
  MENU = (MenuFontNative *)__nw__FUl(0x20);
  if (MENU != NULL) {
    MENU->DISPATCH = MENU_VTABLE8028E500(__vt__9V8028E500);
    MENU->ITEMS = (struct Item8028E4B4 *const *)(*(u8 (*)[])&(*(u8 (*)[])&lbl_8029E6D8));
    MENU->DISPATCH = VTABLE_ADDRESS_8028EBE0(__vt__9V8029C13C);
    MENU->X = 0x20;
    MENU->Y = 0x38;
    MENU->WIDTH = 0x108;
    MENU->HEIGHT = 0x1C;
    MENU->MARGIN_X = 0;
    MENU->MARGIN_Y = 0;
    MENU->SHIFT_X = 0;
    MENU->SHIFT_Y = 0;
    MENU->DEPTH = K_10;
    MENU->ROW_HEIGHT = 0x20;
    MENU->FADE = 4;
    MENU->DISPATCH = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029F340));
  }
  MENU->FADE = 0;
  PROC->W.SUBMENU = MenuOpen(MENU, PROC_OF(PROC), 0);
  HELP = WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0);
  if (HELP != NULL) {
    set_window_message(HELP, "MESS_OUTFIT_YUSO_HELP00");
  }
}
#else
void OutfitConvoyOpenMenu(BasesOutfitProc *PROC) {
  Menu8029F340 *MODEL = new Menu8029F340(lbl_8029E6D8);
  MODEL->FADE = 0;
  // the menu api passes the parent process in a pointer sized word
  PROC->W.SUBMENU = port_menu_open(MODEL, process_of(PROC), 0);
  void *HELP = WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0);
  if (HELP != NULL) static_cast<BasesHelpWindow *>(HELP)->set_label("MESS_OUTFIT_YUSO_HELP00");
}
#endif
#pragma pop

/* tu file OutfitConvoyOpen */
#pragma push
PORT_C_END
#pragma cplusplus on
// a small window with one line of text. F3C and F3E are where the line goes
struct V8029F314 : V8029C298 {
  virtual ~V8029F314();
  s16 F3C, F3E;
  void set_margins(s16 X, s16 Y) {
    s16 HEIGHT = BOTTOM - TOP;
    s16 WIDTH = RIGHT - LEFT;
    s16 END_Y = HEIGHT - Y;
    s16 END_X = WIDTH - X;
    CLIENT_LEFT = X;
    CLIENT_TOP = Y;
    CLIENT_RIGHT = END_X;
    CLIENT_BOTTOM = END_Y;
  }
  V8029F314(s16 X, s16 Y, s16 W, s16 L) : V8029C298(X, Y, W, 0x2C, L) {
    F3C = 0;
    F3E = 0;
    set_margins(2, 8);
  }
};
#ifndef __MWERKS__
V8029F314::~V8029F314() = default;
#endif
// how many items are in the convoy, over its grid
struct V8029F2E8 : V8029F314 {
  virtual ~V8029F2E8();
  V8029F2E8(s32 X, s32 Y, s32 W, s32 L);
#ifndef __MWERKS__
  void V4(BasesListProc *OWNER) override;
#endif
};

extern "C" {
static inline s16 window_height(V8029C298 *WINDOW) {
  return WINDOW->BOTTOM - WINDOW->TOP;
}

static inline void convoy_add_all(Ctor8017B60C *GRID) {
  for (s32 i = 0; i < 200; i++) {
    if (CONVOY_ITEMS[i].ITEM != 0) {
      ItemListAdd(GRID, &CONVOY_ITEMS[i], 0);
    }
  }
}

static inline void convoy_point(CtorSize *POSITION, s16 X, s16 Y) {
  POSITION->x = X;
  POSITION->y = Y;
}
}

static inline Ctor8017B60C *convoy_grid(BasesOutfitProc *PROC) {
  return (Ctor8017B60C *)PROC->W.WINDOWS[OUTFIT_GRID];
}

#pragma force_active on
extern "C" {
// opens the convoy: the roster slides out, and the grid with everything in the convoy comes in at the right
void OutfitConvoyOpen(BasesOutfitProc *PROC) {
#ifdef __MWERKS__
  extern u8 OutfitItemIsOfUse(s32 **ITEM, sptr CONTEXT);
  extern ItemGridTabWindowNative *ItemListConstruct(ItemGridTabWindowNative *GRID, s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 LAYER);
#else
  extern u8 OutfitItemIsOfUse(const ItemSlot *const *ITEM, sptr CONTEXT);
#endif
  Ctor8017B830 *ITEMS;
  V8029C298 *ROSTER;
  V8029F2E8 *CONVOY_COUNT;
  CtorSize ROSTER_POSITION;
  CtorSize GRID_POSITION;

  ITEMS = (Ctor8017B830 *)PROC->W.WINDOWS[OUTFIT_ITEMS];
  ITEMS->TITLE = BAG_TITLE_NONE;
  ITEMS->SHOW_FACE = 1;
  ROSTER = WindowFind(BASES_LIST_OF(PROC), OUTFIT_UNITS_ID, 0);
  if (ROSTER != NULL) {
    s16 HEIGHT = window_height(ROSTER);
    ROSTER_POSITION.x = ROSTER->LEFT;
    ROSTER_POSITION.y = -HEIGHT;
    WindowSlideOut(PROC, ROSTER, &ROSTER_POSITION, 0);
  }
#ifdef __MWERKS__
  ItemGridTabWindowNative *GRID_MEMORY = (ItemGridTabWindowNative *)__nw__FUl(sizeof(ItemGridTabWindowNative));
  if (GRID_MEMORY != NULL) {
    GRID_MEMORY = ItemListConstruct(GRID_MEMORY, 0x260, 0x84, 0x108, 0x110, 0x1F4);
  }
  PROC->W.WINDOWS[OUTFIT_GRID] = GRID_MEMORY;
#else
  PROC->W.WINDOWS[OUTFIT_GRID] = new ItemGridTabWindow(0x260, 0x84, 0x108, 0x110, 0x1F4);
#endif
  if (convoy_grid(PROC) != NULL) {
    convoy_grid(PROC)->REFERENCES++;
  }
  convoy_grid(PROC)->ID = OUTFIT_GRID_ID;
  convoy_grid(PROC)->MOVE_TICKS = 8;
  convoy_grid(PROC)->ITEMS_Y = 2;
  convoy_grid(PROC)->SHOW_CURSOR = 0;
  convoy_add_all(convoy_grid(PROC));
  ItemListSort(convoy_grid(PROC));
  convoy_grid(PROC)->PORTRAIT = 0;
  sptr CONTEXT = (sptr)lbl_802F99A8.UNIT;
  Ctor8017B60C *GRID = convoy_grid(PROC);
  GRID->ALLOWS = OutfitItemIsOfUse;
  GRID->CALLBACK_CONTEXT = CONTEXT;
#ifdef __MWERKS__
  (convoy_grid(PROC))->restore_tab();
#else
  convoy_grid(PROC)->select_tab(lbl_80375D90);
#endif
  register_outfit_window(PROC, convoy_grid(PROC));
  convoy_point(&GRID_POSITION, 0x138, convoy_grid(PROC)->TOP);
  WindowSlideIn(PROC, convoy_grid(PROC), &GRID_POSITION, 0);

  CONVOY_COUNT = new V8029F2E8(0x180, 0x38, 0xB8, 0xBE);
  CONVOY_COUNT->ID = OUTFIT_CONVOY_COUNT_ID;
  CONVOY_COUNT->MOVE_TICKS = 8;
  register_outfit_window(PROC, CONVOY_COUNT);
  RectOpen((sptr)("RID_WAREHOUSE_PLATE"), PROC);
}
#pragma force_active off
}
#pragma pop
PORT_C_BEGIN

/* tu file __ct__9V8029F2E8Fllll */
#pragma push
PORT_C_END
#pragma cplusplus on

#ifndef __MWERKS__
V8029F2E8::~V8029F2E8() = default;
#endif
V8029F2E8::V8029F2E8(s32 X, s32 Y, s32 W, s32 L) : V8029F314(X, Y, W, L) {
  F3C = 0;
  F3E = 0;
  set_margins(0, 0);
  DRAW_FLAGS |= 0x10;
}

#ifndef __MWERKS__
// who has the item the hand is on in the grid of a trade
struct TradeDetailWindow : V8029F314 {
  TradeDetailWindow(s16 X, s16 Y, s16 LAYER) : V8029F314(X, Y, 0x108, LAYER) {
    BOTTOM = Y + 0x20;
    CLIENT_LEFT = 0x54;
    CLIENT_TOP = 4;
    CLIENT_RIGHT = 0x108 - 6;
    CLIENT_BOTTOM = 0x20 - 6;
    DRAW_FLAGS |= 0x10;
  }

  void V4(BasesListProc *) override;

  void set_selection(const ItemGridEntry *SELECTION) {
    ROW = SELECTION;
    UNIT = ROW != NULL ? ROW->UNIT : NULL;
  }

  const ItemGridEntry *ROW = NULL;
  Unit802BB9C4 *UNIT = NULL;
};
PORT_LAYOUT(TradeDetailWindow_layout_check,
  sizeof(TradeDetailWindow) == 0x48 && PORT_OFFSET(TradeDetailWindow, ROW) == 0x40 &&
  PORT_OFFSET(TradeDetailWindow, UNIT) == 0x44)

static void attach_trade_detail(BasesOutfitProc *PROC, ItemGridTabWindow *GRID) {
  TradeDetailWindow *DETAIL = new TradeDetailWindow(0x260, 0x4C, 0x1F4);
  PROC->W.WINDOWS[OUTFIT_ITEM_OWNER] = DETAIL;
  DETAIL->REFERENCES++;
  DETAIL->ID = OUTFIT_ITEM_OWNER_ID;
  DETAIL->MOVE_TICKS = 8;
  DETAIL->set_selection(GRID->selection());
}

#endif
#pragma pop
PORT_C_BEGIN

/* tu file OutfitUseReopen */
#pragma push
PORT_C_END
#pragma cplusplus on
#pragma opt_lifetimes off
struct Col {
  u8 RED, GREEN, BLUE, ALPHA;
  Col() {}
  Col(const Col &COLOR) {
    RED = COLOR.RED;
    GREEN = COLOR.GREEN;
    BLUE = COLOR.BLUE;
    ALPHA = COLOR.ALPHA;
  }
  Col &operator=(const Col &COLOR) {
    if (this != &COLOR) {
      RED = COLOR.RED;
      GREEN = COLOR.GREEN;
      BLUE = COLOR.BLUE;
      ALPHA = COLOR.ALPHA;
    }
    return *this;
  }
};
extern "C" {
#ifdef __MWERKS__
Col *TextColorGet(s32);
#else
#include "game/proto/text_color_get.h"
#endif

static inline void set_text_color(V8029C1E0 *WINDOW, const Col &COLOR) {
#ifdef __MWERKS__
  if ((const void *)&WINDOW->TEXT_COLOR != &COLOR) {
    WINDOW->TEXT_COLOR.r = COLOR.RED;
    WINDOW->TEXT_COLOR.g = COLOR.GREEN;
    WINDOW->TEXT_COLOR.b = COLOR.BLUE;
    WINDOW->TEXT_COLOR.a = COLOR.ALPHA;
  }
#else
  WINDOW->TEXT_COLOR = Rgba8{COLOR.RED, COLOR.GREEN, COLOR.BLUE, COLOR.ALPHA};
#endif
}
}

// the windows of the process by their class
#define outfit_units(PROC) ((Ctor8017B9D0 *)(PROC)->W.WINDOWS[OUTFIT_UNITS])
#define outfit_items(PROC) ((Ctor8017B830 *)(PROC)->W.WINDOWS[OUTFIT_ITEMS])
#define outfit_choose_unit(PROC) ((V8029C1E0 *)(PROC)->W.WINDOWS[OUTFIT_CHOOSE_UNIT])
#define outfit_summary(PROC) ((V8029BA44 *)(PROC)->W.WINDOWS[OUTFIT_SUMMARY])

#ifdef __MWERKS__
extern "C" {
// all units of a list go into the roster
static inline void add_units(Ctor8017B9D0 *UNITS, void *FIRST) {
  for (Unit802BB9C4 *UNIT = (Unit802BB9C4 *)FIRST; UNIT; UNIT = UNIT->NEXT) {
    RosterAddUnit((u8 *)UNITS, (u8 *)UNIT);
  }
}
}
#endif

#pragma force_active on
extern "C" {
// the outfit again after an item was used on a screen of its own: all windows as they were, with the hand on the item. the roster
// is above the screen
void OutfitUseReopen(BasesOutfitProc *PROC) {
  extern u8 OutfitCanUse(void **SLOT, void *UNIT);
  V8029C1E0 *TEXT;
  V8029BA44 *SUMMARY;
  V8029B9E4 *STATS;
  uptr UNIT = (uptr)lbl_802F99A8.UNIT;

#ifdef __MWERKS__
  PROC->W.WINDOWS[OUTFIT_UNITS] = new Ctor8017B9D0(0x38, -0x7C, 0x1F0, 0x7C, 0x226);
  if (outfit_units(PROC)) outfit_units(PROC)->REFERENCES++;
  outfit_units(PROC)->MOVE_TICKS = 8;
  outfit_units(PROC)->ID = OUTFIT_UNITS_ID;
  outfit_units(PROC)->ROW_HEIGHT = 0x1C;
  outfit_units(PROC)->set_visible_rows(3);
  outfit_units(PROC)->COLUMNS = 3;
  if (!(u8)AuxiliaryIsOpen()) {
    add_units(outfit_units(PROC), lbl_802D4744[FACTION_PLAYER].first);
  }
  add_units(outfit_units(PROC), lbl_802D4744[FACTION_ABSENT].first);
  RosterSelectUnit(outfit_units(PROC), (const Unit802BB9C4 *)UNIT);
  outfit_units(PROC)->BRIGHTNESS = K_0_5;
#else
  Ctor8017B9D0 *UNITS = new Ctor8017B9D0(0x38, -0x7C, 0x1F0, 0x7C, 0x226);
  PROC->W.WINDOWS[OUTFIT_UNITS] = UNITS;
  if (UNITS == NULL) return;
  UNITS->REFERENCES++;
  UNITS->MOVE_TICKS = 8;
  UNITS->ID = OUTFIT_UNITS_ID;
  UNITS->ROW_HEIGHT = 0x1C;
  UNITS->SHOWN_ROWS = 3;
  UNITS->COLUMNS = 3;
  if (!(u8)AuxiliaryIsOpen()) UNITS->append_group(FACTION_PLAYER);
  UNITS->append_group(FACTION_ABSENT);
  UNITS->select_unit(reinterpret_cast<Unit802BB9C4 *>(UNIT));
  UNITS->BRIGHTNESS = K_0_5;
#endif
#ifdef __MWERKS__
  PROC->W.WINDOWS[OUTFIT_ITEMS] = new Ctor8017B830(0x20, 0x84, 0x1F4);
  if (outfit_items(PROC)) outfit_items(PROC)->REFERENCES++;
  outfit_items(PROC)->MOVE_TICKS = 8;
  outfit_items(PROC)->ID = OUTFIT_ITEMS_ID;
  outfit_items(PROC)->set_unit(RosterSelectedUnit(outfit_units(PROC)));
  outfit_items(PROC)->SHOW_CURSOR = 1;
  outfit_items(PROC)->TITLE = BAG_TITLE_FACE;
  outfit_items(PROC)->SHOW_FACE = 0;
  outfit_items(PROC)->HALVES = BAG_ITEMS;
  outfit_items(PROC)->SHADES_HALF = 1;
  {
    Ctor8017B830 *ITEMS = outfit_items(PROC);
    ITEMS->ALLOWS = (u8 (*)(void **, void *))OutfitCanUse;
    ITEMS->ALLOWS_ARGUMENT = (void *)UNIT;
  }
  outfit_items(PROC)->SELECTED = lbl_802F99A8.VALUE2;
  WindowAdd(BASES_LIST_OF(PROC), outfit_items(PROC));
#else
  Ctor8017B830 *ITEMS = new Ctor8017B830(0x20, 0x84, 0x1F4);
  PROC->W.WINDOWS[OUTFIT_ITEMS] = ITEMS;
  if (ITEMS != NULL) {
    ITEMS->REFERENCES++;
    ITEMS->MOVE_TICKS = 8;
    ITEMS->ID = OUTFIT_ITEMS_ID;
    ITEMS->set_unit(UNITS->selected_unit());
    ITEMS->SHOW_CURSOR = 1;
    ITEMS->TITLE = BAG_TITLE_FACE;
    ITEMS->SHOW_FACE = 0;
    ITEMS->HALVES = BAG_ITEMS;
    ITEMS->SHADES_HALF = 1;
    ITEMS->ALLOWS = OutfitCanUse;
    ITEMS->ALLOWS_ARGUMENT = lbl_802F99A8.UNIT;
    ITEMS->SELECTED = lbl_802F99A8.VALUE2;
    WindowAdd(BASES_LIST_OF(PROC), ITEMS);
  }
#endif
  TEXT = new V8029C1E0();
  PROC->W.WINDOWS[OUTFIT_CHOOSE_UNIT] = TEXT;
  if (outfit_choose_unit(PROC)) outfit_choose_unit(PROC)->REFERENCES++;
  outfit_choose_unit(PROC)->MOVE_TICKS = 8;
  outfit_choose_unit(PROC)->ID = OUTFIT_CHOOSE_UNIT_ID;
  outfit_choose_unit(PROC)->DRAW_FLAGS |= 0x10;
  {
#ifdef __MWERKS__
    Col COLOR = *TextColorGet(TEXT_BLACK);
    set_text_color(outfit_choose_unit(PROC), COLOR);
#else
    const GXColor COLOR = *TextColorGet(TEXT_BLACK);
    outfit_choose_unit(PROC)->TEXT_COLOR = Rgba8{COLOR.r, COLOR.g, COLOR.b, COLOR.a};
#endif
  }
  outfit_choose_unit(PROC)->OPACITY = K_0;
  outfit_choose_unit(PROC)->TEXT = "MESS_OUTFIT_SELECTUNIT";
  SUMMARY = new V8029BA44(0x260, 0x12C, 0x108, 0x55, 0x1F4, SUMMARY_MODEL | SUMMARY_CLASS | SUMMARY_LEVEL | SUMMARY_EXP | SUMMARY_HP, K_1);
  PROC->W.WINDOWS[OUTFIT_SUMMARY] = SUMMARY;
  if (outfit_summary(PROC)) outfit_summary(PROC)->REFERENCES++;
  outfit_summary(PROC)->ID = OUTFIT_SUMMARY_ID;
  outfit_summary(PROC)->MOVE_TICKS = 8;
  outfit_summary(PROC)->MODEL_LEFT = 1;
  outfit_summary(PROC)->DRAW_FLAGS |= 0x10;
  SUMMARY_SET_UNIT(outfit_summary(PROC), RosterSelectedUnit(outfit_units(PROC)));
  STATS = new V8029B9E4(0x138);
  STATS->ID = OUTFIT_STATS_ID;
  STATS->DRAW_FLAGS |= 0x10;
  UnitStatsSetUnit(STATS, UNIT);
  STATS->SHOW_FACE = 0;
  STATS->MOVE_TICKS = 4;
  WindowAdd(BASES_LIST_OF(PROC), STATS);
  {
    V8029DD4C *QUESTION = new V8029DD4C(0, 0x28, 0x260, 0x3A, 0x226);
    QUESTION->ID = OUTFIT_QUESTION_ID;
    QUESTION->DRAW_FLAGS |= 0x10;
    QUESTION->MARGIN_LEFT = 0x140;
    QUESTION->COLOR = 2;
    QUESTION->ALIGN = 0;
    QUESTION->MOVE_TICKS = 4;
    WindowAdd(BASES_LIST_OF(PROC), QUESTION);
    set_window_message(QUESTION, "MESS_CONFIRM_ITEMUSE");
  }
  WindowRaise(BASES_LIST_OF(PROC), outfit_items(PROC));
  {
    struct V8029C298 *HELP = WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0);
    if (HELP) set_window_message(HELP, "MESS_OUTFIT_IUSE_HELP00");
  }
}
#pragma force_active off
}
#pragma pop
PORT_C_BEGIN

/* tu file OutfitUseLeave */
#pragma push
// where a window slides to
typedef struct WindowPlace {
  s16 x, y;
} WindowPlace;

static inline void set_place(WindowPlace *PLACE, s16 X, s16 Y) {
  PLACE->x = X;
  PLACE->y = Y;
}

#pragma force_active on
// no more items to use: the roster comes back in, the stats and the question go
void OutfitUseLeave(BasesOutfitProc *PROC) {
  WindowPlace UNITS_TO;
  WindowPlace STATS_TO;
  struct V8029C298 *UNITS;
  struct Ctor8017B830 *ITEMS;
  struct V8029C298 *STATS;

  UNITS = (struct V8029C298 *)PROC->W.WINDOWS[OUTFIT_UNITS];
  WindowAdd(BASES_LIST_OF(PROC), (struct V80299D84 *)UNITS);
  set_place(&UNITS_TO, UNITS->LEFT, 0x10);
  WindowSlideIn(PROC, UNITS, &UNITS_TO, 0);
  ITEMS = (struct Ctor8017B830 *)PROC->W.WINDOWS[OUTFIT_ITEMS];
  ITEMS->SHOW_CURSOR = 0;
  ITEMS->HALVES = BAG_WEAPONS | BAG_ITEMS;
  ITEMS->SHADES_HALF = 0;
  ITEMS->SHADES_HALF = 0;
  ITEMS->ALLOWS = 0;
  ITEMS->ALLOWS_ARGUMENT = 0;
  ITEMS->SELECTED = outfit_first_slot(ITEMS);
  STATS = WindowFind(BASES_LIST_OF(PROC), OUTFIT_STATS_ID, 0);
  set_place(&STATS_TO, 0x260, STATS->TOP);
  WindowSlideOut(PROC, STATS, &STATS_TO, 0);
  WindowFadeOut(PROC, WindowFind(BASES_LIST_OF(PROC), OUTFIT_QUESTION_ID, 0), NULL);
  WindowRaise(BASES_LIST_OF(PROC), ITEMS);
}
#pragma pop

/* tu file OutfitUseDone */
#pragma push
#pragma opt_propagation off
PORT_C_END
#pragma cplusplus on
extern "C" void UnitUpdatePlace(void *UNIT);

#pragma force_active on
extern "C" {
// an item was used: heals the unit fully, as the base does, and shows what is left. a promotion changes the summary and the map
// model too
void OutfitUseDone(BasesOutfitProc *PROC) {
    s16 BEFORE;
    s16 SLOT;
    Unit802BB9C4 *UNIT;
    V8029DCD8 *ITEMS;
    void *SUMMARY;

    ITEMS = static_cast<V8029DCD8 *>(PROC->W.WINDOWS[OUTFIT_ITEMS]);
    BEFORE = ITEMS->SELECTED;
    MindFinishAction(&lbl_802F99A8);
    UNIT = lbl_802F99A8.UNIT;
    ITEMS->set_unit(UNIT);
    UnitSetHP(UNIT, UnitGetMaxHP(UNIT));
    SUMMARY = PROC->W.WINDOWS[OUTFIT_SUMMARY];
    if (lbl_8033AEAC.flagsS & 0x10) {
        SUMMARY_SET_UNIT(SUMMARY, UNIT);
        UnitUpdatePlace(UNIT);
    }
    SLOT = BagSlotAbove((ItemMenu80164998 *)ITEMS, BEFORE);
    if (SLOT < 0) {
        SLOT = BagSlotBelow((ItemMenu80164998 *)ITEMS, BEFORE);
    }
    if (SLOT >= 0) {
        ITEMS->SELECTED = SLOT;
        ProcGoto(PROC_OF(PROC), OUTFIT_AT_USE_CHOOSE);
        return;
    }
    ProcGoto(PROC_OF(PROC), OUTFIT_AT_USE_LEAVE);
}
#pragma force_active off
}
#pragma pop
PORT_C_BEGIN

/* tu file OutfitUseAnswer */
#pragma push
#pragma force_active on
// the answer to the question whether to use the item. the VALUE2 keeps the slot for when the outfit opens again
void OutfitUseAnswer(BasesOutfitProc *PROC) {
  struct Ctor8017B830 *ITEMS;
  struct V8029C298 *HELP;

  switch (lbl_802F99A8.MODE) {
  case PROMPT_YES:
    ITEMS = (struct Ctor8017B830 *)PROC->W.WINDOWS[OUTFIT_ITEMS];
    if (BagSelected(ITEMS)) {
      lbl_802F99A8.MODE = MIND_USE;
      lbl_802F99A8.TARGET = lbl_802F99A8.UNIT;
      lbl_802F99A8.SLOT = ITEMS->SELECTED;
      lbl_802F99A8.VALUE2 = ITEMS->SELECTED;
      MindDoAction(&lbl_802F99A8, PROC_OF(PROC));
    }
    break;
  case PROMPT_NO:
    ProcGoto(PROC_OF(PROC), OUTFIT_AT_USE_CHOOSE);
    break;
  }
  HELP = WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0);
  if (HELP) {
    set_window_message(HELP, "MESS_OUTFIT_IUSE_HELP00");
  }
}
#pragma pop

/* tu file OutfitUseAsk */
#pragma push
PORT_C_END
#pragma cplusplus on

#pragma force_active on
// asks whether to use the item
extern "C" void OutfitUseAsk(BasesOutfitProc *PROC) {
#ifdef __MWERKS__
    Menu8028E500 *MODEL;
    s32 INDEX;
    Item8029BBF4 *ITEM;
#endif
    struct V8029C298 *HELP;

    set_window_message(WindowFind(BASES_LIST_OF(PROC), OUTFIT_QUESTION_ID, 0), "MESS_CONFIRM_ITEMUSE");
#ifdef __MWERKS__
    port_open_base_prompt(PROC_OF(PROC), 0x1A8, MODEL, INDEX, ITEM);
#else
    port_open_base_prompt(PROC_OF(PROC), 0x1A8);
#endif
    HELP = WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0);
    if (HELP != NULL) {
        set_window_message(HELP, "MESS_COMMON_HELP00");
    }
}
#pragma force_active off
#pragma pop
PORT_C_BEGIN

/* tu file OutfitUseInput */
#pragma push
PORT_C_END
#pragma cplusplus on

#pragma force_active on
// the hand on the bag to use something. a goes on when the unit can use the item, y opens the help on it, b ends it
extern "C" void OutfitUseInput(BasesOutfitProc *PROC) {
  Ctor8017B830 *ITEMS;
  struct V8029C298 *QUESTION;
  ItemSlot *ITEM;
  u32 PRESSED;

  ITEMS = (Ctor8017B830 *)PROC->W.WINDOWS[OUTFIT_ITEMS];
  QUESTION = WindowFind(BASES_LIST_OF(PROC), OUTFIT_QUESTION_ID, 0);
  ITEM = BagSelected(ITEMS);
  WindowsInput(BASES_LIST_OF(PROC));
  if (ITEM != BagSelected(ITEMS)) {
    ITEM = BagSelected(ITEMS);
    if ((u8)HelpIsOpen(&lbl_8033AD68)) {
      if (ITEM != NULL) {
        ItemPosition AT = ITEM_POSITION(ITEMS);
        HelpGoToItem(&lbl_8033AD68, ITEM, AT.x, AT.y);
      } else {
        HelpClose(&lbl_8033AD68);
      }
    }
  }
  set_window_message(QUESTION, "MESS_OUTFIT_SELECTIUSE");
  if (event_has_input()) {
    return;
  }
  PRESSED = PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held);
  if ((PRESSED & PAD_KEY_A) && ITEM != NULL && !(u8)HelpIsOpen(&lbl_8033AD68)) {
    if (!(u8)UnitCanUseItem((sptr)lbl_802F99A8.UNIT, ITEM->ITEM)) {
      ItemPosition AT = ITEM_POSITION(ITEMS);
      BasesPopupHelpProc *POPUP = PROC_VIEW_OF(BasesPopupHelpProc, ProcStartBlocking(lbl_8029E6B8, PROC_OF(PROC)));
      POPUP->W.X = AT.x;
      POPUP->W.Y = AT.y;
      POPUP->W.MESSAGE = "MH_IUSE_F01";
    } else {
      SFXPlay("SFX_SYS_SELECT1", 100);
      ProcWake(PROC_OF(PROC));
    }
  } else if ((PRESSED & PAD_KEY_Y) && !(u8)HelpIsOpen(&lbl_8033AD68) && ITEM != NULL) {
    ItemPosition AT = ITEM_POSITION(ITEMS);
    HelpOpenItem(&lbl_8033AD68, PROC_OF(PROC), ITEM, AT.x, AT.y);
    lbl_8033AD68.FLAGS |= lbl_803770D4;
  } else if ((PRESSED & (PAD_KEY_Y | PAD_KEY_B)) && (u8)HelpIsOpen(&lbl_8033AD68)) {
    HelpClose(&lbl_8033AD68);
  } else if ((PRESSED & PAD_KEY_B) && !(u8)HelpIsOpen(&lbl_8033AD68)) {
    ProcGoto(PROC_OF(PROC), OUTFIT_AT_USE_LEAVE);
    SFXPlay("SFX_SYS_CANCEL1", 100);
  }
}
#pragma force_active off
#pragma pop
PORT_C_BEGIN

/* tu file OutfitUseOpen */
#pragma push
// what decides which items can be picked
static inline void set_filter(struct Ctor8017B830 *WINDOW, u8 (*ALLOWS)(void **, void *), void *ARGUMENT) {
  WINDOW->ALLOWS = ALLOWS;
  WINDOW->ALLOWS_ARGUMENT = ARGUMENT;
}

static inline void open_to_use(struct Ctor8017B830 *WINDOW) {
  extern u8 OutfitCanUse(void **SLOT, void *UNIT);
  WINDOW->SHOW_CURSOR = 1;
  WINDOW->HALVES = BAG_ITEMS;
  WINDOW->SHADES_HALF = 1;
  set_filter(WINDOW, OutfitCanUse, lbl_802F99A8.UNIT);
  WINDOW->SELECTED = outfit_first_slot(WINDOW);
}

#pragma force_active on
// the items the unit can use: the lower half of the bag, with the stats beside it
void OutfitUseOpen(BasesOutfitProc *PROC) {
  struct Ctor8017B830 *ITEMS;
  struct V8029C298 *STATS;
  struct V8029C298 *QUESTION;
  struct V8029C298 *HELP;

  ITEMS = (struct Ctor8017B830 *)PROC->W.WINDOWS[OUTFIT_ITEMS];
  open_to_use(ITEMS);
  STATS = WindowFind(BASES_LIST_OF(PROC), OUTFIT_STATS_ID, 0);
  if (STATS->LEFT > 0x138) {
    WindowPlace PLACE;
    set_place(&PLACE, 0x138, STATS->TOP);
    WindowSlideIn(PROC, STATS, &PLACE, 0);
  }
  QUESTION = WindowFind(BASES_LIST_OF(PROC), OUTFIT_QUESTION_ID, 0);
  if (WindowOpacity((Node_801397E8 *)QUESTION) < K_1) {
    WindowFadeIn(PROC, QUESTION, 0);
  }
  set_window_message(QUESTION, "MESS_OUTFIT_SELECTIUSE");
  WindowRaise(BASES_LIST_OF(PROC), ITEMS);
  HELP = WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0);
  if (HELP != NULL) {
    set_window_message(HELP, "MESS_OUTFIT_IUSE_HELP00");
  }
}
#pragma pop

/* tu file OutfitCanUse */
#pragma push
s32 UnitCanUseIt(void *, void *);

#pragma force_active on
// whether the unit can use an item
u8 OutfitCanUse(void **SLOT, void *UNIT) {
  if (SLOT == NULL || *SLOT == NULL) {
    return 0;
  }
  return UnitCanUseIt(UNIT, *SLOT);
}
#pragma pop

/* tu file OutfitUseMakeWindows */
#pragma push
PORT_C_END
#pragma cplusplus on

static inline s16 height_of(V8029C298 *WINDOW) {
  return WINDOW->BOTTOM - WINDOW->TOP;
}

#pragma force_active on
extern "C" {
// opens the windows for the use of an item: the roster slides out, the stats wait at the right of the screen and the question is
// still clear
void OutfitUseMakeWindows(BasesOutfitProc *PROC) {
  V8029B9E4 *STATS;
  V8029DD4C *QUESTION;
  WindowPlace UNITS_TO;

  {
    s16 HEIGHT = height_of(((V8029C298 *)PROC->W.WINDOWS[OUTFIT_UNITS]));
    UNITS_TO.x = ((V8029C298 *)PROC->W.WINDOWS[OUTFIT_UNITS])->LEFT;
    UNITS_TO.y = -HEIGHT;
  }
  WindowSlideOut(PROC, ((V8029C298 *)PROC->W.WINDOWS[OUTFIT_UNITS]), &UNITS_TO, 0);
  STATS = new V8029B9E4(0x260);
  STATS->ID = OUTFIT_STATS_ID;
  STATS->DRAW_FLAGS |= 0x10;
  UnitStatsSetUnit(STATS, (sptr)lbl_802F99A8.UNIT);
  STATS->SHOW_FACE = 0;
  STATS->MOVE_TICKS = 4;
  WindowAdd(BASES_LIST_OF(PROC), STATS);
  QUESTION = new V8029DD4C(0, 0x28, 0x260, 0x3A, 0x226);
  QUESTION->ID = OUTFIT_QUESTION_ID;
  QUESTION->DRAW_FLAGS |= 0x10;
  QUESTION->MARGIN_LEFT = 0x140;
  QUESTION->COLOR = 2;
  QUESTION->ALIGN = 0;
  QUESTION->MOVE_TICKS = 4;
  QUESTION->OPACITY = K_0;
  WindowAdd(BASES_LIST_OF(PROC), QUESTION);
}
#pragma force_active off
}
#pragma pop
PORT_C_BEGIN

/* tu file OutfitUnequipLeave */
#pragma push
#pragma force_active on
// nothing more to take off: the menu again, and the bag as before
void OutfitUnequipLeave(BasesOutfitProc *PROC) {
    MenuProc *MENU;
    s32 CURSOR;
    void *UNITS;
    struct Ctor8017B830 *ITEMS;
    struct V8029C298 *HELP;

    MENU = (MenuProc *)PROC->W.SUBMENU;
    ProcUnhold((Proc802B0BB8 *)MENU);
    CURSOR = MENU->W.CURSOR;
    MenuRefresh(MENU);
    MENU->W.CURSOR = CURSOR;
    ProcHoldParent((Proc802B0BB8 *)PROC->W.SUBMENU);
    ITEMS = (struct Ctor8017B830 *)PROC->W.WINDOWS[OUTFIT_ITEMS];
    UNITS = PROC->W.WINDOWS[OUTFIT_UNITS];
    ITEMS->SHOW_CURSOR = 0;
    ITEMS->HALVES = BAG_WEAPONS | BAG_ITEMS;
    ITEMS->SHADES_HALF = 0;
    ITEMS->ALLOWS = 0;
    ITEMS->ALLOWS_ARGUMENT = 0;
    ITEMS->SELECTED = outfit_first_slot(ITEMS);
    WindowRaise(BASES_LIST_OF(PROC), UNITS);
    if (lbl_802F99A8.UNIT != NULL) {
        MuBlendOpen(lbl_802F99A8.UNIT, 0, 4, 0);
    }
    refresh_outfit_status(PROC);
    HELP = WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0);
    if (HELP != NULL) {
        set_window_message(HELP, "MESS_OUTFIT_HELP01");
    }
}
#pragma pop

/* tu file OutfitUnequipInput */
#pragma push
PORT_C_END
#pragma cplusplus on
#pragma use_lmw_stmw on

// the native caller passes a halfword, the definition reads the whole word
#ifdef __MWERKS__
extern "C" void UnitSetEquip(Unit802BB9C4 *UNIT, s16 SLOT);
#else
extern "C" ItemSlot *UnitSetEquip(Unit802BB9C4 *UNIT, s32 SLOT);
#endif

#ifdef __MWERKS__
#define ITEM_CAN_PICK(ITEMS, SLOT) ((u8)(ITEMS)->can_pick(SLOT))
#else
extern "C" s32 BagCanPick(V8029DCD8 *, void **);
#define ITEM_CAN_PICK(ITEMS, SLOT) BagCanPick(ITEMS, reinterpret_cast<void **>(SLOT))
#endif

// shows the bag again with the hand where it was
static inline void refresh_items(V8029DCD8 *ITEMS, Unit802BB9C4 *UNIT) {
  s16 SLOT = ITEMS->SELECTED;
  ITEMS->set_unit(UNIT);
  ITEMS->SELECTED = SLOT;
}

static inline void unequip(ItemSlot *SLOT) {
  SLOT->EQUIPPED = 0;
}
#pragma force_active on
extern "C" {
// the hand on the bag to take equipment off. a does it, and an amulet changes its wearer back. y opens the help on the item, b
// ends it, as does the last thing the unit had on
void OutfitUnequipInput(BasesOutfitProc *PROC) {
  u32 PRESSED;
  Unit802BB9C4 *UNIT;
  V8029DCD8 *ITEMS;
  ItemSlot *ITEM;
  u8 MORE;

  ITEMS = ((V8029DCD8 *)PROC->W.WINDOWS[OUTFIT_ITEMS]);
  ITEM = BagSelected(ITEMS);
  WindowsInput(BASES_LIST_OF(PROC));
  if (ITEM != BagSelected(ITEMS)) {
    ITEM = BagSelected(ITEMS);
    if ((u8)HelpIsOpen(&lbl_8033AD68)) {
      if (ITEM != NULL) {
        ItemPosition AT = ITEM_POSITION(ITEMS);
        HelpGoToItem(&lbl_8033AD68, ITEM, AT.x, AT.y);
      } else {
        HelpClose(&lbl_8033AD68);
      }
    }
  }
  if (event_has_input()) {
    return;
  }
  PRESSED = PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held);
  if ((PRESSED & PAD_KEY_A) && ITEM != NULL && !(u8)HelpIsOpen(&lbl_8033AD68)) {
    UNIT = (Unit802BB9C4 *)(sptr)lbl_802F99A8.UNIT;
    if (!ITEM_CAN_PICK(ITEMS, ITEM)) {
      SFXPlay("SFX_SYS_MISS1", 100);
      return;
    }
    SFXPlay("SFX_SYS_EQUIP_OFF1", 100);
    unequip(UnitGetItemChecked(lbl_802F99A8.UNIT, ITEMS->SELECTED));
    refresh_items(ITEMS, UNIT);
    switch (ITEMS->HALVES) {
    case BAG_WEAPONS:
      MORE = UnitGetWeapon(UNIT) != NULL;
      break;
    case BAG_ITEMS:
      MORE = UnitGetAccessory(UNIT) != NULL;
      break;
    case BAG_WEAPONS | BAG_ITEMS:
      MORE = 0;
      if (UnitGetWeapon(UNIT) != NULL || UnitGetAccessory(UNIT) != NULL) {
        MORE = 1;
      }
      break;
    }
    if (*ItemGetFlags((Item *)ITEM) & ITEM_BEASTSAMUL) {
      ProcStartBlocking(lbl_8029EC20, PROC_OF(PROC));
    }
    if (!MORE) {
      goto LEAVE;
    }
    return;
  } else if ((PRESSED & PAD_KEY_Y) && !(u8)HelpIsOpen(&lbl_8033AD68) && ITEM != NULL) {
    ItemPosition AT = ITEM_POSITION(ITEMS);
    HelpOpenItem(&lbl_8033AD68, PROC_OF(PROC), ITEM, AT.x, AT.y);
    lbl_8033AD68.FLAGS |= lbl_803770D4;
  } else if ((PRESSED & (PAD_KEY_Y | PAD_KEY_B)) && (u8)HelpIsOpen(&lbl_8033AD68)) {
    HelpClose(&lbl_8033AD68);
  } else if ((PRESSED & PAD_KEY_B) && !(u8)HelpIsOpen(&lbl_8033AD68)) {
  LEAVE:
    ProcGoto(PROC_OF(PROC), OUTFIT_AT_UNEQUIP_LEAVE);
    SFXPlay("SFX_SYS_CANCEL1", 100);
  }
}
#pragma force_active off
}
#pragma pop
PORT_C_BEGIN

/* tu file OutfitUnequipOpen */
#pragma push
u8 OutfitIsEquipped(void **SLOT, void *CONTEXT);

#pragma force_active on
// gives the hand to the bag, with what isn't on in grey. a laguz can only take its accessory off
void OutfitUnequipOpen(BasesOutfitProc *PROC) {
  struct Ctor8017B830 *ITEMS = (struct Ctor8017B830 *)PROC->W.WINDOWS[OUTFIT_ITEMS];
  struct V8029C298 *HELP;
  ITEMS->SHOW_CURSOR = 1;
  if (UnitTstSkill(lbl_802F99A8.UNIT->CLASS->SKILL_BYTES, SID_ANIMALIZE)) {
    ITEMS->HALVES = BAG_ITEMS;
    ITEMS->SHADES_HALF = 1;
  }
  set_filter(ITEMS, OutfitIsEquipped, lbl_802F99A8.UNIT);
  ITEMS->SELECTED = outfit_first_slot(ITEMS);
  WindowRaise(BASES_LIST_OF(PROC), ITEMS);
  HELP = WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0);
  if (HELP != NULL) {
    set_window_message(HELP, "MESS_OUTFIT_IDEQUIP_HELP00");
  }
}
#pragma pop

/* tu file OutfitUnequipHideMenu */
#pragma push
#pragma force_active on
// the menu goes while the player takes something off
void OutfitUnequipHideMenu(BasesOutfitProc *PROC) {
    ProcHold((Proc802B0BB8 *)PROC->W.SUBMENU);
}
#pragma pop

/* tu file OutfitIsEquipped */
#pragma push
#pragma force_active on
// whether an item is on
u8 OutfitIsEquipped(void **SLOT, void *CONTEXT) {
  const ItemSlot *ITEM = (const ItemSlot *)SLOT;
  if (ITEM == 0 || ITEM->ITEM == 0) {
    return 0;
  }
  return ITEM->EQUIPPED != 0;
}
#pragma pop

/* tu file OutfitEquipLeave */
#pragma push
#pragma force_active on
// nothing more to put on: the menu again, and the bag as before
void OutfitEquipLeave(BasesOutfitProc *PROC) {
    MenuProc *MENU;
    s32 CURSOR;
    void *UNITS;
    struct Ctor8017B830 *ITEMS;
    struct V8029C298 *HELP;

    MENU = (MenuProc *)PROC->W.SUBMENU;
    ProcUnhold((Proc802B0BB8 *)MENU);
    CURSOR = MENU->W.CURSOR;
    MenuRefresh(MENU);
    MENU->W.CURSOR = CURSOR;
    ProcHoldParent((Proc802B0BB8 *)PROC->W.SUBMENU);
    ITEMS = (struct Ctor8017B830 *)PROC->W.WINDOWS[OUTFIT_ITEMS];
    UNITS = PROC->W.WINDOWS[OUTFIT_UNITS];
    ITEMS->SHOW_CURSOR = 0;
    ITEMS->HALVES = BAG_WEAPONS | BAG_ITEMS;
    ITEMS->SHADES_HALF = 0;
    ITEMS->ALLOWS = 0;
    ITEMS->ALLOWS_ARGUMENT = 0;
    ITEMS->SELECTED = outfit_first_slot(ITEMS);
    WindowRaise(BASES_LIST_OF(PROC), UNITS);
    if (lbl_802F99A8.UNIT != NULL) {
        MuBlendOpen(lbl_802F99A8.UNIT, 0, 4, 0);
    }
    refresh_outfit_status(PROC);
    HELP = WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0);
    if (HELP != NULL) {
        set_window_message(HELP, "MESS_OUTFIT_HELP01");
    }
}
#pragma pop

/* tu file OutfitEquipInput */
#pragma push
PORT_C_END
#pragma cplusplus on
#pragma use_lmw_stmw on

#pragma force_active on
// the hand on the bag to put equipment on. a does it: a weapon goes to the first slot, and an amulet changes its wearer. y opens the
// help on the item, b ends it
extern "C" void OutfitEquipInput(BasesOutfitProc *PROC) {
  Unit802BB9C4 *UNIT;
  V8029DCD8 *ITEMS;
  ItemSlot *ITEM;
  u32 PRESSED;

  ITEMS = ((V8029DCD8 *)PROC->W.WINDOWS[OUTFIT_ITEMS]);
  ITEM = BagSelected(ITEMS);
  WindowsInput(BASES_LIST_OF(PROC));
  if (ITEM != BagSelected(ITEMS)) {
    ITEM = BagSelected(ITEMS);
    if ((u8)HelpIsOpen(&lbl_8033AD68)) {
      if (ITEM != NULL) {
        ItemPosition AT = ITEM_POSITION(ITEMS);
        HelpGoToItem(&lbl_8033AD68, ITEM, AT.x, AT.y);
      } else {
        HelpClose(&lbl_8033AD68);
      }
    }
  }
  if (event_has_input()) {
    return;
  }
  PRESSED = PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held);
  if ((PRESSED & PAD_KEY_A) && ITEM != NULL && !(u8)HelpIsOpen(&lbl_8033AD68)) {
    UNIT = (Unit802BB9C4 *)(sptr)lbl_802F99A8.UNIT;
    if (!ITEM_CAN_PICK(ITEMS, ITEM)) {
      SFXPlay("SFX_SYS_MISS1", 100);
      return;
    }
    SFXPlay("SFX_SYS_EQUIP_ON1", 100);
    UnitSetEquip(UNIT, ITEMS->SELECTED);
    if (*ItemGetFlags((Item *)ITEM) & (ITEM_WEAPON | ITEM_STAFF)) {
      ITEMS->set_unit(UNIT);
    } else {
      refresh_items(ITEMS, UNIT);
    }
    if ((*ItemGetFlags((Item *)ITEM) & ITEM_BEASTSAMUL) || (UNIT->FLAGS & UNIT_BEAST_ACCESSORY)) {
      ProcStartBlocking(lbl_8029EC20, PROC_OF(PROC));
    }
  } else if ((PRESSED & PAD_KEY_Y) && !(u8)HelpIsOpen(&lbl_8033AD68) && ITEM != NULL) {
    ItemPosition AT = ITEM_POSITION(ITEMS);
    HelpOpenItem(&lbl_8033AD68, PROC_OF(PROC), ITEM, AT.x, AT.y);
    lbl_8033AD68.FLAGS |= lbl_803770D4;
  } else if ((PRESSED & (PAD_KEY_Y | PAD_KEY_B)) && (u8)HelpIsOpen(&lbl_8033AD68)) {
    HelpClose(&lbl_8033AD68);
  } else if ((PRESSED & PAD_KEY_B) && !(u8)HelpIsOpen(&lbl_8033AD68)) {
    ProcGoto(PROC_OF(PROC), OUTFIT_AT_EQUIP_LEAVE);
    SFXPlay("SFX_SYS_CANCEL1", 100);
  }
}
#pragma force_active off
#pragma pop
PORT_C_BEGIN

/* tu file OutfitEquipOpen */
#pragma push
s32 OutfitCanEquip(void **SLOT, void *UNIT);

#ifdef __MWERKS__
static inline void set_equip_filter(struct Ctor8017B830 *WINDOW, s32 (*ALLOWS)(void **, void *), void *ARGUMENT) {
  WINDOW->ALLOWS_WORD = ALLOWS;
  WINDOW->ALLOWS_ARGUMENT = ARGUMENT;
}
#else
static u8 equip_slot(void **SLOT, void *CONTEXT) {
  return (u8)OutfitCanEquip(SLOT, CONTEXT);
}
#endif

#pragma force_active on
// gives the hand to the bag, with what the unit can't put on in grey. a laguz only has the lower half
void OutfitEquipOpen(BasesOutfitProc *PROC) {
  struct Ctor8017B830 *ITEMS = (struct Ctor8017B830 *)PROC->W.WINDOWS[OUTFIT_ITEMS];
  struct V8029C298 *HELP;
  ITEMS->SHOW_CURSOR = 1;
  if (UnitTstSkill(lbl_802F99A8.UNIT->CLASS->SKILL_BYTES, SID_ANIMALIZE)) {
    ITEMS->HALVES = BAG_ITEMS;
    ITEMS->SHADES_HALF = 1;
  }
#ifdef __MWERKS__
  set_equip_filter(ITEMS, OutfitCanEquip, lbl_802F99A8.UNIT);
#else
  set_filter(ITEMS, equip_slot, lbl_802F99A8.UNIT);
#endif
  ITEMS->SELECTED = outfit_first_slot(ITEMS);
  WindowRaise(BASES_LIST_OF(PROC), ITEMS);
  HELP = WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0);
  if (HELP != NULL) {
    set_window_message(HELP, "MESS_OUTFIT_IEQUIP_HELP00");
  }
}
#pragma pop

/* tu file OutfitEquipHideMenu */
#pragma push
#pragma force_active on
// the menu goes while the player puts something on
void OutfitEquipHideMenu(BasesOutfitProc *PROC) {
    ProcHold((Proc802B0BB8 *)PROC->W.SUBMENU);
}
#pragma pop

/* tu file OutfitCanEquip */
#pragma push
u8 UnitCanEquip(void *, void *);

#pragma force_active on
// whether the unit can put an item on, staves never
s32 OutfitCanEquip(void **SLOT, void *UNIT) {
  if (SLOT == NULL || *SLOT == NULL) {
    return 0;
  }
  return (*ItemGetFlags((Item *)SLOT) & ITEM_STAFF) ? 0 : UnitCanEquip(UNIT, *SLOT);
}
#pragma pop

/* tu file OutfitItemListLeave */
#pragma push
PORT_C_END
#pragma cplusplus on

static inline void release(void *&SLOT) {
  V80299D84 *WINDOW = (V80299D84 *)SLOT;
  if (WINDOW != 0) {
    if (--WINDOW->REFERENCES == 0) {
      delete WINDOW;
    }
    SLOT = 0;
  }
}

extern "C" {
void RosterSelect(Ctor8016A5D8 *UNITS, s16 INDEX);
}

#pragma force_active on
extern "C" {
// leaves the trade by item: the roster comes back in with the hand on the unit, the grid and the line over it slide out
void OutfitItemListLeave(BasesOutfitProc *PROC) {
  Ctor8016A5D8 *UNITS;

  UNITS = (Ctor8016A5D8 *)PROC->W.WINDOWS[OUTFIT_UNITS];
  WindowAdd(BASES_LIST_OF(PROC), UNITS);
  {
    Place UNITS_TO(UNITS->LEFT, 0x10);
    WindowSlideIn(PROC, UNITS, &UNITS_TO, 0);
  }
  RosterSelect(UNITS, UNITS->MARKED);
  UNITS->SHOW_MARKED = 0;
  UNITS->ALLOWS = 0;
  UNITS->ALLOWS_ARGUMENT = 0;
  {
    Place GRID_TO(0x260, ((struct V8029C298 *)PROC->W.WINDOWS[OUTFIT_GRID])->TOP);
    WindowSlideOut(PROC, PROC->W.WINDOWS[OUTFIT_GRID], &GRID_TO, 1);
  }
  release(PROC->W.WINDOWS[OUTFIT_GRID]);
#ifdef __MWERKS__
  {
    Place OWNER_TO(0x260, ((struct V8029C298 *)PROC->W.WINDOWS[OUTFIT_ITEM_OWNER])->TOP);
    WindowSlideOut(PROC, PROC->W.WINDOWS[OUTFIT_ITEM_OWNER], &OWNER_TO, 0);
  }
#else
  {
    TradeDetailWindow *DETAIL = static_cast<TradeDetailWindow *>(PROC->W.WINDOWS[OUTFIT_ITEM_OWNER]);
    Place OWNER_TO(0x260, DETAIL->TOP);
    WindowSlideOut(PROC, DETAIL, &OWNER_TO, 0);
  }
#endif
  release(PROC->W.WINDOWS[OUTFIT_ITEM_OWNER]);
  WindowRemove(BASES_LIST_OF(PROC), (V80299D84 *)PROC->W.WINDOWS[OUTFIT_PARTNER_ITEMS]);
  release(PROC->W.WINDOWS[OUTFIT_PARTNER_ITEMS]);
}
#pragma force_active off
}
#pragma pop
PORT_C_BEGIN

/* tu file OutfitItemListTraded */
#pragma push
#pragma force_active on
// after the trade: both units are shown as they are now, and the hand is back on the list of items
void OutfitItemListTraded(BasesOutfitProc *PROC) {

  if (lbl_802F99A8.UNIT != NULL) {
    MuBlendOpen(lbl_802F99A8.UNIT, 0, 4, 0);
  }
  if (lbl_802F99A8.TARGET != NULL) {
    MuBlendOpen(lbl_802F99A8.TARGET, 0, 4, 0);
  }
  refresh_outfit_status(PROC);
  ProcGoto(PROC_OF(PROC), OUTFIT_AT_LIST_CHOOSE);
}
#pragma pop

/* tu file OutfitItemListTradeClosed */
#pragma push
PORT_C_END
#pragma cplusplus on

#pragma force_active on
// the trade window has closed: both bags and the list of items again
extern "C" void OutfitItemListTradeClosed(BasesOutfitProc *PROC) {
#ifdef __MWERKS__
  Ctor8017B830 *PARTNER_ITEMS;
#endif
  Ctor8017B60C *GRID;
  s8 i;
  ItemSlot *SLOT;

#ifdef __MWERKS__
  PARTNER_ITEMS = (Ctor8017B830 *)PROC->W.WINDOWS[OUTFIT_PARTNER_ITEMS];
  ((Ctor8017B830 *)PROC->W.WINDOWS[OUTFIT_ITEMS])->set_unit(lbl_802F99A8.UNIT);
  PARTNER_ITEMS->set_unit(lbl_802F99A8.TARGET);
#else
  static_cast<Ctor8017B830 *>(PROC->W.WINDOWS[OUTFIT_ITEMS])->set_unit(lbl_802F99A8.UNIT);
  static_cast<Ctor8017B830 *>(PROC->W.WINDOWS[OUTFIT_PARTNER_ITEMS])->set_unit(lbl_802F99A8.TARGET);
#endif
  GRID = static_cast<Ctor8017B60C *>(PROC->W.WINDOWS[OUTFIT_GRID]);
  ItemListRefreshUnit(GRID, lbl_802F99A8.UNIT);
  ItemListRefreshUnit(GRID, lbl_802F99A8.TARGET);
  ItemListSort(GRID);
  // the unit's own items are not in the list
  for (i = 0; i < 8; i++) {
    SLOT = UnitGetItemChecked(lbl_802F99A8.UNIT, i);
    if (SLOT->ITEM != NULL) {
      ItemListRemove(GRID, SLOT);
    }
  }
  ItemListClampSelection(GRID);
  WindowsShow(BASES_LIST_OF(PROC));
  ProcStartBlocking(lbl_8029EC48, PROC_OF(PROC));
  ProcWake(PROC_OF(PROC));
}
#pragma force_active off
#pragma pop
PORT_C_BEGIN

/* tu file OutfitItemListTrade */
#pragma push
#pragma force_active on
// opens the trade window with the unit that has the item, on the slot it is in
void OutfitItemListTrade(BasesOutfitProc *PROC) {
  Unit802BB9C4 *PARTNER = lbl_802F99A8.TARGET;
  ItemSlot *CHOSEN = ItemListSelected((struct Ctor8017B60C *)PROC->W.WINDOWS[OUTFIT_GRID])->ITEM;
  s8 i;
  ItemSlot *SLOT;

  for (i = 0; i < 8; i++) {
    SLOT = UnitGetItemChecked(PARTNER, i);
    if (SLOT->ITEM != NULL && SLOT == CHOSEN) {
      break;
    }
  }
  (*(void (*)(BasesOutfitProc *, s32, s32, s8))&(*(void (*)(BasesOutfitProc *, s32, s32, s8))&TradeOpenFromBases))(PROC, 0xCC, 1, i);
  WindowsHide(BASES_LIST_OF(PROC));
}
#pragma pop

/* tu file OutfitItemListSlotInput */
#pragma push
PORT_C_END
#pragma cplusplus on
#pragma use_lmw_stmw on

#ifdef __MWERKS__
// the hand of a window as it is drawn, both halves at once
static inline const Pos__10 &hand_of(const V8029DCD8 *ITEMS) { return *(const Pos__10 *)&ITEMS->CURSOR_X; }
#endif

#pragma force_active on
#ifdef __MWERKS__
// the hand on the bag, to choose the slot for an item of the convoy. a swaps the two, and what was in the slot goes into the convoy.
// y opens the help on the item, b goes back to the list
extern "C" void OutfitItemListSlotInput(BasesOutfitProc *PROC) {
  s32 HELD;
  ItemGridSelection *CHOSEN;
  ItemSlot *SLOT;
  bool HAS_ITEM;
  ItemSlot *STORED;
  ItemSlot PREVIOUS;
  s32 FREE;
  u8 SWAPPED;
  Ctor8017B60C *CONVOY;
  s32 PRESSED;
  Ctor8017B60C *GRID;
  Ctor8017B830 *ITEMS;
  ItemSlot *ITEM;

  ITEMS = ((Ctor8017B830 *)PROC->W.WINDOWS[OUTFIT_ITEMS]);
  GRID = ((Ctor8017B60C *)PROC->W.WINDOWS[OUTFIT_GRID]);
  ITEM = BagSelected(ITEMS);
  WindowsInput(BASES_LIST_OF(PROC));
  if (ITEM != BagSelected(ITEMS)) {
    ITEM = BagSelected(ITEMS);
    if ((u8)HelpIsOpen(&lbl_8033AD68)) {
      if (ITEM != NULL && ITEM->ITEM != 0) {
        ItemPosition AT = ITEM_POSITION(ITEMS);
        HelpGoToItem(&lbl_8033AD68, ITEM, AT.x, AT.y);
      } else {
        HelpClose(&lbl_8033AD68);
      }
    }
  }
  if (event_has_input() == 0) {
    HELD = PLAYER_PAD->held;
    PRESSED = HELD & (PLAYER_PAD->prev ^ HELD);
    if ((PRESSED & PAD_KEY_A) && (ITEM != NULL) && !(u8)HelpIsOpen(&lbl_8033AD68)) {
      if (*ItemGetFlags(ITEM) & ITEM_FANG) {
        ItemPosition AT = ITEM_POSITION(ITEMS);
        BasesPopupHelpProc *POPUP = PROC_VIEW_OF(BasesPopupHelpProc, ProcStartBlocking(lbl_8029E6B8, PROC_OF(PROC)));
        POPUP->W.X = AT.x;
        POPUP->W.Y = AT.y;
        POPUP->W.MESSAGE = "MH_YUSO_STORE_F02";
        return;
      }
      CONVOY = ((Ctor8017B60C *)PROC->W.WINDOWS[OUTFIT_GRID]);
      SLOT = ((ItemSlot *)PROC->W.WINDOWS[OUTFIT_ITEMS]);
      CHOSEN = ItemListSelected(CONVOY);
      SLOT = BagSelected(SLOT);
      if (SLOT != NULL && CHOSEN != NULL) {
        HAS_ITEM = SLOT->ITEM != 0;
        ItemCopy(&PREVIOUS, SLOT);
        ItemAssign(SLOT, CHOSEN->ITEM);
        ItemListRemove(CONVOY, CHOSEN->ITEM);
        ItemListClampSelection(CONVOY);
        ItemSlotClear(CHOSEN->ITEM);
        if (HAS_ITEM) {
          FREE = ConvoyFindFree(CONVOY_ITEMS);
          ConvoyAdd(CONVOY_ITEMS, &PREVIOUS);
          STORED = &CONVOY_ITEMS[FREE];
          ItemListAdd(CONVOY, STORED, 0);
          ItemListSort(CONVOY);
          CONVOY->select_tab(CONVOY->item_tab(STORED));
          s32 INDEX = ItemListFindRow(CONVOY, (uptr)STORED);
          ItemListSelect(CONVOY, INDEX);
        }
        lbl_802F99A8.TARGET = 0;
        ProcStartBlocking(lbl_8029EC48, PROC_OF(PROC));
        ItemSlotDestroy(&PREVIOUS, -1);
        SWAPPED = 1;
      } else {
        SWAPPED = 0;
      }
      if (!SWAPPED) {
        SFXPlay("SFX_SYS_MISS1", 0x64U);
        return;
      }
      GRID->SHOW_MARKED = 0;
      Pos__10 HAND(hand_of(ITEMS));
      HAND.x += ITEMS->LEFT - GRID->LEFT;
      GRID->CURSOR_X = HAND.x;
      GRID->CURSOR_Y = HAND.y;
      WindowRaise(BASES_LIST_OF(PROC), GRID);
      ITEMS->TAKES_EMPTY = 0;
      ITEMS->HALVES = BAG_WEAPONS | BAG_ITEMS;
      ITEMS->SHADES_HALF = 0;
      ITEMS->SHOW_CURSOR = 0;
      GRID->SHOW_CURSOR = 1;
      ProcGoto(PROC_OF(PROC), OUTFIT_AT_LIST_CHOOSE);
      SFXPlay("SFX_SYS_SELECT1", 0x64U);
      return;
    }
    if ((PRESSED & PAD_KEY_Y) && !(u8)HelpIsOpen(&lbl_8033AD68) && (ITEM != NULL) && (ITEM->ITEM != 0)) {
      ItemPosition AT = ITEM_POSITION(ITEMS);
      HelpOpenItem(&lbl_8033AD68, PROC_OF(PROC), ITEM, AT.x, AT.y);
      lbl_8033AD68.FLAGS |= lbl_803770D4;
      return;
    }
    if ((PRESSED & (PAD_KEY_Y | PAD_KEY_B)) && (u8)HelpIsOpen(&lbl_8033AD68)) {
      HelpClose(&lbl_8033AD68);
      return;
    }
    if ((PRESSED & PAD_KEY_B) && !(u8)HelpIsOpen(&lbl_8033AD68)) {
      GRID->SHOW_MARKED = 0;
      ItemListSelect(GRID, GRID->MARKED_ROW);
      Pos__10 HAND(hand_of(ITEMS));
      HAND.x += ITEMS->LEFT - GRID->LEFT;
      GRID->CURSOR_X = HAND.x;
      GRID->CURSOR_Y = HAND.y;
      WindowRaise(BASES_LIST_OF(PROC), GRID);
      ITEMS->TAKES_EMPTY = 0;
      ITEMS->HALVES = BAG_WEAPONS | BAG_ITEMS;
      ITEMS->SHADES_HALF = 0;
      ITEMS->SHOW_CURSOR = 0;
      GRID->SHOW_CURSOR = 1;
      ProcGoto(PROC_OF(PROC), OUTFIT_AT_LIST_CHOOSE);
      SFXPlay("SFX_SYS_CANCEL1", 0x64U);
    }
  }
}
#else
static CtorSize outfit_item_position(const V8029DCD8 &PANEL) {
  CtorSize POSITION{0, 0};
  if (PANEL.SELECTED >= 0) {
    POSITION.x = PANEL.MARGIN_X;
    POSITION.y = PANEL.MARGIN_Y + PANEL.SELECTED * PANEL.ROW_HEIGHT + (PANEL.SELECTED >= 4 && PANEL.SELECTED <= 7 ? 0x18 : 0);
  }
  return PANEL.client_position(POSITION);
}

extern "C" void OutfitItemListSlotInput(BasesOutfitProc *PROC) {
  BasesListProc *LIST = BASES_LIST_OF(PROC);
  Ctor8017B830 *ITEMS = static_cast<Ctor8017B830 *>(PROC->W.WINDOWS[OUTFIT_ITEMS]);
  ItemGridTabWindow *GRID = static_cast<ItemGridTabWindow *>(PROC->W.WINDOWS[OUTFIT_GRID]);
  ItemSlot *BEFORE = BagSelected(ITEMS);
  WindowsInput(LIST);
  ItemSlot *SLOT = BagSelected(ITEMS);
  if (BEFORE != SLOT && (u8)HelpIsOpen(&lbl_8033AD68)) {
    if (SLOT != NULL && SLOT->ITEM != NULL) {
      const CtorSize POSITION = outfit_item_position(*ITEMS);
      HelpGoToItem(&lbl_8033AD68, SLOT, POSITION.x, POSITION.y);
    } else {
      HelpClose(&lbl_8033AD68);
    }
  }
  if (event_has_input() != 0) return;
  const u32 HELD = PLAYER_PAD->held;
  const u32 PRESSED = HELD & (PLAYER_PAD->prev ^ HELD);
  const bool HELP_OPEN = (u8)HelpIsOpen(&lbl_8033AD68) != 0;
  if ((PRESSED & PAD_KEY_A) && SLOT != NULL && !HELP_OPEN) {
    if (*ItemGetFlags(SLOT) & ITEM_FANG) {
      const CtorSize POSITION = outfit_item_position(*ITEMS);
      // the creator returns the generic process record, this script starts the popup help process
      BasesPopupHelpProc *POPUP = view_of<BasesPopupHelpProc>(
        ProcStartBlocking(lbl_8029E6B8, process_of(PROC)));
      POPUP->W.X = POSITION.x;
      POPUP->W.Y = POSITION.y;
      POPUP->W.MESSAGE = "MH_YUSO_STORE_F02";
      return;
    }
    ItemGridEntry *SELECTION = GRID->selection();
    if (SELECTION == NULL) {
      SFXPlay("SFX_SYS_MISS1", 0x64U);
      return;
    }

    const bool HAS_ITEM = SLOT->ITEM != NULL;
    ItemSlot PREVIOUS;
    ItemSlot *CHOSEN = SELECTION->ITEM;
    ItemCopy(&PREVIOUS, SLOT);
    ItemAssign(SLOT, CHOSEN);
    GRID->remove(CHOSEN);
    GRID->select_index(GRID->SELECTIONS[GRID->selected_tab()]);
    ItemSlotClear(CHOSEN);
    if (HAS_ITEM) {
      // the selected convoy slot was just cleared
      ItemSlot *STORED = CONVOY_ITEMS;
      while (STORED->ITEM != NULL) ++STORED;
      ConvoyAdd(CONVOY_ITEMS, &PREVIOUS);
      GRID->append(STORED, NULL);
      GRID->sort();
      const s32 TAB = GRID->item_tab(*STORED);
      GRID->select_tab(TAB);
      GRID->select_index(GRID->slot_index(GRID->selected_tab(), STORED));
    }
    lbl_802F99A8.TARGET = 0;
    ProcStartBlocking(lbl_8029EC48, process_of(PROC));
    ItemSlotDestroy(&PREVIOUS, -1);
  } else if ((PRESSED & PAD_KEY_Y) && !HELP_OPEN && SLOT != NULL && SLOT->ITEM != NULL) {
    const CtorSize POSITION = outfit_item_position(*ITEMS);
    HelpOpenItem(&lbl_8033AD68, process_of(PROC), SLOT, POSITION.x, POSITION.y);
    lbl_8033AD68.FLAGS |= lbl_803770D4;
    return;
  } else if ((PRESSED & (PAD_KEY_Y | PAD_KEY_B)) && HELP_OPEN) {
    HelpClose(&lbl_8033AD68);
    return;
  } else if ((PRESSED & PAD_KEY_B) && !HELP_OPEN) {
    GRID->SHOW_MARKED = 0;
    GRID->select_index(GRID->MARKED_ROW);
  } else {
    return;
  }

  GRID->SHOW_MARKED = 0;
  GRID->CURSOR_X = ITEMS->CURSOR_X + ITEMS->LEFT - GRID->LEFT;
  GRID->CURSOR_Y = ITEMS->CURSOR_Y;
  WindowRaise(LIST, GRID);
  ITEMS->TAKES_EMPTY = 0;
  ITEMS->HALVES = BAG_WEAPONS | BAG_ITEMS;
  ITEMS->SHADES_HALF = 0;
  ITEMS->SHOW_CURSOR = 0;
  GRID->SHOW_CURSOR = 1;
  ProcGoto(process_of(PROC), OUTFIT_AT_LIST_CHOOSE);
  SFXPlay(PRESSED & PAD_KEY_A ? "SFX_SYS_SELECT1" : "SFX_SYS_CANCEL1", 0x64U);
}
#endif
#pragma pop
PORT_C_BEGIN

/* tu file OutfitItemListToBag */
#pragma push
#pragma force_active on
// the hand goes from the list over to the bag, to the first empty slot of the half the item belongs in, or to the first one
void OutfitItemListToBag(BasesOutfitProc *PROC) {
#ifdef __MWERKS__
  ItemGridTabWindowNative *GRID;
#else
  ItemGridTabWindow *GRID;
#endif
  struct Ctor8017B830 *ITEMS;
  Pt8014071C HAND;
  s16 SLOT;
  Item *CHOSEN;
  ItemMenu80164998 *PICKER;
  s16 GRID_X;

  ITEMS = (struct Ctor8017B830 *)PROC->W.WINDOWS[OUTFIT_ITEMS];
#ifdef __MWERKS__
  GRID = (ItemGridTabWindowNative *)PROC->W.WINDOWS[OUTFIT_GRID];
#else
  GRID = static_cast<ItemGridTabWindow *>(PROC->W.WINDOWS[OUTFIT_GRID]);
#endif
  WindowRaise(BASES_LIST_OF(PROC), ITEMS);
  ITEMS->TAKES_EMPTY = 1;
  CHOSEN = ItemListSelected((struct Ctor8017B60C *)GRID)->ITEM;
  if (*ItemGetFlags(CHOSEN) & (ITEM_WEAPON | ITEM_STAFF)) {
    ITEMS->HALVES = BAG_WEAPONS;
    ITEMS->SHADES_HALF = 1;
  } else {
    ITEMS->HALVES = BAG_ITEMS;
    ITEMS->SHADES_HALF = 1;
  }
  PICKER = (ItemMenu80164998 *)ITEMS;
  SLOT = BagEmptySlot(PICKER);
  if (SLOT >= 0) {
    ITEMS->SELECTED = SLOT;
  } else {
    ITEMS->SELECTED = BagSlotBelow(PICKER, 0);
  }
#ifdef __MWERKS__
  HAND = GRID->BASE.CURSOR;
  GRID_X = GRID->BASE.BASE.BASE.LEFT;
#else
  HAND.X = GRID->CURSOR_X;
  HAND.Y = GRID->CURSOR_Y;
  GRID_X = GRID->LEFT;
#endif
  HAND.X += GRID_X - ITEMS->LEFT;
  ITEMS->CURSOR_X = HAND.X;
  ITEMS->CURSOR_Y = HAND.Y;
  ITEMS->SHOW_CURSOR = 1;
}
#pragma pop

/* tu file OutfitItemListInput */
#pragma push
PORT_C_END
#pragma cplusplus on

// the unit with what it has now: a weapon in hand, on the map and in the summary
static inline void refresh_unit(BasesOutfitProc *PROC) {
  if (UnitGetEquipWepI(lbl_802F99A8.UNIT) < 0) {
    UnitEquipWeapon(lbl_802F99A8.UNIT, -1);
  }
  if (lbl_802F99A8.UNIT != NULL) {
    MuBlendOpen(lbl_802F99A8.UNIT, 0, 4, 0);
  }
  refresh_outfit_status(PROC);
}

#pragma force_active on
#ifdef __MWERKS__
// the hand on the list of what everyone has. a takes the item: from the convoy the player chooses a slot for it, from another unit the
// trade window opens. y opens the help on the item, x goes over to the roster, b leaves the trade
extern "C" void OutfitItemListInput(BasesOutfitProc *PROC) {
  TradeDetailNative *DETAIL;
  Ctor8017B60C *GRID;
  ItemGridSelection *SELECTED;
  struct V8029C298 *HELP;
  s32 PRESSED;
  s32 HELD;

  GRID = ((Ctor8017B60C *)PROC->W.WINDOWS[OUTFIT_GRID]);
  DETAIL = (TradeDetailNative *)PROC->W.WINDOWS[OUTFIT_ITEM_OWNER];
  SELECTED = ItemListSelected(GRID);
  if (SELECTED != NULL) {
    HELP = WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0);
    if (HELP != NULL) {
      set_window_message(HELP, "MESS_OUTFIT_ITRADE_HELP01");
    }
  } else {
    HELP = WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0);
    if (HELP != NULL) {
      set_window_message(HELP, "MESS_OUTFIT_ITRADE_HELP01N");
    }
  }
  WindowsInput(BASES_LIST_OF(PROC));
  if (SELECTED != ItemListSelected(GRID)) {
    SELECTED = ItemListSelected(GRID);
    if ((u8)HelpIsOpen(&lbl_8033AD68)) {
      if (SELECTED != NULL) {
        ItemPosition AT = GRID->selection_position();
        HelpGoToItem(&lbl_8033AD68, SELECTED->ITEM, AT.x, AT.y);
      } else {
        HelpClose(&lbl_8033AD68);
      }
    }
  }
  DETAIL->ROW = SELECTED;
  if (SELECTED != NULL) {
    DETAIL->UNIT = SELECTED->UNIT;
  } else {
    DETAIL->UNIT = 0;
  }
  if (event_has_input() == 0) {
    HELD = PLAYER_PAD->held;
    PRESSED = HELD & (PLAYER_PAD->prev ^ HELD);
    if ((PRESSED & PAD_KEY_A) && (SELECTED != NULL) && !(u8)HelpIsOpen(&lbl_8033AD68)) {
      if (SELECTED->UNIT == NULL) {
        GRID->SHOW_MARKED = 1;
        GRID->MARKED_ROW = ItemListSelectedRow(GRID);
        GRID->SHOW_CURSOR = 0;
        ProcGoto(PROC_OF(PROC), OUTFIT_AT_LIST_CHOOSE_SLOT);
      } else {
        refresh_unit(PROC);
        lbl_802F99A8.TARGET = SELECTED->UNIT;
        ProcGoto(PROC_OF(PROC), OUTFIT_AT_LIST_TRADE);
      }
      SFXPlay("SFX_SYS_SELECT1", 0x64U);
      return;
    }
    if ((PRESSED & PAD_KEY_Y) && !(u8)HelpIsOpen(&lbl_8033AD68) && (SELECTED != NULL)) {
      ItemPosition AT = GRID->selection_position();
      HelpOpenItem(&lbl_8033AD68, PROC_OF(PROC), SELECTED->ITEM, AT.x, AT.y);
      lbl_8033AD68.FLAGS |= lbl_803770D4;
      return;
    }
    if ((PRESSED & PAD_KEY_X) && !(u8)HelpIsOpen(&lbl_8033AD68)) {
      refresh_unit(PROC);
      ProcGoto(PROC_OF(PROC), OUTFIT_AT_TRADE_PARTNERS);
      SFXPlay("SFX_SYS_INFO_WINDOW_SELECT1", 0x64U);
      return;
    }
    if ((PRESSED & (PAD_KEY_Y | PAD_KEY_B)) && (u8)HelpIsOpen(&lbl_8033AD68)) {
      HelpClose(&lbl_8033AD68);
      return;
    }
    if ((PRESSED & PAD_KEY_B) && !(u8)HelpIsOpen(&lbl_8033AD68)) {
      refresh_unit(PROC);
      ProcGoto(PROC_OF(PROC), OUTFIT_AT_LIST_LEAVE);
      SFXPlay("SFX_SYS_CANCEL1", 0x64U);
    }
  }
}
#else
extern "C" void OutfitItemListInput(BasesOutfitProc *PROC) {
  ItemGridTabWindow *GRID = static_cast<ItemGridTabWindow *>(PROC->W.WINDOWS[OUTFIT_GRID]);
  TradeDetailWindow *DETAIL = static_cast<TradeDetailWindow *>(PROC->W.WINDOWS[OUTFIT_ITEM_OWNER]);
  ItemGridEntry *SELECTED = GRID->selection();
  struct V8029C298 *HELP;
  s32 PRESSED;
  s32 HELD;

  if (SELECTED != NULL) {
    HELP = WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0);
    if (HELP != NULL) {
      set_window_message(HELP, "MESS_OUTFIT_ITRADE_HELP01");
    }
  } else {
    HELP = WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0);
    if (HELP != NULL) {
      set_window_message(HELP, "MESS_OUTFIT_ITRADE_HELP01N");
    }
  }
  WindowsInput(BASES_LIST_OF(PROC));
  if (SELECTED != GRID->selection()) {
    SELECTED = GRID->selection();
    if ((u8)HelpIsOpen(&lbl_8033AD68)) {
      if (SELECTED != NULL) {
        const CtorSize AT = GRID->selection_position();
        HelpGoToItem(&lbl_8033AD68, SELECTED->ITEM, AT.x, AT.y);
      } else {
        HelpClose(&lbl_8033AD68);
      }
    }
  }
  DETAIL->set_selection(SELECTED);
  if (event_has_input() == 0) {
    HELD = PLAYER_PAD->held;
    PRESSED = HELD & (PLAYER_PAD->prev ^ HELD);
    if ((PRESSED & PAD_KEY_A) && (SELECTED != NULL) && !(u8)HelpIsOpen(&lbl_8033AD68)) {
      if (SELECTED->UNIT == NULL) {
        GRID->SHOW_MARKED = 1;
        GRID->MARKED_ROW = GRID->SELECTIONS[GRID->selected_tab()];
        GRID->SHOW_CURSOR = 0;
        ProcGoto(PROC_OF(PROC), OUTFIT_AT_LIST_CHOOSE_SLOT);
      } else {
        refresh_unit(PROC);
        lbl_802F99A8.TARGET = SELECTED->UNIT;
        ProcGoto(PROC_OF(PROC), OUTFIT_AT_LIST_TRADE);
      }
      SFXPlay("SFX_SYS_SELECT1", 0x64U);
      return;
    }
    if ((PRESSED & PAD_KEY_Y) && !(u8)HelpIsOpen(&lbl_8033AD68) && (SELECTED != NULL)) {
      const CtorSize AT = GRID->selection_position();
      HelpOpenItem(&lbl_8033AD68, PROC_OF(PROC), SELECTED->ITEM, AT.x, AT.y);
      lbl_8033AD68.FLAGS |= lbl_803770D4;
      return;
    }
    if ((PRESSED & PAD_KEY_X) && !(u8)HelpIsOpen(&lbl_8033AD68)) {
      refresh_unit(PROC);
      ProcGoto(PROC_OF(PROC), OUTFIT_AT_TRADE_PARTNERS);
      SFXPlay("SFX_SYS_INFO_WINDOW_SELECT1", 0x64U);
      return;
    }
    if ((PRESSED & (PAD_KEY_Y | PAD_KEY_B)) && (u8)HelpIsOpen(&lbl_8033AD68)) {
      HelpClose(&lbl_8033AD68);
      return;
    }
    if ((PRESSED & PAD_KEY_B) && !(u8)HelpIsOpen(&lbl_8033AD68)) {
      refresh_unit(PROC);
      ProcGoto(PROC_OF(PROC), OUTFIT_AT_LIST_LEAVE);
      SFXPlay("SFX_SYS_CANCEL1", 0x64U);
    }
  }
}
#endif
#pragma pop
PORT_C_BEGIN

/* tu file OutfitItemListNop */
#pragma push
#pragma force_active on
// an empty step before the input of the item list
void OutfitItemListNop(void) {

}
#pragma pop

/* tu file OutfitItemListShow */
#pragma push
PORT_C_END
#pragma cplusplus on

#pragma force_active on
// back to the list of what everyone has: the roster and the other bag slide out, the grid and the line with the owner come in
extern "C" void OutfitItemListShow(BasesOutfitProc *PROC) {
  struct V8029C298 *WINDOW;
  Ctor8017B830 *ITEMS;
  struct V8029C298 *GRID;
  struct V8029C298 *DETAIL;

  WINDOW = WindowFind(BASES_LIST_OF(PROC), OUTFIT_UNITS_ID, 0);
  if (WINDOW != NULL) {
    Place UNITS_TO(WINDOW->LEFT, -(s16) (WINDOW->BOTTOM - WINDOW->TOP));
    WindowSlideOut(PROC, WINDOW, &UNITS_TO, 0);
  }
  ITEMS = (Ctor8017B830 *)PROC->W.WINDOWS[OUTFIT_ITEMS];
  ITEMS->TITLE = BAG_TITLE_FACE;
  ITEMS->SHOW_FACE = 0;
  WINDOW = WindowFind(BASES_LIST_OF(PROC), OUTFIT_PARTNER_ITEMS_ID, 0);
  if (WINDOW != NULL) {
    Place PARTNER_TO(0x260, WINDOW->TOP);
    WindowSlideOut(PROC, WINDOW, &PARTNER_TO, 0);
  }
  GRID = WindowFind(BASES_LIST_OF(PROC), OUTFIT_GRID_ID, 0);
  if (GRID == NULL) {
    GRID = (struct V8029C298 *)PROC->W.WINDOWS[OUTFIT_GRID];
    WindowAdd(BASES_LIST_OF(PROC), GRID);
  }
  if (GRID->LEFT != 0x138) {
    Place GRID_TO(0x138, GRID->TOP);
    WindowSlideIn(PROC, GRID, &GRID_TO, 1);
  }
#ifdef __MWERKS__
  DETAIL = WindowFind(BASES_LIST_OF(PROC), OUTFIT_ITEM_OWNER_ID, 0);
  if (DETAIL == NULL) {
    DETAIL = (struct V8029C298 *)PROC->W.WINDOWS[OUTFIT_ITEM_OWNER];
    WindowAdd(BASES_LIST_OF(PROC), DETAIL);
  }
#else
  DETAIL = WindowFind(BASES_LIST_OF(PROC), OUTFIT_ITEM_OWNER_ID, 0);
  if (DETAIL == NULL) {
    DETAIL = static_cast<TradeDetailWindow *>(PROC->W.WINDOWS[OUTFIT_ITEM_OWNER]);
    WindowAdd(BASES_LIST_OF(PROC), DETAIL);
  }
#endif
  if (DETAIL->LEFT != 0x138) {
    Place OWNER_TO(0x138, DETAIL->TOP);
    WindowSlideIn(PROC, DETAIL, &OWNER_TO, 0);
  }
  WindowRaise(BASES_LIST_OF(PROC), GRID);
  WINDOW = WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0);
  if (WINDOW != NULL) {
    set_window_message(WINDOW, "MESS_OUTFIT_ITRADE_HELP01");
  }
}
#pragma force_active off
#pragma pop
PORT_C_BEGIN

/* tu file OutfitItemListOpen */
#pragma push
PORT_C_END
#pragma cplusplus on
#pragma use_lmw_stmw on

extern "C" s32 OutfitCanTradeWith(uptr UNIT, uptr OWN_UNIT);
#ifdef __MWERKS__
extern "C" Ctor8017B830 *__ct__12Ctor8017B830Flll();
#endif

// whether an item goes into the list of a trade: not the unit's own, and never the claws of a laguz
static inline u8 can_trade(void *OWNER, void *ITEM) {
  void *UNIT = lbl_802F99A8.UNIT;
  if (OWNER == NULL) {
    return 1;
  }
  if (OWNER == UNIT) {
    return 0;
  }
  if (UnitTstSkill(((Unit802BB9C4 *)OWNER)->CLASS->SKILL_BYTES, SID_ANIMALIZE) && (*ItemGetFlags((Item *)ITEM) & ITEM_FANG)) {
    return 0;
  }
  return 1;
}

#ifdef __MWERKS__
// the extra inline level lets the first loop's item pointer take its register after the second loop's walker
static inline u8 can_trade_weapon(void *OWNER, void *ITEM) { return can_trade(OWNER, ITEM); }

static inline void add_weapons(Ctor8017B60C *GRID, void *OWNER) {
  s32 i;
  ItemSlot *ITEM;

  for (i = 0; i < 4; i++) {
    ITEM = (*(ItemSlot *(*)(void *, s32))&UnitGetItem)(OWNER, i);
    if (ITEM->ITEM == 0) {
      break;
    }
    if (can_trade_weapon(OWNER, ITEM)) {
      ItemListAdd(GRID, ITEM, OWNER);
    }
  }
}

static inline void add_items(Ctor8017B60C *GRID, void *OWNER) {
  s32 i;
  ItemSlot *ITEM;

  for (i = 0; i < 4; i++) {
    ITEM = (&((Unit802BB9C4 *)OWNER)->ITEMS[4]) + i;
    if (ITEM->ITEM == 0) {
      break;
    }
    if (can_trade(OWNER, ITEM)) {
      ItemListAdd(GRID, ITEM, OWNER);
    }
  }
}

static inline void add_bag(Ctor8017B60C *GRID, void *OWNER) {
  add_weapons(GRID, OWNER);
  add_items(GRID, OWNER);
}
#endif

#ifndef __MWERKS__
// the bags of all units of an army
static void append_tradable(ItemGridTabWindow *GRID, s32 GROUP) {
  for (Unit802BB9C4 *UNIT = static_cast<Unit802BB9C4 *>(lbl_802D4744[GROUP].first); UNIT != NULL; UNIT = UNIT->NEXT) {
    for (s32 ROW = 0; ROW < 8; ROW += 4) {
      for (s32 i = ROW; i < ROW + 4 && UNIT->ITEMS[i].ITEM != NULL; i++) {
        if (can_trade(UNIT, &UNIT->ITEMS[i])) GRID->append(&UNIT->ITEMS[i], UNIT);
      }
    }
  }
}
#endif

#ifdef __MWERKS__

static inline void set_unit_filter(Ctor8016A5D8 *UNITS, s32 (*ALLOWS)(uptr, uptr), Unit802BB9C4 *ARGUMENT) {
  UNITS->ALLOWS = (s32 (*)(void *, void *))ALLOWS;
  UNITS->ALLOWS_ARGUMENT = ARGUMENT;
}
#else
static s32 outfit_unit_filter(void *UNIT, void *CONTEXT) {
  // the unit filter api takes both addresses as pointer sized words
  return OutfitCanTradeWith(reinterpret_cast<uptr>(UNIT), reinterpret_cast<uptr>(CONTEXT));
}
#endif

#ifdef __MWERKS__
static inline void set_item_filter(Ctor8017B60C *GRID, u8 (*ALLOWS)(s32 **, sptr), sptr ARGUMENT) {
  GRID->ALLOWS = ALLOWS;
  GRID->CALLBACK_CONTEXT = ARGUMENT;
}

static inline void add_bags(void *FIRST, Ctor8017B60C *GRID) {
  for (; FIRST != NULL; FIRST = ((Unit802BB9C4 *)FIRST)->NEXT) {
    add_bag(GRID, FIRST);
  }
}

// the hand goes to the unit after the one that trades, or before it at the end
static inline void select_neighbour(Ctor8016A5D8 *UNITS) {
  u32 COUNT = UNITS->ENTRIES.COUNT;
  s16 SELECTED = UNITS->SELECTED;
  s16 INDEX;
  if ((u32) SELECTED < COUNT - 1) {
    INDEX = SELECTED + 1;
    if ((u32) INDEX < COUNT) {
      RosterSelect(UNITS, INDEX);
    }
  } else {
    INDEX = SELECTED - 1;
    if (INDEX >= 0) {
      RosterSelect(UNITS, INDEX);
    }
  }
}

static inline void add_convoy(Ctor8017B60C *GRID) {
  s32 i;
  ItemSlot *ITEM;

  for (i = 0; i < 200; i++) {
    ITEM = &CONVOY_ITEMS[i];
    if (ITEM->ITEM != 0) {
      ItemListAdd(GRID, ITEM, 0);
    }
  }
}

static inline void hold(void *&SLOT, V80299D84 *WINDOW) {
  SLOT = WINDOW;
  if (SLOT != 0) {
    ((V80299D84 *)SLOT)->REFERENCES++;
  }
}
#endif

#pragma force_active on
// opens the trade by item: the grid with what everyone has in the front, the bag of the other unit behind
extern "C" void OutfitItemListOpen(BasesOutfitProc *PROC) {
#ifdef __MWERKS__
  extern void ItemOwnerConstruct(void *WINDOW, s32 X, s32 Y, s32 LAYER);
  extern u8 OutfitItemIsOfUse(s32 **ITEM, sptr UNIT);
#else
  extern u8 OutfitItemIsOfUse(const ItemSlot *const *ITEM, sptr UNIT);
#endif
#ifdef __MWERKS__
  extern void *ItemListConstruct(void *GRID, s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 LAYER);
#endif
  Ctor8016A5D8 *UNITS;
#ifdef __MWERKS__
  void *WINDOW;
#endif

  UNITS = (Ctor8016A5D8 *)PROC->W.WINDOWS[OUTFIT_UNITS];
#ifdef __MWERKS__
  UNITS->MARKED = UNITS->SELECTED;
  set_unit_filter(UNITS, OutfitCanTradeWith, lbl_802F99A8.UNIT);
  select_neighbour(UNITS);
#else
  Ctor8017B9D0 *MENU = static_cast<Ctor8017B9D0 *>(UNITS);
  MENU->MARKED = MENU->SELECTED;
  MENU->ALLOWS = outfit_unit_filter;
  MENU->ALLOWS_ARGUMENT = lbl_802F99A8.UNIT;
  if (MENU->SELECTED >= 0 && (u32)MENU->SELECTED < MENU->ENTRIES.COUNT) {
    const s16 INDEX = MENU->SELECTED;
    Link *NODE = MENU->ENTRIES.END.NEXT;
    for (s16 i = 0; i < INDEX; ++i) NODE = NODE->NEXT;
    NODE = NODE->NEXT != &MENU->ENTRIES.END ? NODE->NEXT : NODE->PREV;
    if (NODE != &MENU->ENTRIES.END) MENU->select_unit(ModelMenuEntry::from_link(NODE)->UNIT);
  }
#endif
#ifdef __MWERKS__
  WINDOW = __nw__FUl(sizeof(Ctor8017B830));
  if (WINDOW != NULL) {
    WINDOW = (*(void *(*)(void *, s32, s32, s32))&(*(void *(*)(void *, s32, s32, s32))&__ct__12Ctor8017B830Flll))(WINDOW, 0x260, 0x84, 0x1F4);
  }
  hold(PROC->W.WINDOWS[OUTFIT_PARTNER_ITEMS], (V80299D84 *)WINDOW);
  ((Ctor8017B830 *)PROC->W.WINDOWS[OUTFIT_PARTNER_ITEMS])->MOVE_TICKS = 8;
  ((Ctor8017B830 *)PROC->W.WINDOWS[OUTFIT_PARTNER_ITEMS])->ID = OUTFIT_PARTNER_ITEMS_ID;
  ((Ctor8017B830 *)PROC->W.WINDOWS[OUTFIT_PARTNER_ITEMS])->set_unit(RosterSelectedUnit(UNITS));
  ((Ctor8017B830 *)PROC->W.WINDOWS[OUTFIT_PARTNER_ITEMS])->SHOW_CURSOR = 0;
#else
  Ctor8017B830 *ITEMS = new Ctor8017B830(0x260, 0x84, 0x1F4);
  PROC->W.WINDOWS[OUTFIT_PARTNER_ITEMS] = ITEMS;
  if (ITEMS != NULL) {
    ITEMS->REFERENCES++;
    ITEMS->MOVE_TICKS = 8;
    ITEMS->ID = OUTFIT_PARTNER_ITEMS_ID;
    ITEMS->set_unit(MENU->selected_unit());
    ITEMS->SHOW_CURSOR = 0;
  }
#endif
#ifdef __MWERKS__
  WINDOW = __nw__FUl(0x12C);
  if (WINDOW != NULL) {
    WINDOW = ItemListConstruct(WINDOW, 0x260, 0x84, 0x108, 0x110, 0x1F4);
  }
  hold(PROC->W.WINDOWS[OUTFIT_GRID], (V80299D84 *)WINDOW);
  ((Ctor8017B60C *)PROC->W.WINDOWS[OUTFIT_GRID])->ID = OUTFIT_GRID_ID;
  ((Ctor8017B60C *)PROC->W.WINDOWS[OUTFIT_GRID])->MOVE_TICKS = 8;
  ((Ctor8017B60C *)PROC->W.WINDOWS[OUTFIT_GRID])->ITEMS_Y = 2;
  if ((u8)AuxiliaryIsOpen() == 0) {
    add_bags(lbl_802D4744[FACTION_PLAYER].first, (Ctor8017B60C *)PROC->W.WINDOWS[OUTFIT_GRID]);
  }
  add_bags(lbl_802D4744[FACTION_ABSENT].first, (Ctor8017B60C *)PROC->W.WINDOWS[OUTFIT_GRID]);
  if ((u8)BMHasConvoy(&lbl_8033A708)) {
    add_convoy((Ctor8017B60C *)PROC->W.WINDOWS[OUTFIT_GRID]);
  }
  ItemListSort((Ctor8017B60C *)PROC->W.WINDOWS[OUTFIT_GRID]);
  ((Ctor8017B60C *)PROC->W.WINDOWS[OUTFIT_GRID])->PORTRAIT = 2;
  {
    void *UNIT = lbl_802F99A8.UNIT;
    set_item_filter((Ctor8017B60C *)PROC->W.WINDOWS[OUTFIT_GRID], OutfitItemIsOfUse, (sptr)UNIT);
    ((Ctor8017B60C *)PROC->W.WINDOWS[OUTFIT_GRID])->restore_tab();
  }
  WindowAdd(BASES_LIST_OF(PROC), (V80299D84 *)PROC->W.WINDOWS[OUTFIT_GRID]);
#else
  ItemGridTabWindow *GRID = new ItemGridTabWindow(0x260, 0x84, 0x108, 0x110, 0x1F4);
  PROC->W.WINDOWS[OUTFIT_GRID] = GRID;
  if (GRID == NULL) return;
  GRID->REFERENCES++;
  GRID->ID = OUTFIT_GRID_ID;
  GRID->MOVE_TICKS = 8;
  GRID->ITEMS_Y = 2;
  if ((u8)AuxiliaryIsOpen() == 0) append_tradable(GRID, FACTION_PLAYER);
  append_tradable(GRID, FACTION_ABSENT);
  if ((u8)BMHasConvoy(&lbl_8033A708)) GRID->append_convoy();
  GRID->sort();
  GRID->PORTRAIT = 2;
  GRID->ALLOWS = OutfitItemIsOfUse;
  GRID->CALLBACK_CONTEXT = reinterpret_cast<sptr>(lbl_802F99A8.UNIT);
  GRID->select_tab(lbl_80375D90);
#endif
#ifdef __MWERKS__
  WINDOW = __nw__FUl(0x48);
  if (WINDOW != NULL) {
    WINDOW = (*(void *(*)(void *, s32, s32, s32))&(*(void *(*)(void *, s32, s32, s32))&ItemOwnerConstruct))(WINDOW, 0x260, 0x4C, 0x1F4);
  }
  hold(PROC->W.WINDOWS[OUTFIT_ITEM_OWNER], (V80299D84 *)WINDOW);
  ((V8029C298 *)PROC->W.WINDOWS[OUTFIT_ITEM_OWNER])->ID = OUTFIT_ITEM_OWNER_ID;
  ((V8029C298 *)PROC->W.WINDOWS[OUTFIT_ITEM_OWNER])->MOVE_TICKS = 8;
  {
    const ItemGridSelection *CHOSEN = ItemListSelected((Ctor8017B60C *)PROC->W.WINDOWS[OUTFIT_GRID]);
    TradeDetailNative *DETAIL = (TradeDetailNative *)PROC->W.WINDOWS[OUTFIT_ITEM_OWNER];
    DETAIL->ROW = CHOSEN;
    if (CHOSEN != NULL) {
      DETAIL->UNIT = CHOSEN->UNIT;
    } else {
      DETAIL->UNIT = 0;
    }
  }
#else
  attach_trade_detail(PROC, GRID);
#endif
#ifdef __MWERKS__
  WindowAdd(BASES_LIST_OF(PROC), (V80299D84 *)PROC->W.WINDOWS[OUTFIT_GRID]);
#else
  WindowAdd(BASES_LIST_OF(PROC), GRID);
#endif
}
#pragma pop
PORT_C_BEGIN

/* tu file ItemOwnerConstruct */
#pragma push
#ifdef __MWERKS__
static inline void set_client_rect(TradeDetailNative *WINDOW, s16 LEFT, s16 TOP, s16 RIGHT, s16 BOTTOM) { WINDOW->BASE.CLIENT_LEFT = LEFT; WINDOW->BASE.CLIENT_TOP = TOP; WINDOW->BASE.CLIENT_RIGHT = RIGHT; WINDOW->BASE.CLIENT_BOTTOM = BOTTOM; }
static inline s16 width_of(TradeDetailNative *WINDOW) { return WINDOW->BASE.RIGHT - WINDOW->BASE.LEFT; }
static inline s16 window_height_of(TradeDetailNative *WINDOW) { return WINDOW->BASE.BOTTOM - WINDOW->BASE.TOP; }
static inline void init_root(TradeDetailNative *WINDOW) { WINDOW->BASE.VT = __vt__9V80299D84; WINDOW->BASE.REFERENCES = 0; }
static inline void set_edges(TradeDetailNative *WINDOW, s32 LEFT, s32 TOP, s32 RIGHT, s32 BOTTOM, s32 WIDTH, s32 HEIGHT) { WINDOW->BASE.LEFT = LEFT; WINDOW->BASE.TOP = TOP; WINDOW->BASE.RIGHT = RIGHT; WINDOW->BASE.BOTTOM = BOTTOM; set_client_rect(WINDOW, 0, 0, WIDTH, HEIGHT); }
// the constructor of V8029C298
static inline void init_window(TradeDetailNative *WINDOW, s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, s16 LAYER) {
  init_root(WINDOW);
  WINDOW->BASE.VT = VTABLE_ADDRESS_8028E1BC(__vt__9V8029C298);
  WINDOW->BASE.ID = -1;
  set_edges(WINDOW, X, Y, X + WIDTH, Y + HEIGHT, WIDTH, HEIGHT);
  WINDOW->BASE.ROOT_X = 0; WINDOW->BASE.ROOT_Y = 0;
  WINDOW->BASE.COLOR[0] = 0xFF; WINDOW->BASE.COLOR[1] = 0xFF; WINDOW->BASE.COLOR[2] = 0xFF; WINDOW->BASE.COLOR[3] = 0xFF;
  WINDOW->BASE.DEPTH = LAYER; WINDOW->BASE.MOVE_TICKS = 0;
  WINDOW->BASE.ZOOM = K_1; WINDOW->BASE.OPACITY = K_1; WINDOW->BASE.BRIGHTNESS = K_1;
  WINDOW->BASE.DRAW_FLAGS = 0; WINDOW->BASE.PARENT = 0;
}

#pragma optimization_level 2
#pragma push
#pragma force_active on
// the constructor of the line that says who has the item, over the grid
void ItemOwnerConstruct(TradeDetailNative *WINDOW, s32 X, s32 Y, s32 LAYER) {
  init_window(WINDOW, X, Y, 0x108, 0x20, LAYER);
  WINDOW->BASE.VT = (*(u8 (*)[])&(*(u8 (*)[])&__vt__9V8029F314));
  WINDOW->F3C = 0; WINDOW->F3E = 0;
  set_client_rect(WINDOW, 2, 8, width_of(WINDOW) - 2, window_height_of(WINDOW) - 8);
  WINDOW->BASE.VT = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029F2BC));
  WINDOW->ROW = 0;
  set_client_rect(WINDOW, 0x54, 4, width_of(WINDOW) - 6, window_height_of(WINDOW) - 6);
  WINDOW->F3C = 0; WINDOW->F3E = 0;
  WINDOW->BASE.DRAW_FLAGS |= 0x10;
}
#pragma pop
#endif
#pragma pop

/* tu file OutfitTradeLeave */
#pragma push
PORT_C_END
#pragma cplusplus on

#pragma force_active on
// leaves the trade: one hand on the roster again, on the unit, and the windows of the trade go
extern "C" void OutfitTradeLeave(BasesOutfitProc *PROC) {
  Ctor8016A5D8 *UNITS = static_cast<Ctor8016A5D8 *>(PROC->W.WINDOWS[OUTFIT_UNITS]);

  RosterSelect(UNITS, UNITS->MARKED);
  UNITS->SHOW_MARKED = 0;
  UNITS->ALLOWS = 0;
  UNITS->ALLOWS_ARGUMENT = NULL;
  Place PARTNER_TO(0x260, static_cast<V8029C298 *>(PROC->W.WINDOWS[OUTFIT_PARTNER_ITEMS])->TOP);
  WindowSlideOut(PROC, PROC->W.WINDOWS[OUTFIT_PARTNER_ITEMS], &PARTNER_TO, 1);
  release(PROC->W.WINDOWS[OUTFIT_PARTNER_ITEMS]);
  WindowRemove(BASES_LIST_OF(PROC), static_cast<V8029C298 *>(PROC->W.WINDOWS[OUTFIT_GRID]));
  release(PROC->W.WINDOWS[OUTFIT_GRID]);
#ifdef __MWERKS__
  WindowRemove(BASES_LIST_OF(PROC), static_cast<V8029C298 *>(PROC->W.WINDOWS[OUTFIT_ITEM_OWNER]));
  release(PROC->W.WINDOWS[OUTFIT_ITEM_OWNER]);
#else
  TradeDetailWindow *DETAIL = static_cast<TradeDetailWindow *>(PROC->W.WINDOWS[OUTFIT_ITEM_OWNER]);
  WindowRemove(BASES_LIST_OF(PROC), DETAIL);
  release(PROC->W.WINDOWS[OUTFIT_ITEM_OWNER]);
#endif
}
#pragma pop
PORT_C_BEGIN

/* tu file OutfitTraded */
#pragma push
#pragma force_active on
// after the trade: both units are shown as they are now, and the hand is back on the roster
void OutfitTraded(BasesOutfitProc *PROC) {

  if (lbl_802F99A8.UNIT != NULL) {
    MuBlendOpen(lbl_802F99A8.UNIT, 0, 4, 0);
  }
  if (lbl_802F99A8.TARGET != NULL) {
    MuBlendOpen(lbl_802F99A8.TARGET, 0, 4, 0);
  }
  refresh_outfit_status(PROC);
  ProcGoto(PROC_OF(PROC), OUTFIT_AT_TRADE_CHOOSE_PARTNER);
}
#pragma pop

/* tu file OutfitTradeClosed */
#pragma push
PORT_C_END
#pragma cplusplus on

#pragma force_active on
// the trade window has closed, as in OutfitItemListTradeClosed
extern "C" void OutfitTradeClosed(BasesOutfitProc *PROC) {
#ifdef __MWERKS__
  Ctor8017B830 *PARTNER_ITEMS;
#endif
  Ctor8017B60C *GRID;
  s8 i;
  ItemSlot *SLOT;

#ifdef __MWERKS__
  PARTNER_ITEMS = (Ctor8017B830 *)PROC->W.WINDOWS[OUTFIT_PARTNER_ITEMS];
  ((Ctor8017B830 *)PROC->W.WINDOWS[OUTFIT_ITEMS])->set_unit(lbl_802F99A8.UNIT);
  PARTNER_ITEMS->set_unit(lbl_802F99A8.TARGET);
#else
  static_cast<Ctor8017B830 *>(PROC->W.WINDOWS[OUTFIT_ITEMS])->set_unit(lbl_802F99A8.UNIT);
  static_cast<Ctor8017B830 *>(PROC->W.WINDOWS[OUTFIT_PARTNER_ITEMS])->set_unit(lbl_802F99A8.TARGET);
#endif
  GRID = static_cast<Ctor8017B60C *>(PROC->W.WINDOWS[OUTFIT_GRID]);
  ItemListRefreshUnit(GRID, lbl_802F99A8.UNIT);
  ItemListRefreshUnit(GRID, lbl_802F99A8.TARGET);
  ItemListSort(GRID);
  // the unit's own items are not in the list
  for (i = 0; i < 8; i++) {
    SLOT = UnitGetItemChecked(lbl_802F99A8.UNIT, i);
    if (SLOT->ITEM != NULL) {
      ItemListRemove(GRID, SLOT);
    }
  }
  ItemListClampSelection(GRID);
  WindowsShow(BASES_LIST_OF(PROC));
  ProcStartBlocking(lbl_8029EC48, PROC_OF(PROC));
  ProcWake(PROC_OF(PROC));
}
#pragma force_active off
#pragma pop
PORT_C_BEGIN

/* tu file OutfitTrade */
#pragma push
#pragma force_active on
// opens the trade window with the other unit
void OutfitTrade(BasesOutfitProc *PROC) {
    TradeOpenFromBases(PROC, 0xCC, -1, -1);
    WindowsHide(BASES_LIST_OF(PROC));
}
#pragma pop

/* tu file OutfitTradeInput */
#pragma push
PORT_C_END
#pragma cplusplus on

// where the hand of the roster is. slot 9 of the native class, the host class has another slot there
#ifdef __MWERKS__
#define UNIT_POSITION(UNITS) ((UNITS)->V9())
#else
static inline CtorSize unit_panel_position(const Ctor8016A5D8 *UNITS) { return UNITS->selection_position(); }
#define UNIT_POSITION(UNITS) unit_panel_position(UNITS)
#endif

extern "C" u8 UnitHasNoItems(void *UNIT);

#pragma force_active on
// the hand on the roster to choose who to trade with. a goes on when one of the two has something, y opens the status screen, x goes over
// to the list of items, b leaves the trade
extern "C" void OutfitTradeInput(BasesOutfitProc *PROC) {
  s32 PRESSED;
  s32 HELD;
  Ctor8017B9D0 *UNITS;
  Unit802BB9C4 *UNIT;
  Ctor8017B830 *PARTNER_ITEMS;
  BasesPopupHelpProc *POPUP;

  UNITS = ((Ctor8017B9D0 *)PROC->W.WINDOWS[OUTFIT_UNITS]);
  PARTNER_ITEMS = ((Ctor8017B830 *)PROC->W.WINDOWS[OUTFIT_PARTNER_ITEMS]);
  UNIT = RosterSelectedUnit(UNITS);
  WindowsInput(BASES_LIST_OF(PROC));
  if (UNIT != RosterSelectedUnit(UNITS)) {
    UNIT = RosterSelectedUnit(UNITS);
    PARTNER_ITEMS->set_unit(UNIT);
  }
  if (event_has_input() == 0) {
    HELD = PLAYER_PAD->held;
    PRESSED = HELD & (PLAYER_PAD->prev ^ HELD);
    if ((PRESSED & PAD_KEY_A) && (UNIT != NULL)) {
      if (lbl_802F99A8.UNIT == UNIT) {
        ItemPosition AT = UNIT_POSITION(UNITS);
        POPUP = PROC_VIEW_OF(BasesPopupHelpProc, ProcStartBlocking(lbl_8029E6B8, PROC_OF(PROC)));
        POPUP->W.X = AT.x;
        POPUP->W.Y = AT.y;
        POPUP->W.MESSAGE = "MH_ITRADE_F01";
        return;
      }
      if ((UnitHasNoItems(lbl_802F99A8.UNIT) != 0) && (UnitHasNoItems(UNIT) != 0)) {
        ItemPosition AT = UNIT_POSITION(UNITS);
        POPUP = PROC_VIEW_OF(BasesPopupHelpProc, ProcStartBlocking(lbl_8029E6B8, PROC_OF(PROC)));
        POPUP->W.X = AT.x;
        POPUP->W.Y = AT.y;
        POPUP->W.MESSAGE = "MH_ITRADE_F02";
        return;
      }
      lbl_802F99A8.TARGET = UNIT;
      ProcWake(PROC_OF(PROC));
      SFXPlay("SFX_SYS_SELECT1", 0x64U);
      return;
    }
    if ((PRESSED & PAD_KEY_Y) && (UNIT != NULL)) {
      BasesOpenStatus(UNIT, PROC_OF(PROC), 0x01000000);
      PROC->W.RESUME_LABEL = OUTFIT_AT_TRADE_CHOOSE_PARTNER;
      ProcGoto(PROC_OF(PROC), OUTFIT_AT_STATUS_CLOSED);
      return;
    }
    if ((PRESSED & PAD_KEY_X) && (UNIT != NULL)) {
      ProcGoto(PROC_OF(PROC), OUTFIT_AT_LIST_SHOW);
      SFXPlay("SFX_SYS_INFO_WINDOW_SELECT1", 0x64U);
      return;
    }
    if (PRESSED & PAD_KEY_B) {
      ProcGoto(PROC_OF(PROC), OUTFIT_AT_TRADE_LEAVE);
      SFXPlay("SFX_SYS_CANCEL1", 0x64U);
    }
  }
}
#pragma pop
PORT_C_BEGIN

/* tu file OutfitTradeShow */
#pragma push
PORT_C_END
#pragma cplusplus on

#pragma force_active on
// the roster to choose who to trade with, with a second hand on the unit. what the list of items had there slides out
extern "C" void OutfitTradeShow(BasesOutfitProc *PROC) {
  struct V8029C298 *WINDOW;
  Ctor8017B830 *ITEMS;
  Ctor8017B9D0 *UNITS;
  Ctor8017B830 *PARTNER_ITEMS;

  UNITS = (Ctor8017B9D0 *)WindowFind(BASES_LIST_OF(PROC), OUTFIT_UNITS_ID, 0);
  if (UNITS == NULL) {
    UNITS = (Ctor8017B9D0 *)PROC->W.WINDOWS[OUTFIT_UNITS];
    WindowAdd(BASES_LIST_OF(PROC), UNITS);
  }
  if (UNITS->TOP != 0x10) {
    Place UNITS_TO(UNITS->LEFT, 0x10);
    WindowSlideIn(PROC, UNITS, &UNITS_TO, 0);
  }
  UNITS->BRIGHTNESS = K_1;
  UNITS->SHOW_MARKED = 1;
  ITEMS = (Ctor8017B830 *)PROC->W.WINDOWS[OUTFIT_ITEMS];
  ITEMS->TITLE = BAG_TITLE_NONE;
  ITEMS->SHOW_FACE = 1;
  WINDOW = WindowFind(BASES_LIST_OF(PROC), OUTFIT_GRID_ID, 0);
  if (WINDOW != NULL) {
    Place GRID_TO(0x260, WINDOW->TOP);
    WindowSlideOut(PROC, WINDOW, &GRID_TO, 0);
  }
  WINDOW = WindowFind(BASES_LIST_OF(PROC), OUTFIT_ITEM_OWNER_ID, 0);
  if (WINDOW != NULL) {
    Place OWNER_TO(0x260, WINDOW->TOP);
    WindowSlideOut(PROC, WINDOW, &OWNER_TO, 0);
  }
  PARTNER_ITEMS = (Ctor8017B830 *)WindowFind(BASES_LIST_OF(PROC), OUTFIT_PARTNER_ITEMS_ID, 0);
  if (PARTNER_ITEMS == NULL) {
    PARTNER_ITEMS = ((Ctor8017B830 *)PROC->W.WINDOWS[OUTFIT_PARTNER_ITEMS]);
    WindowAdd(BASES_LIST_OF(PROC), PARTNER_ITEMS);
  }
  if (PARTNER_ITEMS->LEFT != 0x138) {
    Place PARTNER_TO(0x138, PARTNER_ITEMS->TOP);
    WindowSlideIn(PROC, PARTNER_ITEMS, &PARTNER_TO, 1);
  }
  PARTNER_ITEMS->set_unit(RosterSelectedUnit(UNITS));
  WindowRaise(BASES_LIST_OF(PROC), UNITS);
  WINDOW = WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0);
  if (WINDOW != NULL) {
    set_window_message(WINDOW, "MESS_OUTFIT_ITRADE_HELP00");
  }
}
#pragma force_active off
#pragma pop
PORT_C_BEGIN

/* tu file OutfitTradeOpen */
#pragma push
PORT_C_END
#pragma cplusplus on
#pragma use_lmw_stmw on

#pragma force_active on
// opens a trade with another unit: the roster stays, with a second hand on the unit, and the other bag comes in at the right
extern "C" void OutfitTradeOpen(BasesOutfitProc *PROC) {
#ifdef __MWERKS__
  extern u8 OutfitItemIsOfUse(s32 **ITEM, sptr UNIT);
#else
  extern u8 OutfitItemIsOfUse(const ItemSlot *const *ITEM, sptr UNIT);
#endif
#ifdef __MWERKS__
  extern void *ItemListConstruct(void *GRID, s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 LAYER);
#endif
  Ctor8016A5D8 *UNITS;
#ifdef __MWERKS__
  void *WINDOW;
#endif

  UNITS = (Ctor8016A5D8 *)PROC->W.WINDOWS[OUTFIT_UNITS];
#ifdef __MWERKS__
  UNITS->MARKED = UNITS->SELECTED;
  set_unit_filter(UNITS, OutfitCanTradeWith, lbl_802F99A8.UNIT);
  select_neighbour(UNITS);
#else
  Ctor8017B9D0 *MENU = static_cast<Ctor8017B9D0 *>(UNITS);
  MENU->MARKED = MENU->SELECTED;
  MENU->ALLOWS = outfit_unit_filter;
  MENU->ALLOWS_ARGUMENT = lbl_802F99A8.UNIT;
  if (MENU->SELECTED >= 0 && (u32)MENU->SELECTED < MENU->ENTRIES.COUNT) {
    const s16 INDEX = MENU->SELECTED;
    Link *NODE = MENU->ENTRIES.END.NEXT;
    for (s16 i = 0; i < INDEX; ++i) NODE = NODE->NEXT;
    NODE = NODE->NEXT != &MENU->ENTRIES.END ? NODE->NEXT : NODE->PREV;
    if (NODE != &MENU->ENTRIES.END) MENU->select_unit(ModelMenuEntry::from_link(NODE)->UNIT);
  }
#endif
#ifdef __MWERKS__
  WINDOW = __nw__FUl(sizeof(Ctor8017B830));
  if (WINDOW != NULL) {
    WINDOW = (*(void *(*)(void *, s32, s32, s32))&(*(void *(*)(void *, s32, s32, s32))&__ct__12Ctor8017B830Flll))(WINDOW, 0x260, 0x84, 0x1F4);
  }
  hold(PROC->W.WINDOWS[OUTFIT_PARTNER_ITEMS], (V80299D84 *)WINDOW);
  ((Ctor8017B830 *)PROC->W.WINDOWS[OUTFIT_PARTNER_ITEMS])->MOVE_TICKS = 8;
  ((Ctor8017B830 *)PROC->W.WINDOWS[OUTFIT_PARTNER_ITEMS])->ID = OUTFIT_PARTNER_ITEMS_ID;
  ((Ctor8017B830 *)PROC->W.WINDOWS[OUTFIT_PARTNER_ITEMS])->set_unit(RosterSelectedUnit(UNITS));
  ((Ctor8017B830 *)PROC->W.WINDOWS[OUTFIT_PARTNER_ITEMS])->SHOW_CURSOR = 0;
#else
  Ctor8017B830 *ITEMS = new Ctor8017B830(0x260, 0x84, 0x1F4);
  PROC->W.WINDOWS[OUTFIT_PARTNER_ITEMS] = ITEMS;
  if (ITEMS != NULL) {
    ITEMS->REFERENCES++;
    ITEMS->MOVE_TICKS = 8;
    ITEMS->ID = OUTFIT_PARTNER_ITEMS_ID;
    ITEMS->set_unit(MENU->selected_unit());
    ITEMS->SHOW_CURSOR = 0;
  }
#endif
  WindowAdd(BASES_LIST_OF(PROC), (V80299D84 *)PROC->W.WINDOWS[OUTFIT_PARTNER_ITEMS]);
#ifdef __MWERKS__
  WINDOW = __nw__FUl(0x12C);
  if (WINDOW != NULL) {
    WINDOW = ItemListConstruct(WINDOW, 0x260, 0x84, 0x108, 0x110, 0x1F4);
  }
  hold(PROC->W.WINDOWS[OUTFIT_GRID], (V80299D84 *)WINDOW);
  ((Ctor8017B60C *)PROC->W.WINDOWS[OUTFIT_GRID])->ID = OUTFIT_GRID_ID;
  ((Ctor8017B60C *)PROC->W.WINDOWS[OUTFIT_GRID])->MOVE_TICKS = 8;
  ((Ctor8017B60C *)PROC->W.WINDOWS[OUTFIT_GRID])->ITEMS_Y = 2;
  if ((u8)AuxiliaryIsOpen() == 0) {
    add_bags(lbl_802D4744[FACTION_PLAYER].first, (Ctor8017B60C *)PROC->W.WINDOWS[OUTFIT_GRID]);
  }
  add_bags(lbl_802D4744[FACTION_ABSENT].first, (Ctor8017B60C *)PROC->W.WINDOWS[OUTFIT_GRID]);
  if ((u8)BMHasConvoy(&lbl_8033A708)) {
    add_convoy((Ctor8017B60C *)PROC->W.WINDOWS[OUTFIT_GRID]);
  }
  ItemListSort((Ctor8017B60C *)PROC->W.WINDOWS[OUTFIT_GRID]);
  ((Ctor8017B60C *)PROC->W.WINDOWS[OUTFIT_GRID])->PORTRAIT = 2;
  {
    void *UNIT = lbl_802F99A8.UNIT;
    set_item_filter((Ctor8017B60C *)PROC->W.WINDOWS[OUTFIT_GRID], OutfitItemIsOfUse, (sptr)UNIT);
    ((Ctor8017B60C *)PROC->W.WINDOWS[OUTFIT_GRID])->restore_tab();
  }
#else
  ItemGridTabWindow *GRID = new ItemGridTabWindow(0x260, 0x84, 0x108, 0x110, 0x1F4);
  PROC->W.WINDOWS[OUTFIT_GRID] = GRID;
  if (GRID == NULL) return;
  GRID->REFERENCES++;
  GRID->ID = OUTFIT_GRID_ID;
  GRID->MOVE_TICKS = 8;
  GRID->ITEMS_Y = 2;
  if ((u8)AuxiliaryIsOpen() == 0) append_tradable(GRID, FACTION_PLAYER);
  append_tradable(GRID, FACTION_ABSENT);
  if ((u8)BMHasConvoy(&lbl_8033A708)) GRID->append_convoy();
  GRID->sort();
  GRID->PORTRAIT = 2;
  GRID->ALLOWS = OutfitItemIsOfUse;
  GRID->CALLBACK_CONTEXT = reinterpret_cast<sptr>(lbl_802F99A8.UNIT);
  GRID->select_tab(lbl_80375D90);
#endif
#ifdef __MWERKS__
  WINDOW = __nw__FUl(0x48);
  if (WINDOW != NULL) {
    WINDOW = (*(void *(*)(void *, s32, s32, s32))&(*(void *(*)(void *, s32, s32, s32))&ItemOwnerConstruct))(WINDOW, 0x260, 0x4C, 0x1F4);
  }
  hold(PROC->W.WINDOWS[OUTFIT_ITEM_OWNER], (V80299D84 *)WINDOW);
  ((V8029C298 *)PROC->W.WINDOWS[OUTFIT_ITEM_OWNER])->ID = OUTFIT_ITEM_OWNER_ID;
  ((V8029C298 *)PROC->W.WINDOWS[OUTFIT_ITEM_OWNER])->MOVE_TICKS = 8;
  {
    const ItemGridSelection *CHOSEN = ItemListSelected((Ctor8017B60C *)PROC->W.WINDOWS[OUTFIT_GRID]);
    TradeDetailNative *DETAIL = (TradeDetailNative *)PROC->W.WINDOWS[OUTFIT_ITEM_OWNER];
    DETAIL->ROW = CHOSEN;
    if (CHOSEN != NULL) {
      DETAIL->UNIT = CHOSEN->UNIT;
    } else {
      DETAIL->UNIT = 0;
    }
  }
#else
  attach_trade_detail(PROC, GRID);
#endif
}
#pragma pop
PORT_C_BEGIN

/* tu file OutfitCanTradeWith */
#pragma push
#pragma force_active on
// whether a unit can be the other side of a trade: not the unit itself, and one of the two must have something
s32 OutfitCanTradeWith(uptr UNIT, uptr OWN_UNIT) {
    if (UNIT == OWN_UNIT) {
        return 0;
    }
    if ((UnitHasNoItems((void *)UNIT) != 0) && (UnitHasNoItems((void *)OWN_UNIT) != 0)) {
        return 0;
    }
    return 1;
}
#pragma pop

/* tu file OutfitItemIsOfUse */
#pragma push
s32 UnitCanUseOrConsume(void *UNIT, void *ITEM);
#pragma force_active on
#ifdef __MWERKS__
// whether an item is of use to the unit, the others are grey in the list
u8 OutfitItemIsOfUse(s32 **ITEM, sptr UNIT) {
    return UnitCanUseOrConsume((void *) UNIT, (void *) **ITEM);
}
#else
u8 OutfitItemIsOfUse(const ItemSlot *const *ITEM, sptr UNIT) {
  return UnitCanUseOrConsume(reinterpret_cast<void *>(UNIT), (*ITEM)->ITEM);
}
#endif
#pragma pop

/* tu file OutfitOpenMenu */
#pragma push
#pragma force_active on
#ifdef __MWERKS__
// opens the menu for the unit. in a chapter's preparations it has no shops and nothing to use or discard
void OutfitOpenMenu(BasesOutfitProc *PROC) {
  void OutfitMenuNewPreparations(void);
  void OutfitMenuNew(void);
  MenuFontNative *MENU;
  struct V8029C298 *HELP;

  ((struct V8029C298 *)PROC->W.WINDOWS[OUTFIT_UNITS])->BRIGHTNESS = K_0_5;
  ((struct Ctor8017B830 *)PROC->W.WINDOWS[OUTFIT_ITEMS])->TITLE = BAG_TITLE_FACE;
  ((struct Ctor8017B830 *)PROC->W.WINDOWS[OUTFIT_ITEMS])->SHOW_FACE = 0;
  if (SallyIsOpen() || (u8)AuxiliaryIsOpen()) {
    MENU = (*(MenuFontNative *(*)(void))&(*(MenuFontNative *(*)(void))&OutfitMenuNewPreparations))();
  } else {
    MENU = (*(MenuFontNative *(*)(void))&(*(MenuFontNative *(*)(void))&OutfitMenuNew))();
  }
  MENU->X = 0x144;
  MENU->Y = 0xA4;
  MENU->WIDTH = 0xC8;
  MENU->SHIFT_X = 0;
  MENU->DEPTH = K_200;
  MENU->FADE = 4;
  PROC->W.SUBMENU = MenuOpen(MENU, PROC_OF(PROC), 0);
  HELP = WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0);
  if (HELP != NULL) {
    set_window_message(HELP, "MESS_OUTFIT_HELP01");
  }
}
#else
void OutfitOpenMenu(BasesOutfitProc *PROC) {
  model_menu_window<BasesOutfitProc>(PROC, OUTFIT_UNITS)->BRIGHTNESS = K_0_5;
  Ctor8017B830 *ITEMS = static_cast<Ctor8017B830 *>(PROC->W.WINDOWS[OUTFIT_ITEMS]);
  ITEMS->TITLE = BAG_TITLE_FACE;
  ITEMS->SHOW_FACE = 0;
  Menu8029C048 *MODEL = SallyIsOpen() || (u8)AuxiliaryIsOpen() ? OutfitMenuNewPreparations() : OutfitMenuNew();
  MODEL->X = 0x144;
  MODEL->Y = 0xa4;
  MODEL->WIDTH = 0xc8;
  MODEL->SHIFT_X = 0;
  MODEL->DEPTH = K_200;
  MODEL->FADE = 4;
  // the menu api passes the parent process in a pointer sized word
  PROC->W.SUBMENU = port_menu_open(MODEL, process_of(PROC), 0);
  void *HELP = WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0);
  if (HELP != NULL) static_cast<BasesHelpWindow *>(HELP)->set_label("MESS_OUTFIT_HELP01");
}
#endif
#pragma pop

/* tu file OutfitMenuNew */
#pragma push
extern s8 lbl_80376450;
#ifdef __MWERKS__
extern void *lbl_80376454;
#endif
extern s8 lbl_80376458;
#ifdef __MWERKS__
extern void *lbl_8037645C;
#endif
extern s8 lbl_80376460;
#ifdef __MWERKS__
extern void *lbl_80376464;
#endif
extern s8 lbl_80376468;
#ifdef __MWERKS__
extern void * volatile lbl_8037646C;
#endif
extern s8 lbl_80376474;
#ifdef __MWERKS__
extern void *lbl_80376478;
#endif
extern s8 lbl_8037647C;
#ifdef __MWERKS__
extern void *lbl_80376480;
#endif
extern s8 lbl_80376484;
#ifdef __MWERKS__
extern void *lbl_80376488;
#endif
extern s8 lbl_8037648C;
#ifdef __MWERKS__
extern void *lbl_80376490;
#endif
extern s8 lbl_80376494;
#ifdef __MWERKS__
extern void *lbl_80376498;
#endif

#pragma force_active on
#ifdef __MWERKS__
// the menu for a unit in the base: trade, list, convoy, store all, equip, unequip, use, discard and shops. its entries are
// made the first time
void OutfitMenuNew(void) {
    void *MENU;

    if (lbl_80376450 == 0) {
        lbl_80376454 = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029F21C));
        lbl_80376450 = 1;
    }
    if (lbl_80376458 == 0) {
        lbl_8037645C = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029F1CC));
        lbl_80376458 = 1;
    }
    if (lbl_80376460 == 0) {
        lbl_80376464 = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029F17C));
        lbl_80376460 = 1;
    }
    if (lbl_80376468 == 0) {
        lbl_8037646C = lbl_8028E4B4;
        lbl_8037646C = VTABLE_ADDRESS_8028E1BC(lbl_8029C0EC);
        lbl_8037646C = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029F26C));
        lbl_8037646C = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029F12C));
        lbl_80376468 = 1;
    }
    if (lbl_80376474 == 0) {
        lbl_80376478 = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029F0DC));
        lbl_80376474 = 1;
    }
    if (lbl_8037647C == 0) {
        lbl_80376480 = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029F08C));
        lbl_8037647C = 1;
    }
    if (lbl_80376484 == 0) {
        lbl_80376488 = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029F03C));
        lbl_80376484 = 1;
    }
    if (lbl_8037648C == 0) {
        lbl_80376490 = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029EFEC));
        lbl_8037648C = 1;
    }
    if (lbl_80376494 == 0) {
        lbl_80376498 = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029EDB8));
        lbl_80376494 = 1;
    }
    MENU = __nw__FUl(sizeof(OutfitMenuFontNative));
    if (MENU != NULL) {
        OutfitMenuFontNative *RECORD = (OutfitMenuFontNative *)MENU;
        RECORD->BASE.DISPATCH = MENU_VTABLE8028E500(__vt__9V8028E500);
        RECORD->BASE.ITEMS = (struct Item8028E4B4 *const *)(*(u8 (*)[])&(*(u8 (*)[])&lbl_8029E714));
        RECORD->BASE.DISPATCH = VTABLE_ADDRESS_8028EBE0(__vt__9V8029C13C);
        RECORD->BASE.X = 0;
        RECORD->BASE.Y = 0;
        RECORD->BASE.WIDTH = 0x80;
        RECORD->BASE.HEIGHT = 0;
        RECORD->BASE.MARGIN_X = 2;
        RECORD->BASE.MARGIN_Y = 0xC;
        RECORD->BASE.SHIFT_X = 0x10;
        RECORD->BASE.SHIFT_Y = 0;
        RECORD->BASE.DEPTH = (f32) K_0;
        RECORD->BASE.ROW_HEIGHT = 0x20;
        RECORD->BASE.FADE = 4;
        RECORD->BASE.DISPATCH = VTABLE_ADDRESS_8028EBE0(lbl_8029C048);
        RECORD->COLUMNS = 2;
        RECORD->BASE.DISPATCH = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029ED14));
        RECORD->BASE.DISPATCH = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029EC70));
    }
}
#else
Menu8029C048 *OutfitMenuNew(void) {
  return new Menu8029EC70(lbl_8029E714);
}
#endif
#pragma pop

/* tu file OutfitMenuPreparationsDestroy */
#pragma push
#ifdef __MWERKS__
void __dl__FPv(void *);
#endif

#pragma force_active on
#ifdef __MWERKS__
// the destructor of the menu before a battle
void *OutfitMenuPreparationsDestroy(void *MENU, s16 DELETES) {
  if (MENU != NULL) {
    ((MenuFontNative *)MENU)->DISPATCH = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029ED14));
    if (MENU != NULL) {
      ((MenuFontNative *)MENU)->DISPATCH = VTABLE_ADDRESS_8028EBE0(lbl_8029C048);
      if (MENU != NULL) {
        ((MenuFontNative *)MENU)->DISPATCH = VTABLE_ADDRESS_8028EBE0(__vt__9V8029C13C);
      }
    }
    if (DELETES > 0) {
      __dl__FPv(MENU);
    }
  }
  return MENU;
}
#else
Menu8029ED14 *OutfitMenuPreparationsDestroy(Menu8029ED14 *MODEL, s16 FLAGS) {
  if (MODEL != NULL) {
    if (FLAGS > 0) delete MODEL;
    else MODEL->~Menu8029ED14();
  }
  return MODEL;
}
#endif
#pragma pop

/* tu file OutfitMenuNewPreparations */
#pragma push
extern s8 lbl_8037641C;
#ifdef __MWERKS__
extern void *lbl_80376420;
#endif
extern s8 lbl_80376424;
#ifdef __MWERKS__
extern void *lbl_80376428;
#endif
extern s8 lbl_8037642C;
#ifdef __MWERKS__
extern void *lbl_80376430;
#endif
extern s8 lbl_80376434;
#ifdef __MWERKS__
extern void * volatile lbl_80376438;
#endif
extern s8 lbl_80376440;
#ifdef __MWERKS__
extern void *lbl_80376444;
#endif
extern s8 lbl_80376448;
#ifdef __MWERKS__
extern void *lbl_8037644C;
#endif

#pragma force_active on
#ifdef __MWERKS__
// the same before a battle, without the last three
void OutfitMenuNewPreparations(void) {
    void *MENU;

    if (lbl_8037641C == 0) {
        lbl_80376420 = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029F21C));
        lbl_8037641C = 1;
    }
    if (lbl_80376424 == 0) {
        lbl_80376428 = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029F1CC));
        lbl_80376424 = 1;
    }
    if (lbl_8037642C == 0) {
        lbl_80376430 = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029F17C));
        lbl_8037642C = 1;
    }
    if (lbl_80376434 == 0) {
        lbl_80376438 = lbl_8028E4B4;
        lbl_80376438 = VTABLE_ADDRESS_8028E1BC(lbl_8029C0EC);
        lbl_80376438 = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029F26C));
        lbl_80376438 = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029F12C));
        lbl_80376434 = 1;
    }
    if (lbl_80376440 == 0) {
        lbl_80376444 = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029F0DC));
        lbl_80376440 = 1;
    }
    if (lbl_80376448 == 0) {
        lbl_8037644C = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029F08C));
        lbl_80376448 = 1;
    }
    MENU = __nw__FUl(sizeof(OutfitMenuFontNative));
    if (MENU != NULL) {
        OutfitMenuFontNative *RECORD = (OutfitMenuFontNative *)MENU;
        RECORD->BASE.DISPATCH = MENU_VTABLE8028E500(__vt__9V8028E500);
        RECORD->BASE.ITEMS = (struct Item8028E4B4 *const *)(*(u8 (*)[])&(*(u8 (*)[])&lbl_8029E6F8));
        RECORD->BASE.DISPATCH = VTABLE_ADDRESS_8028EBE0(__vt__9V8029C13C);
        RECORD->BASE.X = 0;
        RECORD->BASE.Y = 0;
        RECORD->BASE.WIDTH = 0x80;
        RECORD->BASE.HEIGHT = 0;
        RECORD->BASE.MARGIN_X = 2;
        RECORD->BASE.MARGIN_Y = 0xC;
        RECORD->BASE.SHIFT_X = 0x10;
        RECORD->BASE.SHIFT_Y = 0;
        RECORD->BASE.DEPTH = (f32) K_0;
        RECORD->BASE.ROW_HEIGHT = 0x20;
        RECORD->BASE.FADE = 4;
        RECORD->BASE.DISPATCH = VTABLE_ADDRESS_8028EBE0(lbl_8029C048);
        RECORD->COLUMNS = 2;
        RECORD->BASE.DISPATCH = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029ED14));
    }
}
#else
Menu8029C048 *OutfitMenuNewPreparations(void) {
  return new Menu8029ED14(lbl_8029E6F8);
}
#endif
#pragma pop

/* tu file OutfitInput */
#pragma push
PORT_C_END
#pragma cplusplus on

#pragma force_active on
// the hand on the roster: the bag and the summary follow it. a opens the menu for the unit, y the status screen, x the unit list, b leaves
extern "C" void OutfitInput(BasesOutfitProc *PROC) {
  s32 PRESSED;
  s32 HELD;
  Unit802BB9C4 *UNIT;
  void *SUMMARY;

  UNIT = RosterSelectedUnit((Ctor8016A5D8 *)PROC->W.WINDOWS[OUTFIT_UNITS]);
  WindowsInput(BASES_LIST_OF(PROC));
  if (UNIT != RosterSelectedUnit((Ctor8016A5D8 *)PROC->W.WINDOWS[OUTFIT_UNITS])) {
    UNIT = RosterSelectedUnit((Ctor8016A5D8 *)PROC->W.WINDOWS[OUTFIT_UNITS]);
    ((Ctor8017B830 *)PROC->W.WINDOWS[OUTFIT_ITEMS])->set_unit(UNIT);
    SUMMARY_SET_UNIT(PROC->W.WINDOWS[OUTFIT_SUMMARY], UNIT);
  }
  if (event_has_input() == 0) {
    HELD = PLAYER_PAD->held;
    PRESSED = HELD & (PLAYER_PAD->prev ^ HELD);
    if ((PRESSED & PAD_KEY_A) && (UNIT != 0)) {
      MindPickUnitInPlace(&lbl_802F99A8, UNIT);
      ((struct Ctor8017B830 *)PROC->W.WINDOWS[OUTFIT_ITEMS])->TITLE = BAG_TITLE_FACE;
      ((struct Ctor8017B830 *)PROC->W.WINDOWS[OUTFIT_ITEMS])->SHOW_FACE = 0;
      SUMMARY = PROC->W.WINDOWS[OUTFIT_SUMMARY];
      Place SUMMARY_TO(0x260, ((struct V8029C298 *)SUMMARY)->TOP);
      WindowSlideOut(PROC, SUMMARY, &SUMMARY_TO, 1);
      WindowFadeOut(PROC, PROC->W.WINDOWS[OUTFIT_CHOOSE_UNIT], NULL);
      ProcGoto(PROC_OF(PROC), OUTFIT_AT_MENU);
      SFXPlay("SFX_SYS_SELECT1", 0x64U);
      return;
    }
    if ((PRESSED & PAD_KEY_Y) && (UNIT != 0)) {
      BasesOpenStatus(UNIT, PROC_OF(PROC), 0x01000000);
      PROC->W.RESUME_LABEL = OUTFIT_AT_CHOOSE_UNIT;
      ProcGoto(PROC_OF(PROC), OUTFIT_AT_STATUS_CLOSED);
      return;
    }
    if ((PRESSED & PAD_KEY_X) && (UNIT != 0)) {
      BasesOpenUnitList(UNIT, PROC_OF(PROC));
      PROC->W.RESUME_LABEL = OUTFIT_AT_CHOOSE_UNIT;
      ProcGoto(PROC_OF(PROC), OUTFIT_AT_UNIT_LIST_CLOSED);
      return;
    }
    if (PRESSED & PAD_KEY_B) {
      ProcGoto(PROC_OF(PROC), OUTFIT_AT_LEAVE);
      SFXPlay("SFX_SYS_CANCEL1", 0x64U);
    }
  }
}
#pragma pop
PORT_C_BEGIN

/* tu file OutfitShow */
#pragma push
#pragma opt_propagation off
PORT_C_END
#pragma cplusplus on

#ifndef __MWERKS__
// a window of the outfit, which goes into the list of the process again when it was taken out
template <class Window>
static Window *outfit_window(BasesOutfitProc *PROC, s16 ID, s32 INDEX) {
  Window *WINDOW = static_cast<Window *>(WindowFind(BASES_LIST_OF(PROC), ID, 0));
  if (WINDOW == NULL) {
    WINDOW = static_cast<Window *>(PROC->W.WINDOWS[INDEX]);
    WindowAdd(BASES_LIST_OF(PROC), WINDOW);
  }
  return WINDOW;
}

static f32 outfit_opacity(const V8029C298 &WINDOW) {
  return WINDOW.PARENT ? WINDOW.OPACITY * outfit_opacity(*WINDOW.PARENT) : WINDOW.OPACITY;
}
#endif

#pragma force_active on
// the roster to choose a unit, with the summary, the bag and the line that says to choose one
extern "C" void OutfitShow(BasesOutfitProc *PROC) {
#ifdef __MWERKS__
  struct V8029C298 *HELP;
  s32 MODEL;
  Ctor8017B9D0 *UNITS;
  V8029BA44 *SUMMARY;
  V8029C1E0 *CHOOSE_UNIT;
  Ctor8017B830 *ITEMS;

  UNITS = (Ctor8017B9D0 *)WindowFind(BASES_LIST_OF(PROC), OUTFIT_UNITS_ID, 0);
  if (UNITS == NULL) {
    UNITS = (Ctor8017B9D0 *)PROC->W.WINDOWS[OUTFIT_UNITS];
    WindowAdd(BASES_LIST_OF(PROC), UNITS);
  }
  if (UNITS->TOP != 0x10) {
    Place UNITS_TO(UNITS->LEFT, 0x10);
    WindowSlideIn(PROC, UNITS, &UNITS_TO, 0);
  }
  UNITS->SHOW_MARKED = 0;
  UNITS->ALLOWS = 0;
  UNITS->ALLOWS_ARGUMENT = 0;
  UNITS->BRIGHTNESS = K_1;
  SUMMARY = (V8029BA44 *)WindowFind(BASES_LIST_OF(PROC), OUTFIT_SUMMARY_ID, 0);
  if (SUMMARY == NULL) {
    SUMMARY = (V8029BA44 *)PROC->W.WINDOWS[OUTFIT_SUMMARY];
    WindowAdd(BASES_LIST_OF(PROC), SUMMARY);
  }
  MODEL = SUMMARY_MODEL;
  SUMMARY->SHOWS = MODEL + (SUMMARY_CLASS | SUMMARY_LEVEL | SUMMARY_EXP | SUMMARY_HP);
  SUMMARY->V8();
  if (SUMMARY->LEFT != 0x138) {
    Place SUMMARY_TO(0x138, SUMMARY->TOP);
    WindowSlideIn(PROC, SUMMARY, &SUMMARY_TO, 0);
  }
  CHOOSE_UNIT = (V8029C1E0 *)WindowFind(BASES_LIST_OF(PROC), OUTFIT_CHOOSE_UNIT_ID, 0);
  if (CHOOSE_UNIT == NULL) {
    CHOOSE_UNIT = (V8029C1E0 *)PROC->W.WINDOWS[OUTFIT_CHOOSE_UNIT];
    WindowAdd(BASES_LIST_OF(PROC), CHOOSE_UNIT);
  }
  if (WindowOpacity(CHOOSE_UNIT) < K_1) {
    WindowFadeIn(PROC, CHOOSE_UNIT, NULL);
  }
  ITEMS = (Ctor8017B830 *)WindowFind(BASES_LIST_OF(PROC), OUTFIT_ITEMS_ID, 0);
  if (ITEMS == NULL) {
    ITEMS = (Ctor8017B830 *)PROC->W.WINDOWS[OUTFIT_ITEMS];
    WindowAdd(BASES_LIST_OF(PROC), ITEMS);
  }
  ITEMS->TITLE = BAG_TITLE_NONE;
  ITEMS->SHOW_FACE = 1;
  WindowRaise(BASES_LIST_OF(PROC), UNITS);
  HELP = WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0);
  if (HELP != NULL) {
    set_window_message(HELP, "MESS_OUTFIT_HELP00");
  }
#else
  Ctor8017B9D0 *UNITS = outfit_window<Ctor8017B9D0>(PROC, OUTFIT_UNITS_ID, OUTFIT_UNITS);
  if (UNITS->TOP != 0x10) {
    Place POSITION(UNITS->LEFT, 0x10);
    WindowSlideIn(PROC, UNITS, &POSITION, 0);
  }
  UNITS->SHOW_MARKED = 0;
  UNITS->ALLOWS = NULL;
  UNITS->ALLOWS_ARGUMENT = NULL;
  UNITS->BRIGHTNESS = K_1;

  V8029BA44 *SUMMARY = outfit_window<V8029BA44>(PROC, OUTFIT_SUMMARY_ID, OUTFIT_SUMMARY);
  SUMMARY->SHOWS = SUMMARY_MODEL | SUMMARY_CLASS | SUMMARY_LEVEL | SUMMARY_EXP | SUMMARY_HP;
  SUMMARY->V8();
  if (SUMMARY->LEFT != 0x138) {
    Place POSITION(0x138, SUMMARY->TOP);
    WindowSlideIn(PROC, SUMMARY, &POSITION, 0);
  }

  V8029C1E0 *CHOOSE_UNIT = outfit_window<V8029C1E0>(PROC, OUTFIT_CHOOSE_UNIT_ID, OUTFIT_CHOOSE_UNIT);
  if (outfit_opacity(*CHOOSE_UNIT) < K_1) {
    WindowFadeIn(PROC, CHOOSE_UNIT, NULL);
  }
  Ctor8017B830 *ITEMS = outfit_window<Ctor8017B830>(PROC, OUTFIT_ITEMS_ID, OUTFIT_ITEMS);
  ITEMS->TITLE = BAG_TITLE_NONE;
  ITEMS->SHOW_FACE = 1;
  WindowRaise(BASES_LIST_OF(PROC), UNITS);

  BasesHelpWindow *HELP = static_cast<BasesHelpWindow *>(WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0));
  if (HELP != NULL) {
    HELP->set_label("MESS_OUTFIT_HELP00");
  }
#endif
}
#pragma pop
PORT_C_BEGIN

/* tu file OutfitMakeWindows */
#pragma push
PORT_C_END
#pragma cplusplus on
#pragma opt_lifetimes off

#pragma force_active on
// makes the windows of the outfit: the roster, the bag, the line that says to choose a unit and the summary
extern "C" void OutfitMakeWindows(BasesOutfitProc *PROC) {
  V8029C1E0 *TEXT;
  V8029BA44 *SUMMARY;

#ifdef __MWERKS__
  PROC->W.WINDOWS[OUTFIT_UNITS] = new Ctor8017B9D0(0x38, 0x10, 0x1F0, 0x7C, 0x226);
  if (outfit_units(PROC)) outfit_units(PROC)->REFERENCES++;
  outfit_units(PROC)->MOVE_TICKS = 8;
  outfit_units(PROC)->ID = OUTFIT_UNITS_ID;
  outfit_units(PROC)->ROW_HEIGHT = 0x1C;
  outfit_units(PROC)->set_visible_rows(3);
  outfit_units(PROC)->COLUMNS = 3;
  if (!(u8)AuxiliaryIsOpen()) {
    add_units(outfit_units(PROC), lbl_802D4744[FACTION_PLAYER].first);
  }
  add_units(outfit_units(PROC), lbl_802D4744[FACTION_ABSENT].first);
  WindowAdd(BASES_LIST_OF(PROC), outfit_units(PROC));
#else
  Ctor8017B9D0 *UNITS = new Ctor8017B9D0(0x38, 0x10, 0x1F0, 0x7C, 0x226);
  PROC->W.WINDOWS[OUTFIT_UNITS] = UNITS;
  if (UNITS == NULL) return;
  UNITS->REFERENCES++;
  UNITS->MOVE_TICKS = 8;
  UNITS->ID = OUTFIT_UNITS_ID;
  UNITS->ROW_HEIGHT = 0x1C;
  UNITS->SHOWN_ROWS = 3;
  UNITS->COLUMNS = 3;
  if (!(u8)AuxiliaryIsOpen()) UNITS->append_group(FACTION_PLAYER);
  UNITS->append_group(FACTION_ABSENT);
  WindowAdd(BASES_LIST_OF(PROC), UNITS);
#endif
#ifdef __MWERKS__
  PROC->W.WINDOWS[OUTFIT_ITEMS] = new Ctor8017B830(0x20, 0x84, 0x1F4);
  if (outfit_items(PROC)) outfit_items(PROC)->REFERENCES++;
  outfit_items(PROC)->MOVE_TICKS = 8;
  outfit_items(PROC)->ID = OUTFIT_ITEMS_ID;
  outfit_items(PROC)->set_unit(RosterSelectedUnit(outfit_units(PROC)));
  outfit_items(PROC)->SHOW_CURSOR = 0;
  WindowAdd(BASES_LIST_OF(PROC), outfit_items(PROC));
#else
  Ctor8017B830 *ITEMS = new Ctor8017B830(0x20, 0x84, 0x1F4);
  PROC->W.WINDOWS[OUTFIT_ITEMS] = ITEMS;
  if (ITEMS != NULL) {
    ITEMS->REFERENCES++;
    ITEMS->MOVE_TICKS = 8;
    ITEMS->ID = OUTFIT_ITEMS_ID;
    ITEMS->set_unit(UNITS->selected_unit());
    ITEMS->SHOW_CURSOR = 0;
    WindowAdd(BASES_LIST_OF(PROC), ITEMS);
  }
#endif
  TEXT = new V8029C1E0();
  PROC->W.WINDOWS[OUTFIT_CHOOSE_UNIT] = TEXT;
  if (outfit_choose_unit(PROC)) outfit_choose_unit(PROC)->REFERENCES++;
  outfit_choose_unit(PROC)->MOVE_TICKS = 8;
  outfit_choose_unit(PROC)->ID = OUTFIT_CHOOSE_UNIT_ID;
  outfit_choose_unit(PROC)->DRAW_FLAGS |= 0x10;
  {
#ifdef __MWERKS__
    Col COLOR = *TextColorGet(TEXT_BLACK);
    set_text_color(outfit_choose_unit(PROC), COLOR);
#else
    const GXColor COLOR = *TextColorGet(TEXT_BLACK);
    outfit_choose_unit(PROC)->TEXT_COLOR = Rgba8{COLOR.r, COLOR.g, COLOR.b, COLOR.a};
#endif
  }
  outfit_choose_unit(PROC)->TEXT = "MESS_OUTFIT_SELECTUNIT";
  WindowAdd(BASES_LIST_OF(PROC), outfit_choose_unit(PROC));
  SUMMARY = new V8029BA44();
  PROC->W.WINDOWS[OUTFIT_SUMMARY] = SUMMARY;
  if (outfit_summary(PROC)) outfit_summary(PROC)->REFERENCES++;
  outfit_summary(PROC)->ID = OUTFIT_SUMMARY_ID;
  outfit_summary(PROC)->MOVE_TICKS = 8;
  outfit_summary(PROC)->MODEL_LEFT = 1;
  outfit_summary(PROC)->DRAW_FLAGS |= 0x10;
  SUMMARY_SET_UNIT(outfit_summary(PROC), RosterSelectedUnit(outfit_units(PROC)));
  WindowAdd(BASES_LIST_OF(PROC), outfit_summary(PROC));
  WindowRaise(BASES_LIST_OF(PROC), outfit_units(PROC));
}
#pragma force_active off
#pragma pop
PORT_C_BEGIN

/* tu file OutfitMakeHelpLine */
#pragma push
PORT_C_END
#pragma cplusplus on
#ifdef PORT_GAME_SDK
extern "C" s32 strlen(const char *);
#endif
#ifdef __MWERKS__
#define SET_TABLE(WINDOW, TABLE) (*(const void **)(WINDOW) = (TABLE))
// what new V8029DD78(0, 0x190, 0x260, 0x30, 0x64, K_1) does. the table of that class still has the name lbl_8029DD78
static inline void init_help_line(V8029DD78 *LINE) {
  SET_TABLE(LINE, __vt__9V80299D84);
  LINE->REFERENCES = 0;
  SET_TABLE(LINE, VTABLE_ADDRESS_8028E1BC(__vt__9V8029C298));
  LINE->ID = -1;
  LINE->LEFT = 0;
  LINE->TOP = 0x190;
  LINE->RIGHT = 0x260;
  LINE->BOTTOM = 0x1C0;
  LINE->CLIENT_LEFT = 0;
  LINE->CLIENT_TOP = 0;
  LINE->CLIENT_RIGHT = 0x260;
  LINE->CLIENT_BOTTOM = 0x30;
  LINE->ROOT_X = 0;
  LINE->ROOT_Y = 0;
  LINE->F1E = 0xFF;
  LINE->F1F = 0xFF;
  LINE->F20 = 0xFF;
  LINE->F21 = 0xFF;
  LINE->DEPTH = 0x64;
  LINE->MOVE_TICKS = 0;
  LINE->ZOOM = K_1;
  LINE->OPACITY = K_1;
  LINE->BRIGHTNESS = K_1;
  LINE->DRAW_FLAGS = 0;
  LINE->PARENT = 0;
  SET_TABLE(LINE, VTABLE_ADDRESS_8028EBE0(__vt__9V8029DDA4));
  LINE->LABEL.size = 0;
  LINE->LABEL.cap = 0;
  LINE->LABEL.data = 0;
  LINE->LABEL.cap = 0;
  LINE->ALIGN = 0;
  LINE->COLOR = 1;
  LINE->MARGIN_LEFT = 0;
  LINE->MARGIN_TOP = 0;
  LINE->MARGIN_RIGHT = 0;
  LINE->F54 = 0;
  SET_TABLE(LINE, VTABLE_ADDRESS_8028EBE0(lbl_8029DD78));
  LINE->STYLE = 1;
  LINE->MARGIN_LEFT = 0x30;
  LINE->MARGIN_RIGHT = 0x30;
}
#endif

#pragma force_active on
// the line at the bottom that says what to do. before a battle it has no box behind it, as the screen of the preparations has one
extern "C" void OutfitMakeHelpLine(BasesOutfitProc *PROC) {
#ifdef __MWERKS__
  V8029DD78 *HELP;

  HELP = (V8029DD78 *)(*(void *(*)(u32))&(*(void *(*)(u32))&__nw__FUl))(sizeof(V8029DD78));
  if (HELP) {
    init_help_line(HELP);
  }
  HELP->ID = HELP_LINE_ID;
  HELP->ALIGN = 1;
  StrAssignChars(&HELP->LABEL, (sptr)(""), strlen((const char *)""));
  HELP->DRAW_FLAGS |= 0x10;
  HELP->STYLE = 1;
  WindowAdd(BASES_LIST_OF(PROC), HELP);
#else
  BasesHelpWindow *WINDOW = new BasesHelpWindow(0x64, K_1);
  WindowAdd(BASES_LIST_OF(PROC), WINDOW);
#endif
  lbl_802F99A8.TARGET = 0;
  if (SallyIsOpen() || (u8)AuxiliaryIsOpen()) {
    V8029DD78 *LINE = (V8029DD78 *)WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0);
    if (LINE != NULL) {
      LINE->STYLE = 0;
    }
  }
}
#pragma pop
PORT_C_BEGIN

/* tu file PopupHelpOpen */
#pragma push
#pragma force_active on
// a help window with a message at a place of the screen, until a button is pressed
void PopupHelpOpen(char *MESSAGE, void *PARENT, f32 X, f32 Y) {
  BasesPopupHelpProc *POPUP = PROC_VIEW_OF(BasesPopupHelpProc, ProcStartBlocking(lbl_8029E6B8, (Proc802B0BB8 *)PARENT));

  POPUP->W.X = X;
  POPUP->W.Y = Y;
  POPUP->W.MESSAGE = MESSAGE;
}
#pragma pop

/* tu file PopupHelpWait */
#pragma push
#pragma force_active on
// any button or direction closes it
void PopupHelpWait(Proc802B0BB8 *PROC) {
  if (!event_has_input()) {
    if (PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held) & 0x0F001F7F) {
      HelpClose(&lbl_8033AD68);
      ProcWake(PROC);
    }
  }
}
#pragma pop

/* tu file PopupHelpShow */
#pragma push
#pragma force_active on
// opens the help window of such a message
void PopupHelpShow(BasesPopupHelpProc *PROC) {
#ifdef __MWERKS__
  // the native call passes the position before the message
  (*(void (*)(Help8033AD68 *, Proc802B0BB8 *, f32, f32, u8 *))&HelpOpenText)(&lbl_8033AD68, PROC_OF(PROC), PROC->W.X, PROC->W.Y, (u8 *)PROC->W.MESSAGE);
#else
  HelpOpenText(&lbl_8033AD68, PROC_OF(PROC), (u8 *)PROC->W.MESSAGE, PROC->W.X, PROC->W.Y);
#endif
  lbl_8033AD68.FLAGS |= lbl_803770D4;
  lbl_8033AD68.KIND = 1;
}
#pragma pop

/* tu file OutfitMenuDestroy */
#pragma push
#pragma force_active on
#ifdef __MWERKS__
// the destructor of the menu for a unit in the base
void *OutfitMenuDestroy(void *MENU, s16 DELETES) {
  if (MENU) {
    ((struct MenuFontNative *)MENU)->DISPATCH = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029EC70));
    if (MENU) {
      ((struct MenuFontNative *)MENU)->DISPATCH = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029ED14));
      if (MENU) {
        ((struct MenuFontNative *)MENU)->DISPATCH = VTABLE_ADDRESS_8028EBE0(lbl_8029C048);
        if (MENU) {
          ((struct MenuFontNative *)MENU)->DISPATCH = VTABLE_ADDRESS_8028EBE0(__vt__9V8029C13C);
        }
      }
    }
    if (DELETES > 0) {
      __dl__FPv(MENU);
    }
  }
  return MENU;
}
#else
Menu8029EC70 *OutfitMenuDestroy(Menu8029EC70 *MENU, s16 DELETES) {
  if (MENU != NULL) {
    if (DELETES > 0) delete MENU;
    else MENU->~Menu8029EC70();
  }
  return MENU;
}
#endif
#pragma pop

/* tu file OutfitMenuDraw */
#pragma push
PORT_C_END
#pragma cplusplus on
#include "game/menu/menu_font_classes.h"
struct LineColor {
  u8 r;
  u8 g;
  u8 b;
  u8 a;
  LineColor(u8 RED, u8 GREEN, u8 BLUE, u8 ALPHA) { r = RED; g = GREEN; b = BLUE; a = ALPHA; }
};
extern "C" {
void MenuFrameDraw(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, u8 ALPHA, u16 FLAGS);
void Gfx2DStateBegin(void);
void Gfx2DStateBrightness(u8 ALPHA);
void Gfx2DStateEnd(void);
void LineDraw(s16 X, s16 Y, s16 END_X, s16 END_Y, s16 FLAGS, const LineColor &COLOR);
}

#pragma force_active on
extern "C" {
// draws the box of the menu for a unit, with a line over its last row, where the shops are
void OutfitMenuDraw(Menu8029C13C *MODEL, MenuProc *MENU) {
  s16 Y;
  s16 LENGTH;

  MODEL->v33(MENU);
  Y = MODEL->v19();
  if (Y == 0) {
    Y = MENU_SIZES(MODEL)->v20() * MODEL->v36(MENU) + MODEL->v17() * 2;
  }
  MenuFrameDraw(0, 0, MODEL->v18(), Y, 0xE6, 0x10);
  Gfx2DStateBegin();
  Gfx2DStateBrightness(0x80);
  Gfx2DStateEnd();
  Y = Y - MENU_SIZES(MODEL)->v20() - 8;
  LENGTH = MODEL->v18() - 0x10;
  LineDraw(8, Y, LENGTH + 8, Y, 0x10, LineColor(0xFF, 0xFF, 0xFF, 0x33));
}
#pragma force_active off
}
#pragma pop
PORT_C_BEGIN

/* tu file OutfitMenuDrawCursor */
#pragma push
PORT_C_END
#pragma cplusplus on
extern "C" void Gfx2DStateMoveDepth(f32 Z);

static inline u8 menu_takes_input(MenuProc *MENU) {
  u8 TAKES = 0;
  if (PROC_OF(MENU)->HOLD == 0 && PROC_OF(MENU)->FREEZE == 0) {
    TAKES = 1;
  }
  return TAKES;
}

#pragma use_lmw_stmw on
#pragma force_active on
extern "C" {
// draws the hand of that menu, which goes half of the way in every frame, and the panel behind the entry. the shops are alone in their
// row, where the panel is half as wide again in japanese and italian
void OutfitMenuDrawCursor(Menu8029C13C *MODEL, MenuProc *MENU) {
  s16 X;
  s16 Y;
  s16 WIDTH;
  s16 HEIGHT;
  u8 TAKES;

  MODEL->v33(MENU);
  X = ((MenuItemProc *)ProcByNumber(MENU->W.ITEM_INDICES[MENU->W.CURSOR]))->W.X;
  Y = ((MenuItemProc *)ProcByNumber(MENU->W.ITEM_INDICES[MENU->W.CURSOR]))->W.Y;
  WIDTH = MODEL->v38();
  HEIGHT = MENU_SIZES(MODEL)->v20();
  if (MENU->W.CURSOR == MENU->W.ITEM_COUNT - 1) {
    Y += 6;
    switch (SYSTEM_RECORD.lang) {
    case LANGUAGE_JAPANESE:
      WIDTH = K_1_5 * WIDTH;
      break;
    case LANGUAGE_ITALIAN:
      WIDTH = K_1_5 * WIDTH;
      break;
    case 7:
      break;
    }
  }
  if (MENU->W.CURSOR_Y < 0) {
    MENU->W.CURSOR_X = X;
    MENU->W.CURSOR_Y = Y;
  } else {
    MENU->W.CURSOR_X = (MENU->W.CURSOR_X + X + 1) / 2;
    MENU->W.CURSOR_Y = (MENU->W.CURSOR_Y + Y + 1) / 2;
  }
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(K_MINUS_1);
  Gfx2DStateBrightness(menu_takes_input(MENU) ? 0x80 : 0x40);
  Gfx2DStateEnd();
  DrawMovingHand(MENU->W.CURSOR_X, MENU->W.CURSOR_Y, menu_takes_input(MENU));
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(K_1_5);
  Gfx2DStateEnd();
  TAKES = menu_takes_input(MENU);
  { s32 PANEL = WIDTH; DrawMenuGlow((PANEL >> 1) + (X - MODEL->v34()), Y + (HEIGHT >> 1), PANEL, 0x17, 0x19, 0x4C, TAKES); }
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(K_MINUS_1_5);
  Gfx2DStateEnd();
  Gfx2DStateBegin();
  Gfx2DStateBrightness(0x80);
  Gfx2DStateEnd();
}
#pragma force_active off
}
#pragma pop
PORT_C_BEGIN

/* tu file OutfitMenuOpened */
#pragma push
void FrameMenuOpened(void);

#pragma force_active on
// the menu opens with its cursor on what was chosen the last time
void OutfitMenuOpened(void *MODEL, void *MENU) {
  s32 CURSOR;
  FrameMenuOpened();
  CURSOR = PROC_VIEW_OF(BasesOutfitProc, (ProcFind(lbl_8029E73C)))->W.MENU_CURSOR;
  if (CURSOR >= 0) {
    ((MenuProc *)MENU)->W.CURSOR = CURSOR;
  }
}
#pragma pop

/* tu file OutfitMenuClosed */
#pragma push
void FrameMenuClosed(void *MODEL, void *MENU);

#pragma force_active on
#ifdef __MWERKS__
// closed: remembers the cursor for that
void OutfitMenuClosed(void *MODEL, u8 *MENU) {
  BasesOutfitProc *OUTFIT = PROC_VIEW_OF(BasesOutfitProc, ProcFind(lbl_8029E73C));
  OUTFIT->W.MENU_CURSOR = ((MenuProc *)MENU)->W.CURSOR;
  FrameMenuClosed(MODEL, MENU);
}
#else
void OutfitMenuClosed(Menu8029ED14 *MODEL, MenuProc *MENU) {
  // the creator returns the generic process record, this script starts the outfit process
  BasesOutfitProc *OWNER = view_of<BasesOutfitProc>(ProcFind(lbl_8029E73C));
  OWNER->W.MENU_CURSOR = MENU->W.CURSOR;
  FrameMenuClosed(MODEL, MENU);
}
#endif
#pragma pop

/* tu file OutfitShopsLabel */
#pragma push
#pragma force_active on
// the entry for the shops (lbl_8029EDB8): its name
char *OutfitShopsLabel(void) {
    return MessageGet("MMM_SHOP");
}
#pragma pop

/* tu file OutfitShopsHelp */
#pragma push
#pragma force_active on
// its help text
char *OutfitShopsHelp(void) {
  return "MH_BSHOP";
}
#pragma pop

/* tu file OutfitOpenShops */
#pragma push
PORT_C_END
#pragma cplusplus on
#ifdef __MWERKS__
#include "game/bases/outfit_shop_items.h"
#endif
extern s8 lbl_803763FC;
extern s8 lbl_80376404;
extern s8 lbl_8037640C;
extern s8 lbl_80376414;

#ifdef __MWERKS__
static inline void init_entry(Obj480376400 *ENTRY, void *TABLE) { ENTRY->vt = TABLE; }
#endif

#pragma force_active on
extern "C" {
#ifdef __MWERKS__
// opens the menu of the shops beside it: armory, item shop, secondhand shop and forge
s32 OutfitOpenShops(void *ENTRY, Proc802B0BB8 *MENU) {
  MenuFontNative *MODEL;

  if (lbl_803763FC == 0) {
    init_entry(&lbl_80376400, (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029EF9C)));
    lbl_803763FC = 1;
  }
  if (lbl_80376404 == 0) {
    init_entry(&lbl_80376408, (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029EF4C)));
    lbl_80376404 = 1;
  }
  if (lbl_8037640C == 0) {
    init_entry(&lbl_80376410, (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029EEFC)));
    lbl_8037640C = 1;
  }
  if (lbl_80376414 == 0) {
    init_entry(&lbl_80376418, (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029EEAC)));
    lbl_80376414 = 1;
  }
  MODEL = (MenuFontNative *)(*(void *(*)(u32))&(*(void *(*)(u32))&__nw__FUl))(0x20);
  if (MODEL != NULL) {
    MODEL->DISPATCH = MENU_VTABLE8028E500(__vt__9V8028E500);
    MODEL->ITEMS = (struct Item8028E4B4 *const *)(*(u8 (*)[])&(*(u8 (*)[])&lbl_8029E6E4));
    MODEL->DISPATCH = VTABLE_ADDRESS_8028EBE0(__vt__9V8029C13C);
    MODEL->X = 0;
    MODEL->Y = 0;
    MODEL->WIDTH = 0x80;
    MODEL->HEIGHT = 0;
    MODEL->MARGIN_X = 2;
    MODEL->MARGIN_Y = 0xC;
    MODEL->SHIFT_X = 0x10;
    MODEL->SHIFT_Y = 0;
    MODEL->DEPTH = K_0;
    MODEL->ROW_HEIGHT = 0x20;
    MODEL->FADE = 4;
    MODEL->DISPATCH = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029EE08));
  }
  MODEL->X = 0x19A;
  MODEL->Y = 0xDC;
  MODEL->WIDTH = 0x90;
  MODEL->SHIFT_X = 0;
  MODEL->DEPTH = K_190;
  MODEL->FADE = 4;
  MenuOpen(MODEL, MENU, 0);
  return MENU_SOUND_SELECT;
}
#else
s32 OutfitOpenShops(void *ENTRY, Proc802B0BB8 *MENU) {
  Menu8029EE08 *MODEL = new Menu8029EE08(lbl_8029E6E4);
  port_menu_open(MODEL, MENU, 0);
  return MENU_SOUND_SELECT;
}
#endif
#pragma force_active off
}
#pragma pop
PORT_C_BEGIN

/* tu file OutfitShopsDrawItem */
#pragma push
PORT_C_END
#pragma cplusplus on

#include "game/gxcolor.h"

extern "C" s32 TextLineHeight(s32 FONT, f32 SCALE);
extern "C" void Gfx2DBeginDraw(u8 type);
extern "C" void Gfx2DSetTextPosition(f32 X, f32 Y);
#ifdef __MWERKS__
extern "C" void Gfx2DSetGXColor(GXColor *COLOR);
#else
extern "C" void Gfx2DSetGXColor(GXColor COLOR);
#endif
extern "C" void Gfx2DSetShadow(u8 SHADOW, f32 DISTANCE);
extern "C" void Gfx2DSetText(const char *TEXT);
extern "C" void Gfx2DEndDraw(void);
extern "C" s32 TextWidth(char *TEXT, s32 FONT, f32 SCALE);

#pragma force_active on
extern "C" {
#ifdef __MWERKS__
// draws the entry for the shops: yellow, alone in its row, in the middle or a little to the right of it
void OutfitShopsDrawItem(Item8029C0EC *ENTRY, MenuProc *MENU, MenuItemProc *ITEM) {
    s16 TEXT_Y;
    char *TEXT;
    s16 WIDTH;
    s16 TEXT_WIDTH;
    f32 X;
    f32 Y;

    ENTRY->v17(MENU);
    TEXT_Y = (s16) ((MENU_SIZES(MENU->W.MODEL)->v20() - TextLineHeight(-1, K_1)) >> 1);
    TEXT = ITEM->W.MODEL->v4(ITEM);
    WIDTH = MENU_SIZES(MENU->W.MODEL)->v38();
    TEXT_WIDTH = TextWidth(TEXT, -1, K_1);
    Y = ITEM->W.Y + 6;
    switch (SYSTEM_RECORD.lang) {
    case LANGUAGE_JAPANESE:
        X = ((WIDTH - TEXT_WIDTH) >> 1) + ITEM->W.X + 0x18;
        break;
    case LANGUAGE_ENGLISH:
    case LANGUAGE_GERMAN:
    case LANGUAGE_FRENCH:
    case LANGUAGE_SPANISH:
    case 7:
        X = ITEM->W.X + ((WIDTH - TEXT_WIDTH) >> 1);
        break;
    case LANGUAGE_ITALIAN:
        X = ((WIDTH - TEXT_WIDTH) >> 1) + ITEM->W.X + 0x18;
        break;
    }
    Gfx2DBeginDraw(6);
    Gfx2DSetTextPosition(X, Y + TEXT_Y);
    if (ITEM->W.STATE == MENU_ITEM_GREY) {
        GXColor COLOR = *(*(GXColor *(*)(s32 ENTRY))&(*(GXColor *(*)(s32))&TextColorGet))(TEXT_GREY);
        Gfx2DSetGXColor(&COLOR);
    } else {
        GXColor COLOR = *(*(GXColor *(*)(s32 ENTRY))&(*(GXColor *(*)(s32))&TextColorGet))(TEXT_YELLOW);
        Gfx2DSetGXColor(&COLOR);
        Gfx2DSetShadow(1, K_2);
    }
    Gfx2DSetText(TEXT);
    Gfx2DEndDraw();
    Gfx2DStateBegin();
    Gfx2DStateBrightness(0x80);
    Gfx2DStateEnd();
}
#else
void OutfitShopsDrawItem(Item8029EDB8 *ENTRY, MenuProc *MENU, MenuItemProc *ITEM) {
    s16 TEXT_Y;
    char *TEXT;
    s16 WIDTH;
    s16 TEXT_WIDTH;
    f32 X;
    f32 Y;

    ENTRY->v17(MENU);
    TEXT_Y = (s16) ((static_cast<Menu8029C13C *>(MENU->W.MODEL)->v20() - TextLineHeight(-1, K_1)) >> 1);
    TEXT = ITEM->W.MODEL->v4(ITEM);
    WIDTH = static_cast<Menu8029C13C *>(MENU->W.MODEL)->v38();
    TEXT_WIDTH = TextWidth(TEXT, -1, K_1);
    Y = ITEM->W.Y + 6;
    switch (SYSTEM_RECORD.lang) {
    case LANGUAGE_JAPANESE:
        X = ((WIDTH - TEXT_WIDTH) >> 1) + ITEM->W.X + 0x18;
        break;
    case LANGUAGE_ENGLISH:
    case LANGUAGE_GERMAN:
    case LANGUAGE_FRENCH:
    case LANGUAGE_SPANISH:
    case 7:
        X = ITEM->W.X + ((WIDTH - TEXT_WIDTH) >> 1);
        break;
    case LANGUAGE_ITALIAN:
        X = ((WIDTH - TEXT_WIDTH) >> 1) + ITEM->W.X + 0x18;
        break;
    }
    Gfx2DBeginDraw(6);
    Gfx2DSetTextPosition(X, Y + TEXT_Y);
    if (ITEM->W.STATE == MENU_ITEM_GREY) {
        GXColor COLOR = *TextColorGet(TEXT_GREY);
        Gfx2DSetGXColor(COLOR);
    } else {
        GXColor COLOR = *TextColorGet(TEXT_YELLOW);
        Gfx2DSetGXColor(COLOR);
        Gfx2DSetShadow(1, K_2);
    }
    Gfx2DSetText(TEXT);
    Gfx2DEndDraw();
    Gfx2DStateBegin();
    Gfx2DStateBrightness(0x80);
    Gfx2DStateEnd();
}
#endif
#pragma force_active off
}
#pragma pop
PORT_C_BEGIN

/* tu file ShopMenuOpened */
#pragma push
#pragma force_active on
// the menu of the shops opens, the line at the bottom says so
void ShopMenuOpened(void) {
  struct V8029C298 *HELP;

  FrameMenuOpened();
  HELP = WindowFind(PROC_VIEW_OF(BasesListProc, ProcFind(lbl_8029E73C)), HELP_LINE_ID, 0);
  if (HELP != NULL) {
    set_window_message(HELP, "MESS_OUTFIT_HELP02");
  }
}
#pragma pop

/* tu file ShopMenuClosed */
#pragma push
#pragma force_active on
#ifdef __MWERKS__
// closed: the line is about the menu of the unit again
void ShopMenuClosed(void *MODEL, void *MENU) {
  struct V8029C298 *HELP;

  FrameMenuClosed(MODEL, MENU);
  HELP = WindowFind(PROC_VIEW_OF(BasesListProc, ProcFind(lbl_8029E73C)), HELP_LINE_ID, 0);
  if (HELP != NULL) {
    set_window_message(HELP, "MESS_OUTFIT_HELP01");
  }
}
#else
void ShopMenuClosed(Menu8029EE08 *MODEL, MenuProc *MENU) {
  struct V8029C298 *HELP;

  FrameMenuClosed(MODEL, MENU);
  HELP = WindowFind(PROC_VIEW_OF(BasesListProc, ProcFind(lbl_8029E73C)), HELP_LINE_ID, 0);
  if (HELP != NULL) {
    set_window_message(HELP, "MESS_OUTFIT_HELP01");
  }
}
#endif
#pragma pop

/* tu file OutfitForgeLabel */
#pragma push
#pragma force_active on
// the entry for the forge (lbl_8029EEAC): its name
char *OutfitForgeLabel(void) {
    return MessageGet("MMM_FSHOP");
}
#pragma pop

/* tu file OutfitForgeHelp */
#pragma push
#pragma force_active on
// its help text
char *OutfitForgeHelp(void) {
  return "MH_BFSHOP";
}
#pragma pop

/* tu file OutfitForgeState */
#pragma push
#pragma force_active on
// grey when something was forged at this base already
u8 OutfitForgeState(void) {
  s32 STATE = MENU_ITEM_NORMAL;
  if (lbl_8033A708.F51 != 0) {
    STATE = MENU_ITEM_GREY;
  }
  return STATE;
}
#pragma pop

/* tu file OutfitForgeChosen */
#pragma push
#pragma force_active on
// chosen: the outfit goes on to the forge. a grey entry says why it is grey, as in all the functions like this one below
s32 OutfitForgeChosen(Item8028E4B4 *ENTRY, MenuProc *MENU, MenuItemProc *ITEM) {
  BasesOutfitProc *OUTFIT;
  if (ITEM->W.STATE == MENU_ITEM_GREY) {
    f32 X = MENU->W.X + ITEM->W.X;
    f32 Y = MENU->W.Y + ITEM->W.Y;
    BasesPopupHelpProc *POPUP = PROC_VIEW_OF(BasesPopupHelpProc, ProcStartBlocking(lbl_8029E6B8, PROC_OF(MENU)));
    POPUP->W.X = X;
    POPUP->W.Y = Y;
    POPUP->W.MESSAGE = "MH_FSHOP_FORGED_NG";
    return 0;
  }
  OUTFIT = (BasesOutfitProc *)ProcFind(lbl_8029E73C);
  OUTFIT->W.SELECTION = MENU;
  lbl_802F99A8.MODE = OUTFIT_CHOICE_FORGE;
  ProcGoto((Proc802B0BB8 *)OUTFIT, OUTFIT_AT_FORGE);
  ProcReleaseParent((Proc802B0BB8 *)OUTFIT->W.SUBMENU);
  return MENU_SOUND_SELECT;
}
#pragma pop

/* tu file OutfitSecondhandLabel */
#pragma push
#pragma force_active on
// the entry for the secondhand shop (lbl_8029EEFC): its name
char *OutfitSecondhandLabel(void) {
    return MessageGet((char *)"MMM_SSHOP");
}
#pragma pop

/* tu file OutfitSecondhandHelp */
#pragma push
#pragma force_active on
// its help text
char *OutfitSecondhandHelp(void) {
  return "MH_BSSHOP";
}
#pragma pop

/* tu file OutfitSecondhandChosen */
#pragma push
#pragma force_active on
// chosen
s32 OutfitSecondhandChosen(void *ENTRY, void *MENU) {
  BasesOutfitProc *OUTFIT = PROC_VIEW_OF(BasesOutfitProc, ProcFind(lbl_8029E73C));
  OUTFIT->W.SELECTION = MENU;
  lbl_802F99A8.MODE = OUTFIT_CHOICE_SECONDHAND;
  ProcGoto((Proc802B0BB8 *)OUTFIT, OUTFIT_AT_SECONDHAND);
  ProcReleaseParent((Proc802B0BB8 *)OUTFIT->W.SUBMENU);
  return MENU_SOUND_SELECT;
}
#pragma pop

/* tu file OutfitItemShopLabel */
#pragma push
#pragma force_active on
// the entry for the item shop (lbl_8029EF4C): its name
char *OutfitItemShopLabel(void) {
    return MessageGet((char *)"MMM_ISHOP");
}
#pragma pop

/* tu file OutfitItemShopHelp */
#pragma push
#pragma force_active on
// its help text
char *OutfitItemShopHelp(void) {
  return "MH_BISHOP";
}
#pragma pop

/* tu file OutfitItemShopChosen */
#pragma push
#pragma force_active on
// chosen
s32 OutfitItemShopChosen(void *ENTRY, void *MENU) {
  BasesOutfitProc *OUTFIT = PROC_VIEW_OF(BasesOutfitProc, ProcFind(lbl_8029E73C));
  OUTFIT->W.SELECTION = MENU;
  lbl_802F99A8.MODE = OUTFIT_CHOICE_ITEM_SHOP;
  ProcGoto((Proc802B0BB8 *)OUTFIT, OUTFIT_AT_ITEM_SHOP);
  ProcReleaseParent((Proc802B0BB8 *)OUTFIT->W.SUBMENU);
  return MENU_SOUND_SELECT;
}
#pragma pop

/* tu file OutfitArmoryLabel */
#pragma push
#pragma force_active on
// the entry for the armory (lbl_8029EF9C): its name
char *OutfitArmoryLabel(void) {
    return MessageGet((char *)"MMM_WSHOP");
}
#pragma pop

/* tu file OutfitArmoryHelp */
#pragma push
#pragma force_active on
// its help text
char *OutfitArmoryHelp(void) {
  return "MH_BWSHOP";
}
#pragma pop

/* tu file OutfitArmoryChosen */
#pragma push
#pragma force_active on
// chosen
s32 OutfitArmoryChosen(void *ENTRY, void *MENU) {
  BasesOutfitProc *OUTFIT = PROC_VIEW_OF(BasesOutfitProc, ProcFind(lbl_8029E73C));
  OUTFIT->W.SELECTION = MENU;
  lbl_802F99A8.MODE = OUTFIT_CHOICE_ARMORY;
  ProcGoto((Proc802B0BB8 *)OUTFIT, OUTFIT_AT_ARMORY);
  ProcReleaseParent((Proc802B0BB8 *)OUTFIT->W.SUBMENU);
  return MENU_SOUND_SELECT;
}
#pragma pop

/* tu file OutfitDiscardLabel */
#pragma push
#pragma force_active on
// the entry for discard (lbl_8029EFEC): its name
char *OutfitDiscardLabel(void) {
    return MessageGet((char *)"MMM_IDROP");
}
#pragma pop

/* tu file OutfitDiscardHelp */
#pragma push
#pragma force_active on
// its help text
char *OutfitDiscardHelp(void) {
  return "MH_BDROP";
}
#pragma pop

/* tu file OutfitDiscardState */
#pragma push
#pragma use_lmw_stmw on

// a laguz can't put its claws away, a valuable item stays for everyone
static inline void check_laguz(Unit802BB9C4 *UNIT, u8 *NOTHING, s8 *INDEX) {
  ItemSlot *SLOT;
  for (*INDEX = 0; *INDEX < 8; (*INDEX)++) {
    SLOT = UnitGetItemChecked(UNIT, *INDEX);
    if (SLOT->ITEM != NULL && (*ItemGetFlags((Item *)SLOT) & ITEM_VALUABLE) == 0 && (*ItemGetFlags((Item *)SLOT) & ITEM_FANG) == 0) {
      *NOTHING = 0;
      return;
    }
  }
}

static inline void check_beorc(Unit802BB9C4 *UNIT, u8 *NOTHING, s8 *INDEX) {
  ItemSlot *SLOT;
  for (*INDEX = 0; *INDEX < 8; (*INDEX)++) {
    SLOT = UnitGetItemChecked(UNIT, *INDEX);
    if (SLOT->ITEM != NULL && (*ItemGetFlags((Item *)SLOT) & ITEM_VALUABLE) == 0) {
      *NOTHING = 0;
      return;
    }
  }
}

// the counters live here so they take their registers before the by-value NOTHING
static inline u8 nothing_to_discard(Unit802BB9C4 *UNIT, u8 NOTHING) {
  s8 LAGUZ_INDEX;
  s8 BEORC_INDEX;
  if (UnitTstSkill(UNIT->SKILLS, SID_ANIMALIZE)) {
    check_laguz(UNIT, &NOTHING, &LAGUZ_INDEX);
  } else {
    check_beorc(UNIT, &NOTHING, &BEORC_INDEX);
  }
  return NOTHING;
}

#pragma force_active on
// grey when the unit has nothing it could throw away
u8 OutfitDiscardState(void) {
  u8 NOTHING;
  s32 STATE;

  NOTHING = 1;
  NOTHING = nothing_to_discard(lbl_802F99A8.UNIT, NOTHING);
  STATE = MENU_ITEM_GREY;
  if (!NOTHING) {
    STATE = MENU_ITEM_NORMAL;
  }
  return STATE;
}
#pragma pop

/* tu file OutfitDiscardChosen */
#pragma push
#pragma force_active on
// chosen
s32 OutfitDiscardChosen(Item8028E4B4 *ENTRY, MenuProc *MENU, MenuItemProc *ITEM) {
  if (ITEM->W.STATE == MENU_ITEM_GREY) {
    f32 X = MENU->W.X + ITEM->W.X;
    f32 Y = MENU->W.Y + ITEM->W.Y;
    BasesPopupHelpProc *POPUP = PROC_VIEW_OF(BasesPopupHelpProc, ProcStartBlocking(lbl_8029E6B8, PROC_OF(MENU)));
    POPUP->W.X = X;
    POPUP->W.Y = Y;
    POPUP->W.MESSAGE = "MH_IDROP_F00";
    return 0;
  }
  lbl_802F99A8.MODE = OUTFIT_CHOICE_DISCARD;
  return MENU_CLOSE_ALL | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file OutfitMenuDrawItem */
#pragma push
#pragma use_lmw_stmw on
PORT_C_END
#pragma cplusplus on

#ifdef __MWERKS__
extern "C" void IconSheetDraw(void *SHEET, s32 X, s32 Y, s32 ICON);
#endif

#pragma force_active on
// draws an entry of the menu for a unit, with its icon before the name
extern "C" void OutfitMenuDrawItem(Item8029C0EC *ENTRY, MenuProc *MENU, MenuItemProc *ITEM) {
    s16 ICON_WIDTH;
    Menu8029C13C *MODEL;
    s16 TEXT_Y;
    s16 ICON_Y;
    char *TEXT;
    s16 WIDTH;
    s16 TEXT_WIDTH;
    f32 X;
    f32 Y;

    ENTRY->v17(MENU);
    ICON_WIDTH = ITEM->W.MODEL->v5() ? 0x18 : 0;
    MODEL = static_cast<Menu8029C13C *>(MENU->W.MODEL);
    TEXT_Y = (s16) ((MENU_SIZES(MODEL)->v20() - TextLineHeight(-1, K_1)) >> 1);
    ICON_Y = (s16) ((MENU_SIZES(static_cast<Menu8029C13C *>(MENU->W.MODEL))->v20() - 0x18) >> 1);
    TEXT = ITEM->W.MODEL->v4(ITEM);
    WIDTH = static_cast<Menu8029C13C *>(MENU->W.MODEL)->v38();
    TEXT_WIDTH = TextWidth(TEXT, -1, K_1);
    X = ITEM->W.X + ((WIDTH - TEXT_WIDTH) >> 1);
    Y = ITEM->W.Y;
    Gfx2DBeginDraw(6);
    Gfx2DSetTextPosition(X + ICON_WIDTH, Y + TEXT_Y);
    if (ITEM->W.STATE == MENU_ITEM_GREY) {
#ifdef __MWERKS__
        GXColor COLOR = *(*(GXColor *(*)(s32))&(*(GXColor *(*)(s32))&TextColorGet))(TEXT_GREY);
        Gfx2DSetGXColor(&COLOR);
#else
        GXColor COLOR = *TextColorGet(TEXT_GREY);
        Gfx2DSetGXColor(COLOR);
#endif
    } else {
        Gfx2DSetShadow(1, K_2);
    }
    Gfx2DSetText(TEXT);
    Gfx2DEndDraw();
    if (ITEM->W.MODEL->v5() != 0) {
        IconSheetDraw(lbl_802FA7E8, X, Y + ICON_Y, ITEM->W.MODEL->v5());
    }
    Gfx2DStateBegin();
    Gfx2DStateBrightness(0x80);
    Gfx2DStateEnd();
}
#pragma pop
PORT_C_BEGIN

/* tu file OutfitUseLabel */
#pragma push
#pragma force_active on
// the entry for use (lbl_8029F03C): its name
char *OutfitUseLabel(void) {
    return MessageGet((char *)"MMM_IUSE");
}
#pragma pop

/* tu file OutfitUseHelp */
#pragma push
#pragma force_active on
// its help text
char *OutfitUseHelp(void) {
  return "MH_BUSE";
}
#pragma pop

/* tu file OutfitUseState */
#pragma push
#pragma force_active on
// grey when the unit has nothing it can use, only the lower half of the bag counts
u8 OutfitUseState(void) {
#ifdef __MWERKS__
  void *UNIT;
  u8 FOUND = 0;
  s32 i = 0;
  s32 STATE;

  UNIT = lbl_802F99A8.UNIT;
  for (; i < 4; i++) {
    if ((&((Unit802BB9C4 *)UNIT)->ITEMS[4])[i].ITEM == NULL) {
      break;
    }
    if ((*(u8 (*)(void *, void *))&(*(u8 (*)(void *, void *))&UnitCanUseItem))(UNIT, (&((Unit802BB9C4 *)UNIT)->ITEMS[4])[i].ITEM)) {
      FOUND = 1;
      break;
    }
  }
  STATE = MENU_ITEM_GREY;
  if (FOUND) {
    STATE = MENU_ITEM_NORMAL;
  }
  return STATE;
#else
  Unit802BB9C4 *UNIT = lbl_802F99A8.UNIT;
  for (s32 i = 4; i < 8 && UNIT->ITEMS[i].ITEM != NULL; i++) {
    if ((u8)UnitCanUseItem((sptr)UNIT, UNIT->ITEMS[i].ITEM)) {
      return MENU_ITEM_NORMAL;
    }
  }
  return MENU_ITEM_GREY;
#endif
}
#pragma pop

/* tu file OutfitUseChosen */
#pragma push
#pragma force_active on
// chosen
s32 OutfitUseChosen(Item8028E4B4 *ENTRY, MenuProc *MENU, MenuItemProc *ITEM) {
  if (ITEM->W.STATE == MENU_ITEM_GREY) {
    f32 X = MENU->W.X + ITEM->W.X;
    f32 Y = MENU->W.Y + ITEM->W.Y;
    BasesPopupHelpProc *POPUP = PROC_VIEW_OF(BasesPopupHelpProc, ProcStartBlocking(lbl_8029E6B8, PROC_OF(MENU)));
    POPUP->W.X = X;
    POPUP->W.Y = Y;
    POPUP->W.MESSAGE = "MH_IUSE_F00";
    return 0;
  }
  lbl_802F99A8.MODE = OUTFIT_CHOICE_USE;
  return MENU_CLOSE_ALL | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file OutfitUnequipLabel */
#pragma push
#pragma force_active on
// the entry for unequip (lbl_8029F08C): its name
char *OutfitUnequipLabel(void) {
    return MessageGet((char *)"MMM_IDEQUIP");
}
#pragma pop

/* tu file OutfitUnequipHelp */
#pragma push
#pragma force_active on
// its help text
char *OutfitUnequipHelp(void) {
  return "MH_BDEQ";
}
#pragma pop

/* tu file OutfitUnequipState */
#pragma push
static inline Unit802BB9C4 *outfit_unit(void) { return lbl_802F99A8.UNIT; }

#pragma force_active on
// grey when the unit has nothing on. the claws of a laguz don't count
u8 OutfitUnequipState(void) {
  s32 WEARS;
  Unit802BB9C4 *UNIT;
  s32 STATE;

  UNIT = outfit_unit();
  if (UnitTstSkill(UNIT->SKILLS, SID_ANIMALIZE)) {
    WEARS = (UnitGetAccessory(UNIT) != NULL);
  } else {
    WEARS = (UnitGetWeapon(UNIT) != NULL) || (UnitGetAccessory(UNIT) != NULL);
  }
  STATE = MENU_ITEM_GREY;
  if ((u8)WEARS) {
    STATE = MENU_ITEM_NORMAL;
  }
  return STATE;
}
#pragma pop

/* tu file OutfitUnequipChosen */
#pragma push
#pragma force_active on
// chosen
s32 OutfitUnequipChosen(Item8028E4B4 *ENTRY, MenuProc *MENU, MenuItemProc *ITEM) {
    f32 X;
    f32 Y;
    BasesOutfitProc *OUTFIT;
    BasesPopupHelpProc *POPUP;

    if (ITEM->W.STATE == MENU_ITEM_GREY) {
        X = MENU->W.X + ITEM->W.X;
        Y = MENU->W.Y + ITEM->W.Y;
        POPUP = PROC_VIEW_OF(BasesPopupHelpProc, ProcStartBlocking(lbl_8029E6B8, PROC_OF(MENU)));
        POPUP->W.X = X;
        POPUP->W.Y = Y;
        POPUP->W.MESSAGE = "MH_IDEQUIP_F00";
        return 0;
    }
    OUTFIT = PROC_VIEW_OF(BasesOutfitProc, ProcFind(lbl_8029E73C));
    lbl_802F99A8.MODE = OUTFIT_CHOICE_UNEQUIP;
    ProcGoto((Proc802B0BB8 *)OUTFIT, OUTFIT_AT_UNEQUIP);
    ProcReleaseParent((Proc802B0BB8 *)OUTFIT->W.SUBMENU);
    return MENU_SOUND_SELECT;
}
#pragma pop

/* tu file OutfitEquipLabel */
#pragma push
#pragma force_active on
// the entry for equip (lbl_8029F0DC): its name
char *OutfitEquipLabel(void) {
    return MessageGet((char *)"MMM_IEQUIP");
}
#pragma pop

/* tu file OutfitEquipHelp */
#pragma push
#pragma force_active on
// its help text
char *OutfitEquipHelp(void) {
  return "MH_BEQ";
}
#pragma pop

/* tu file OutfitEquipState */
#pragma push
#pragma force_active on
// grey when the unit has nothing it could put on
u8 OutfitEquipState(void) {
  Unit802BB9C4 *UNIT;
  u8 FOUND;
  s32 i;
  ItemSlot *SLOT;

  FOUND = 0;
  UNIT = lbl_802F99A8.UNIT;
  for (i = 0; i < 8; i++) {
    SLOT = UnitGetItemChecked(UNIT, i);
    if (SLOT->ITEM != NULL && (*ItemGetFlags((Item *)SLOT) & ITEM_STAFF) == 0 && (*ItemGetFlags((Item *)SLOT) & ITEM_FANG) == 0 && UnitCanEquip(UNIT, SLOT->ITEM)) {
      FOUND = 1;
      break;
    }
  }
  {
    s32 STATE = MENU_ITEM_GREY;
    if (FOUND) STATE = MENU_ITEM_NORMAL;
    return STATE;
  }
}
#pragma pop

/* tu file OutfitEquipChosen */
#pragma push
#pragma force_active on
// chosen
s32 OutfitEquipChosen(Item8028E4B4 *ENTRY, MenuProc *MENU, MenuItemProc *ITEM) {
    f32 X;
    f32 Y;
    BasesOutfitProc *OUTFIT;
    BasesPopupHelpProc *POPUP;

    if (ITEM->W.STATE == MENU_ITEM_GREY) {
        X = MENU->W.X + ITEM->W.X;
        Y = MENU->W.Y + ITEM->W.Y;
        POPUP = PROC_VIEW_OF(BasesPopupHelpProc, ProcStartBlocking(lbl_8029E6B8, PROC_OF(MENU)));
        POPUP->W.X = X;
        POPUP->W.Y = Y;
        POPUP->W.MESSAGE = "MH_IEQUIP_F00";
        return 0;
    }
    OUTFIT = PROC_VIEW_OF(BasesOutfitProc, ProcFind(lbl_8029E73C));
    lbl_802F99A8.MODE = OUTFIT_CHOICE_EQUIP;
    ProcGoto((Proc802B0BB8 *)OUTFIT, OUTFIT_AT_EQUIP);
    ProcReleaseParent((Proc802B0BB8 *)OUTFIT->W.SUBMENU);
    return MENU_SOUND_SELECT;
}
#pragma pop

/* tu file OutfitStoreAllLabel */
#pragma push
#pragma force_active on
// the entry for store all (lbl_8029F12C): its name
char *OutfitStoreAllLabel(void) {
    return MessageGet((char *)"MMM_STORE_ALL");
}
#pragma pop

/* tu file OutfitStoreAllHelp */
#pragma push
#pragma force_active on
// its help text
char *OutfitStoreAllHelp(void) {
  return "MH_BSTORE_ALL";
}
#pragma pop

/* tu file OutfitStoreAllState */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" s32 ConvoyGetCount(void *CONVOY);

// why an entry that stores is grey, its REASON. the entry of the convoy's own menu starts at the second one
enum { STORE_NO_CONVOY, STORE_NOTHING, STORE_FULL };
enum { CONVOY_STORE_NOTHING, CONVOY_STORE_FULL };

// the claws of a laguz can't go into the convoy
static inline u8 nothing_to_store(void) {
  Unit802BB9C4 *UNIT;
  u8 NOTHING;
  s8 i;

  NOTHING = 1;
  UNIT = lbl_802F99A8.UNIT;
  if (UnitTstSkill(UNIT->SKILLS, SID_ANIMALIZE)) {
    for (i = 0; i < 8; i++) {
      ItemSlot *SLOT = UnitGetItemChecked(UNIT, i);
      if (SLOT->ITEM != NULL && (*ItemGetFlags((Item *)SLOT) & ITEM_FANG) == 0) {
        NOTHING = 0;
        break;
      }
    }
  } else {
    NOTHING = UnitHasNoItems(UNIT);
  }
  return NOTHING;
}

#pragma force_active on
// grey without a convoy, without anything to store and without room for it
extern "C" s32 OutfitStoreAllState(Item8029F12C *ENTRY) {
  if (!(u8)BMHasConvoy(&lbl_8033A708)) {
    ENTRY->REASON = STORE_NO_CONVOY;
    return MENU_ITEM_GREY;
  }
  if (nothing_to_store()) {
    ENTRY->REASON = STORE_NOTHING;
    return MENU_ITEM_GREY;
  }
  if (200 - ConvoyGetCount(CONVOY_ITEMS) <= 0) {
    ENTRY->REASON = STORE_FULL;
    return MENU_ITEM_GREY;
  }
  return MENU_ITEM_NORMAL;
}
#pragma pop

/* tu file OutfitStoreAllChosen */
#pragma push
#pragma cplusplus on
#pragma force_active on
// chosen
extern "C" s32 OutfitStoreAllChosen(Item8029F12C *ENTRY, MenuProc *MENU, MenuItemProc *ITEM) {
  f32 X;
  f32 Y;
  BasesOutfitProc *OUTFIT;
  BasesPopupHelpProc *POPUP;

  if (ITEM->W.STATE == MENU_ITEM_GREY) {
    X = MENU->W.X + ITEM->W.X;
    Y = MENU->W.Y + ITEM->W.Y;
    switch (ENTRY->REASON) {
    case STORE_NO_CONVOY:
      POPUP = PROC_VIEW_OF(BasesPopupHelpProc, ProcStartBlocking(lbl_8029E6B8, PROC_OF(MENU)));
      POPUP->W.X = X;
      POPUP->W.Y = Y;
      POPUP->W.MESSAGE = "MH_IWAREHOUSE_F00";
      break;
    case STORE_NOTHING:
      POPUP = PROC_VIEW_OF(BasesPopupHelpProc, ProcStartBlocking(lbl_8029E6B8, PROC_OF(MENU)));
      POPUP->W.X = X;
      POPUP->W.Y = Y;
      POPUP->W.MESSAGE = "MH_YUSO_STORE_F00";
      break;
    case STORE_FULL:
      POPUP = PROC_VIEW_OF(BasesPopupHelpProc, ProcStartBlocking(lbl_8029E6B8, PROC_OF(MENU)));
      POPUP->W.X = X;
      POPUP->W.Y = Y;
      POPUP->W.MESSAGE = "MH_YUSO_STORE_F01";
      break;
    }
    return 0;
  }
  OUTFIT = (BasesOutfitProc *)ProcFind(lbl_8029E73C);
  lbl_802F99A8.MODE = OUTFIT_CHOICE_STORE_ALL;
  ProcGoto((Proc802B0BB8 *)OUTFIT, OUTFIT_AT_STORE_ALL);
  ProcReleaseParent((Proc802B0BB8 *)OUTFIT->W.SUBMENU);
  return MENU_SOUND_SELECT;
}
#pragma pop

/* tu file OutfitConvoyLabel */
#pragma push
#pragma force_active on
// the entry for the convoy (lbl_8029F17C): its name
char *OutfitConvoyLabel(void) {
    return MessageGet((char *)"MMM_YUSO");
}
#pragma pop

/* tu file OutfitConvoyHelp */
#pragma push
#pragma force_active on
// its help text
char *OutfitConvoyHelp(void) {
  return "MH_BYUT";
}
#pragma pop

/* tu file OutfitConvoyState */
#pragma push
#pragma force_active on
// grey as long as there is no convoy
s32 OutfitConvoyState(void) {
  return (u8)BMHasConvoy(&lbl_8033A708) ? MENU_ITEM_NORMAL : MENU_ITEM_GREY;
}
#pragma pop

/* tu file OutfitConvoyChosen */
#pragma push
#pragma force_active on
// chosen
s32 OutfitConvoyChosen(Item8028E4B4 *ENTRY, MenuProc *MENU, MenuItemProc *ITEM) {
  if (ITEM->W.STATE == MENU_ITEM_GREY) {
    f32 X = MENU->W.X + ITEM->W.X;
    f32 Y = MENU->W.Y + ITEM->W.Y;
    BasesPopupHelpProc *POPUP = PROC_VIEW_OF(BasesPopupHelpProc, ProcStartBlocking(lbl_8029E6B8, PROC_OF(MENU)));
    POPUP->W.X = X;
    POPUP->W.Y = Y;
    POPUP->W.MESSAGE = "MH_IWAREHOUSE_F00";
    return 0;
  }
  lbl_802F99A8.MODE = OUTFIT_CHOICE_CONVOY;
  return MENU_CLOSE_ALL | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file OutfitItemListLabel */
#pragma push
#pragma force_active on
// the entry for the list of what everyone has (lbl_8029F1CC): its name
char *OutfitItemListLabel(void) {
    return MessageGet((char *)"MMM_LIST");
}
#pragma pop

/* tu file OutfitItemListHelp */
#pragma push
#pragma force_active on
// its help text
char *OutfitItemListHelp(void) {
  return "MH_BLTRADE";
}
#pragma pop

/* tu file OutfitItemListState */
#pragma push
#pragma force_active on
// grey without another unit and without a convoy
s32 OutfitItemListState(void) {
  s32 COUNT = 0;
  if ((u8)AuxiliaryIsOpen() == 0) {
    COUNT = ForceGetCount(lbl_802D4744 + FACTION_PLAYER);
  }
  COUNT += ForceGetCount(lbl_802D4744 + FACTION_ABSENT);
  if (COUNT <= 1 && (u8)BMHasConvoy(&lbl_8033A708) == 0) {
    return MENU_ITEM_GREY;
  }
  return MENU_ITEM_NORMAL;
}
#pragma pop

/* tu file OutfitItemListChosen */
#pragma push
#pragma force_active on
// chosen
s32 OutfitItemListChosen(Item8028E4B4 *ENTRY, MenuProc *MENU, MenuItemProc *ITEM) {
  if (ITEM->W.STATE == MENU_ITEM_GREY) {
    f32 X = MENU->W.X + ITEM->W.X;
    f32 Y = MENU->W.Y + ITEM->W.Y;
    BasesPopupHelpProc *POPUP = PROC_VIEW_OF(BasesPopupHelpProc, ProcStartBlocking(lbl_8029E6B8, PROC_OF(MENU)));
    POPUP->W.X = X;
    POPUP->W.Y = Y;
    POPUP->W.MESSAGE = "MH_LTRADE_F00";
    return 0;
  }
  lbl_802F99A8.MODE = OUTFIT_CHOICE_LIST;
  return MENU_CLOSE_ALL | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file OutfitTradeLabel */
#pragma push
#pragma force_active on
// the entry for trade (lbl_8029F21C): its name
char *OutfitTradeLabel(void) {
    return MessageGet((char *)"MMM_ITRADE");
}
#pragma pop

/* tu file OutfitTradeHelp */
#pragma push
#pragma force_active on
// its help text
char *OutfitTradeHelp(void) {
  return "MH_BITRADE";
}
#pragma pop

/* tu file OutfitTradeState */
#pragma push
#pragma force_active on
// it can always be chosen
s32 OutfitTradeState(void) {
    return MENU_ITEM_NORMAL;
}
#pragma pop

/* tu file OutfitTradeChosen */
#pragma push
#pragma force_active on
// chosen
s32 OutfitTradeChosen(Item8028E4B4 *ENTRY, MenuProc *MENU, MenuItemProc *ITEM) {
  if (ITEM->W.STATE == MENU_ITEM_GREY) {
    f32 X = MENU->W.X + ITEM->W.X;
    f32 Y = MENU->W.Y + ITEM->W.Y;
    BasesPopupHelpProc *POPUP = PROC_VIEW_OF(BasesPopupHelpProc, ProcStartBlocking(lbl_8029E6B8, PROC_OF(MENU)));
    POPUP->W.X = X;
    POPUP->W.Y = Y;
    POPUP->W.MESSAGE = "MH_ITRADE_F00";
    return 0;
  }
  lbl_802F99A8.MODE = OUTFIT_CHOICE_TRADE;
  return MENU_CLOSE_ALL | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file ItemOwnerDrawFrame */
#pragma push
PORT_C_END
#pragma cplusplus on

extern "C" void OwnerPlateDraw(s32 X, s32 Y, s32 FLAGS);

#pragma force_active on
extern "C" {
#ifdef __MWERKS__
// draws the box of the line that says who has the item
void ItemOwnerDrawFrame(VSlots3 *WINDOW) {
  WINDOW->v2();
  OwnerPlateDraw(0, 0, 0x10);
}
#endif
#pragma force_active off
}
#pragma pop
PORT_C_BEGIN

/* tu file ItemOwnerDraw */
#pragma push
PORT_C_END
#pragma cplusplus on

extern "C" void Gfx2DStateTexture(void *TEXTURE, u16 FLAGS);
extern "C" char *PersonGetName(void *PERSON);
extern "C" void TextQueue(s16 X, s16 Y, s32 COLOR, const char *FORMAT, ...);

#include "game/unit/unit_record.h"

#ifdef __MWERKS__
struct TradeDetailWindow : V8029F314 {
  virtual void V8(BasesListProc *OWNER);  // draws the box
  const ItemGridSelection *ROW;
  Unit802BB9C4 *UNIT;
};

static inline char *owner_name(Unit802BB9C4 *UNIT) {
    if (UNIT != NULL) {
        return PersonGetName(UNIT->PERSON);
    }
    return MessageGet("MMM_YUSO");
}

#pragma push
#pragma force_active on
// draws the line: the name of who has the item, the convoy, or a dash without an item
extern "C" void ItemOwnerDraw(TradeDetailWindow *WINDOW, BasesListProc *OWNER) {
    char *TEXT;
    s16 WIDTH;
    s16 X;

    WINDOW->V8(OWNER);
    WINDOW->V3(OWNER);
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(K_MINUS_1);
    Gfx2DStateTexture(NULL, WINDOW->DRAW_FLAGS | 3);
    Gfx2DStateEnd();
    if (WINDOW->ROW == NULL) {
        TEXT = "\201|\201|\201|\201|\201|\201|\201|";
    } else {
        TEXT = owner_name(WINDOW->UNIT);
    }
    WIDTH = WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT;
    X = (WIDTH - TextWidth(TEXT, -1, K_1)) >> 1;
    TextQueue(X, (s16)((0x16 - TextLineHeight(-1, K_1)) >> 1), TEXT_WHITE, TEXT);
}
#pragma pop
#else
void TradeDetailWindow::V4(BasesListProc *OWNER) {
  V2(OWNER);
  OwnerPlateDraw(0, 0, 0x10);
  V3(OWNER);

  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(K_MINUS_1);
  Gfx2DStateTexture(NULL, DRAW_FLAGS | 3);
  Gfx2DStateEnd();

  char EMPTY[] = "\201|\201|\201|\201|\201|\201|\201|";
  char *NAME = EMPTY;
  if (ROW != NULL) {
    NAME = UNIT != NULL ? PersonGetName(UNIT->PERSON) : MessageGet("MMM_YUSO");
  }
  const s16 X = ((CLIENT_RIGHT - CLIENT_LEFT) - TextWidth(NAME, -1, K_1)) >> 1;
  const s16 Y = (0x16 - TextLineHeight(-1, K_1)) >> 1;
  TextQueue(X, Y, TEXT_WHITE, NAME);
}
#endif
#pragma pop
PORT_C_BEGIN

/* tu file ConvoyCountDraw */
#pragma push
PORT_C_END
#pragma cplusplus on
#pragma opt_common_subs off
#pragma force_active on
// draws how many of the 200 places in the convoy are taken
extern "C" void ConvoyCountDraw(V8029F2E8 *WINDOW, BasesListProc *OWNER) {
  s16 Y;
  s16 X;
  s16 LABEL_WIDTH;

  WINDOW->V3(OWNER);
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(K_MINUS_1);
  Gfx2DStateTexture(NULL, WINDOW->DRAW_FLAGS | 3);
  Gfx2DStateEnd();
  Y = WINDOW->F3E;
  X = (s16)(WINDOW->RIGHT - WINDOW->LEFT) >> 1;
  LABEL_WIDTH = TextWidth(MessageGet("MESS_OUTFIT_CAPACITY"), -1, K_1);
  TextQueue(X - LABEL_WIDTH - 4, Y, TEXT_LABEL, MessageGet("MESS_OUTFIT_CAPACITY"));
  TextQueue(X + 4, Y, TEXT_WHITE, "#C02%3d#C0c\201^%3d", ConvoyGetCount(CONVOY_ITEMS), 200);
  TextQueue(X + 0xA0, Y, TEXT_LABEL, MessageGet("MESS_OUTFIT_NUM"));
}
#pragma force_active off
#ifndef __MWERKS__
void V8029F2E8::V4(BasesListProc *OWNER) { ConvoyCountDraw(this, OWNER); }
#endif
#pragma pop
PORT_C_BEGIN

/* tu file ConvoyCountDrawFrame */
#pragma push
PORT_C_END
#pragma cplusplus on

extern "C" void AllSkillsFrameDraw(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, u8 ALPHA, u16 FLAGS);

#pragma force_active on
extern "C" {
// draws the box of that window
void ConvoyCountDrawFrame(V8029C298 *WINDOW, BasesListProc *OWNER) {
  WINDOW->V2(OWNER);
  AllSkillsFrameDraw(0, 0, WINDOW->RIGHT - WINDOW->LEFT, WINDOW->BOTTOM - WINDOW->TOP, 0xb3, 0x10);
}
#pragma force_active off
}
#pragma pop
PORT_C_BEGIN

/* tu file ConvoyMenuDestroy */
#pragma push
#pragma force_active on
#ifdef __MWERKS__
// the destructor of the menu of the convoy
void *ConvoyMenuDestroy(void *MENU, s16 DELETES) {
  if (MENU != NULL) {
    ((MenuFontNative *)MENU)->DISPATCH = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029F340));
    if (MENU != NULL) {
      ((MenuFontNative *)MENU)->DISPATCH = VTABLE_ADDRESS_8028EBE0(__vt__9V8029C13C);
    }
    if (DELETES > 0) {
      __dl__FPv(MENU);
    }
  }
  return MENU;
}
#else
Menu8029F340 *ConvoyMenuDestroy(Menu8029F340 *MODEL, s16 FLAGS) {
  if (MODEL != NULL) {
    if (FLAGS > 0) delete MODEL;
    else MODEL->~Menu8029F340();
  }
  return MODEL;
}
#endif
#pragma pop

/* tu file ConvoyMenuNoOpenSound */
#pragma push
#pragma force_active on
// it makes no sound when it opens
s32 ConvoyMenuNoOpenSound(void) {
    return 0;
}
#pragma pop

/* tu file ConvoyMenuNoCloseSound */
#pragma push
#pragma force_active on
// nor when it closes
s32 ConvoyMenuNoCloseSound(void) {
    return 0;
}
#pragma pop

/* tu file ConvoyMenuItemHeight */
#pragma push
#pragma force_active on
// the height of its rows
s32 ConvoyMenuItemHeight(void) {
    return 0x1C;
}
#pragma pop

/* tu file ConvoyMenuItemWidth */
#pragma push
PORT_C_END
#pragma cplusplus on

#pragma force_active on
// the width of an entry of that menu, which has room for three
extern "C" s16 ConvoyMenuItemWidth(VSlots19S *MODEL) {
  s32 WIDTH = MODEL->v18();
  s16 INSIDE = WIDTH - MODEL->v16() * 2;
  return INSIDE / 3;
}
#pragma force_active off
#pragma pop
PORT_C_BEGIN

/* tu file ConvoyMenuOpened */
#pragma push
#pragma force_active on
// the menu of the convoy opens with its cursor on the first entry that isn't grey
void ConvoyMenuOpened(void *MODEL, MenuProc *MENU) {
  lbl_802F99A8.MODE = 0;
  while (MENU->W.CURSOR < MENU->W.ITEM_COUNT) {
    if (((MenuItemProc *)ProcByNumber(MENU->W.ITEM_INDICES[MENU->W.CURSOR]))->W.STATE != MENU_ITEM_GREY) {
      break;
    }
    MENU->W.CURSOR++;
  }
  if (MENU->W.CURSOR >= MENU->W.ITEM_COUNT) {
    MENU->W.CURSOR = 0;
  }
}
#pragma pop

/* tu file ConvoyMenuPlaceItems */
#pragma push
PORT_C_END
#pragma cplusplus on

#pragma force_active on
// places its entries in one row, at equal distances
extern "C" void ConvoyMenuPlaceItems(void *MODEL, MenuProc *MENU) {
  s32 i;
  MenuItemProc *ITEM;
  s16 STEP;

  for (i = 0; i < MENU->W.ITEM_COUNT; i++) {
    ITEM = (MenuItemProc *)ProcByNumber(MENU->W.ITEM_INDICES[i]);
    STEP = MENU->W.MODEL->v18() / (MENU->W.ITEM_COUNT + 1);
    ITEM->W.X = (i + 1) * STEP + MENU->W.MODEL->v16();
    ITEM->W.Y = 0;
  }
}
#pragma force_active off
#pragma pop
PORT_C_BEGIN

/* tu file ConvoyMenuSetMatrix */
#pragma push
PORT_C_END
#pragma cplusplus on

extern "C" void Gfx2DStateTransform(f32 X, f32 Y, f32 Z, f32 SCALE);
extern "C" void Gfx2DStateAlpha(u8 ALPHA);

#pragma force_active on
extern "C" {
// moves the 2d matrix to the menu of the convoy, half transparent while the pad works on something else
void ConvoyMenuSetMatrix(Menu8029C13C *MODEL, MenuProc *MENU) {
  u8 TAKES;

  Gfx2DStateBegin();
  Gfx2DStateTransform(MODEL->v21(), MODEL->v22(), MODEL->v25(), K_1);
  Gfx2DStateAlpha(0xff);
  TAKES = 0;
  if (PROC_OF(MENU)->HOLD == 0 && PROC_OF(MENU)->FREEZE == 0) {
    TAKES = 1;
  }
  Gfx2DStateBrightness(TAKES ? 0x80 : 0x40);
  Gfx2DStateEnd();
}
#pragma force_active off
}
#pragma pop
PORT_C_BEGIN

/* tu file ConvoyMenuDraw */
#pragma push
PORT_C_END
#pragma cplusplus on
#pragma force_active on
// it has no box, only the matrix is set for the entries
extern "C" void ConvoyMenuDraw(Menu8029C13C *MODEL, MenuProc *MENU) {
  MODEL->v33(MENU);
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(K_MINUS_1);
  Gfx2DStateBrightness(0x80);
  Gfx2DStateEnd();
}
#pragma pop
PORT_C_BEGIN

/* tu file ConvoyMenuDrawCursor */
#pragma push
// the two virtual results stay s32 and narrow where they are used
PORT_C_END
#pragma cplusplus on
#pragma use_lmw_stmw on

// the width parameter is s16 so the sign extension comes from the call
extern "C" s32 TextHeight(void *, s32, f32);

#pragma opt_lifetimes off
#pragma force_active on
// draws the hand of the menu of the convoy, at the left end of the text it is on, and the panel behind the entry
extern "C" void ConvoyMenuDrawCursor(Menu8029C13C *MODEL, MenuProc *MENU) {
  MenuItemProc *ITEM;
  s16 X;
  s16 Y;
  s16 TEXT_WIDTH;
  s16 WIDTH;
  s32 HEIGHT;

  ITEM = (MenuItemProc *)ProcByNumber(MENU->W.ITEM_INDICES[MENU->W.CURSOR]);
  X = ITEM->W.X;
  Y = ITEM->W.Y;
  TEXT_WIDTH = TextWidth(ITEM->W.MODEL->v1(), -1, K_1);
  X = X - TEXT_WIDTH / 2;
  Y = Y + (0x1C - TextHeight(ITEM->W.MODEL->v1(), -1, K_1)) / 2;
  if (MENU->W.CURSOR_X < 0 || MENU->W.CURSOR_Y < 0) {
    MENU->W.CURSOR_X = X;
    MENU->W.CURSOR_Y = Y;
  } else {
    MENU->W.CURSOR_X = (MENU->W.CURSOR_X + X) / 2;
    MENU->W.CURSOR_Y = (MENU->W.CURSOR_Y + Y) / 2;
  }
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(K_MINUS_1);
  Gfx2DStateBrightness(menu_takes_input(MENU) ? 0x80 : 0x40);
  Gfx2DStateEnd();
  DrawMovingHand(MENU->W.CURSOR_X, MENU->W.CURSOR_Y, menu_takes_input(MENU));
  WIDTH = MODEL->v38();
  HEIGHT = MODEL->v20();
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(K_1_5);
  Gfx2DStateEnd();
  DrawMenuGlow(MENU->W.CURSOR_X + (TEXT_WIDTH >> 1), MENU->W.CURSOR_Y + ((s16)HEIGHT >> 1), WIDTH, 0x18, 0x19, 0x4C, menu_takes_input(MENU));
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(K_MINUS_1_5);
  Gfx2DStateEnd();
  Gfx2DStateBegin();
  Gfx2DStateBrightness(0x80);
  Gfx2DStateEnd();
}
#pragma pop
PORT_C_BEGIN

/* tu file ConvoyMenuMoveCursor */
#pragma push
PORT_C_END
#pragma cplusplus on

static inline MenuItemProc *entry_of(MenuProc *MENU, s32 INDEX) {
  return (MenuItemProc *)ProcByNumber(MENU->W.ITEM_INDICES[INDEX]);
}

#pragma force_active on
// left and right move the cursor of the menu of the convoy. an open help window goes over to the new entry
extern "C" void ConvoyMenuMoveCursor(void *MODEL, MenuProc *MENU) {
  u32 PRESSED;
  f32 X;
  f32 Y;
  char *HELP;

  if (!event_has_input()) {
    PRESSED = PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held);
    MENU->W.PREVIOUS_CURSOR = MENU->W.CURSOR;
    if (MENU->W.CURSOR != 0 && (PRESSED & PAD_ANY_LEFT)) {
      MENU->W.CURSOR--;
    }
    if (MENU->W.CURSOR != MENU->W.ITEM_COUNT - 1 && (PRESSED & PAD_ANY_RIGHT)) {
      MENU->W.CURSOR++;
    }
    if (MENU->W.CURSOR != MENU->W.PREVIOUS_CURSOR && (u8)HelpIsOpen(&lbl_8033AD68)) {
      X = MENU->W.X + entry_of(MENU, MENU->W.CURSOR)->W.X;
      Y = MENU->W.Y + entry_of(MENU, MENU->W.CURSOR)->W.Y;
      HELP = entry_of(MENU, MENU->W.CURSOR)->W.MODEL->v2();
      if (HELP != 0) {
        HelpGoToText(&lbl_8033AD68, (u8 *)HELP, X, Y);
      }
    }
    if (MENU->W.CURSOR != MENU->W.PREVIOUS_CURSOR) {
      MenuItemProc *ITEM = entry_of(MENU, MENU->W.PREVIOUS_CURSOR);
      ITEM->W.MODEL->v15(MENU, ITEM);
      ITEM = entry_of(MENU, MENU->W.CURSOR);
      ITEM->W.MODEL->v14(MENU, ITEM);
      SFXPlay("SFX_SYS_CURSOR_WINDOW_MOVE2", 0x64);
    }
  }
}
#pragma pop
PORT_C_BEGIN

/* tu file OutfitTakeLabel */
#pragma push
#pragma force_active on
// the entry for take, in the menu of the convoy (lbl_8029F3E8): its name
char *OutfitTakeLabel(void) {
    return MessageGet((char *)"MMM_CHECK");
}
#pragma pop

/* tu file OutfitTakeHelp */
#pragma push
#pragma force_active on
// its help text
char *OutfitTakeHelp(void) {
  return "MH_BCHECK";
}
#pragma pop

/* tu file OutfitTakeState */
#pragma push
// the choice has to be between two values of an enum here, the names of menu_item_work.h give other code
typedef enum { ENTRY_NORMAL = MENU_ITEM_NORMAL, ENTRY_FIRST, ENTRY_GREY } EntryState;
static inline s32 convoy_has_items(void) { return ConvoyGetCount(CONVOY_ITEMS) != 0; }

#pragma force_active on
// grey while the convoy is empty
u8 OutfitTakeState(void) { return convoy_has_items() ? ENTRY_NORMAL : ENTRY_GREY; }
#pragma pop

/* tu file OutfitTakeChosen */
#pragma push
#pragma force_active on
// chosen, the menu waits behind the grid
s32 OutfitTakeChosen(void *ENTRY, void *MENU, MenuItemProc *ITEM) {
  f32 X;
  f32 Y;
  BasesPopupHelpProc *POPUP;

  if (ITEM->W.STATE == MENU_ITEM_GREY) {
    X = ((MenuProc *)MENU)->W.X + ITEM->W.X;
    Y = ((MenuProc *)MENU)->W.Y + ITEM->W.Y;
    POPUP = PROC_VIEW_OF(BasesPopupHelpProc, ProcStartBlocking(lbl_8029E6B8, (Proc802B0BB8 *)MENU));
    POPUP->W.X = X;
    POPUP->W.Y = Y;
    POPUP->W.MESSAGE = "MH_YUSO_CHECK_F00";
    return 0;
  }
  lbl_802F99A8.MODE = CONVOY_CHOICE_TAKE;
  ProcReleaseParent((Proc802B0BB8 *)MENU);
  ProcHold((Proc802B0BB8 *)MENU);
  return MENU_SOUND_SELECT;
}
#pragma pop

/* tu file ConvoyMenuItemStyle */
#pragma push
#pragma force_active on
// how the text of its entries is drawn
void ConvoyMenuItemStyle(void) {
    Gfx2DStateBegin();
    Gfx2DStateTexture(0, 0x13);
    Gfx2DStateBrightness(0x80);
    Gfx2DStateEnd();
}
#pragma pop

/* tu file ConvoyMenuDrawItem */
#pragma push
PORT_C_END
#pragma cplusplus on

#pragma force_active on
#ifdef __MWERKS__
// draws an entry of the menu of the convoy, in the middle of its place
extern "C" void ConvoyMenuDrawItem(Item8029C0EC *ENTRY, MenuProc *MENU, MenuItemProc *ITEM) {
  f32 X;
  f32 Y;

  ENTRY->v17(MENU);
  X = ITEM->W.X;
  Y = ITEM->W.Y;
  X -= TextWidth(ENTRY->v1(), -1, K_1) / 2;
  Y += (0x1C - TextHeight(ENTRY->v1(), -1, K_1)) / 2;
  Gfx2DBeginDraw(6);
  if (ITEM->W.STATE == MENU_ITEM_GREY) {
    (*(void (*)(GXColor))&(*(void (*)(GXColor))&Gfx2DSetGXColor))(*(*(GXColor *(*)(s32))&(*(GXColor *(*)(s32))&TextColorGet))(TEXT_GREY));
  } else {
    (*(void (*)(GXColor))&(*(void (*)(GXColor))&Gfx2DSetGXColor))(*(*(GXColor *(*)(s32))&(*(GXColor *(*)(s32))&TextColorGet))(TEXT_BLACK));
  }
  Gfx2DSetTextPosition(X, Y);
  Gfx2DSetText(ENTRY->v1());
  Gfx2DEndDraw();
}
#else
void ConvoyMenuDrawItem(Item8029F488 *ENTRY, MenuProc *MENU, MenuItemProc *ITEM) {
  ENTRY->v17(MENU);
  const f32 X = ITEM->W.X - TextWidth(ENTRY->v1(), -1, K_1) / 2;
  const f32 Y = ITEM->W.Y + (0x1c - TextHeight(ENTRY->v1(), -1, K_1)) / 2;
  Gfx2DBeginDraw(6);
  Gfx2DSetGXColor(*TextColorGet(ITEM->W.STATE == MENU_ITEM_GREY ? TEXT_GREY : TEXT_BLACK));
  Gfx2DSetTextPosition(X, Y);
  Gfx2DSetText(ENTRY->v1());
  Gfx2DEndDraw();
}
#endif
#pragma pop
PORT_C_BEGIN

/* tu file OutfitStoreLabel */
#pragma push
#pragma force_active on
// the entry for store, in the menu of the convoy (lbl_8029F438): its name
char *OutfitStoreLabel(void) {
    return MessageGet((char *)"MMM_STORE");
}
#pragma pop

/* tu file OutfitStoreHelp */
#pragma push
#pragma force_active on
// its help text
char *OutfitStoreHelp(void) {
  return "MH_BSTORE";
}
#pragma pop

/* tu file OutfitStoreState */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on

#pragma force_active on
// grey without anything to store and without room for it
extern "C" s32 OutfitStoreState(Item8029F438 *ENTRY) {
  if (nothing_to_store()) {
    ENTRY->REASON = CONVOY_STORE_NOTHING;
    return MENU_ITEM_GREY;
  }
  if (ConvoyFindFree(CONVOY_ITEMS) < 0) {
    ENTRY->REASON = CONVOY_STORE_FULL;
    return MENU_ITEM_GREY;
  }
  return MENU_ITEM_NORMAL;
}
#pragma pop

/* tu file OutfitStoreChosen */
#pragma push
#pragma cplusplus on
#pragma force_active on
// chosen, the menu waits behind the bag
extern "C" s32 OutfitStoreChosen(Item8029F438 *ENTRY, MenuProc *MENU, MenuItemProc *ITEM) {
    f32 X;
    f32 Y;
    BasesPopupHelpProc *POPUP;

    if (ITEM->W.STATE == MENU_ITEM_GREY) {
        X = MENU->W.X + ITEM->W.X;
        Y = MENU->W.Y + ITEM->W.Y;
        switch (ENTRY->REASON) {
        case CONVOY_STORE_NOTHING:
            POPUP = PROC_VIEW_OF(BasesPopupHelpProc, ProcStartBlocking(lbl_8029E6B8, PROC_OF(MENU)));
            POPUP->W.X = X;
            POPUP->W.Y = Y;
            POPUP->W.MESSAGE = "MH_YUSO_STORE_F00";
            break;
        case CONVOY_STORE_FULL:
            POPUP = PROC_VIEW_OF(BasesPopupHelpProc, ProcStartBlocking(lbl_8029E6B8, PROC_OF(MENU)));
            POPUP->W.X = X;
            POPUP->W.Y = Y;
            POPUP->W.MESSAGE = "MH_YUSO_STORE_F01";
            break;
        }
        return 0;
    }
    lbl_802F99A8.MODE = CONVOY_CHOICE_STORE;
    ProcReleaseParent(PROC_OF(MENU));
    ProcHold(PROC_OF(MENU));
    return MENU_SOUND_SELECT;
}
#pragma pop

/* tu file ItemListConstruct */
#pragma push
PORT_C_END
#pragma cplusplus on

#ifdef __MWERKS__
extern "C" void *__ct__12Ctor8017B60CFlllll();
extern "C" void *__ct__12Ctor8017B370Flll();
extern "C" void WindowAddChild(void *WINDOW, void *CHILD);

// Place with whole words, which is how this constructor makes it
struct WordPlace {
  s16 x;
  s16 y;
  WordPlace(s32 X, s32 Y) : x(X), y(Y) {}
};

static inline void move_to(Win8029C298 *WINDOW, const WordPlace &TO) {
  WINDOW->RIGHT = TO.x + (s16)(WINDOW->RIGHT - WINDOW->LEFT);
  WINDOW->LEFT = TO.x;
  WINDOW->BOTTOM = TO.y + (s16)(WINDOW->BOTTOM - WINDOW->TOP);
  WINDOW->TOP = TO.y;
}

// reading the child pointer once as an inline argument gives it its register before the moved x
static inline void put_above(Win8029C298 *WINDOW, s32 X, s32 MARGIN) {
  move_to(WINDOW, WordPlace(X, -(MARGIN + (s16)(WINDOW->BOTTOM - WINDOW->TOP))));
}

#pragma push
#pragma force_active on
// the constructor of an item grid with the row of tabs over it
extern "C" ItemGridTabWindowNative *ItemListConstruct(ItemGridTabWindowNative *GRID, s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 LAYER) {
  void *TABS;

  (*(void *(*)(void *, s32, s32, s32, s32, s32))&(*(void *(*)(void *, s32, s32, s32, s32, s32))&__ct__12Ctor8017B60CFlllll))(GRID, X, Y, WIDTH, HEIGHT, LAYER);
  GRID->BASE.BASE.BASE.VT = lbl_8029C49C;
  TABS = (*(void *(*)(u32))&(*(void *(*)(u32))&__nw__FUl))(sizeof(ItemGridTabNative));
  if (TABS != NULL) {
    TABS = (*(void *(*)(void *, s32, s32, s32))&(*(void *(*)(void *, s32, s32, s32))&__ct__12Ctor8017B370Flll))(TABS, (WIDTH - 0x108) >> 1, 0, GRID->BASE.BASE.BASE.DEPTH - 5);
  }
  GRID->TABS = (ItemGridTabNative *)TABS;
  put_above(&GRID->TABS->BASE, ((WIDTH - 0x108) >> 1) + -GRID->BASE.BASE.BASE.CLIENT_LEFT, GRID->BASE.BASE.BASE.CLIENT_TOP);
  WindowAddChild(GRID, GRID->TABS);
  GRID->BASE.ITEMS_X = 0x14;
  GRID->BASE.ITEMS_Y = 0;
  GRID->BASE.VISIBLE_ROWS = (HEIGHT - (GRID->BASE.ITEMS_Y + 0xC)) / 32;
  return GRID;
}
#pragma pop
#endif
#pragma pop
PORT_C_BEGIN

/* tu file __ct__12Ctor8017B370Flll */
#pragma push
PORT_C_END
#pragma cplusplus on

#ifdef __MWERKS__
#include "game/gfx/icon_sheet_tables.h"
#endif
#include "game/bases/item_list_vtbl.h"

#ifdef __MWERKS__
struct V8029C56C {
  s32 F0;
  u8 PAD4[0x40];
  virtual ~V8029C56C();
  virtual void V1();
  virtual void V2();
  virtual void V3();
  virtual void V4();
  virtual void V5();
  virtual void V6();
  virtual void V7();
  virtual void V8();
  virtual void V9();
  virtual void V10();
  virtual void V11();
  virtual void V12();
  virtual void V13();
  virtual void V14();
  virtual s32 V15();
};

#include "game/gfx/icon_sheet_class.h"

// the pictures of the tabs
struct ItemGridTabIcons : IconSheet8005A498Native {
  ItemGridTabIcons() {
    DISPATCH = lbl_8028FB38;
    DISPATCH = lbl_8028FBEC;
    DISPATCH = lbl_8029C56C;
    STATE.RESOURCE = 0;
    ((V8029C56C *)this)->V1();
  }
};

// the row of tabs over an item grid, with an arrow at each end
struct Ctor8017B370 : V8029C298 {
  virtual ~Ctor8017B370();
  s32 TAB;
  ItemGridTabIcons ICONS;
  V8029F5E0 FIRST, LAST;
  Ctor8017B370(s32 X, s32 Y, s32 LAYER);
};

PORT_LAYOUT(ItemGridIconsMember, PORT_OFFSET(Ctor8017B370, ICONS) == 0x40)
PORT_LAYOUT(ItemGridTabBarSize, sizeof(Ctor8017B370) == 0xD8)

Ctor8017B370::Ctor8017B370(s32 X, s32 Y, s32 LAYER) : V8029C298(X, Y, 0x108, 0, LAYER, K_1), TAB(0),
    FIRST(0, K_1, K_0), LAST(1, K_1, K_0) {
  s16 WIDTH;
  s16 HEIGHT;
  BOTTOM = TOP + (s16)((V8029C56C *)&ICONS)->V15();
  HEIGHT = (s16)(BOTTOM - TOP) >> 1;
  FIRST.POSITION.x = -(FIRST.V6() >> 1);
  FIRST.POSITION.y = HEIGHT;
  FIRST.POSITION.z = 0;
  WIDTH = RIGHT - LEFT;
  LAST.POSITION.x = WIDTH + (FIRST.V6() >> 1);
  LAST.POSITION.y = HEIGHT;
  LAST.POSITION.z = 0;
}
#else
#include "game/bases/item_grid_classes.h"

Ctor8017B370::Ctor8017B370(s32 X, s32 Y, s32 LAYER)
  : V8029C298(X, Y, 0x108, 0, LAYER, K_1), TAB(0),
    FIRST(0, K_1, K_0), LAST(1, K_1, K_0) {
  BOTTOM = TOP + ICONS.tile_height();
  const s16 HEIGHT = (s16)(BOTTOM - TOP) >> 1;
  const s16 ARROW = FIRST.arrow_width(false) >> 1;
  FIRST.set_position(-ARROW, HEIGHT, 0);
  LAST.set_position((s16)(RIGHT - LEFT) + ARROW, HEIGHT, 0);
}

Ctor8017B370::~Ctor8017B370() = default;

void *Ctor8017B370::operator new(PORT_SIZE_T SIZE) throw() {
  return __nw__FUl(SIZE);
}

void Ctor8017B370::operator delete(void *OBJECT) throw() {
  __dl__FPv(OBJECT);
}
#endif
#pragma pop
PORT_C_BEGIN

/* tu file __ct__12Ctor8017B60CFlllll */
#pragma push
PORT_C_END
#pragma cplusplus on

extern "C" void *ItemListTabConstruct(void *OBJECT);
extern "C" void *ItemListTabDestroy(void *TAB, s32 DELETES);
extern "C" void ItemListClear(void *OBJECT);
extern "C" void __construct_array(void *OBJECT, void *CONSTRUCTOR, void *DESTRUCTOR, u32 SIZE, u32 COUNT);

#ifdef __MWERKS__
Ctor8017B60C::Ctor8017B60C(s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 LAYER) : V8029C270(X, Y, WIDTH, HEIGHT, LAYER, K_1) {
  SCROLLBAR = 0;
  SHOW_CURSOR = 1;
  SHOW_MARKED = 0;
  CURSOR_X = -1;
  CURSOR_Y = -1;
  VISIBLE_ROWS = 0;
  SCROLL_LEFT = K_0;
  ITEMS_X = 0;
  ITEMS_Y = 0;
  SLIDE_X = 0;
  SLIDE_Y = 0;
  __construct_array(LISTS, ItemListTabConstruct, ItemListTabDestroy, 0xC, 0xB);
  PORTRAIT = 0;
  ALLOWS = 0;
  ItemListClear(this);
  V8();
}
#else

ItemGridEntries::ItemGridEntries() {
  COUNT = 0;
  END.PREV = &END;
  END.NEXT = &END;
}

ItemGridEntries::~ItemGridEntries() {
  Link *NODE = END.NEXT;
  while (NODE != &END) {
    Link *NEXT = NODE->NEXT;
    __dl__FPv(NODE);
    NODE = NEXT;
  }
}

Ctor8017B60C::Ctor8017B60C(s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 LAYER)
  : V8029C270(X, Y, WIDTH, HEIGHT, LAYER, K_1), SCROLLBAR(NULL), SHOW_CURSOR(1), SHOW_MARKED(0),
    SELECTIONS(), SCROLL_ROWS(), CURSOR_X(-1), CURSOR_Y(-1), VISIBLE_ROWS(0), SCROLL_LEFT(K_0),
    ITEMS_X(0), ITEMS_Y(0), SLIDE_X(0), SLIDE_Y(0), PORTRAIT(0), ALLOWS(NULL), CALLBACK_CONTEXT(0) {
  V8();
}

Ctor8017B60C::~Ctor8017B60C() {
  remove_window_scrollbar(*this, SCROLLBAR);
}

void *Ctor8017B60C::operator new(PORT_SIZE_T SIZE) throw() {
  return __nw__FUl(SIZE);
}

void Ctor8017B60C::operator delete(void *OBJECT) throw() {
  __dl__FPv(OBJECT);
}

void Ctor8017B60C::select_tab(s32) {}
s32 Ctor8017B60C::selected_tab() const { return 0; }
s32 Ctor8017B60C::item_tab(ItemSlot &) { return 0; }

void Ctor8017B60C::refresh_scrollbar() {
  if (SCROLLBAR != NULL) {
    const s32 TAB = selected_tab();
    SCROLLBAR->set_range(LISTS[TAB].COUNT * 32, VISIBLE_ROWS * 32, SCROLL_ROWS[TAB] * 32 - (s16)SCROLL_LEFT);
  }
}

extern "C" void WindowRemoveChild(V8029C270 *, V8029C298 *);

ItemGridTabWindow::ItemGridTabWindow(s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 LAYER)
  : Ctor8017B60C(X, Y, WIDTH, HEIGHT, LAYER),
    TABS(new Ctor8017B370((WIDTH - 0x108) >> 1, 0, DEPTH - 5)) {
  if (TABS != NULL) {
    TABS->LEFT -= CLIENT_LEFT;
    TABS->RIGHT -= CLIENT_LEFT;
    TABS->TOP = -(CLIENT_TOP + (s16)(TABS->BOTTOM - TABS->TOP));
    TABS->BOTTOM = -CLIENT_TOP;
    TABS->PARENT = this;
    TABS->ROOT_X = LEFT + ROOT_X - TABS->LEFT;
    TABS->ROOT_Y = TOP + ROOT_Y - TABS->TOP;
    port_bases_append(&ELEMENTS, TABS);
    TABS->REFERENCES++;
  }
  ITEMS_X = 0x14;
  VISIBLE_ROWS = (HEIGHT - 0xC) / 32;
}

ItemGridTabWindow::~ItemGridTabWindow() {
  WindowRemoveChild(this, TABS);
}

void ItemGridTabWindow::select_tab(s32 TAB) {
  if (TABS != NULL && TAB >= 0 && TAB < 11) {
    TABS->TAB = TAB;
    lbl_80375D90 = TAB;
    refresh_scrollbar();
  }
}

s32 ItemGridTabWindow::selected_tab() const {
  return TABS != NULL ? TABS->TAB : 0;
}

SecondhandItemGridWindow::SecondhandItemGridWindow(s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 LAYER)
  : ItemGridTabWindow(X, Y, WIDTH, HEIGHT, LAYER) {
  ITEMS_X = 0xC;
}

void Ctor8017B60C::V8() {
  CLIENT_LEFT = 3;
  CLIENT_TOP = 6;
  CLIENT_RIGHT = (s16)(RIGHT - LEFT) - 3;
  CLIENT_BOTTOM = (s16)(BOTTOM - TOP) - 6;
  SCROLLBAR = replace_window_scrollbar(*this, SCROLLBAR, (s16)(CLIENT_RIGHT - CLIENT_LEFT) - 0xC, CLIENT_BOTTOM - CLIENT_TOP, 1);
}
#endif
#pragma pop
PORT_C_BEGIN

/* tu file ItemListTabConstruct */
#pragma push
#pragma force_active on
// the constructor of a tab's list
void *ItemListTabConstruct(void *LIST) {
    ListInit(LIST);
    return LIST;
}
#pragma pop

/* tu file ConvoyCountDestroy */
#pragma push
#pragma force_active on
// the destructor of the line that says how full the convoy is
void *ConvoyCountDestroy(void *WINDOW, s16 DELETES) {
#ifdef __MWERKS__
  if (WINDOW) {
    ((Win8029C298 *)WINDOW)->VT = (*(u8 (*)[])&(*(u8 (*)[])&__vt__9V8029F2E8));
    if (WINDOW) {
      ((Win8029C298 *)WINDOW)->VT = (*(u8 (*)[])&(*(u8 (*)[])&__vt__9V8029F314));
      if (WINDOW) {
        ((Win8029C298 *)WINDOW)->VT = VTABLE_ADDRESS_8028E1BC(__vt__9V8029C298);
        if (WINDOW) {
          ((Win8029C298 *)WINDOW)->VT = __vt__9V80299D84;
        }
      }
    }
    if (DELETES > 0) {
      __dl__FPv(WINDOW);
    }
  }
#else
  if (WINDOW != NULL) {
    V8029F2E8 *LINE = static_cast<V8029F2E8 *>(WINDOW);
    if (DELETES > 0) delete LINE;
    else LINE->~V8029F2E8();
  }
#endif
  return WINDOW;
}
#pragma pop

/* tu file __ct__12Ctor8017B830Flll */
#pragma push
PORT_C_END
#pragma cplusplus on

Ctor8017B830::Ctor8017B830(s32 POSITION_X, s32 POSITION_Y, s32 LAYER) : V8029DCD8(POSITION_X, POSITION_Y, LAYER) {
  TITLE = 0;
  MARGIN_X = 0x14;
  MARGIN_Y = 0xA;
  ROW_HEIGHT = 0x1C;
#ifndef __MWERKS__
  ALLOWS_ARGUMENT = NULL;
#endif
  V8();
}
#pragma pop
PORT_C_BEGIN

/* tu file __ct__12Ctor8017B9D0Flllll */
#pragma push
PORT_C_END
#pragma cplusplus on
#include "game/pt_ctor.h"
#ifdef __MWERKS__
extern "C" void __ct__12Ctor8016A5D8FRC3PosRC3Poslll();
#pragma push
#pragma force_active on
extern "C" {
// the roster with the thinner frame, one row shown until its owner asks for more
Ctor8017B9D0 *__ct__12Ctor8017B9D0Flllll(Ctor8017B9D0 *UNITS, s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 LAYER) {
  (*(void (*)(Ctor8017B9D0 *, const PtCtor &, const PtCtor &, s32))&(*(void (*)(Ctor8017B9D0 *, const PtCtor &, const PtCtor &, s32))&__ct__12Ctor8016A5D8FRC3PosRC3Poslll))(UNITS, PtCtor(X, Y), PtCtor(WIDTH, HEIGHT), LAYER);
  *(void **)UNITS = lbl_8029BB24;
  UNITS->SHOWN_ROWS = 1;
  UNITS->V8();
  return UNITS;
}
#pragma force_active off
}
#pragma pop
#else

Ctor8017B9D0::Ctor8017B9D0(s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 LAYER)
  : Ctor8016A5D8(CtorSize{(s16)X, (s16)Y}, CtorSize{(s16)WIDTH, (s16)HEIGHT}, LAYER), SHOWN_ROWS(1) {
  V8();
}

void Ctor8017B9D0::V8() {
  CLIENT_LEFT = 0x20;
  CLIENT_TOP = 8;
  CLIENT_RIGHT = (s16)(RIGHT - LEFT) - CLIENT_LEFT;
  CLIENT_BOTTOM = (s16)(BOTTOM - TOP) - CLIENT_TOP;
  MARGIN_X = 8;
  MARGIN_Y = 0xC;
  const s16 WIDTH = CLIENT_RIGHT - CLIENT_LEFT;
  const s16 HEIGHT = CLIENT_BOTTOM - CLIENT_TOP;
  SCROLLBAR = replace_window_scrollbar(*this, SCROLLBAR, WIDTH + 0x10, HEIGHT, 0);
  UP_ARROW.set_position(WIDTH >> 1, 0, 0);
  DOWN_ARROW.set_position(WIDTH >> 1, HEIGHT, 0);
}
#endif
#pragma pop
PORT_C_BEGIN

/* tu file __ct__12Ctor8016A5D8FRC3PosRC3Poslll */
#pragma push
// PX and PY are parameters that callers never pass. they number below the inline locals, so the loaded position values colour after the
// base constructor copy. callers pass three arguments through their own extern "C" prototype
PORT_C_END
#pragma cplusplus on

#ifdef __MWERKS__

Ctor8016A5D8::Ctor8016A5D8(const Pos &POSITION, const Pos &SIZE, s32 LAYER, s32 PX, s32 PY) : V8029C270(PX = POSITION.x, PY = POSITION.y, SIZE, LAYER, K_1),
    SCROLLBAR(0), SHOW_CURSOR(1), SHOW_MARKED(0), SELECTED(0), CURSOR_X(-1), CURSOR_Y(-1), TOP_ROW(0), COLUMNS(1), ROW_HEIGHT(0x20), SLIDE(K_0), DRAWN_SLIDE(0), MARGIN_X(0x10), MARGIN_Y(0), ALLOWS(0),
    UP_ARROW(2, K_1, K_0), DOWN_ARROW(3, K_1, K_0) {
  V8();
}
#else
Ctor8016A5D8::Ctor8016A5D8(const CtorSize &POSITION, const CtorSize &SIZE, s32 LAYER) : V8029C270(POSITION.x, POSITION.y, SIZE, LAYER, K_1),
    SCROLLBAR(0), SHOW_CURSOR(1), SHOW_MARKED(0), SELECTED(0), CURSOR_X(-1), CURSOR_Y(-1), TOP_ROW(0), COLUMNS(1), ROW_HEIGHT(0x20), SLIDE(K_0), DRAWN_SLIDE(0), MARGIN_X(0x10), MARGIN_Y(0), ALLOWS(0),
    UP_ARROW(2, K_1, K_0), DOWN_ARROW(3, K_1, K_0) {
  MARKED = 0;
  ALLOWS_ARGUMENT = 0;
  V8();
}
#endif
#pragma pop
PORT_C_BEGIN

PORT_SECTION(".sdata2") const f32 lbl_80378F18 = 10.0f;
PORT_SECTION(".sdata2") const f32 lbl_80378F1C = 1.0f;
PORT_SECTION(".sdata2") const f32 lbl_80378F20 = 0.0f;
PORT_SECTION(".sdata2") const f32 lbl_80378F24 = 1.5f;
PORT_SECTION(".sdata2") const f32 lbl_80378F28 = 0.5f;
PORT_SECTION(".sdata2") const f32 lbl_80378F2C = 200.0f;
PORT_SECTION(".sdata2") const f32 lbl_80378F30 = -1.0f;
PORT_SECTION(".sdata2") const f32 lbl_80378F34 = -1.5f;
PORT_SECTION(".sdata2") const f32 lbl_80378F38 = 190.0f;
PORT_SECTION(".sdata2") const f32 lbl_80378F3C = 2.0f;

/* tu file ShopMenuDestroy */
#pragma push
#pragma force_active on
#ifdef __MWERKS__
// the destructor of the menu of the shops
void *ShopMenuDestroy(void *MENU, s16 DELETES) {
  if (MENU != NULL) {
    ((MenuFontNative *)MENU)->DISPATCH = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029EE08));
    if (MENU != NULL) {
      ((MenuFontNative *)MENU)->DISPATCH = VTABLE_ADDRESS_8028EBE0(__vt__9V8029C13C);
    }
    if (DELETES > 0) {
      __dl__FPv(MENU);
    }
  }
  return MENU;
}
#else
Menu8029EE08 *ShopMenuDestroy(Menu8029EE08 *MODEL, s16 FLAGS) {
  if (MODEL != NULL) {
    if (FLAGS > 0) delete MODEL;
    else MODEL->~Menu8029EE08();
  }
  return MODEL;
}
#endif
#pragma pop

/* tu file ItemOwnerDestroy */
#pragma push
#pragma force_active on
// the destructor of the line that says who has an item
void *ItemOwnerDestroy(void *WINDOW, s16 DELETES) {
#ifdef __MWERKS__
  if (WINDOW) {
    ((Win8029C298 *)WINDOW)->VT = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029F2BC));
    if (WINDOW) {
      ((Win8029C298 *)WINDOW)->VT = (*(u8 (*)[])&(*(u8 (*)[])&__vt__9V8029F314));
      if (WINDOW) {
        ((Win8029C298 *)WINDOW)->VT = VTABLE_ADDRESS_8028E1BC(__vt__9V8029C298);
        if (WINDOW) {
          ((Win8029C298 *)WINDOW)->VT = __vt__9V80299D84;
        }
      }
    }
    if (DELETES > 0) {
      __dl__FPv(WINDOW);
    }
  }
#else
  if (WINDOW != NULL) {
    TradeDetailWindow *LINE = static_cast<TradeDetailWindow *>(WINDOW);
    if (DELETES > 0) delete LINE;
    else LINE->~TradeDetailWindow();
  }
#endif
  return WINDOW;
}
#pragma pop
#pragma push
#pragma force_active on
#ifndef __MWERKS__
Item8029F438 lbl_803763EC;
Item8029F3E8 lbl_803763F8;
Item8029EF9C lbl_80376400;
Item8029EF4C lbl_80376408;
Item8029EEFC lbl_80376410;
Item8029EEAC lbl_80376418;
Item8029F21C lbl_80376420;
Item8029F1CC lbl_80376428;
Item8029F17C lbl_80376430;
Item8029F12C lbl_80376438;
Item8029F0DC lbl_80376444;
Item8029F08C lbl_8037644C;
Item8029F21C lbl_80376454;
Item8029F1CC lbl_8037645C;
Item8029F17C lbl_80376464;
Item8029F12C lbl_8037646C;
Item8029F0DC lbl_80376478;
Item8029F08C lbl_80376480;
Item8029F03C lbl_80376488;
Item8029EFEC lbl_80376490;
Item8029EDB8 lbl_80376498;
#endif
PORT_SECTION(".data") ProcWord lbl_8029E6B8[8] = {0x00002003, (ProcWord)"E_BasesPopupHelp", 0x0001100A, 0x0000200F, (ProcWord)&PopupHelpShow, 0x0000201A, (ProcWord)&PopupHelpWait, 0x00000000};
#pragma pop

#pragma push
#pragma force_active on
#ifdef __MWERKS__
PORT_SECTION(".data") void * lbl_8029E6D8[3] = {(void *)&lbl_803763EC, (void *)&lbl_803763F8, (void *)0x00000000};
#else
Item8028E4B4 *lbl_8029E6D8[3] = {&lbl_803763EC, &lbl_803763F8, NULL};
#endif
#pragma pop

#pragma push
#pragma force_active on
#ifdef __MWERKS__
PORT_SECTION(".data") void * lbl_8029E6E4[5] = {(void *)&lbl_80376400, (void *)&lbl_80376408, (void *)&lbl_80376410, (void *)&lbl_80376418, (void *)0x00000000};
#else
Item8028E4B4 *lbl_8029E6E4[5] = {&lbl_80376400, &lbl_80376408, &lbl_80376410, &lbl_80376418, NULL};
#endif
#pragma pop

#pragma push
#pragma force_active on
#ifdef __MWERKS__
PORT_SECTION(".data") void * lbl_8029E6F8[7] = {(void *)&lbl_80376420, (void *)&lbl_80376428, (void *)&lbl_80376430, (void *)&lbl_80376438, (void *)&lbl_80376444, (void *)&lbl_8037644C, (void *)0x00000000};
#else
Item8028E4B4 *lbl_8029E6F8[7] = {&lbl_80376420, &lbl_80376428, &lbl_80376430, &lbl_80376438, &lbl_80376444, &lbl_8037644C, NULL};
#endif
#pragma pop

#pragma push
#pragma force_active on
#ifdef __MWERKS__
PORT_SECTION(".data") void * lbl_8029E714[10] = {(void *)&lbl_80376454, (void *)&lbl_8037645C, (void *)&lbl_80376464, (void *)&lbl_8037646C, (void *)&lbl_80376478, (void *)&lbl_80376480, (void *)&lbl_80376488, (void *)&lbl_80376490, (void *)&lbl_80376498, (void *)0x00000000};
#else
Item8028E4B4 *lbl_8029E714[10] = {&lbl_80376454, &lbl_8037645C, &lbl_80376464, &lbl_8037646C, &lbl_80376478, &lbl_80376480, &lbl_80376488, &lbl_80376490, &lbl_80376498, NULL};
#endif
#pragma pop

void WindowsDraw(BasesListProc *PROC);
#ifndef __MWERKS__
#define BASES_SCRIPT_WORD_80221200 0x80221200
#else
extern char __CARDUnlock[];
// rule: bytes the script word is a packed command that dtk relocated against a function, mwcc needs the symbol form
#define BASES_SCRIPT_WORD_80221200 ((void *)((char *)&__CARDUnlock + 0x3C8))
#endif
#pragma push
#pragma force_active on
PORT_SECTION(".data") ProcWord lbl_8029E73C[313] = {0x00002003, (ProcWord)"BasesOutfitProc", 0x00002004, (ProcWord)&OutfitClose, 0x0000100A, 0x00002005, (ProcWord)&WindowsDraw, 0x00022010, (ProcWord)&SallyIsOpen, 0x00022010, (ProcWord)&AuxiliaryIsOpen, 0x00011001, 0x00022102, 0x000000C8, 0x0000100C, 0x00021001, 0x00072102, 0x000000C8, 0x0000100C, 0x00001001, 0x0000200F, (ProcWord)&OutfitMakeHelpLine, 0x00031001, 0x0000200F, (ProcWord)&OutfitMakeWindows, 0x00041001, 0x0000200F, (ProcWord)&OutfitShow, 0x00001104, 0x00051001, 0x0000201A, (ProcWord)&OutfitInput, 0x00061001, 0x0000200F, (ProcWord)&OutfitOpenMenu, 0x00071001, 0x00041201,
#ifdef __MWERKS__
  // rule: bytes the script word is a packed command that dtk relocated against a function, mwcc needs the symbol form
  (ProcWord)((char *)&NoticeFrameDraw + 0x72C)
#else
  0x80091200
#endif
, 0x810D1200, 0x821E1200, 0x83281200, 0x86191200, 0x872A1200, 0x54911001, 0x00091001, 0x0000200F, (ProcWord)&OutfitTradeOpen, 0x000A1001, 0x0000200F, (ProcWord)&OutfitTradeShow, 0x000B1001, 0x0000201A, (ProcWord)&OutfitTradeInput, 0x00032102, 0x000000C8, 0x00001104, 0x0000200F, (ProcWord)&OutfitTrade, 0x0000201A, (ProcWord)&OutfitTradeClosed, 0x00022103, 0x000000C8, 0x00001104, 0x0000200F, (ProcWord)&OutfitTraded, 0x000C1001, 0x0000200F, (ProcWord)&OutfitTradeLeave, 0x0006100C, 0x000D1001, 0x0000200F, (ProcWord)&OutfitItemListOpen, 0x000E1001, 0x0000200F, (ProcWord)&OutfitItemListShow, 0x000F1001, 0x0000200F, (ProcWord)&OutfitItemListNop, 0x0000201A, (ProcWord)&OutfitItemListInput, 0x00101001, 0x0000200F, (ProcWord)&OutfitItemListToBag, 0x0000201A, (ProcWord)&OutfitItemListSlotInput, 0x00111001, 0x00032102, 0x000000C8, 0x00001104, 0x0000200F, (ProcWord)&OutfitItemListTrade, 0x0000201A, (ProcWord)&OutfitItemListTradeClosed, 0x00022103, 0x000000C8, 0x00001104, 0x0000200F, (ProcWord)&OutfitItemListTraded, 0x00121001, 0x0000200F, (ProcWord)&OutfitItemListLeave, 0x0006100C, 0x001E1001, 0x0000200F, (ProcWord)&OutfitConvoyOpen, 0x001F1001, 0x0000200F, (ProcWord)&OutfitConvoyOpenMenu, 0x0021100C, 0x00201001, 0x0000200F, (ProcWord)&OutfitConvoyReopenMenu, 0x0021100C, 0x00211001, 0x00291201, (ProcWord)BASES_SCRIPT_WORD_80221200, 0x81251200, 0x54911001, 0x00221001, 0x0000200F, (ProcWord)&OutfitTakeShowCursor, 0x00231001, 0x0000200F, (ProcWord)&OutfitTakeRaiseGrid, 0x0000201A, (ProcWord)&OutfitTakeInput, 0x0000200F, (ProcWord)&OutfitTake, 0x0023100C, 0x00241001, 0x0000200F, (ProcWord)&OutfitTakeLeave, 0x0020100C, 0x00251001, 0x0000200F, (ProcWord)&OutfitStoreShowCursor, 0x00261001, 0x0000200F, (ProcWord)&OutfitStoreRaiseBag, 0x0000201A, (ProcWord)&OutfitStoreInput, 0x0000200F, (ProcWord)&OutfitStore, 0x0026100C, 0x00271001, 0x0000200F, (ProcWord)&OutfitStoreLeave, 0x0020100C, 0x00291001, 0x0000200F, (ProcWord)&OutfitConvoyLeave, 0x0006100C, 0x00281001, 0x0000200F, (ProcWord)&OutfitStoreAllHideMenu, 0x0000200F, (ProcWord)&OutfitStoreAll, 0x0000200F, (ProcWord)&OutfitStoreAllDone, 0x0007100C, 0x00131001, 0x0000200F, (ProcWord)&OutfitEquipHideMenu, 0x0000200F, (ProcWord)&OutfitEquipOpen, 0x00141001, 0x0000201A, (ProcWord)&OutfitEquipInput, 0x00151001, 0x0000200F, (ProcWord)&OutfitEquipLeave, 0x0007100C, 0x00161001, 0x0000200F, (ProcWord)&OutfitUnequipHideMenu, 0x0000200F, (ProcWord)&OutfitUnequipOpen, 0x00171001, 0x0000201A, (ProcWord)&OutfitUnequipInput, 0x00181001, 0x0000200F, (ProcWord)&OutfitUnequipLeave, 0x0007100C, 0x00191001, 0x0000200F, (ProcWord)&OutfitUseMakeWindows, 0x0000200F, (ProcWord)&OutfitUseOpen, 0x001A1001, 0x0000201A, (ProcWord)&OutfitUseInput, 0x0000200F, (ProcWord)&OutfitUseAsk, 0x0000200F, (ProcWord)&OutfitUseAnswer, 0x001B1001, 0x0000200F, (ProcWord)&OutfitUseDone, 0x001C1001, 0x0000200F, (ProcWord)&OutfitUseLeave, 0x0006100C, 0x001D1001, 0x00002005, (ProcWord)&WindowsDraw, 0x00022103, 0x000000C8, 0x0000200F, (ProcWord)&OutfitMakeHelpLine, 0x0000200F, (ProcWord)&OutfitUseReopen, 0x001B100C, 0x002A1001, 0x0000200F, (ProcWord)&OutfitDiscardNop, 0x0000200F, (ProcWord)&OutfitDiscardOpen, 0x002B1001, 0x0000201A, (ProcWord)&OutfitDiscardInput, 0x0000200F, (ProcWord)&OutfitDiscardAnswer, 0x0000200F, (ProcWord)&OutfitDiscardNext, 0x002C1001, 0x0000200F, (ProcWord)&OutfitDiscardLeave, 0x0006100C, 0x002D1001, 0x0000200F, (ProcWord)&OutfitArmoryHideMenu, 0x00032102, 0x000000C8, 0x00001104, 0x0000200F, (ProcWord)&OutfitOpenArmory, 0x00022103, 0x000000C8, 0x0000201A, (ProcWord)&OutfitArmoryClosed, 0x0007100C, 0x002E1001, 0x0000200F, (ProcWord)&OutfitItemShopHideMenu, 0x00032102, 0x000000C8, 0x00001104, 0x0000200F, (ProcWord)&OutfitOpenItemShop, 0x00022103, 0x000000C8, 0x0000201A, (ProcWord)&OutfitItemShopClosed, 0x0007100C, 0x00301001, 0x0000200F, (ProcWord)&OutfitForgeHideMenu, 0x00032102, 0x000000C8, 0x00001104, 0x0000200F, (ProcWord)&OutfitOpenForge, 0x00022103, 0x000000C8, 0x0000201A, (ProcWord)&OutfitForgeClosed, 0x0007100C, 0x002F1001, 0x0000200F, (ProcWord)&OutfitSecondhandHideMenu, 0x00032102, 0x000000C8, 0x00001104, 0x0000200F, (ProcWord)&OutfitOpenSecondhand, 0x00022103, 0x000000C8, 0x0000201A, (ProcWord)&OutfitSecondhandClosed, 0x0007100C, 0x00311001, 0x0000200F, (ProcWord)&OutfitStatusClosed, 0x00001104, 0x0000200F, (ProcWord)&OutfitResume, 0x0031100C, 0x00321001, 0x0000200F, (ProcWord)&OutfitUnitListClosed, 0x0032100C, 0x00351001, 0x00332010, (ProcWord)&SallyIsOpen, 0x00332010, (ProcWord)&AuxiliaryIsOpen, 0x00032102, 0x000000C8, 0x00001104, 0x00331001, 0x0000200F, (ProcWord)&OutfitEndNop, 0x00342011, (ProcWord)&SallyIsOpen, 0x00342011, (ProcWord)&AuxiliaryIsOpen, 0x00072103, 0x000000C8, 0x00001023, 0x0000100A, 0x00341001, 0x00000000};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") ProcWord lbl_8029EC20[10] = {0x00002003, (ProcWord)"AmulMetamorDesc", 0x0000200F, (ProcWord)&AmuletShow, 0x0000200F, (ProcWord)&AmuletChangeForm, 0x0000200F, (ProcWord)&AmuletDone, 0x00351001, 0x00000000};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") ProcWord lbl_8029EC48[10] = {0x00002003, (ProcWord)"AmulMetamorForTradeDesc", 0x0000200F, (ProcWord)&AmuletTradeShow, 0x0000200F, (ProcWord)&AmuletTradeChangeForm, 0x0000200F, (ProcWord)&AmuletTradeDone, 0x00351001, 0x00000000};
#pragma pop

extern char ColumnMenuPlaceItems[];
extern char ColumnMenuMoveCursor[];
PORT_C_ENTRY s16 FrameMenuMarginX(MenuFontNative *MODEL);
PORT_C_ENTRY s16 FrameMenuMarginY(MenuFontNative *MODEL);
PORT_C_ENTRY s16 FrameMenuWidth(MenuFontNative *MODEL);
PORT_C_ENTRY s16 FrameMenuHeight(MenuFontNative *MODEL);
PORT_C_ENTRY s16 FrameMenuRowHeight(MenuFontNative *MODEL);
PORT_C_ENTRY s16 FrameMenuX(MenuFontNative *MODEL);
PORT_C_ENTRY s16 FrameMenuY(MenuFontNative *MODEL);
PORT_C_ENTRY s16 FrameMenuOpenTicks(MenuFontNative *MODEL);
PORT_C_ENTRY s16 FrameMenuCloseTicks(MenuFontNative *MODEL);
PORT_C_ENTRY f32 FrameMenuDepth(MenuFontNative *MODEL);
extern char FrameMenuSelectSound[];
extern char FrameMenuCursorSound[];
extern char FrameMenuTransform[];
PORT_C_ENTRY s16 FrameMenuShiftX(MenuFontNative *MODEL);
PORT_C_ENTRY s16 FrameMenuShiftY(MenuFontNative *MODEL);
extern char ColumnMenuRowCount[];
PORT_C_ENTRY s16 ColumnMenuColumnCount(OutfitMenuFontNative *MODEL);
extern char ColumnMenuItemWidth[];
#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_8029EC70[41] = {(void *)0x00000000, (void *)0x00000000, (void *)&MenuTitleDefault, (void *)&MenuOpensWithoutCursor, (void *)&OutfitMenuDraw, (void *)&OutfitMenuOpened, (void *)&OutfitMenuClosed, (void *)&ColumnMenuPlaceItems, (void *)&MenuCancel, (void *)&MenuToggleHelp, (void *)&MenuPressZNop, (void *)&MenuPressStartNop, (void *)&OutfitMenuDrawCursor, (void *)&ColumnMenuMoveCursor, (void *)&MenuPassLeftRight, (void *)&MenuShowCursorOnInput, (void *)&MenuHandleButtons, (void *)&MenuGetItem, (void *)&FrameMenuMarginX, (void *)&FrameMenuMarginY, (void *)&FrameMenuWidth, (void *)&FrameMenuHeight, (void *)&FrameMenuRowHeight, (void *)&FrameMenuX, (void *)&FrameMenuY, (void *)&FrameMenuOpenTicks, (void *)&FrameMenuCloseTicks, (void *)&FrameMenuDepth, (void *)&MenuOpenSoundDefault, (void *)&MenuCloseSoundDefault, (void *)&MenuCancelSoundDefault, (void *)&MenuErrorSoundDefault, (void *)&FrameMenuSelectSound, (void *)&FrameMenuCursorSound, (void *)&OutfitMenuDestroy, (void *)&FrameMenuTransform, (void *)&FrameMenuShiftX, (void *)&FrameMenuShiftY, (void *)&ColumnMenuRowCount, (void *)&ColumnMenuColumnCount, (void *)&ColumnMenuItemWidth};
#pragma pop

extern char FrameMenuDraw[];
extern char FrameMenuDrawCursor[];
#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_8029ED14[41] = {(void *)0x00000000, (void *)0x00000000, (void *)&MenuTitleDefault, (void *)&MenuOpensWithoutCursor, (void *)&FrameMenuDraw, (void *)&OutfitMenuOpened, (void *)&OutfitMenuClosed, (void *)&ColumnMenuPlaceItems, (void *)&MenuCancel, (void *)&MenuToggleHelp, (void *)&MenuPressZNop, (void *)&MenuPressStartNop, (void *)&FrameMenuDrawCursor, (void *)&ColumnMenuMoveCursor, (void *)&MenuPassLeftRight, (void *)&MenuShowCursorOnInput, (void *)&MenuHandleButtons, (void *)&MenuGetItem, (void *)&FrameMenuMarginX, (void *)&FrameMenuMarginY, (void *)&FrameMenuWidth, (void *)&FrameMenuHeight, (void *)&FrameMenuRowHeight, (void *)&FrameMenuX, (void *)&FrameMenuY, (void *)&FrameMenuOpenTicks, (void *)&FrameMenuCloseTicks, (void *)&FrameMenuDepth, (void *)&MenuOpenSoundDefault, (void *)&MenuCloseSoundDefault, (void *)&MenuCancelSoundDefault, (void *)&MenuErrorSoundDefault, (void *)&FrameMenuSelectSound, (void *)&FrameMenuCursorSound, (void *)&OutfitMenuPreparationsDestroy, (void *)&FrameMenuTransform, (void *)&FrameMenuShiftX, (void *)&FrameMenuShiftY, (void *)&ColumnMenuRowCount, (void *)&ColumnMenuColumnCount, (void *)&ColumnMenuItemWidth};
#pragma pop

PORT_C_ENTRY void FrameMenuItemBegin(void *ENTRY, MenuProc *MENU);
#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_8029EDB8[20] = {(void *)0x00000000, (void *)0x00000000, (void *)&MenuItemMessageDefault, (void *)&OutfitShopsLabel, (void *)&OutfitShopsHelp, (void *)&MenuItemHelpMessage, (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&MenuItemStateDefault, (void *)&MenuItemStateAt, (void *)&OutfitShopsDrawItem, (void *)&OutfitOpenShops, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&MenuItemLeftRightNop, (void *)&MenuItemIdleNop, (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault, (void *)&FrameMenuItemBegin};
#pragma pop

extern char FrameMenuShiftItems[];
PORT_C_ENTRY s32 FrameMenuRowCount(void *ARG0, MenuProc *ARG1);
PORT_C_ENTRY s32 FrameMenuColumnCount(void);
extern char FrameMenuItemWidth[];
#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_8029EE08[41] = {(void *)0x00000000, (void *)0x00000000, (void *)&MenuTitleDefault, (void *)&MenuOpensWithoutCursor, (void *)&FrameMenuDraw, (void *)&ShopMenuOpened, (void *)&ShopMenuClosed, (void *)&FrameMenuShiftItems, (void *)&MenuCancel, (void *)&MenuToggleHelp, (void *)&MenuPressZNop, (void *)&MenuPressStartNop, (void *)&FrameMenuDrawCursor, (void *)&MenuMoveCursor, (void *)&MenuPassLeftRight, (void *)&MenuShowCursorOnInput, (void *)&MenuHandleButtons, (void *)&MenuGetItem, (void *)&FrameMenuMarginX, (void *)&FrameMenuMarginY, (void *)&FrameMenuWidth, (void *)&FrameMenuHeight, (void *)&FrameMenuRowHeight, (void *)&FrameMenuX, (void *)&FrameMenuY, (void *)&FrameMenuOpenTicks, (void *)&FrameMenuCloseTicks, (void *)&FrameMenuDepth, (void *)&MenuOpenSoundDefault, (void *)&MenuCloseSoundDefault, (void *)&MenuCancelSoundDefault, (void *)&MenuErrorSoundDefault, (void *)&FrameMenuSelectSound, (void *)&FrameMenuCursorSound, (void *)&ShopMenuDestroy, (void *)&FrameMenuTransform, (void *)&FrameMenuShiftX, (void *)&FrameMenuShiftY, (void *)&FrameMenuRowCount, (void *)&FrameMenuColumnCount, (void *)&FrameMenuItemWidth};
#pragma pop

#include "game/menu/window_slots.h"
#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_8029EEAC[20] = {(void *)0x00000000, (void *)0x00000000, (void *)&MenuItemMessageDefault, (void *)&OutfitForgeLabel, (void *)&OutfitForgeHelp, (void *)&MenuItemHelpMessage, (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&OutfitForgeState, (void *)&MenuItemStateAt, (void *)&FrameMenuItemDrawCentred, (void *)&OutfitForgeChosen, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&MenuItemLeftRightNop, (void *)&MenuItemIdleNop, (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault, (void *)&FrameMenuItemBegin};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_8029EEFC[20] = {(void *)0x00000000, (void *)0x00000000, (void *)&MenuItemMessageDefault, (void *)&OutfitSecondhandLabel, (void *)&OutfitSecondhandHelp, (void *)&MenuItemHelpMessage, (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&MenuItemStateDefault, (void *)&MenuItemStateAt, (void *)&FrameMenuItemDrawCentred, (void *)&OutfitSecondhandChosen, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&MenuItemLeftRightNop, (void *)&MenuItemIdleNop, (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault, (void *)&FrameMenuItemBegin};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_8029EF4C[20] = {(void *)0x00000000, (void *)0x00000000, (void *)&MenuItemMessageDefault, (void *)&OutfitItemShopLabel, (void *)&OutfitItemShopHelp, (void *)&MenuItemHelpMessage, (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&MenuItemStateDefault, (void *)&MenuItemStateAt, (void *)&FrameMenuItemDrawCentred, (void *)&OutfitItemShopChosen, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&MenuItemLeftRightNop, (void *)&MenuItemIdleNop, (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault, (void *)&FrameMenuItemBegin};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_8029EF9C[20] = {(void *)0x00000000, (void *)0x00000000, (void *)&MenuItemMessageDefault, (void *)&OutfitArmoryLabel, (void *)&OutfitArmoryHelp, (void *)&MenuItemHelpMessage, (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&MenuItemStateDefault, (void *)&MenuItemStateAt, (void *)&FrameMenuItemDrawCentred, (void *)&OutfitArmoryChosen, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&MenuItemLeftRightNop, (void *)&MenuItemIdleNop, (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault, (void *)&FrameMenuItemBegin};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_8029EFEC[20] = {(void *)0x00000000, (void *)0x00000000, (void *)&MenuItemMessageDefault, (void *)&OutfitDiscardLabel, (void *)&OutfitDiscardHelp, (void *)&MenuItemHelpMessage, (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&OutfitDiscardState, (void *)&MenuItemStateAt, (void *)&OutfitMenuDrawItem, (void *)&OutfitDiscardChosen, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&MenuItemLeftRightNop, (void *)&MenuItemIdleNop, (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault, (void *)&FrameMenuItemBegin};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_8029F03C[20] = {(void *)0x00000000, (void *)0x00000000, (void *)&MenuItemMessageDefault, (void *)&OutfitUseLabel, (void *)&OutfitUseHelp, (void *)&MenuItemHelpMessage, (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&OutfitUseState, (void *)&MenuItemStateAt, (void *)&OutfitMenuDrawItem, (void *)&OutfitUseChosen, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&MenuItemLeftRightNop, (void *)&MenuItemIdleNop, (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault, (void *)&FrameMenuItemBegin};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_8029F08C[20] = {(void *)0x00000000, (void *)0x00000000, (void *)&MenuItemMessageDefault, (void *)&OutfitUnequipLabel, (void *)&OutfitUnequipHelp, (void *)&MenuItemHelpMessage, (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&OutfitUnequipState, (void *)&MenuItemStateAt, (void *)&OutfitMenuDrawItem, (void *)&OutfitUnequipChosen, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&MenuItemLeftRightNop, (void *)&MenuItemIdleNop, (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault, (void *)&FrameMenuItemBegin};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_8029F0DC[20] = {(void *)0x00000000, (void *)0x00000000, (void *)&MenuItemMessageDefault, (void *)&OutfitEquipLabel, (void *)&OutfitEquipHelp, (void *)&MenuItemHelpMessage, (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&OutfitEquipState, (void *)&MenuItemStateAt, (void *)&OutfitMenuDrawItem, (void *)&OutfitEquipChosen, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&MenuItemLeftRightNop, (void *)&MenuItemIdleNop, (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault, (void *)&FrameMenuItemBegin};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_8029F12C[20] = {(void *)0x00000000, (void *)0x00000000, (void *)&MenuItemMessageDefault, (void *)&OutfitStoreAllLabel, (void *)&OutfitStoreAllHelp, (void *)&MenuItemHelpMessage, (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&OutfitStoreAllState, (void *)&MenuItemStateAt, (void *)&OutfitMenuDrawItem, (void *)&OutfitStoreAllChosen, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&MenuItemLeftRightNop, (void *)&MenuItemIdleNop, (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault, (void *)&FrameMenuItemBegin};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_8029F17C[20] = {(void *)0x00000000, (void *)0x00000000, (void *)&MenuItemMessageDefault, (void *)&OutfitConvoyLabel, (void *)&OutfitConvoyHelp, (void *)&MenuItemHelpMessage, (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&OutfitConvoyState, (void *)&MenuItemStateAt, (void *)&OutfitMenuDrawItem, (void *)&OutfitConvoyChosen, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&MenuItemLeftRightNop, (void *)&MenuItemIdleNop, (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault, (void *)&FrameMenuItemBegin};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_8029F1CC[20] = {(void *)0x00000000, (void *)0x00000000, (void *)&MenuItemMessageDefault, (void *)&OutfitItemListLabel, (void *)&OutfitItemListHelp, (void *)&MenuItemHelpMessage, (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&OutfitItemListState, (void *)&MenuItemStateAt, (void *)&OutfitMenuDrawItem, (void *)&OutfitItemListChosen, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&MenuItemLeftRightNop, (void *)&MenuItemIdleNop, (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault, (void *)&FrameMenuItemBegin};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_8029F21C[20] = {(void *)0x00000000, (void *)0x00000000, (void *)&MenuItemMessageDefault, (void *)&OutfitTradeLabel, (void *)&OutfitTradeHelp, (void *)&MenuItemHelpMessage, (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&OutfitTradeState, (void *)&MenuItemStateAt, (void *)&OutfitMenuDrawItem, (void *)&OutfitTradeChosen, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&MenuItemLeftRightNop, (void *)&MenuItemIdleNop, (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault, (void *)&FrameMenuItemBegin};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_8029F26C[20] = {(void *)0x00000000, (void *)0x00000000, (void *)&MenuItemMessageDefault, (void *)&MenuItemLabelDefault, (void *)&MenuItemHelpDefault, (void *)&MenuItemHelpMessage, (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&MenuItemStateDefault, (void *)&MenuItemStateAt, (void *)&OutfitMenuDrawItem, (void *)&MenuItemPickDefault, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&MenuItemLeftRightNop, (void *)&MenuItemIdleNop, (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault, (void *)&FrameMenuItemBegin};
#pragma pop

s32 PlainWindowFindChildNone(void);
void PlainWindowDrawCursorNop(void);
void PlainWindowMoveCursorNop(void);
void PlainWindowInputNop(void);
#pragma push
#pragma force_active on
#ifdef __MWERKS__
PORT_SECTION(".data") void * lbl_8029F2BC[11] = {(void *)0x00000000, (void *)0x00000000, (void *)&ItemOwnerDestroy, (void *)&PlainWindowFindChildNone, (void *)&WindowSetOrigin, (void *)&WindowSetClientOrigin, (void *)&ItemOwnerDraw, (void *)&PlainWindowDrawCursorNop, (void *)&PlainWindowMoveCursorNop, (void *)&PlainWindowInputNop, (void *)&ItemOwnerDrawFrame};
#endif
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") void * __vt__9V8029F2E8[11] = {(void *)0x00000000, (void *)0x00000000, (void *)&ConvoyCountDestroy, (void *)&PlainWindowFindChildNone, (void *)&WindowSetOrigin, (void *)&WindowSetClientOrigin, (void *)&ConvoyCountDraw, (void *)&PlainWindowDrawCursorNop, (void *)&PlainWindowMoveCursorNop, (void *)&PlainWindowInputNop, (void *)&ConvoyCountDrawFrame};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") void * __vt__9V8029F314[11] = {(void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)&PlainWindowFindChildNone, (void *)&WindowSetOrigin, (void *)&WindowSetClientOrigin, (void *)0x00000000, (void *)&PlainWindowDrawCursorNop, (void *)&PlainWindowMoveCursorNop, (void *)&PlainWindowInputNop, (void *)&ConvoyCountDrawFrame};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_8029F340[42] = {(void *)0x00000000, (void *)0x00000000, (void *)&MenuTitleDefault, (void *)&MenuOpensWithoutCursor, (void *)&ConvoyMenuDraw, (void *)&ConvoyMenuOpened, (void *)&FrameMenuClosed, (void *)&ConvoyMenuPlaceItems, (void *)&MenuCancel, (void *)&MenuToggleHelp, (void *)&MenuPressZNop, (void *)&MenuPressStartNop, (void *)&ConvoyMenuDrawCursor, (void *)&ConvoyMenuMoveCursor, (void *)&MenuPassLeftRight, (void *)&MenuShowCursorOnInput, (void *)&MenuHandleButtons, (void *)&MenuGetItem, (void *)&FrameMenuMarginX, (void *)&FrameMenuMarginY, (void *)&FrameMenuWidth, (void *)&FrameMenuHeight, (void *)&FrameMenuRowHeight, (void *)&FrameMenuX, (void *)&FrameMenuY, (void *)&FrameMenuOpenTicks, (void *)&FrameMenuCloseTicks, (void *)&FrameMenuDepth, (void *)&ConvoyMenuNoOpenSound, (void *)&ConvoyMenuNoCloseSound, (void *)&MenuCancelSoundDefault, (void *)&MenuErrorSoundDefault, (void *)&FrameMenuSelectSound, (void *)&FrameMenuCursorSound, (void *)&ConvoyMenuDestroy, (void *)&ConvoyMenuSetMatrix, (void *)&FrameMenuShiftX, (void *)&FrameMenuShiftY, (void *)&FrameMenuRowCount, (void *)&FrameMenuColumnCount, (void *)&ConvoyMenuItemWidth, (void *)&ConvoyMenuItemHeight};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_8029F3E8[20] = {(void *)0x00000000, (void *)0x00000000, (void *)&MenuItemMessageDefault, (void *)&OutfitTakeLabel, (void *)&OutfitTakeHelp, (void *)&MenuItemHelpMessage, (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&OutfitTakeState, (void *)&MenuItemStateAt, (void *)&ConvoyMenuDrawItem, (void *)&OutfitTakeChosen, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&MenuItemLeftRightNop, (void *)&MenuItemIdleNop, (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault, (void *)&ConvoyMenuItemStyle};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_8029F438[20] = {(void *)0x00000000, (void *)0x00000000, (void *)&MenuItemMessageDefault, (void *)&OutfitStoreLabel, (void *)&OutfitStoreHelp, (void *)&MenuItemHelpMessage, (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&OutfitStoreState, (void *)&MenuItemStateAt, (void *)&ConvoyMenuDrawItem, (void *)&OutfitStoreChosen, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&MenuItemLeftRightNop, (void *)&MenuItemIdleNop, (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault, (void *)&ConvoyMenuItemStyle};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_8029F488[20] = {(void *)0x00000000, (void *)0x00000000, (void *)&MenuItemMessageDefault, (void *)&MenuItemLabelDefault, (void *)&MenuItemHelpDefault, (void *)&MenuItemHelpMessage, (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&MenuItemStateDefault, (void *)&MenuItemStateAt, (void *)&ConvoyMenuDrawItem, (void *)&MenuItemPickDefault, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&MenuItemLeftRightNop, (void *)&MenuItemIdleNop, (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault, (void *)&ConvoyMenuItemStyle};
#pragma pop
PORT_C_END

#ifndef __MWERKS__
char *Item8029EDB8::v1() { return OutfitShopsLabel(); }
char *Item8029EDB8::v2() { return OutfitShopsHelp(); }
s32 Item8029EDB8::v9(MenuProc *MENU, MenuItemProc *ITEM) {
  return OutfitOpenShops(this, process_of(MENU));
}

char *Item8029EEAC::v1() { return OutfitForgeLabel(); }
char *Item8029EEAC::v2() { return OutfitForgeHelp(); }
s32 Item8029EEAC::v6() { return OutfitForgeState(); }
s32 Item8029EEAC::v9(MenuProc *MENU, MenuItemProc *ITEM) {
  return OutfitForgeChosen(this, MENU, ITEM);
}

char *Item8029EEFC::v1() { return OutfitSecondhandLabel(); }
char *Item8029EEFC::v2() { return OutfitSecondhandHelp(); }
s32 Item8029EEFC::v9(MenuProc *MENU, MenuItemProc *ITEM) {
  return OutfitSecondhandChosen(this, MENU);
}

char *Item8029EF4C::v1() { return OutfitItemShopLabel(); }
char *Item8029EF4C::v2() { return OutfitItemShopHelp(); }
s32 Item8029EF4C::v9(MenuProc *MENU, MenuItemProc *ITEM) {
  return OutfitItemShopChosen(this, MENU);
}

char *Item8029EF9C::v1() { return OutfitArmoryLabel(); }
char *Item8029EF9C::v2() { return OutfitArmoryHelp(); }
s32 Item8029EF9C::v9(MenuProc *MENU, MenuItemProc *ITEM) {
  return OutfitArmoryChosen(this, MENU);
}

char *Item8029EFEC::v1() { return OutfitDiscardLabel(); }
char *Item8029EFEC::v2() { return OutfitDiscardHelp(); }
s32 Item8029EFEC::v6() { return OutfitDiscardState(); }
s32 Item8029EFEC::v9(MenuProc *MENU, MenuItemProc *ITEM) {
  return OutfitDiscardChosen(this, MENU, ITEM);
}

char *Item8029F03C::v1() { return OutfitUseLabel(); }
char *Item8029F03C::v2() { return OutfitUseHelp(); }
s32 Item8029F03C::v6() { return OutfitUseState(); }
s32 Item8029F03C::v9(MenuProc *MENU, MenuItemProc *ITEM) {
  return OutfitUseChosen(this, MENU, ITEM);
}

char *Item8029F08C::v1() { return OutfitUnequipLabel(); }
char *Item8029F08C::v2() { return OutfitUnequipHelp(); }
s32 Item8029F08C::v6() { return OutfitUnequipState(); }
s32 Item8029F08C::v9(MenuProc *MENU, MenuItemProc *ITEM) {
  return OutfitUnequipChosen(this, MENU, ITEM);
}

char *Item8029F0DC::v1() { return OutfitEquipLabel(); }
char *Item8029F0DC::v2() { return OutfitEquipHelp(); }
s32 Item8029F0DC::v6() { return OutfitEquipState(); }
s32 Item8029F0DC::v9(MenuProc *MENU, MenuItemProc *ITEM) {
  return OutfitEquipChosen(this, MENU, ITEM);
}

char *Item8029F12C::v1() { return OutfitStoreAllLabel(); }
char *Item8029F12C::v2() { return OutfitStoreAllHelp(); }
s32 Item8029F12C::v6() { return OutfitStoreAllState(this); }
s32 Item8029F12C::v9(MenuProc *MENU, MenuItemProc *ITEM) {
  return OutfitStoreAllChosen(this, MENU, ITEM);
}

char *Item8029F17C::v1() { return OutfitConvoyLabel(); }
char *Item8029F17C::v2() { return OutfitConvoyHelp(); }
s32 Item8029F17C::v6() { return OutfitConvoyState(); }
s32 Item8029F17C::v9(MenuProc *MENU, MenuItemProc *ITEM) {
  return OutfitConvoyChosen(this, MENU, ITEM);
}

char *Item8029F1CC::v1() { return OutfitItemListLabel(); }
char *Item8029F1CC::v2() { return OutfitItemListHelp(); }
s32 Item8029F1CC::v6() { return OutfitItemListState(); }
s32 Item8029F1CC::v9(MenuProc *MENU, MenuItemProc *ITEM) {
  return OutfitItemListChosen(this, MENU, ITEM);
}

char *Item8029F21C::v1() { return OutfitTradeLabel(); }
char *Item8029F21C::v2() { return OutfitTradeHelp(); }
s32 Item8029F21C::v6() { return OutfitTradeState(); }
s32 Item8029F21C::v9(MenuProc *MENU, MenuItemProc *ITEM) {
  return OutfitTradeChosen(this, MENU, ITEM);
}

char *Item8029F3E8::v1() { return OutfitTakeLabel(); }
char *Item8029F3E8::v2() { return OutfitTakeHelp(); }
s32 Item8029F3E8::v6() { return OutfitTakeState(); }
s32 Item8029F3E8::v9(MenuProc *MENU, MenuItemProc *ITEM) {
  return OutfitTakeChosen(this, MENU, ITEM);
}

char *Item8029F438::v1() { return OutfitStoreLabel(); }
char *Item8029F438::v2() { return OutfitStoreHelp(); }
s32 Item8029F438::v6() { return OutfitStoreState(this); }
s32 Item8029F438::v9(MenuProc *MENU, MenuItemProc *ITEM) {
  return OutfitStoreChosen(this, MENU, ITEM);
}

Menu8029ED14::Menu8029ED14(Item8028E4B4 *const *ITEMS) : Menu8029C048(ITEMS) {
  X = Y = HEIGHT = 0;
  WIDTH = 0x80;
  MARGIN_X = 2;
  MARGIN_Y = 0xc;
  SHIFT_X = 0x10;
  DEPTH = K_0;
}
void Menu8029ED14::v3(MenuProc *MENU) { OutfitMenuOpened(this, MENU); }
void Menu8029ED14::v4(MenuProc *MENU) { OutfitMenuClosed(this, MENU); }

void Menu8029EC70::v2(MenuProc *MENU) { OutfitMenuDraw(this, MENU); }
void Menu8029EC70::v10(MenuProc *MENU) { OutfitMenuDrawCursor(this, MENU); }

Menu8029EE08::Menu8029EE08(Item8028E4B4 *const *ITEMS) : Menu8029C13C(ITEMS) {
  X = 0x19a;
  Y = 0xdc;
  WIDTH = 0x90;
  HEIGHT = 0;
  MARGIN_X = 2;
  MARGIN_Y = 0xc;
  DEPTH = K_190;
}
void Menu8029EE08::v3(MenuProc *) { ShopMenuOpened(); }
void Menu8029EE08::v4(MenuProc *MENU) { ShopMenuClosed(this, MENU); }

Menu8029F340::Menu8029F340(Item8028E4B4 *const *ITEMS) : Menu8029C13C(ITEMS) {
  X = 0x20;
  Y = 0x38;
  WIDTH = 0x108;
  HEIGHT = 0x1c;
  DEPTH = K_10;
}
void Menu8029F340::v2(MenuProc *MENU) { ConvoyMenuDraw(this, MENU); }
void Menu8029F340::v3(MenuProc *MENU) { ConvoyMenuOpened(this, MENU); }
void Menu8029F340::v5(MenuProc *MENU) { ConvoyMenuPlaceItems(this, MENU); }
void Menu8029F340::v10(MenuProc *MENU) { ConvoyMenuDrawCursor(this, MENU); }
void Menu8029F340::v11(MenuProc *MENU) { ConvoyMenuMoveCursor(this, MENU); }
void Menu8029F340::v33(MenuProc *MENU) { ConvoyMenuSetMatrix(this, MENU); }
void Item8029F488::v17(MenuProc *) { ConvoyMenuItemStyle(); }
void Item8029F488::v8(MenuProc *MENU, MenuItemProc *ITEM) { ConvoyMenuDrawItem(this, MENU, ITEM); }
void Item8029F26C::v8(MenuProc *MENU, MenuItemProc *ITEM) { OutfitMenuDrawItem(this, MENU, ITEM); }
void Item8029EDB8::v8(MenuProc *MENU, MenuItemProc *ITEM) { OutfitShopsDrawItem(this, MENU, ITEM); }
#endif
