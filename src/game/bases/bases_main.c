#include "m2c/m2c_prelude.h"
#include "game/proto/text_color_get.h"
#include "game/proto/text_draw.h"
#include "game/proto/save_functions.h"
#include "game/proto/script_functions.h"
#include "game/proto/unit_functions_apart.h"
#include "game/menu/framed_menu_vtbl.h"
#include "game/bases/bases_window_vtbl.h"
#include "game/bases/help_line_vtbl.h"
#include "game/bases/item_list_last_tab.h"
#include "game/native_vtbl.h"
#include "game/menu/ref_window_vtbl.h"
#include "game/visitor_and_preview_vtbl.h"
#include "game/window_and_item_vtbl.h"
#include "game/menu/menu_vtables.h"
#include "game/game_new.h"
#include "game/menu/menu_work.h"
#include "game/menu/menu_item_work.h"
#include "game/bases/bases_work.h"
#include "game/bases/bases_xinfo_work.h"
#include "game/proto/proc.h"
#include "game/menu/prompt_menu.h"
#include "game/proto/prompt.h"
#include "game/proto/bases_main.h"
#include "game/proto/memory_card.h"
#include "game/proto/text_functions.h"
#include "game/proto/rect.h"
#include "game/proto/map_functions.h"
#include "game/proto/map_camera.h"
#include "game/proto/file_cache.h"
#include "game/proto/unit_status.h"
#include "game/proto/fade.h"
#include "game/proto/event_runner.h"
#include "game/proto/tex_db.h"
#include "game/proto/unit_list.h"
#include "game/proto/sound_manager.h"
#include "game/proto/support_screen.h"
#include "game/proto/educate.h"
#include "game/proto/bases_info.h"
#include "game/proto/menu_functions.h"
#include "game/proto/menu_functions_apart.h"
#include "game/proto/window_find.h"
#include "game/proto/window_list_destroy.h"
#include "game/system/proc_record.h"
#include "game/bases/bases_ulist_work.h"
#include "game/map/game_state.h"
#include "game/map/mind_record.h"
#include "game/system/pad_record.h"
#include "game/system/game_flags.h"
#include "game/save/system_record.h"
#include "game/menu/help_window_record.h"
#include "game/sound/sound_slots.h"
#include "game/menu/menu_item_vtbl.h"
#include "game/bases/bases_help_window.h"
#include "game/bases/bases_menu_port.h"
#include "game/bases/bases_ids.h"
#include "game/menu/framed_menu_record.h"
#include "game/text/text_colors.h"
#ifndef __MWERKS__
#include "game/menu/menu_prompts.h"
#endif
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
static void tu_pool_strings(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "\223\372\226{\214\352";
  P[5] = "English";
  P[6] = "German";
  P[7] = "French";
  P[8] = "Spanish";
  P[9] = "Italian";
  P[10] = "Dutch";
  P[11] = "";
  P[12] = "D_";
  P[13] = "F_";
  P[14] = "S_";
  P[15] = "I_";
  P[16] = "_D";
  P[17] = "_F";
  P[18] = "_S";
  P[19] = "_I";
  P[20] = "\202\310\202\265";
  P[21] = "\203v\203\214\203C\203\204\201[";
  P[22] = "\202b\202o";
  P[23] = "E_BasesToken";
  P[24] = "BasesProc";
  P[25] = "BasesXinfoProc";
  P[26] = "BasesUlistProc";
  P[27] = "RestoreSallyDisposition";
  P[28] = "FinalDisposition";
  P[29] = "SFX_SYS_SELECT1";
  P[30] = "E_Talk";
  P[31] = "MESS_CONFIRM_EXIT_BASES";
  P[32] = "MESS_COMMON_HELP00";
  P[33] = "MESS_COMMON_HELP01";
  P[34] = "shop/shopitem_n.bin";
  P[35] = "shop/shopitem_h.bin";
  P[36] = "shop/shopitem_m.bin";
  P[37] = "BGM_SELECT1";
  P[38] = "MESS_COMMON_HELP02";
  P[39] = "SFX_SYS_CURSOR_WINDOW_MOVE1";
  P[40] = "DefaultMenu";
  P[41] = "SFX_SYS_CANCEL1";
  P[42] = "SFX_SYS_MISS1";
  P[43] = "MMM_EDIT_SKL";
  P[44] = "MH_BSKILL";
  P[45] = "N/A";
  P[46] = "DefaultMenuItem";
  P[47] = "MMM_ASSIGN_EXP";
  P[48] = "MH_BEXP";
  P[49] = "MMM_READY";
  P[50] = "MH_BFIN";
  P[51] = "MMM_SAVE";
  P[52] = "MH_BSAVE";
  P[53] = "MH_MC_CERTITY_NG";
  P[54] = "MMM_OUTFIT";
  P[55] = "MH_BPREP";
  P[56] = "MMM_EDUCATE";
  P[57] = "MH_BGROW";
  P[58] = "MMM_CONVERSATION";
  P[59] = "MH_BCONV";
  P[60] = "MH_INFO_NG";
  P[61] = "MMM_BYELL";
  P[62] = "MH_BSUP";
  P[63] = "MH_YELL_NG";
  P[64] = "basic_string::length error.  Resizing out of range\012";
  P[65] = "Memory allocation failure";
}
static void tu_pool_lbl_802814B8(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "\223\372\226{\214\352";
  P[5] = "English";
  P[6] = "German";
  P[7] = "French";
  P[8] = "Spanish";
  P[9] = "Italian";
  P[10] = "Dutch";
  P[11] = "";
  P[12] = "D_";
  P[13] = "F_";
  P[14] = "S_";
  P[15] = "I_";
  P[16] = "_D";
  P[17] = "_F";
  P[18] = "_S";
  P[19] = "_I";
  P[20] = "\202\310\202\265";
  P[21] = "\203v\203\214\203C\203\204\201[";
  P[22] = "\202b\202o";
}

/* tu file BasesRestoreMap */
#pragma push
#pragma force_active on

PORT_C_BEGIN
void BMRestoreMapEvents(void *arg0);
PORT_C_END
#ifdef __MWERKS__
void BMSetCursor(void *, f32, f32);
#endif

// puts the units of a base that was saved on the map back where they stood
PORT_C_ENTRY void BasesRestoreMap(void) {
  BMRestoreMapEvents(&lbl_8033A708);
  UnitsLoadModelsOnMap();
  UnitsUpdatePlaces();
  BMSetCursor(&lbl_8033A708, lbl_8033A708.F52, lbl_8033A708.F53);
  MapCameraJumpAndTurn();
}
#pragma pop

/* tu file BasesLoadMap */
#pragma push
PORT_C_BEGIN
void BMLoadMap(void *arg0, char *arg1);

PORT_C_END

#pragma force_active on
// loads the map of a save made in the base and lets its events deploy the units
PORT_C_ENTRY void BasesLoadMap(Proc802B0BB8 *PROC) {
  BMLoadMap(&lbl_8033A708, 0);
  ENVSilentOn(0);
  VmFindFunction("RestoreSallyDisposition");
  VmCallFound();
  EventRunFunction("FinalDisposition", PROC);
}
#pragma pop

/* tu file UnitsAreDeployed */
#pragma push
#pragma force_active on
// whether the units of the chapter are on the map already. the base then has no conversations, and a save keeps the units
s32 UnitsAreDeployed(void) {
  return lbl_8033A708.DEPLOYED != 0;
}
#pragma pop

/* tu file SetUnitsDeployed */
#pragma push
#pragma force_active on
// from here on they are
PORT_C_ENTRY void SetUnitsDeployed(void) { lbl_8033A708.DEPLOYED = 1; }
#pragma pop

/* tu file BasesOpenUnitList */
#pragma push
extern ProcWord lbl_8029E180[19];

#pragma force_active on
// opens the unit list over a screen of the base
void BasesOpenUnitList(void *SELECTION, Proc802B0BB8 *PARENT) {
  BasesUlistProc *PROC = PROC_VIEW_OF(BasesUlistProc, ProcStartBlocking(lbl_8029E180, PARENT));
  PROC->W.SELECTION = SELECTION;
}
#pragma pop

/* tu file BasesUnitListSound */
#pragma push
#pragma force_active on
// the sound of a choice, at the start of that list
void BasesUnitListSound(void) {
  SFXPlay((char *)"SFX_SYS_SELECT1", 0x64);
}
#pragma pop

/* tu file BasesUnitListHideWindows */
#pragma push
#pragma force_active on
// hides the windows of the base below the unit list, a conversation stands still
void BasesUnitListHideWindows(void) {
  void *TALK;

  AllWindowsHide();
  TALK = ProcFindByName("E_Talk");
  if (TALK != NULL) {
    ProcFreeze((Proc802B0BB8 *)TALK);
  }
}
#pragma pop

/* tu file BasesUnitListShow */
#pragma push
#pragma force_active on
void BasesUnitListShow(BasesUlistProc *PROC) {
  BasesUlistProc *LIST = PROC;
  lbl_8033A708.LIST_UNIT = LIST->W.SELECTION;
  UnitListOpenBases(PROC, &lbl_8033A708);
}
#pragma pop

/* tu file BasesUnitListClosed */
#pragma push
#pragma force_active on
// shows them again
void BasesUnitListClosed(void) {
  void *TALK;

  AllWindowsShow();
  TALK = ProcFindByName("E_Talk");
  if (TALK != NULL) {
    ProcUnfreeze((Proc802B0BB8 *)TALK);
  }
}
#pragma pop

/* tu file BasesOpenStatus */
#pragma push
extern ProcWord lbl_8029E150[12];

#pragma force_active on
// opens the status screen of a unit over a screen of the base
void BasesOpenStatus(void *SELECTION, Proc802B0BB8 *PARENT, s32 OPTIONS) {
  BasesXinfoProc *PROC = PROC_VIEW_OF(BasesXinfoProc, ProcStartBlocking(lbl_8029E150, PARENT));
  PROC->W.SELECTION = SELECTION;
  PROC->W.OPTIONS = OPTIONS;
}
#pragma pop

/* tu file BasesStatusClosed */
#pragma push
#pragma force_active on
// shows the windows of the base again after the status screen
void BasesStatusClosed(void) {
  void *TALK;

  AllWindowsShow();
  TALK = ProcFindByName("E_Talk");
  if (TALK != NULL) {
    ProcUnfreeze((Proc802B0BB8 *)TALK);
  }
}
#pragma pop

/* tu file BasesStatusNop */
#pragma push
#pragma force_active on
// an empty step before the status screen opens
void BasesStatusNop(void) {
}
#pragma pop

/* tu file BasesStatusShow */
#pragma push
#pragma force_active on
// hides the windows and opens the status screen
void BasesStatusShow(BasesXinfoProc *PROC) {
  BasesXinfoProc *STATUS = PROC;
  uptr TALK;
  (*(void (*)(void *))&(*(void (*)(void *))&AllWindowsHide))(PROC);
  TALK = (uptr)ProcFindByName((const char *)((u8 *)"E_Talk"));
  if (TALK != 0) {
    ProcFreeze((Proc802B0BB8 *)TALK);
  }
  UnitStatusOpen(STATUS->W.SELECTION, PROC, STATUS->W.OPTIONS);
}
#pragma pop

/* tu file BasesEnd */
#pragma push
extern ProcWord lbl_8029DEAC[169];

#pragma force_active on
// ends the base at once
PORT_C_ENTRY void BasesEnd(void *CALLER) {
  void *PROC = ProcFind(lbl_8029DEAC);
  if (PROC != NULL) {
    MapViewRelease(PROC);
    ProcEnd((Proc802B0BB8 *)PROC);
  }
}
#pragma pop

/* tu file BasesIsOpen */
#pragma push
#pragma force_active on
// whether the base is open
s32 BasesIsOpen(void) {
  return ProcFind(lbl_8029DEAC) != 0;
}
#pragma pop

/* tu file BasesOpenAtExp */
#pragma push
extern ProcWord lbl_8029DE70[5];

static inline void init_bases(BasesMainProc *PROC) {
  if (PROC != NULL) {
    WindowListInit(BASES_LIST_OF(PROC));
    PROC->W.RECT.RECT_KEY = 0;
    PROC->W.MODULE = 0;
    PROC->W.SHOP_MODULE = 0;
    PROC->W.MENU = 0;
    PROC->W.SUBMENU = 0;
  }
}

#pragma force_active on
// opens the base again after a promotion from bonus experience
BasesMainProc *BasesOpenAtExp(Proc802B0BB8 *PARENT) {
  BasesMainProc *PROC = PROC_VIEW_OF(BasesMainProc, ProcStartBlocking(lbl_8029DEAC, PARENT));
  init_bases(PROC);
  ProcStart(lbl_8029DE70, (Proc802B0BB8 *)PROC);
  ProcGoto((Proc802B0BB8 *)PROC, BASES_AT_OPEN_AT_EXP);
  return PROC;
}
#pragma pop

/* tu file BasesOpenAtOutfit */
#pragma push
#pragma force_active on
// opens the base again after a promotion by an item
BasesMainProc *BasesOpenAtOutfit(Proc802B0BB8 *PARENT) {
  BasesMainProc *PROC = PROC_VIEW_OF(BasesMainProc, ProcStartBlocking(lbl_8029DEAC, PARENT));
  init_bases(PROC);
  ProcStart(lbl_8029DE70, (Proc802B0BB8 *)PROC);
  ProcGoto((Proc802B0BB8 *)PROC, BASES_AT_OPEN_AT_OUTFIT);
  return PROC;
}
#pragma pop

/* tu file BasesOpen */
#pragma push
#pragma force_active on
// opens the base
BasesMainProc *BasesOpen(Proc802B0BB8 *PARENT) {
  BasesMainProc *PROC;

  PROC = PROC_VIEW_OF(BasesMainProc, ProcStartBlocking(lbl_8029DEAC, PARENT));
  init_bases(PROC);
  ProcStart(lbl_8029DE70, (Proc802B0BB8 *)PROC);
  return PROC;
}
#pragma pop

/* tu file BasesClose */
#pragma push
PORT_C_BEGIN
void BasesPicturesRelease(void);
PORT_C_END
#include "game/proto/module_release.h"
#include "game/proto/system_functions_apart.h"
void *WindowListDestroy(void *PROC, s16 DELETES);

#pragma force_active on
// the end of the base: gives up what it has loaded and fades its music out
void BasesClose(BasesMainProc *PROC) {
  BasesPicturesRelease();
  ModuleRelease(PROC->W.MODULE);
  ModuleRelease(PROC->W.SHOP_MODULE);
  if (PROC != NULL) {
    if (PROC != NULL) {
#ifdef __MWERKS__
      WindowListDestroy(PROC, 0);
#else
      port_bases_release(PROC, 0);
#endif
    }
  }
  lbl_80375D90 = 0;
  if (!(lbl_803753B0 & EVENT_SUSPENDED)) {
    ENVSilentOff();
    (*(void (*)(void *, s32))&SoundStop)(BGM_SLOTS, 0x1F4);
  }
}
#pragma pop

/* tu file BasesOpenMenu */
#pragma push
#ifdef __MWERKS__
typedef MenuFontNative BasesMenu;
#else
typedef Menu8029C13C BasesMenu;
#endif

#include "game/proto/menu.h"
#include "game/proto/menu_base_slots.h"

#pragma force_active on
// opens the menu of the base. it is there at once, without the usual fade
void BasesOpenMenu(BasesMainProc *PROC) {
  extern BasesMenu *BasesMenuNew(void);
#ifdef __MWERKS__
  MenuFontNative *MODEL = (MenuFontNative *)(*(void *(*)(void *))&(*(void *(*)(void *))&BasesMenuNew))(PROC);
  void *MENU;

  MODEL->DEPTH = (890.0f);
  MODEL->FADE = 0;
  MENU = MenuOpen(MODEL, PROC_OF(PROC), 0);
#else
  BasesMenu *MODEL = BasesMenuNew();

  MODEL->DEPTH = 890.0f;
  MODEL->FADE = 0;
  void *MENU = port_open_bases_main(MODEL, PROC_OF(PROC));
#endif
  ProcReleaseParent((Proc802B0BB8 *)MENU);
  PROC->W.MENU = (Proc802B0BB8 *)MENU;
}
#pragma pop

/* tu file BasesMenuNew */
#pragma push
#ifdef __MWERKS__
#include "game/bases/bases_talk_item.h"
void *__nw__FUl(s32 arg0);
#endif
PORT_C_BEGIN
#ifdef __MWERKS__
extern u8 lbl_8029BF54[];
#endif
PORT_C_END
#ifdef __MWERKS__
extern void *lbl_8029DE90[7];
extern void *lbl_8029E310[41];
extern void *lbl_8029E3B4[20];
extern void *lbl_8029E404[20];
extern void *lbl_8029E454[20];
extern void *lbl_8029E4A4[20];
extern void *lbl_8029E4F4[20];
extern void *lbl_8029E544[21];
PORT_C_BEGIN
extern s8 lbl_803763B0;
extern void *lbl_803763B4;
extern s8 lbl_803763B8;
extern s8 lbl_803763C4;
extern void *lbl_803763C8;
extern s8 lbl_803763CC;
extern void *lbl_803763D0;
extern s8 lbl_803763D4;
extern void *lbl_803763D8;
extern s8 lbl_803763DC;
extern void *lbl_803763E0;
PORT_C_END

// the constructors of the menu and of its item for the conversations, one step for each class they are built on
static inline void talk_item_base(Menu803763BC *ITEM) { ITEM->vt0 = lbl_8028E4B4; }
static inline void talk_item_font(Menu803763BC *ITEM) { talk_item_base(ITEM); ITEM->vt0 = VTABLE_ADDRESS_8028E1BC(lbl_8029C0EC); }
static inline void talk_item_plate(Menu803763BC *ITEM) { talk_item_font(ITEM); ITEM->vt0 = VTABLE_ADDRESS_8028E1BC(lbl_8029BF54); }
static inline void init_talk_item(Menu803763BC *ITEM) { talk_item_plate(ITEM); ITEM->vt0 = lbl_8029E4F4; }

static inline void menu_base(BasesMenu *MODEL) { MODEL->DISPATCH = MENU_VTABLE8028E500(__vt__9V8028E500); }
static inline void menu_font(BasesMenu *MODEL) {
  menu_base(MODEL);
  MODEL->ITEMS = (struct Item8028E4B4 *const *)lbl_8029DE90;
  MODEL->DISPATCH = VTABLE_ADDRESS_8028EBE0(__vt__9V8029C13C);
  MODEL->X = 0x1A;
  MODEL->Y = 0;
  MODEL->WIDTH = 0x94;
  MODEL->HEIGHT = 0x1C0;
  MODEL->MARGIN_X = 0;
  MODEL->MARGIN_Y = 0x75;
  MODEL->SHIFT_X = -2;
  MODEL->SHIFT_Y = 0;
  MODEL->DEPTH = (10.0f);
  MODEL->ROW_HEIGHT = 0x20;
  MODEL->FADE = 4;
}
static inline void menu_plates(BasesMenu *MODEL) {
  menu_font(MODEL);
  MODEL->DISPATCH = VTABLE_ADDRESS_8028E1BC(lbl_8029BFA4);
  MODEL->ROW_HEIGHT = 0x28;
  MODEL->FADE = 0;
}
static inline void init_bases_menu(BasesMenu *MODEL) {
  menu_plates(MODEL);
  MODEL->DISPATCH = lbl_8029E310;
}

#endif

#pragma force_active on
// makes the menu of the base: outfit, growth, support, conversations, save and the way out. the items are made once
BasesMenu *BasesMenuNew(void) {
#ifdef __MWERKS__
  BasesMenu *MODEL;

  if (lbl_803763B0 == 0) {
    lbl_803763B4 = lbl_8029E544;
    lbl_803763B0 = 1;
  }
  if (lbl_803763B8 == 0) {
    init_talk_item(&lbl_803763BC);
    lbl_803763B8 = 1;
  }
  if (lbl_803763C4 == 0) {
    lbl_803763C8 = lbl_8029E4A4;
    lbl_803763C4 = 1;
  }
  if (lbl_803763CC == 0) {
    lbl_803763D0 = lbl_8029E454;
    lbl_803763CC = 1;
  }
  if (lbl_803763D4 == 0) {
    lbl_803763D8 = lbl_8029E404;
    lbl_803763D4 = 1;
  }
  if (lbl_803763DC == 0) {
    lbl_803763E0 = lbl_8029E3B4;
    lbl_803763DC = 1;
  }
  MODEL = (BasesMenu *)__nw__FUl(sizeof(*MODEL));
  if (MODEL != NULL) {
    init_bases_menu(MODEL);
  }
  return MODEL;
#else
  return new Menu8029E310();
#endif
}
#pragma pop

/* tu file BasesWaitNop */
#pragma push
#pragma force_active on
// does nothing while the menu is open
void BasesWaitNop(void) {
}
#pragma pop

/* tu file BasesOpenEducate */
#pragma push
#pragma force_active on
// opens the screen for bonus experience or for skills, the MODE of lbl_802F99A8 says which
void BasesOpenEducate(BasesMainProc *PROC) {
  ProcFreeze(PROC->W.MENU);
  WindowsHide(BASES_LIST_OF(PROC));
  EducateOpen(PROC_OF(PROC));
}
#pragma pop

/* tu file BasesEducateClosed */
#pragma push
#pragma force_active on
// the base comes back after it
void BasesEducateClosed(BasesMainProc *PROC) {
  ProcUnfreeze(PROC->W.MENU);
  WindowsShow(BASES_LIST_OF(PROC));
  ProcWake(PROC_OF(PROC));
}
#pragma pop

/* tu file BasesReopenEducate */
#pragma push
#pragma force_active on
// goes back to the screen for bonus experience after a promotion
void BasesReopenEducate(BasesMainProc *PROC) {
  ProcFreeze(PROC->W.MENU);
  WindowsHide(BASES_LIST_OF(PROC));
  EducateReopenAfterPromotion(PROC_OF(PROC));
}
#pragma pop

/* tu file BasesOpenSupport */
#pragma push
#pragma force_active on
// opens the support conversations
void BasesOpenSupport(BasesMainProc *PROC) {
  ProcFreeze(PROC->W.MENU);
  WindowsHide(BASES_LIST_OF(PROC));
  SupportScreenOpen(PROC_OF(PROC));
}
#pragma pop

/* tu file BasesSupportClosed */
#pragma push
#ifdef __MWERKS__
void MenuRefresh(void *);
#else
PORT_C_ENTRY void MenuRefresh(MenuProc *MENU);
#endif

#pragma force_active on
// the base comes back. the menu is made new, as an entry may be over now, with the cursor where it was
void BasesSupportClosed(BasesMainProc *PROC) {
  s32 CURSOR;
  MenuProc *MENU;

  ProcUnfreeze(PROC->W.MENU);
  WindowsShow(BASES_LIST_OF(PROC));
  CURSOR = PROC_VIEW_OF(MenuProc, PROC->W.SUBMENU)->W.CURSOR;
  MenuRefresh(PORT_CAST(MenuProc *, PROC->W.SUBMENU));
  MENU = PROC_VIEW_OF(MenuProc, PROC->W.SUBMENU);
  MENU->W.CURSOR = CURSOR;
  (*(void (*)(void *, void *))&(*(void (*)(void *, void *))&ProcWake))(PROC, MENU);
}
#pragma pop

/* tu file BasesOpenInfo */
#pragma push
#pragma force_active on
// opens the base conversations
void BasesOpenInfo(BasesMainProc *PROC) {
  ProcFreeze(PROC->W.MENU);
  WindowsHide(BASES_LIST_OF(PROC));
  InfoOpen(PROC);
}
#pragma pop

/* tu file BasesInfoClosed */
#pragma push
#pragma force_active on
// the same after the base conversations
void BasesInfoClosed(BasesMainProc *PROC) {
  s32 CURSOR;
  MenuProc *MENU;

  ProcUnfreeze(PROC->W.MENU);
  WindowsShow(BASES_LIST_OF(PROC));
  CURSOR = PROC_VIEW_OF(MenuProc, PROC->W.SUBMENU)->W.CURSOR;
  MenuRefresh(PORT_CAST(MenuProc *, PROC->W.SUBMENU));
  MENU = PROC_VIEW_OF(MenuProc, PROC->W.SUBMENU);
  MENU->W.CURSOR = CURSOR;
  (*(void (*)(void *, void *))&(*(void (*)(void *, void *))&ProcWake))(PROC, MENU);
}
#pragma pop

/* tu file BasesOpenSave */
#pragma push
#pragma force_active on
// opens the save screen, the picture behind the menu stands still
void BasesOpenSave(BasesMainProc *PROC) {
  ProcFreeze(PROC->W.MENU);
  if (PROC->W.RECT.RECT_KEY != NULL) {
    ProcHold((Proc802B0BB8 *)(RectFind((char *)PROC->W.RECT.RECT_KEY)));
  }
  WindowsHide(BASES_LIST_OF(PROC));
  lbl_8033A708.SAVE_PLACE = 1;
  FileMenuOpenToSave(PROC);
}
#pragma pop

/* tu file BasesSaveClosed */
#pragma push
#pragma force_active on
// the base comes back after it
void BasesSaveClosed(BasesMainProc *PROC) {
  ProcUnfreeze(PROC->W.MENU);
  if (PROC->W.RECT.RECT_KEY != NULL) {
    ProcUnhold((Proc802B0BB8 *)RectFind(PROC->W.RECT.RECT_KEY));
  }
  WindowsShow(BASES_LIST_OF(PROC));
  ProcWake(PROC_OF(PROC));
}
#pragma pop

/* tu file BasesOpenOutfit */
#pragma push
PORT_C_BEGIN
BasesOutfitProc *OutfitOpen(Proc802B0BB8 *PARENT);
PORT_C_END

#pragma force_active on
// opens the outfit
void BasesOpenOutfit(BasesMainProc *PROC) {
  ProcFreeze(PROC->W.MENU);
  WindowsHide(BASES_LIST_OF(PROC));
  OutfitOpen(PROC_OF(PROC));
}
#pragma pop

/* tu file BasesOutfitClosed */
#pragma push
#pragma force_active on
// the base comes back after the outfit
void BasesOutfitClosed(BasesMainProc *PROC) {
  ProcUnfreeze(PROC->W.MENU);
  WindowsShow(BASES_LIST_OF(PROC));
  ProcWake(PROC_OF(PROC));
}
#pragma pop

/* tu file BasesMenuGo */
#pragma push
#pragma force_active on
// the menu that was used last takes the input again
void BasesMenuGo(BasesMainProc *PROC) {
  ProcUnhold(PROC->W.SUBMENU);
}
#pragma pop

/* tu file BasesMenuStop */
#pragma push
#pragma force_active on
// the menu that was used last waits
void BasesMenuStop(BasesMainProc *PROC) {
  ProcHold(PROC->W.SUBMENU);
}
#pragma pop

/* tu file BasesReopenOutfit */
#pragma push
PORT_C_BEGIN
BasesOutfitProc *OutfitReopen(Proc802B0BB8 *PARENT);
PORT_C_END

#pragma force_active on
// the outfit goes on after an item that had a screen of its own
void BasesReopenOutfit(BasesMainProc *PROC) {
  ProcFreeze(PROC->W.MENU);
  WindowsHide(BASES_LIST_OF(PROC));
  OutfitReopen(PROC_OF(PROC));
}
#pragma pop

/* tu file BasesAskExit */
#pragma push
#pragma force_active on
// asks whether to leave the base
void BasesAskExit(BasesMainProc *PROC) {
  PromptMenu8013CABC *PROMPT;
  struct V8029C298 *HELP;
  ProcHold(PROC->W.MENU);
#ifdef __MWERKS__
  PROMPT = (PromptMenu8013CABC *)PromptNew((u8 *)"MESS_CONFIRM_EXIT_BASES");
  PROMPT->SHOW_PANEL = 1;
  MenuOpen(PROMPT, PROC_OF(PROC), 0);
#else
  port_open_exit_prompt(PROC_OF(PROC), "MESS_CONFIRM_EXIT_BASES", "fepor: bases exit dialog opened");
#endif
  HELP = WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0);
  if (HELP != NULL) {
    set_window_message(HELP, "MESS_COMMON_HELP00");
  }
}
#pragma pop

/* tu file BasesTakeExitAnswer */
#pragma push
#pragma force_active on
// waits for the answer
void BasesTakeExitAnswer(BasesMainProc *PROC) {
  struct V8029C298 *HELP;

  switch (lbl_802F99A8.MODE) {
  case PROMPT_YES:
    ProcGoto(PROC_OF(PROC), BASES_AT_LEAVE);
    break;
  case PROMPT_NO:
    ProcUnhold(PROC->W.MENU);
    HELP = WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0);
    if (HELP != NULL) {
      set_window_message(HELP, "MESS_COMMON_HELP01");
    }
    ProcWake(PROC_OF(PROC));
    break;
  }
}
#pragma pop

/* tu file BasesOpenMenuBehindOutfit */
#pragma push
#pragma force_active on
// opens it behind the outfit, which gets the input
void BasesOpenMenuBehindOutfit(BasesMainProc *PROC) {
  extern BasesMenu *BasesMenuNew(void);
#ifdef __MWERKS__
  MenuFontNative *MODEL;
  void *MENU;
  MODEL = (MenuFontNative *)(*(void *(*)(void *))&(*(void *(*)(void *))&BasesMenuNew))(PROC);
  MODEL->DEPTH = (890.0f);
  MODEL->FADE = 0;
  MENU = MenuOpen(MODEL, PROC_OF(PROC), 0);
#else
  BasesMenu *MODEL = BasesMenuNew();

  MODEL->DEPTH = 890.0f;
  MODEL->FADE = 0;
  void *MENU = port_open_bases_main(MODEL, PROC_OF(PROC));
#endif
  ProcReleaseParent((Proc802B0BB8 *)MENU);
  ((MenuProc *)MENU)->W.STATE = 0;
  PROC->W.MENU = (Proc802B0BB8 *)MENU;
  PROC->W.SUBMENU = (Proc802B0BB8 *)MENU;
}
#pragma pop

/* tu file BasesPreload */
#pragma push
#ifdef PORT_GAME_SDK
char *strcpy(char *, const char *);
#endif
#ifdef __MWERKS__
void BasesPicturesPreload(void);
#else
PORT_C_BEGIN
void BasesPicturesPreload(void);
PORT_C_END
#endif
PORT_C_BEGIN
void *BasesRectsGetPath(void);
PORT_C_END

#pragma force_active on
// loads the textures and pictures of the base ahead, and what the shops have on this difficulty
void BasesPreload(void) {
  char SHOP_PATH[0x48];

  BasesPicturesPreload();
  CachePreload(BasesRectsGetPath());
  switch (lbl_8033A708.DIFFICULTY) {
  case DIFFICULTY_NORMAL:
  case DIFFICULTY_EASY:
    strcpy(SHOP_PATH, "shop/shopitem_n.bin");
    break;
  case DIFFICULTY_HARD:
    strcpy(SHOP_PATH, "shop/shopitem_h.bin");
    break;
  case DIFFICULTY_MANIAC:
    strcpy(SHOP_PATH, "shop/shopitem_m.bin");
    break;
  }
  CachePreload(SHOP_PATH);
}
#pragma pop

/* tu file BasesWaitLoaded */
#pragma push
#ifdef __MWERKS__
s32 BasesPicturesAreReady(void);
#else
PORT_C_BEGIN
u8 BasesPicturesAreReady(void);
PORT_C_END
#endif

#ifdef __MWERKS__
void BasesPicturesLoad(void);
#else
PORT_C_BEGIN
void BasesPicturesLoad(void);
PORT_C_END
#endif

#pragma force_active on
// waits for them
void BasesWaitLoaded(BasesMainProc *PROC) {
  char SHOP_PATH[0x40];

  switch (lbl_8033A708.DIFFICULTY) {
  case DIFFICULTY_NORMAL:
  case DIFFICULTY_EASY:
    strcpy(SHOP_PATH, "shop/shopitem_n.bin");
    break;
  case DIFFICULTY_HARD:
    strcpy(SHOP_PATH, "shop/shopitem_h.bin");
    break;
  case DIFFICULTY_MANIAC:
    strcpy(SHOP_PATH, "shop/shopitem_m.bin");
    break;
  }
  if (BasesPicturesAreReady() != 0) {
    if (!CacheIsReady((char *)BasesRectsGetPath()) || !CacheIsReady(SHOP_PATH)) {
      return;
    }
    BasesPicturesLoad();
    PROC->W.MODULE = (struct Hdr80375060 *)ModuleLoad((const char *)BasesRectsGetPath());
    PROC->W.SHOP_MODULE = (struct Hdr80375060 *)ModuleLoad(SHOP_PATH);
    ProcWake(PROC_OF(PROC));
  }
}
#pragma pop

/* tu file BasesShow */
#pragma push
#include "game/system/database_tables.h"
#pragma cplusplus on
#include "game/bases/help_line.h"
extern "C" {
#ifdef __MWERKS__
Tbl803754A4 *BMGetChapterData(void *STATE);
void RectSet(void *RECT, u8 LAYER, f32 DEPTH);
#else
#include "game/event/rect_record.h"
void RectSet(T_80109490 *RECT, u8 LAYER, f32 DEPTH);
#endif
#ifdef PORT_GAME_SDK
u32 strlen(const char *);
#endif
}

#pragma opt_common_subs off
#pragma force_active on
// opens the base: the chapter's picture of it behind everything, the help line and the music
extern "C" void BasesShow(BasesMainProc *PROC) {
#ifdef __MWERKS__
  V8029DD78 *LINE;
  struct V8029C298 *HELP;
#endif

  {
    void *PICTURE = PORT_BPTR(void, BMGetChapterData(&lbl_8033A708)->BASE_PICTURE);
    if (PROC->W.RECT.RECT_KEY != NULL) {
      RectKill((char *)PROC->W.RECT.RECT_KEY);
    }
    if (PICTURE != NULL) {
      PROC->W.RECT.RECT_KEY = (char *)PICTURE;
#ifdef __MWERKS__
      RectSet(RectOpen((sptr)PICTURE, PROC), 2, (90.0f));
#else
      RectSet(static_cast<T_80109490 *>(RectOpen((sptr)PICTURE, PROC)), 2, 90.0f);
#endif
    }
  }
#ifdef __MWERKS__
  LINE = (V8029DD78 *)__nw__FUl(sizeof(V8029DD78));
  if (LINE != NULL) {
    init_help_line(LINE, 0x64);
  }
  LINE->ID = HELP_LINE_ID;
  LINE->ALIGN = LABEL_CENTER;
  StrAssignChars(&LINE->LABEL, (sptr)(""), strlen(""));
  LINE->DRAW_FLAGS |= 0x10;
  LINE->STYLE = 1;
  WindowAdd(BASES_LIST_OF(PROC), LINE);
  HELP = WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0);
  if (HELP != NULL) {
    set_window_message(HELP, "MESS_COMMON_HELP01");
  }
#else
  BasesListProc *OWNER = BASES_LIST_OF(PROC);
  BasesHelpWindow *WINDOW = new BasesHelpWindow(0x64, 1.0f);
  if (WINDOW != NULL) {
    WindowAdd(OWNER, WINDOW);
    WINDOW->set_label("MESS_COMMON_HELP01");
  }
#endif
  lbl_803753B0 &= ~EVENT_SKIPPED;
  ProcEndByName("E_BasesToken");
  lbl_80375D90 = 0;
  if (!(lbl_803753B0 & EVENT_SUSPENDED)) {
    ENVSilentOn(0);
    BGMPlayIn(0, "BGM_SELECT1", 0x64, 1);
  }
}
#pragma pop

/* tu file BasesOpenMenuAtExp */
#pragma push
#ifdef __MWERKS__
extern void *lbl_8029DE84[3];
extern void *lbl_8029E1CC[41];
extern void *lbl_8029E270[20];
extern void *lbl_8029E2C0[20];
PORT_C_BEGIN
extern s8 lbl_803763A0;
extern void *lbl_803763A4;
extern s8 lbl_803763A8;
extern void *lbl_803763AC;
PORT_C_END

static inline void educate_menu_font(BasesMenu *MODEL) {
  menu_base(MODEL);
  MODEL->ITEMS = (struct Item8028E4B4 *const *)lbl_8029DE84;
  MODEL->DISPATCH = VTABLE_ADDRESS_8028EBE0(__vt__9V8029C13C);
  MODEL->X = 0;
  MODEL->Y = 0;
  MODEL->WIDTH = 0x80;
  MODEL->HEIGHT = 0;
  MODEL->MARGIN_X = 2;
  MODEL->MARGIN_Y = 0xC;
  MODEL->SHIFT_X = 0x10;
  MODEL->SHIFT_Y = 0;
  MODEL->DEPTH = (0.0f);
  MODEL->ROW_HEIGHT = 0x20;
  MODEL->FADE = 4;
}
static inline void init_educate_menu(BasesMenu *MODEL) {
  educate_menu_font(MODEL);
  MODEL->DISPATCH = lbl_8029E1CC;
}
#endif

#pragma force_active on
// opens the menu with the cursor on growth and the small menu beside it, for the way back from a promotion
void BasesOpenMenuAtExp(BasesMainProc *PROC) {
  extern BasesMenu *BasesMenuNew(void);
  BasesMenu *BASES;
  BasesMenu *EDUCATE;
  MenuProc *BASES_MENU;
  MenuProc *EDUCATE_MENU;

  BASES = BasesMenuNew();
  BASES->DEPTH = (890.0f);
  BASES->FADE = 0;
#ifdef __MWERKS__
  BASES_MENU = (MenuProc *)MenuOpen(BASES, PROC_OF(PROC), 0);
#else
  BASES_MENU = port_open_bases_main(BASES, process_of(PROC));
#endif
  ProcReleaseParent(PROC_OF(BASES_MENU));
  BASES_MENU->W.CURSOR = 1;
  BASES_MENU->W.STATE = 0;
  PROC->W.MENU = PROC_OF(BASES_MENU);
#ifdef __MWERKS__
  if (lbl_803763A0 == 0) {
    lbl_803763A4 = lbl_8029E2C0;
    lbl_803763A0 = 1;
  }
  if (lbl_803763A8 == 0) {
    lbl_803763AC = lbl_8029E270;
    lbl_803763A8 = 1;
  }
  EDUCATE = (BasesMenu *)__nw__FUl(sizeof(*EDUCATE));
  if (EDUCATE != NULL) {
    init_educate_menu(EDUCATE);
  }
#else
  EDUCATE = new Menu8029E1CC();
#endif
  EDUCATE->X = 0x9E;
  EDUCATE->Y = 0x8C;
  EDUCATE->WIDTH = 0x8A;
  EDUCATE->SHIFT_X = 0;
  EDUCATE->DEPTH = (880.0f);
  EDUCATE->FADE = 4;
#ifdef __MWERKS__
  EDUCATE_MENU = (MenuProc *)MenuOpen(EDUCATE, PROC_OF(BASES_MENU), 0);
#else
  EDUCATE_MENU = port_menu_open(EDUCATE, process_of(BASES_MENU), 0);
#endif
  EDUCATE_MENU->W.STATE = 0;
  PROC->W.SUBMENU = PROC_OF(EDUCATE_MENU);
}
#pragma pop

/* tu file BasesPictureGo */
#pragma push
#pragma force_active on
// the picture behind the base moves again
void BasesPictureGo(BasesRectProc *VIEW) {
  if (VIEW->W.RECT_KEY != NULL) {
    ProcUnhold((Proc802B0BB8 *)RectFind(VIEW->W.RECT_KEY));
  }
}
#pragma pop

/* tu file BasesPictureStop */
#pragma push
#pragma force_active on
// the picture behind the base stands still
void BasesPictureStop(BasesRectProc *VIEW) {
  if (VIEW->W.RECT_KEY != NULL) {
    ProcHold((Proc802B0BB8 *)RectFind(VIEW->W.RECT_KEY));
  }
}
#pragma pop

/* tu file BasesSetPicture */
#pragma push
#pragma force_active on
// puts another picture behind a screen of the base, none for NULL
void BasesSetPicture(BasesRectProc *VIEW, char *KEY, f32 DEPTH) {
  if (VIEW->W.RECT_KEY) {
    RectKill(VIEW->W.RECT_KEY);
  }
  if (KEY != NULL) {
    VIEW->W.RECT_KEY = KEY;
#ifdef __MWERKS__
    (*(void (*)(void *, f32, s32))&(*(void (*)(void *, f32, s32))&RectSet))(RectOpen((sptr)KEY, VIEW), DEPTH, 2);
#else
    RectSet(static_cast<T_80109490 *>(RectOpen((sptr)KEY, VIEW)), 2, DEPTH);
#endif
  }
}
#pragma pop

/* tu file BasesRectDestroy */
#pragma push
#ifdef __MWERKS__
M2C_UNK __dl__FPv(s32);
#endif

#pragma force_active on
// destroys the windows of a screen with a picture
sptr BasesRectDestroy(sptr PROC, s16 DELETES) {
  if (PROC != 0) {
#ifdef __MWERKS__
    WindowListDestroy((void *)PROC, 0);
#else
    port_bases_release((void *)PROC, 0);
#endif
    if (DELETES > 0) {
#ifdef __MWERKS__
      __dl__FPv(PROC);
#else
      __dl__FPv((void *)PROC);
#endif
    }
  }
  return PROC;
}
#pragma pop

/* tu file BasesRectInit */
#pragma push
#pragma force_active on
// a screen with a picture starts without windows and without the picture
BasesRectProc *BasesRectInit(BasesRectProc *VIEW) {
  WindowListInit(BASES_LIST_OF(VIEW));
  VIEW->W.RECT_KEY = 0;
  return VIEW;
}
#pragma pop

/* tu file EducateMenuDestroy */
#pragma push
#pragma force_active on
// destroys the small menu
void *EducateMenuDestroy(void *OBJECT, s16 DELETES) {
#ifdef __MWERKS__
  if (OBJECT != NULL) {
    ((MenuFontNative *)OBJECT)->DISPATCH = lbl_8029E1CC;
    if (OBJECT != NULL) {
      ((MenuFontNative *)OBJECT)->DISPATCH = VTABLE_ADDRESS_8028EBE0(__vt__9V8029C13C);
    }
    if (DELETES > 0) {
      (*(void (*)(void *))&(*(void (*)(void *))&__dl__FPv))(OBJECT);
    }
  }
#else
  Menu8029C13C *MODEL = static_cast<Menu8029C13C *>(OBJECT);
  if (MODEL != NULL) {
    if (DELETES > 0) delete MODEL;
    else MODEL->~Menu8029C13C();
  }
#endif
  return OBJECT;
}
#pragma pop

/* tu file EducateMenuOpened */
#pragma push
#pragma force_active on
// the small menu opens, the help line says how to go back
PORT_C_ENTRY void EducateMenuOpened(void) {
  struct V8029C298 *HELP;

  FrameMenuOpened();
  // the main bases process is found by its script and is a bases list process
  HELP = WindowFind(BASES_LIST_OF(PROC_VIEW_OF(BasesMainProc, ProcFind(lbl_8029DEAC))), HELP_LINE_ID, 0);
  if (HELP) {
    set_window_message(HELP, "MESS_COMMON_HELP02");
  }
}
#pragma pop

/* tu file EducateMenuClosed */
#pragma push
PORT_C_ENTRY void FrameMenuClosed(void *CLOSED, void *PROC);

#pragma force_active on
// the small menu has closed
#ifdef __MWERKS__
void EducateMenuClosed(void *MODEL, void *MENU) {
#else
PORT_C_ENTRY void EducateMenuClosed(Menu8029C13C *MODEL, MenuProc *MENU) {
#endif
  // the main bases process is found by its script and is a bases list process
  struct V8029C298 *HELP = WindowFind(BASES_LIST_OF(PROC_VIEW_OF(BasesMainProc, ProcFind(lbl_8029DEAC))), HELP_LINE_ID, 0);
  if (HELP != NULL) {
    set_window_message(HELP, "MESS_COMMON_HELP01");
  }
  FrameMenuClosed(MODEL, MENU);
}
#pragma pop

/* tu file EducateSkillsLabel */
#pragma push
#ifdef __MWERKS__
#define BASES_LABEL void
#define BASES_LABEL_TEXT(KEY) MessageGet(KEY)
#else
#define BASES_LABEL char *
#define BASES_LABEL_TEXT(KEY) return MessageGet(KEY)
#endif

#pragma force_active on
// the entry "skills" of the small menu: its label, its help and what it does
BASES_LABEL EducateSkillsLabel(void) {
  BASES_LABEL_TEXT("MMM_EDIT_SKL");
}
#pragma pop

/* tu file EducateSkillsHelp */
#pragma push
#pragma force_active on
char *EducateSkillsHelp(void) {
  return "MH_BSKILL";
}
#pragma pop

/* tu file EducateSkillsPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 EducateSkillsPick(struct Item8029E270 *ITEM, Proc802B0BB8 *MENU) {
  void *BASES;
  lbl_802F99A8.MODE = EDUCATE_SKILLS;
  BASES = ProcFind(lbl_8029DEAC);
  ((BasesMainProc *)BASES)->W.SUBMENU = MENU;
  ProcGoto((Proc802B0BB8 *)BASES, BASES_AT_EDUCATE);
  return MENU_SOUND_SELECT;
}
#pragma pop

/* tu file EducateExpLabel */
#pragma push
#pragma force_active on
// the entry "bonus exp" of the small menu
BASES_LABEL EducateExpLabel(void) {
  BASES_LABEL_TEXT("MMM_ASSIGN_EXP");
}
#pragma pop

/* tu file EducateExpHelp */
#pragma push
#pragma force_active on
char *EducateExpHelp(void) {
  return "MH_BEXP";
}
#pragma pop

/* tu file EducateExpPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 EducateExpPick(struct Item8029E2C0 *ITEM, Proc802B0BB8 *MENU) {
  void *BASES;
  lbl_802F99A8.MODE = EDUCATE_EXP;
  BASES = ProcFind(lbl_8029DEAC);
  ((BasesMainProc *)BASES)->W.SUBMENU = MENU;
  ProcGoto((Proc802B0BB8 *)BASES, BASES_AT_EDUCATE);
  return MENU_SOUND_SELECT;
}
#pragma pop

/* tu file BasesMenuDestroy */
#pragma push
#pragma force_active on
// destroys the menu of the base
#ifdef __MWERKS__
void *BasesMenuDestroy(void *OBJECT, s16 DELETES) {
#else
PORT_C_ENTRY void *BasesMenuDestroy(Menu8029C13C *OBJECT, s16 DELETES) {
#endif
#ifdef __MWERKS__
  if (OBJECT != NULL) {
    ((MenuFontNative *)OBJECT)->DISPATCH = lbl_8029E310;
    if (OBJECT != NULL) {
      ((MenuFontNative *)OBJECT)->DISPATCH = VTABLE_ADDRESS_8028E1BC(lbl_8029BFA4);
      if (OBJECT != NULL) {
        ((MenuFontNative *)OBJECT)->DISPATCH = VTABLE_ADDRESS_8028EBE0(__vt__9V8029C13C);
      }
    }
    if (DELETES > 0) {
      (*(void (*)(void *))&(*(void (*)(void *))&__dl__FPv))(OBJECT);
    }
  }
#else
  Menu8029C13C *MODEL = static_cast<Menu8029C13C *>(OBJECT);
  if (MODEL != NULL) {
    if (DELETES > 0) delete MODEL;
    else MODEL->~Menu8029C13C();
  }
#endif
  return OBJECT;
}
#pragma pop

/* tu file BasesMenuPressB */
#pragma push
#include "game/proto/help_window.h"

#pragma force_active on
// b in the menu closes an open help window, else it asks whether to leave
PORT_C_ENTRY s32 BasesMenuPressB(void) {
  if ((u8)HelpIsOpen(&lbl_8033AD68)) {
    return MENU_HELP_CLOSE;
  }
  ProcGoto(ProcFind(lbl_8029DEAC), BASES_AT_ASK_EXIT);
  return MENU_SOUND_CANCEL;
}
#pragma pop

/* tu file BasesMenuButtons */
#pragma push
#pragma cplusplus on
#include "game/proto/prompt.h"
#include "game/menu/menu_item_at.h"
// the slots of an item and of a menu model that the buttons call, see menu_model.h
struct ItemButtons {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void press_a(MenuProc *MENU, MenuItemProc *ENTRY);
  virtual void press_x(MenuProc *MENU, MenuItemProc *ENTRY);
  virtual void press_z(MenuProc *MENU, MenuItemProc *ENTRY);
  virtual void v12();
  virtual void idle(MenuProc *MENU, MenuItemProc *ENTRY);
};
struct MenuButtons {
  u8 PAD[4];
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void press_b(MenuProc *MENU, MenuItemProc *ENTRY);
  virtual void press_y(MenuProc *MENU, MenuItemProc *ENTRY);
};

// while an event plays the pad belongs to its script
static inline bool event_has_input(void) {
  return (lbl_803753B0 & EVENT_SUSPENDED) && !(lbl_803753B0 & EVENT_PLAYER_PAD);
}

#pragma force_active on
// the buttons of the menu. start does what b does, and with the help window open neither a nor start does anything
extern "C" void BasesMenuButtons(void *MODEL, MenuProc *MENU) {
  MenuItemProc *ENTRY;
  u32 PRESSED;

  ENTRY = MENU_ITEM_AT(MENU, MENU->W.CURSOR);
  if (event_has_input()) {
    ((ItemButtons *)ENTRY->W.HANDLER)->idle(MENU, ENTRY);
    return;
  }
  PRESSED = PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held);
  if ((PRESSED & PAD_KEY_A) && !(u8)HelpIsOpen(&lbl_8033AD68)) {
    ((ItemButtons *)ENTRY->W.HANDLER)->press_a(MENU, ENTRY);
  } else if (PRESSED & PAD_KEY_B) {
    ((MenuButtons *)MENU->W.MENU)->press_b(MENU, ENTRY);
  } else if (PRESSED & PAD_KEY_X) {
    ((ItemButtons *)ENTRY->W.HANDLER)->press_x(MENU, ENTRY);
  } else if (PRESSED & PAD_KEY_Y) {
    ((MenuButtons *)MENU->W.MENU)->press_y(MENU, ENTRY);
  } else if (PRESSED & PAD_KEY_Z) {
    ((ItemButtons *)ENTRY->W.HANDLER)->press_z(MENU, ENTRY);
  } else if ((PRESSED & PAD_KEY_START) && !(u8)HelpIsOpen(&lbl_8033AD68)) {
    ((MenuButtons *)MENU->W.MENU)->press_b(MENU, ENTRY);
  } else {
    ((ItemButtons *)ENTRY->W.HANDLER)->idle(MENU, ENTRY);
  }
}
#pragma pop

/* tu file BasesReadyLabel */
#pragma push
#pragma force_active on
// the entry that leaves the base for the battle
BASES_LABEL BasesReadyLabel(void) {
  BASES_LABEL_TEXT("MMM_READY");
}
#pragma pop

/* tu file BasesReadyHelp */
#pragma push
#pragma force_active on
char *BasesReadyHelp(void) {
  return "MH_BFIN";
}
#pragma pop

/* tu file BasesReadyPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 BasesReadyPick(struct Item8029E3B4 *ITEM, Proc802B0BB8 *MENU) {
  void *BASES = ProcFind(lbl_8029DEAC);
  ((BasesMainProc *)BASES)->W.SUBMENU = MENU;
  ProcGoto((Proc802B0BB8 *)BASES, BASES_AT_ASK_EXIT);
  return MENU_SOUND_SELECT;
}
#pragma pop

/* tu file BasesSaveLabel */
#pragma push
#pragma force_active on
// the entry "save"
BASES_LABEL BasesSaveLabel(void) {
  BASES_LABEL_TEXT("MMM_SAVE");
}
#pragma pop

/* tu file BasesSaveHelp */
#pragma push
#pragma force_active on
char *BasesSaveHelp(void) {
  return "MH_BSAVE";
}
#pragma pop

/* tu file BasesSaveState */
#pragma push
#pragma force_active on
// grey when the game was started without a memory card
PORT_C_ENTRY u8 BasesSaveState(void) {
  u8 CAN_SAVE = SystemIsValid(&SYSTEM_RECORD);
  s32 STATE = MENU_ITEM_GREY;

  if (CAN_SAVE) {
    STATE = MENU_ITEM_NORMAL;
  }
  return STATE;
}
#pragma pop

/* tu file BasesSavePick */
#pragma push
#pragma cplusplus on
#pragma opt_propagation off

// a menu model, whose slots 21 and 22 are its place on the screen
struct MenuPlace {
  u8 PAD[4];
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual void v18();
  virtual void v19();
  virtual void v20();
  virtual s16 x();
  virtual s16 y();
};

extern "C" {
#ifdef __MWERKS__
void PopupHelpOpen(f32 X, f32 Y, char *KEY, void *PARENT);
#else
void PopupHelpOpen(char *KEY, void *PARENT, f32 X, f32 Y);
#endif

#pragma push
#pragma force_active on
#ifdef __MWERKS__
s32 BasesSavePick(struct Item8029E404 *ITEM, MenuProc *OWNER, MenuItemProc *ENTRY) {
  if (ENTRY->W.STATE == MENU_ITEM_GREY) {
    MenuProc *MENU = OWNER;
    s16 PLACE_X = ((MenuPlace *)MENU->W.MENU)->x();
    f32 X;
    f32 Y;
    s16 PLACE_Y;
    X = PLACE_X + ENTRY->W.X;
    PLACE_Y = ((MenuPlace *)MENU->W.MENU)->y();
    Y = PLACE_Y + ENTRY->W.Y;
    PopupHelpOpen(X, Y, (char *)((uptr)"MH_MC_CERTITY_NG"), MENU);
#else
s32 BasesSavePick(struct Item8029E404 *ITEM, MenuProc *OWNER, MenuItemProc *ENTRY) {
  if (ENTRY->W.STATE == MENU_ITEM_GREY) {
    PopupHelpOpen((char *)"MH_MC_CERTITY_NG", OWNER, OWNER->W.MODEL->v21() + ENTRY->W.X, OWNER->W.MODEL->v22() + ENTRY->W.Y);
#endif
    return 0;
  } else {
    Proc802B0BB8 *BASES = ProcFind(lbl_8029DEAC);
    PROC_VIEW_OF(BasesMainProc, BASES)->W.SUBMENU = (Proc802B0BB8 *)OWNER;
    ProcGoto(BASES, BASES_AT_SAVE);
    return MENU_SOUND_SELECT;
  }
}
#pragma pop
}
#pragma pop

/* tu file BasesOutfitLabel */
/* tu file BasesOutfitHelp */
/* tu file BasesOutfitPick */
/* tu file BasesEducateLabel */
/* tu file BasesEducateHelp */
/* tu file BasesEducatePick */
/* tu file BasesInfoLabel */
/* tu file BasesInfoHelp */
/* tu file BasesInfoState */
/* tu file BasesInfoDraw */
/* tu file BasesInfoPick */
/* tu file BasesSupportLabel */
/* tu file BasesSupportHelp */
/* tu file BasesSupportDraw */
/* tu file BasesSupportPick */
#pragma push
/* tu file BasesOutfitLabel */
#pragma push
#pragma force_active on
// the entry "outfit"
BASES_LABEL BasesOutfitLabel(void) {
  BASES_LABEL_TEXT("MMM_OUTFIT");
}
#pragma pop

/* tu file BasesOutfitHelp */
#pragma push
#pragma force_active on
char *BasesOutfitHelp(void) {
  return "MH_BPREP";
}
#pragma pop

/* tu file BasesOutfitPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 BasesOutfitPick(struct Item8029E454 *ITEM, Proc802B0BB8 *MENU, MenuItemProc *ENTRY) {
  void *BASES;
  if (ENTRY->W.STATE == MENU_ITEM_GREY) {
    return 0;
  }
  BASES = ProcFind(lbl_8029DEAC);
  ((BasesMainProc *)BASES)->W.SUBMENU = MENU;
  ProcGoto((Proc802B0BB8 *)BASES, BASES_AT_OUTFIT);
  return MENU_SOUND_SELECT;
}
#pragma pop

/* tu file BasesEducateLabel */
#pragma push
#pragma force_active on
// the entry "growth", which opens the small menu
BASES_LABEL BasesEducateLabel(void) {
  BASES_LABEL_TEXT("MMM_EDUCATE");
}
#pragma pop

/* tu file BasesEducateHelp */
#pragma push
#pragma force_active on
char *BasesEducateHelp(void) {
  return "MH_BGROW";
}
#pragma pop

/* tu file BasesEducatePick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 BasesEducatePick(struct Item8029E4A4 *ITEM, Proc802B0BB8 *MENU, MenuItemProc *ENTRY) {
  BasesMenu *EDUCATE;

  if (ENTRY->W.STATE == MENU_ITEM_GREY) {
    return 0;
  }
#ifdef __MWERKS__
  if (lbl_803763A0 == 0) {
    lbl_803763A4 = lbl_8029E2C0;
    lbl_803763A0 = 1;
  }
  if (lbl_803763A8 == 0) {
    lbl_803763AC = lbl_8029E270;
    lbl_803763A8 = 1;
  }
  EDUCATE = (BasesMenu *)(*(void *(*)(u32 SIZE))&(*(void *(*)(u32 SIZE))&__nw__FUl))(sizeof(*EDUCATE));
  if (EDUCATE != NULL) {
    init_educate_menu(EDUCATE);
  }
#else
  EDUCATE = new Menu8029E1CC();
#endif
  EDUCATE->X = 0x9E;
  EDUCATE->Y = 0xB5;
  EDUCATE->WIDTH = 0x8A;
  EDUCATE->SHIFT_X = 0;
  EDUCATE->DEPTH = (880.0f);
  EDUCATE->FADE = 4;
#ifdef __MWERKS__
  MenuOpen(EDUCATE, MENU, 0);
#else
  port_menu_open(EDUCATE, MENU, 0);
#endif
  return MENU_SOUND_SELECT;
}
#pragma pop

/* tu file BasesInfoLabel */
#pragma push
#pragma force_active on
// the entry "info", the conversations of the base
BASES_LABEL BasesInfoLabel(void) {
  BASES_LABEL_TEXT("MMM_CONVERSATION");
}
#pragma pop

/* tu file BasesInfoHelp */
#pragma push
#pragma force_active on
char *BasesInfoHelp(void) {
  return "MH_BCONV";
}
#pragma pop

/* tu file BasesInfoState */
#pragma push
#pragma force_active on
// grey without a conversation that is new, not there at all once the units are on the map
PORT_C_ENTRY u8 BasesInfoState(void *ITEM) {
  u8 HAS_NEW;
  s32 STATE;
  if (lbl_8033A708.DEPLOYED != 0) {
    return MENU_ITEM_HIDDEN;
  }
  HAS_NEW = InfoHasNew();
  ((Item8029E4F4 *)ITEM)->AVAILABLE = HAS_NEW;
  STATE = MENU_ITEM_GREY;
  if (HAS_NEW) {
    STATE = MENU_ITEM_NORMAL;
  }
  return STATE;
}
#pragma pop

/* tu file BasesInfoDraw */
#pragma push
#pragma cplusplus on
#include "game/proto/Prim2D.h"
// the slots of an item that draw its text, see menu_model.h
struct ItemText {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual char *text(MenuItemProc *ENTRY);
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void before_text();
  // of the entry for the conversations: one of them is new
  u8 HAS_NEW;
};
extern "C" {
void MenuPlateDraw(s16 X, s16 Y, u8 SELECTED, u16 FLAGS);
}

#pragma force_active on
// draws the entry on its plate, with a pulsing green text while there is a new conversation
extern "C" void BasesInfoDraw(ItemText *ITEM, void *MENU, MenuItemProc *ENTRY) {
  s32 TEXT_X;
  s32 TEXT_Y;
  f32 X;
  f32 Y;

  ITEM->before_text();
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth((-0.200000003f));
  Gfx2DStateEnd();
  TEXT_X = (0x9A - TextWidth(((ItemText *)ENTRY->W.HANDLER)->text(ENTRY), -1, (1.0f))) >> 1;
  TEXT_Y = (0x24 - TextLineHeight(-1, (1.0f))) >> 1;
  X = ENTRY->W.X;
  Y = ENTRY->W.Y;
  Gfx2DBeginDraw(6);
  Gfx2DSetTextPosition(X + TEXT_X, Y + TEXT_Y);
  if (ENTRY->W.STATE == MENU_ITEM_GREY) {
    Gfx2DSetGXColor(*TextColorGet(TEXT_GREY));
  } else if (ITEM->HAS_NEW) {
    Gfx2DSetGXColor(*TextColorGet(TEXT_GREEN_PULSING));
    Gfx2DSetShadow(1, (2.0f));
  } else {
    Gfx2DSetShadow(1, (2.0f));
  }
  Gfx2DSetText(((ItemText *)ENTRY->W.HANDLER)->text(ENTRY));
  Gfx2DEndDraw();
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(0.100000001f);
  Gfx2DStateEnd();
  MenuPlateDraw(X, Y, ENTRY->W.SELECTED, 0x10);
}
#pragma pop

/* tu file BasesInfoPick */
#pragma push
#pragma force_active on
s32 BasesInfoPick(void *ITEM, MenuProc *MENU, MenuItemProc *ENTRY) {
  void *BASES;
  if (ENTRY->W.STATE == MENU_ITEM_GREY) {
#ifdef __MWERKS__
    s32 X = MENU->W.X + ENTRY->W.X;
    s32 Y = MENU->W.Y + ENTRY->W.Y;
    PopupHelpOpen(X, Y, "MH_INFO_NG", MENU);
#else
    PopupHelpOpen((char *)"MH_INFO_NG", MENU, MENU->W.X + ENTRY->W.X, MENU->W.Y + ENTRY->W.Y);
#endif
    return 0;
  }
  BASES = ProcFind(lbl_8029DEAC);
  ((BasesMainProc *)BASES)->W.SUBMENU = (Proc802B0BB8 *)MENU;
  ProcGoto((Proc802B0BB8 *)BASES, BASES_AT_INFO);
  return MENU_SOUND_SELECT;
}
#pragma pop

/* tu file BasesSupportLabel */
#pragma push
#pragma force_active on
// the entry "support"
BASES_LABEL BasesSupportLabel(void) {
  BASES_LABEL_TEXT("MMM_BYELL");
}
#undef BASES_LABEL_TEXT
#undef BASES_LABEL
#pragma pop

/* tu file BasesSupportHelp */
#pragma push
#pragma force_active on
char *BasesSupportHelp(void) {
  return "MH_BSUP";
}
#pragma pop

/* tu file BasesSupportDraw */
#pragma push
#pragma cplusplus on
extern "C" {
u8 SupportTalkIsDue(void);
}

#pragma force_active on
// draws the entry on its plate, with a pulsing green text while two units can support
extern "C" void BasesSupportDraw(ItemText *ITEM, void *MENU, MenuItemProc *ENTRY) {
  s32 TEXT_X;
  s32 TEXT_Y;
  f32 X;
  f32 Y;

  ITEM->before_text();
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth((-0.200000003f));
  Gfx2DStateEnd();
  TEXT_X = (0x9A - TextWidth(((ItemText *)ENTRY->W.HANDLER)->text(ENTRY), -1, (1.0f))) >> 1;
  TEXT_Y = (0x24 - TextLineHeight(-1, (1.0f))) >> 1;
  X = ENTRY->W.X;
  Y = ENTRY->W.Y;
  Gfx2DBeginDraw(6);
  Gfx2DSetTextPosition(X + TEXT_X, Y + TEXT_Y);
  if (ENTRY->W.STATE == MENU_ITEM_GREY) {
    Gfx2DSetGXColor(*TextColorGet(TEXT_GREY));
  } else if (SupportTalkIsDue()) {
    Gfx2DSetGXColor(*TextColorGet(TEXT_GREEN_PULSING));
    Gfx2DSetShadow(1, (2.0f));
  } else {
    Gfx2DSetShadow(1, (2.0f));
  }
  Gfx2DSetText(((ItemText *)ENTRY->W.HANDLER)->text(ENTRY));
  Gfx2DEndDraw();
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(0.100000001f);
  Gfx2DStateEnd();
  MenuPlateDraw(X, Y, ENTRY->W.SELECTED, 0x10);
}
#pragma pop

/* tu file BasesSupportPick */
#pragma push
#pragma force_active on
s32 BasesSupportPick(struct Item8029E544 *ITEM, MenuProc *MENU, MenuItemProc *ENTRY) {
  void *BASES;
  if (ENTRY->W.STATE == MENU_ITEM_GREY) {
#ifdef __MWERKS__
    s32 X = MENU->W.X + ENTRY->W.X;
    s32 Y = MENU->W.Y + ENTRY->W.Y;
    PopupHelpOpen(X, Y, "MH_YELL_NG", MENU);
#else
    PopupHelpOpen((char *)"MH_YELL_NG", MENU, MENU->W.X + ENTRY->W.X, MENU->W.Y + ENTRY->W.Y);
#endif
    return 0;
  }
  BASES = ProcFind(lbl_8029DEAC);
  ((BasesMainProc *)BASES)->W.SUBMENU = (Proc802B0BB8 *)MENU;
  ProcGoto((Proc802B0BB8 *)BASES, BASES_AT_SUPPORT);
  return MENU_SOUND_SELECT;
}
#pragma pop
#pragma pop

// event tables of this tu, in address order. they own the pool strings they point at
PORT_C_BEGIN
void WindowsDraw(BasesListProc *arg0);
PORT_C_END

#ifdef __MWERKS__
void FrameMenuDraw(void *P, s32 arg1);
void FrameMenuShiftItems(void *A0, MenuProc *A1);
void FrameMenuDrawCursor(void *arg0, void *arg1);

void FrameMenuTransform(void *arg0, void *arg1);

void FrameMenuItemDrawCentred(void *arg0, void *arg1, void *arg2);
#else
PORT_C_BEGIN
#include "game/menu/window_slots.h"
PORT_C_END
#endif

#ifdef __MWERKS__
void PlateMenuDraw(void *arg0);
#else
PORT_C_BEGIN
extern char PlateMenuDraw[];
PORT_C_END
#endif

#ifdef __MWERKS__
void PlateMenuItemDraw(void *arg0, void *arg1, void *arg2);
#else
PORT_C_BEGIN
extern char PlateMenuItemDraw[];
PORT_C_END
#endif

#pragma push
#pragma force_active on
// only there so that others can see that the base is opening. it ends when the base is up
PORT_SECTION(".data") ProcWord lbl_8029DE70[5] = {
  0x00002003, (ProcWord)"E_BasesToken",
  0x00001007,
  0x0000100B,
  0x00000000
};
#ifdef __MWERKS__
PORT_SECTION(".data") void * lbl_8029DE84[3] = {(void *)&lbl_803763A4, (void *)&lbl_803763AC, (void *)0x00000000};
PORT_SECTION(".data") void * lbl_8029DE90[7] = {(void *)&lbl_803763D0, (void *)&lbl_803763C8, (void *)&lbl_803763B4, (void *)&lbl_803763BC, (void *)&lbl_803763D8, (void *)&lbl_803763E0, (void *)0x00000000};
#endif
// the base. the first commands load and fade in, then each label of BasesLabel holds the menu, opens a screen and brings the
// base back
PORT_SECTION(".data") ProcWord lbl_8029DEAC[169] = {
  0x00002003, (ProcWord)"BasesProc",
  0x00002004, (ProcWord)&BasesClose,
  0x0000100A,
  0x00012102, 0x00000000,
  0x0000200F, (ProcWord)&BasesPreload,
  0x0000201A, (ProcWord)&BasesWaitLoaded,
  0x00001001,
  0x0000200F, (ProcWord)&BasesShow,
  0x00002005, (ProcWord)&WindowsDraw,
  0x00012011, (ProcWord)&FadeIsBlack,
  0x00022103, 0x000000C8,
  // BASES_AT_FADED_IN
  0x00011001,
  0x0000200F, (ProcWord)&MapViewHold,
  // BASES_AT_MENU
  0x00021001,
  0x0000200F, (ProcWord)&BasesOpenMenu,
  // BASES_AT_WAIT
  0x00031001,
  0x0000201A, (ProcWord)&BasesWaitNop,
  // BASES_AT_EDUCATE
  0x00051001,
  0x0000200F, (ProcWord)&BasesMenuStop,
  0x00032102, 0x000000C8,
  0x00001104,
  0x0000200F, (ProcWord)&BasesOpenEducate,
  // BASES_AT_EDUCATE_CLOSED
  0x00061001,
  0x00022103, 0x000000C8,
  0x0000201A, (ProcWord)&BasesEducateClosed,
  0x0000200F, (ProcWord)&BasesMenuGo,
  0x0003100C,
  // BASES_AT_EXP_AGAIN
  0x00071001,
  0x0000200F, (ProcWord)&BasesMenuStop,
  0x00012102, 0x00000000,
  0x00001104,
  0x0000200F, (ProcWord)&BasesReopenEducate,
  0x0006100C,
  // BASES_AT_SUPPORT
  0x00091001,
  0x0000200F, (ProcWord)&BasesMenuStop,
  0x00032102, 0x000000C8,
  0x00001104,
  0x0000200F, (ProcWord)&BasesOpenSupport,
  0x00022103, 0x000000C8,
  0x0000201A, (ProcWord)&BasesSupportClosed,
  0x0000200F, (ProcWord)&BasesMenuGo,
  0x0003100C,
  // BASES_AT_INFO
  0x000A1001,
  0x0000200F, (ProcWord)&BasesMenuStop,
  0x00032102, 0x000000C8,
  0x00001104,
  0x0000200F, (ProcWord)&BasesOpenInfo,
  0x00022103, 0x000000C8,
  0x0000201A, (ProcWord)&BasesInfoClosed,
  0x0000200F, (ProcWord)&BasesMenuGo,
  0x0003100C,
  // BASES_AT_SAVE
  0x000B1001,
  0x0000200F, (ProcWord)&BasesMenuStop,
  0x00032102, 0x000000C8,
  0x00001104,
  0x0000200F, (ProcWord)&BasesOpenSave,
  0x00022103, 0x000000C8,
  0x0000201A, (ProcWord)&BasesSaveClosed,
  0x0000200F, (ProcWord)&BasesMenuGo,
  0x0003100C,
  // BASES_AT_OUTFIT
  0x000D1001,
  0x0000200F, (ProcWord)&BasesMenuStop,
  0x00032102, 0x000000C8,
  0x00001104,
  0x0000200F, (ProcWord)&BasesOpenOutfit,
  // BASES_AT_OUTFIT_CLOSED
  0x000E1001,
  0x00022103, 0x000000C8,
  0x0000201A, (ProcWord)&BasesOutfitClosed,
  0x0000200F, (ProcWord)&BasesMenuGo,
  0x0003100C,
  // BASES_AT_OUTFIT_AGAIN
  0x000F1001,
  0x0000200F, (ProcWord)&BasesMenuStop,
  0x00012102, 0x00000000,
  0x00001104,
  0x0000200F, (ProcWord)&BasesReopenOutfit,
  0x000E100C,
  // BASES_AT_ASK_EXIT
  0x000C1001,
  0x0000200F, (ProcWord)&BasesAskExit,
  0x0000201A, (ProcWord)&BasesTakeExitAnswer,
  0x0003100C,
  // BASES_AT_OPEN_AT_OUTFIT
  0x00101001,
  0x00012102, 0x00000000,
  0x0000200F, (ProcWord)&BasesPreload,
  0x0000201A, (ProcWord)&BasesWaitLoaded,
  0x0000200F, (ProcWord)&BasesShow,
  0x00002005, (ProcWord)&WindowsDraw,
  0x0000200F, (ProcWord)&MapViewHold,
  0x0000200F, (ProcWord)&BasesOpenMenuBehindOutfit,
  0x000F100C,
  // BASES_AT_OPEN_AT_EXP
  0x00081001,
  0x00012102, 0x00000000,
  0x0000200F, (ProcWord)&BasesPreload,
  0x0000201A, (ProcWord)&BasesWaitLoaded,
  0x0000200F, (ProcWord)&BasesShow,
  0x00002005, (ProcWord)&WindowsDraw,
  0x0000200F, (ProcWord)&MapViewHold,
  0x0000200F, (ProcWord)&BasesOpenMenuAtExp,
  0x0007100C,
  // BASES_AT_LEAVE
  0x00111001,
  0x00032102, 0x000000C8,
  0x00001104,
  0x0000200F, (ProcWord)&MapViewRelease,
  0x00000000
};
// the status screen over a screen of the base
PORT_SECTION(".data") ProcWord lbl_8029E150[12] = {
  0x00002003, (ProcWord)"BasesXinfoProc",
  0x54911001,
  0x00002004, (ProcWord)&BasesStatusClosed,
  0x0000100A,
  0x0000200F, (ProcWord)&BasesStatusNop,
  0x0000100A,
  0x0000200F, (ProcWord)&BasesStatusShow,
  0x00000000
};
// the unit list over a screen of the base
PORT_SECTION(".data") ProcWord lbl_8029E180[19] = {
  0x00002003, (ProcWord)"BasesUlistProc",
  0x54911001,
  0x0000200F, (ProcWord)&BasesUnitListSound,
  0x00032102, 0x00000032,
  0x00001104,
  0x0000200F, (ProcWord)&BasesUnitListHideWindows,
  0x0000100A,
  0x0000200F, (ProcWord)&BasesUnitListShow,
  0x0000200F, (ProcWord)&BasesUnitListClosed,
  0x0000100A,
  0x00022103, 0x00000032,
  0x00000000
};
#ifdef __MWERKS__
// the tables of the small menu, its two entries, the menu of the base and its six entries
PORT_SECTION(".data") void * lbl_8029E1CC[41] = {(void *)0x00000000, (void *)0x00000000, (void *)&MenuTitleDefault, (void *)&MenuOpensWithoutCursor, (void *)&FrameMenuDraw, (void *)&EducateMenuOpened, (void *)&EducateMenuClosed, (void *)&FrameMenuShiftItems, (void *)&MenuCancel, (void *)&MenuToggleHelp, (void *)&MenuPressZNop, (void *)&MenuPressStartNop, (void *)&FrameMenuDrawCursor, (void *)&MenuMoveCursor, (void *)&MenuPassLeftRight, (void *)&MenuShowCursorOnInput, (void *)&MenuHandleButtons, (void *)&MenuGetItem, (void *)&FrameMenuMarginX, (void *)&FrameMenuMarginY, (void *)&FrameMenuWidth, (void *)&FrameMenuHeight, (void *)&FrameMenuRowHeight, (void *)&FrameMenuX, (void *)&FrameMenuY, (void *)&FrameMenuOpenTicks, (void *)&FrameMenuCloseTicks, (void *)&FrameMenuDepth, (void *)&MenuOpenSoundDefault, (void *)&MenuCloseSoundDefault, (void *)&MenuCancelSoundDefault, (void *)&MenuErrorSoundDefault, (void *)&FrameMenuSelectSound, (void *)&FrameMenuCursorSound, (void *)&EducateMenuDestroy, (void *)&FrameMenuTransform, (void *)&FrameMenuShiftX, (void *)&FrameMenuShiftY, (void *)&FrameMenuRowCount, (void *)&FrameMenuColumnCount, (void *)&FrameMenuItemWidth};
PORT_SECTION(".data") void * lbl_8029E270[20] = {(void *)0x00000000, (void *)0x00000000, (void *)&MenuItemMessageDefault, (void *)&EducateSkillsLabel, (void *)&EducateSkillsHelp, (void *)&MenuItemHelpMessage, (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&MenuItemStateDefault, (void *)&MenuItemStateAt, (void *)&FrameMenuItemDrawCentred, (void *)&EducateSkillsPick, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&MenuItemLeftRightNop, (void *)&MenuItemIdleNop, (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault, (void *)&FrameMenuItemBegin};
PORT_SECTION(".data") void * lbl_8029E2C0[20] = {(void *)0x00000000, (void *)0x00000000, (void *)&MenuItemMessageDefault, (void *)&EducateExpLabel, (void *)&EducateExpHelp, (void *)&MenuItemHelpMessage, (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&MenuItemStateDefault, (void *)&MenuItemStateAt, (void *)&FrameMenuItemDrawCentred, (void *)&EducateExpPick, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&MenuItemLeftRightNop, (void *)&MenuItemIdleNop, (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault, (void *)&FrameMenuItemBegin};
PORT_SECTION(".data") void * lbl_8029E310[41] = {(void *)0x00000000, (void *)0x00000000, (void *)&MenuTitleDefault, (void *)&MenuOpensWithoutCursor, (void *)&PlateMenuDraw, (void *)&FrameMenuOpened, (void *)&FrameMenuClosed, (void *)&FrameMenuShiftItems, (void *)&BasesMenuPressB, (void *)&MenuToggleHelp, (void *)&MenuPressZNop, (void *)&MenuPressStartNop, (void *)&PlateMenuDrawCursorNop, (void *)&MenuMoveCursor, (void *)&MenuPassLeftRight, (void *)&MenuShowCursorOnInput, (void *)&BasesMenuButtons, (void *)&MenuGetItem, (void *)&FrameMenuMarginX, (void *)&FrameMenuMarginY, (void *)&FrameMenuWidth, (void *)&FrameMenuHeight, (void *)&FrameMenuRowHeight, (void *)&FrameMenuX, (void *)&FrameMenuY, (void *)&FrameMenuOpenTicks, (void *)&FrameMenuCloseTicks, (void *)&FrameMenuDepth, (void *)&MenuOpenSoundDefault, (void *)&MenuCloseSoundDefault, (void *)&MenuCancelSoundDefault, (void *)&MenuErrorSoundDefault, (void *)&FrameMenuSelectSound, (void *)&FrameMenuCursorSound, (void *)&BasesMenuDestroy, (void *)&PlateMenuTransform, (void *)&FrameMenuShiftX, (void *)&FrameMenuShiftY, (void *)&FrameMenuRowCount, (void *)&FrameMenuColumnCount, (void *)&FrameMenuItemWidth};
PORT_SECTION(".data") void * lbl_8029E3B4[20] = {(void *)0x00000000, (void *)0x00000000, (void *)&MenuItemMessageDefault, (void *)&BasesReadyLabel, (void *)&BasesReadyHelp, (void *)&MenuItemHelpMessage, (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&MenuItemStateDefault, (void *)&MenuItemStateAt, (void *)&PlateMenuItemDraw, (void *)&BasesReadyPick, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&MenuItemLeftRightNop, (void *)&MenuItemIdleNop, (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault, (void *)&PlateMenuItemBegin};
PORT_SECTION(".data") void * lbl_8029E404[20] = {(void *)0x00000000, (void *)0x00000000, (void *)&MenuItemMessageDefault, (void *)&BasesSaveLabel, (void *)&BasesSaveHelp, (void *)&MenuItemHelpMessage, (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&BasesSaveState, (void *)&MenuItemStateAt, (void *)&PlateMenuItemDraw, (void *)&BasesSavePick, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&MenuItemLeftRightNop, (void *)&MenuItemIdleNop, (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault, (void *)&PlateMenuItemBegin};
PORT_SECTION(".data") void * lbl_8029E454[20] = {(void *)0x00000000, (void *)0x00000000, (void *)&MenuItemMessageDefault, (void *)&BasesOutfitLabel, (void *)&BasesOutfitHelp, (void *)&MenuItemHelpMessage, (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&MenuItemStateDefault, (void *)&MenuItemStateAt, (void *)&PlateMenuItemDraw, (void *)&BasesOutfitPick, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&MenuItemLeftRightNop, (void *)&MenuItemIdleNop, (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault, (void *)&PlateMenuItemBegin};
PORT_SECTION(".data") void * lbl_8029E4A4[20] = {(void *)0x00000000, (void *)0x00000000, (void *)&MenuItemMessageDefault, (void *)&BasesEducateLabel, (void *)&BasesEducateHelp, (void *)&MenuItemHelpMessage, (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&MenuItemStateDefault, (void *)&MenuItemStateAt, (void *)&PlateMenuItemDraw, (void *)&BasesEducatePick, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&MenuItemLeftRightNop, (void *)&MenuItemIdleNop, (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault, (void *)&PlateMenuItemBegin};
PORT_SECTION(".data") void * lbl_8029E4F4[20] = {(void *)0x00000000, (void *)0x00000000, (void *)&MenuItemMessageDefault, (void *)&BasesInfoLabel, (void *)&BasesInfoHelp, (void *)&MenuItemHelpMessage, (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&BasesInfoState, (void *)&MenuItemStateAt, (void *)&BasesInfoDraw, (void *)&BasesInfoPick, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&MenuItemLeftRightNop, (void *)&MenuItemIdleNop, (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault, (void *)&PlateMenuItemBegin};
PORT_SECTION(".data") void * lbl_8029E544[21] = {(void *)0x00000000, (void *)0x00000000, (void *)&MenuItemMessageDefault, (void *)&BasesSupportLabel, (void *)&BasesSupportHelp, (void *)&MenuItemHelpMessage, (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&MenuItemStateDefault, (void *)&MenuItemStateAt, (void *)&BasesSupportDraw, (void *)&BasesSupportPick, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&MenuItemLeftRightNop, (void *)&MenuItemIdleNop, (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault, (void *)&PlateMenuItemBegin, (void *)0x00000000};
#endif
#pragma pop

#ifndef __MWERKS__
class Item8029E270 : public Item8029C0EC {
public:
  char *v1() MENU_OVERRIDE { return EducateSkillsLabel(); }
  char *v2() MENU_OVERRIDE { return EducateSkillsHelp(); }
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE {
    return EducateSkillsPick(this, process_of(MENU));
  }
};

class Item8029E2C0 : public Item8029C0EC {
public:
  char *v1() MENU_OVERRIDE { return EducateExpLabel(); }
  char *v2() MENU_OVERRIDE { return EducateExpHelp(); }
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE {
    return EducateExpPick(this, process_of(MENU));
  }
};

class Item8029E3B4 : public Item8029BF54 {
public:
  char *v1() MENU_OVERRIDE { return BasesReadyLabel(); }
  char *v2() MENU_OVERRIDE { return BasesReadyHelp(); }
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE {
    return BasesReadyPick(this, process_of(MENU));
  }
};

class Item8029E404 : public Item8029BF54 {
public:
  char *v1() MENU_OVERRIDE { return BasesSaveLabel(); }
  char *v2() MENU_OVERRIDE { return BasesSaveHelp(); }
  s32 v6() MENU_OVERRIDE { return BasesSaveState(); }
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE {
    return BasesSavePick(this, MENU, ITEM);
  }
};

class Item8029E454 : public Item8029BF54 {
public:
  char *v1() MENU_OVERRIDE { return BasesOutfitLabel(); }
  char *v2() MENU_OVERRIDE { return BasesOutfitHelp(); }
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE {
    return BasesOutfitPick(this, process_of(MENU), ITEM);
  }
};

class Item8029E4A4 : public Item8029BF54 {
public:
  char *v1() MENU_OVERRIDE { return BasesEducateLabel(); }
  char *v2() MENU_OVERRIDE { return BasesEducateHelp(); }
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE {
    return BasesEducatePick(this, process_of(MENU), ITEM);
  }
};

char *Item8029E4F4::v1() { return BasesInfoLabel(); }
char *Item8029E4F4::v2() { return BasesInfoHelp(); }
s32 Item8029E4F4::v6() { return BasesInfoState(this); }
s32 Item8029E4F4::v9(MenuProc *MENU, MenuItemProc *ITEM) {
    return BasesInfoPick(this, MENU, ITEM);
  }
class Item8029E544 : public Item8029BF54 {
public:
  char *v1() MENU_OVERRIDE { return BasesSupportLabel(); }
  char *v2() MENU_OVERRIDE { return BasesSupportHelp(); }
  bool highlighted() MENU_OVERRIDE { return SupportTalkIsDue() != 0; }
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE {
    return BasesSupportPick(this, MENU, ITEM);
  }
};

PORT_C_BEGIN
Item8029E270 lbl_803763AC;
Item8029E2C0 lbl_803763A4;
Item8029E3B4 lbl_803763E0;
Item8029E404 lbl_803763D8;
Item8029E454 lbl_803763D0;
Item8029E4A4 lbl_803763C8;
Item8029E4F4 lbl_803763BC;
Item8029E544 lbl_803763B4;
Item8028E4B4 *lbl_8029DE84[3] = {&lbl_803763A4, &lbl_803763AC, NULL};
Item8028E4B4 *lbl_8029DE90[7] = {&lbl_803763D0, &lbl_803763C8, &lbl_803763B4, &lbl_803763BC, &lbl_803763D8, &lbl_803763E0, NULL};
PORT_C_END

s32 Menu8029E310::v6(MenuProc *, MenuItemProc *) { return BasesMenuPressB(); }
void Menu8029E1CC::v3(MenuProc *) { EducateMenuOpened(); }
void Menu8029E1CC::v4(MenuProc *MENU) { EducateMenuClosed(this, MENU); }
#endif
