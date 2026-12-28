#include "m2c/m2c_prelude.h"
#include "game/menu/menu_model_cxx.h"
#include "game/port_wide.h"
#include "game/proto/map_item_menus.h"
#include "game/proto/menu.h"
#include "game/proto/bm_state.h"
#include "game/proto/text_draw.h"
#include "game/proto/menu_base_slots.h"
#include "game/proto/save_functions.h"
#include "game/proto/bases_functions.h"
#include "game/bases/help_line_vtbl.h"
#include "game/map/map_camera_lock.h"
#include "game/map/sally_last_choice.h"
#include "game/menu/menu_window_vtbl.h"
#include "game/float_consts.h"
#include "game/native_vtbl.h"
#include "game/menu/ref_window_vtbl.h"
#include "game/map/map_overlay_vtbl.h"
#include "game/proto/window_find.h"
#ifdef __MWERKS__
#include "game/map/sally_menu_object.h"
PORT_LAYOUT(SallyMenuStorage, PORT_OFFSET(VtObj, vt) == 4 && sizeof(VtObj) == 8)
#else
#ifdef FEPOR_RUNTIME
#include "game/port_runtime.h"
#endif
static void open_sally_menu(Proc802B0BB8 *PARENT);
#endif
#include "game/system/proc_record.h"
#include "game/window_and_item_vtbl.h"
#include "game/visitor_and_preview_vtbl.h"
#include "game/menu/menu_vtables.h"
#include "game/game_new.h"
#include "game/map/sally_jump_work.h"
#include "game/menu/menu_work.h"
#include "game/menu/menu_item_work.h"
#include "game/bases/bases_work.h"
PORT_C_BEGIN
#include "game/proto/proc.h"
#include "game/proto/prompt.h"
#include "game/menu/prompt_menu.h"
#include "game/proto/system_functions.h"
#include "game/proto/text_functions.h"
#include "game/proto/module_release.h"
#include "game/proto/system_functions_apart.h"
#include "game/proto/unit_functions.h"
#include "game/proto/ctrl_info_hide.h"
#include "game/proto/map_functions.h"
#include "game/proto/Prim2D.h"
#include "game/proto/ident_base.h"
#include "game/proto/map_camera.h"
#include "game/proto/map_route.h"
#include "game/proto/unit_action.h"
#include "game/proto/kouho_selector.h"
#include "game/proto/unit_map_model.h"
#include "game/proto/GCamera.h"
#include "game/proto/gx_cache.h"
#include "game/proto/unit_status.h"
#include "game/proto/menu_frames.h"
#include "game/proto/unit_info.h"
#include "game/proto/event_runner.h"
#include "game/proto/map_sight.h"
#include "game/proto/tex_db.h"
#include "game/proto/map_cursor.h"
#include "game/proto/unit_list.h"
#include "game/proto/sound_manager.h"
#include "game/proto/jyokyo.h"
#include "game/proto/outfit.h"
#include "game/proto/config_screen.h"
#include "game/unit/unit_record.h"
#include "game/map/map_grids.h"
#include "game/map/game_state.h"
#include "game/map/mind_record.h"
#include "game/system/pad_record.h"
#include "game/system/game_flags.h"
#include "game/save/system_record.h"
#include "game/menu/help_window_record.h"
#include "game/proto/help_window.h"
#include "game/map/target_list.h"
#include "game/unit/unit_lists.h"
#include "game/proto/menu_functions.h"
#include "game/proto/menu_functions_apart.h"
#include "game/proto/window_list_destroy.h"
PORT_C_END
#include "game/gxcolor.h"
#include "game/vec3.h"
#include "game/map/sally_ids.h"
#pragma cplusplus on
PORT_MW_C_BEGIN
#include "game/proto/menu_providers.h"
PORT_MW_C_END
#include "game/proto/menu_functions.h"
#include "game/proto/menu_functions_apart.h"
#include "game/proto/window_list_destroy.h"
#include "game/proto/menu.h"
#include "game/proto/map_item_menus.h"
#include "game/proto/sally.h"
#include "game/proto/fade.h"
#include "game/map/map_look.h"
#include "game/bases/help_line.h"
#include "game/map/map_overlay.h"
#ifndef __MWERKS__
#include "game/menu/menu_prompts.h"
#endif

#pragma auto_inline off
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
static void tu_pool_strings(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "\202\310\202\265";
  P[5] = "\203v\203\214\203C\203\204\201[";
  P[6] = "\202b\202o";
  P[7] = "Terminate";
  P[8] = "Skip";
  P[9] = "Opened";
  P[10] = "Mine";
  P[11] = "Fragile";
  P[12] = "Unused";
  P[13] = "Torch";
  P[14] = "Shooter";
  P[15] = "Unused2";
  P[16] = "Pit";
  P[17] = "Rock";
  P[18] = "Tmp";
  P[19] = "DoorOpened";
  P[20] = "RoofOpened";
  P[21] = "TBoxOpened";
  P[22] = "VillageVisited";
  P[23] = "VillageDestroyed";
  P[24] = "FalledPit";
  P[25] = "FalledRock";
  P[26] = "Animated";
  P[27] = "Hide";
  P[28] = "\223\372\226{\214\352";
  P[29] = "English";
  P[30] = "German";
  P[31] = "French";
  P[32] = "Spanish";
  P[33] = "Italian";
  P[34] = "Dutch";
  P[35] = "";
  P[36] = "D_";
  P[37] = "F_";
  P[38] = "S_";
  P[39] = "I_";
  P[40] = "_D";
  P[41] = "_F";
  P[42] = "_S";
  P[43] = "_I";
  P[44] = "BMapSallyCursorProc";
  P[45] = "E_SallyToken";
  P[46] = "BMapSallyProc";
  P[47] = "PID_IKE";
  P[48] = "RestoreSallyDisposition";
  P[49] = "FinalDisposition";
  P[50] = "MESS_CONFIRM_BACKTO_BASES";
  P[51] = "MESS_CONFIRM_EXIT_SALLY";
  P[52] = "MESS_COMMON_HELP00";
  P[53] = "MESS_SALLY_HELP01";
  P[54] = "MESS_SALLY_HELP02";
  P[55] = "MESS_SALLY_HELP10";
  P[56] = "MESS_SALLY_HELP04";
  P[57] = "MESS_SALLY_HELP05";
  P[58] = "SFX_SYS_SELECT1";
  P[59] = "SFX_SYS_ENEMY_UNIT_SELECT1";
  P[60] = "SFX_SYS_ENEMY_UNIT_CANCEL1";
  P[61] = "SFX_SYS_CANCEL1";
  P[62] = "MESS_SALLY_HELP06";
  P[63] = "MESS_SALLY_HELP07";
  P[64] = "MESS_SALLY_HELP08";
  P[65] = "MESS_SALLY_HELP09";
  P[66] = "SFX_SYS_MISS1";
  P[67] = "SFX_SYS_UNIT_CHANGE1";
  P[68] = "MESS_SALLY_HELP03";
  P[69] = "SFX_SYS_UNIT_SELECT1";
  P[70] = "BGM_SELECT2";
  P[71] = "MESS_SALLY_HELP00";
  P[72] = "SFX_SYS_CURSOR_MAP_MOVE1";
  P[73] = "SFX_SYS_WINDOW_OPEN1";
  P[74] = "SFX_SYS_WINDOW_CLOSE1";
  P[75] = "DefaultMenu";
  P[76] = "SFX_SYS_CURSOR_WINDOW_MOVE1";
  P[77] = "MMM_ENDSALLY";
  P[78] = "MH_BENDSALLY";
  P[79] = "N/A";
  P[80] = "DefaultMenuItem";
  P[81] = "MMM_SAVE2";
  P[82] = "MH_BSAVE";
  P[83] = "MH_SAL_TRIAL_SAVE_NG";
  P[84] = "MH_MC_CERTITY_NG";
  P[85] = "MBM_ENV";
  P[86] = "MH_BMENV";
  P[87] = "MBM_STAT";
  P[88] = "MH_BMJKY";
  P[89] = "MMM_TOBASES";
  P[90] = "MH_BTOBASES";
  P[91] = "Opening1";
  P[92] = "MMM_ITEM_DISPOS";
  P[93] = "MH_BOUTFIT";
  P[94] = "MMM_VIEWMAP";
  P[95] = "MH_BVIEWMAP";
  P[96] = "MMM_CHDISPOS";
  P[97] = "MH_BCHDISPOS";
  P[98] = "MMM_SELSALLY";
  P[99] = "MH_BSELSALLY";
  P[100] = "\203w\203\213\203v\203f\203t\203H\203\213\203g\217\356\225\361";
  P[101] = "basic_string::length error.  Resizing out of range\012";
  P[102] = "Memory allocation failure";
}

// the preparations for a battle, BMapSallyProc: a menu (SallyChoice) over the map, where the player picks the units, puts them on other
// places of the map, looks at the map, goes to the outfit, the status, the options and the save, and begins

extern "C" {
extern ProcWord SALLY_CURSOR_SCRIPT[];
extern ProcWord SALLY_JUMP_SCRIPT[];
extern ProcWord SALLY_TOKEN_SCRIPT[];
extern ProcWord SALLY_SCRIPT[];
#ifdef __MWERKS__
extern void *SALLY_MENU_ITEMS[];
extern void *SALLY_MENU_VTABLE[];
extern void *lbl_80299A90[];
extern void *lbl_80299AE4[];
extern void *lbl_80299B38[];
extern void *lbl_80299B8C[];
extern void *lbl_80299BE0[];
extern void *lbl_80299C34[];
extern void *lbl_80299C88[];
extern void *lbl_80299CDC[];
extern void *lbl_80299D30[];
// the menu and its items, each made the first time the menu opens
extern void *lbl_80375CA0;
extern s8 lbl_80375CA4;
extern void *lbl_80375CA8;
extern s8 lbl_80375CAC;
extern void *lbl_80375CB0;
extern s8 lbl_80375CB4;
extern void *lbl_80375CB8;
extern s8 lbl_80375CBC;
extern void *lbl_80375CC0;
extern s8 lbl_80375CC4;
extern void *lbl_80375CC8;
extern s8 lbl_80375CCC;
extern void *lbl_80375CD0;
extern s8 lbl_80375CD4;
extern void *lbl_80375CD8;
extern s8 lbl_80375CDC;
extern void *lbl_80375CE0;
#endif
extern s8 lbl_80375C9D;
extern s8 lbl_80375CE4;
// the unit under the cursor whose reach shows, and whether that has been set to none
extern Unit802BB9C4 *SALLY_REACH_UNIT;
extern s8 lbl_80375C9C;
// 0, the least number of free places that is noted
extern s16 lbl_80375128;

void UnitsLoadModelsOnMap(void);
void UnitsUpdatePlaces(void);
void *UnitGetByPID(char *PID);
s32 VmFindFunction(void *NAME);
s32 VmCallFound(void);
void UnitSetPosition(void *UNIT, u8 X, u8 Y);
u8 FactionGetRelation(u8 FACTION, u8 OTHER);
void MoveLimitViewClose(void);
void MoveLimitViewOpen(void);
s32 ForceGetCount(UnitList802D4744 *LIST);
void ForceInit(UnitList802D4744 *LIST, s32 FACTION);
void ForceRemoveUnit(UnitList802D4744 *LIST, Unit802BB9C4 *UNIT);
void ForceAddUnit(UnitList802D4744 *LIST, Unit802BB9C4 *UNIT);
void BasesPicturesRelease(void);
void BasesPicturesLoad(void);
void BasesPicturesPreload(void);
void *BasesRectsGetPath(void);
u8 CacheIsReady(void *PATH);
void CachePreload(void *PATH);
void *ModuleLoad(const char *PATH);
void ColorTileDrawBegin(void);
u8 SystemIsValid(void *SYSTEM);
void LabelMenuDrawCursor(void *MODEL, MenuProc *MENU);
s32 PlaceLinkDown(Pos802F99C0 *PLACE, s32 *UNUSED_ARGUMENT);
s32 PlaceLinkRight(Pos802F99C0 *PLACE, s32 *UNUSED_ARGUMENT);
s32 PlaceLinkUp(Pos802F99C0 *PLACE, s32 *UNUSED_ARGUMENT);
s32 PlaceLinkLeft(Pos802F99C0 *PLACE, s32 *UNUSED_ARGUMENT);
#ifdef __MWERKS__
void *__nw__FUl(s32 SIZE);
void BMSetCursor(void *STATE, f32 X, f32 Y);
s32 BasesPicturesAreReady(void);
// the native call passes the colour's address, the host passes the colour the definition takes
void ColorTileDraw(s32 X, s32 Y, GXColor *COLOR);
#define DRAW_TILE(X, Y, C) ColorTileDraw((X), (Y), &(C))
#else
u8 BasesPicturesAreReady(void);
void ColorTileDraw(s32 X, s32 Y, GXColor COLOR);
#define DRAW_TILE(X, Y, C) ColorTileDraw((X), (Y), (C))
#endif
#ifdef PORT_GAME_SDK
s32 strlen(const char *);
#endif
void SallyQueuePlaces(void *PROC);
void SallyDrawPlaces(void);
void SallyShadeMap(void *PROC);
void SallyOpenMenu(Proc802B0BB8 *PROC);
void SallySortUnits(void);

// how deep the windows of the preparations lie
#define SALLY_DEPTH 0x316
// the dark sheet over the map behind the menu
#define SHADE_ID 0x40

#pragma force_active on
// comes back to the map from another screen of the preparations: its units and the camera are as they were
void SallyRestoreMap(void) {
  void *IKE;

  BMRestoreMapEvents(&lbl_8033A708);
  UnitsLoadModelsOnMap();
  UnitsUpdatePlaces();
  IKE = UnitGetByPID("PID_IKE");
  if (IKE != NULL) {
    UnitPutCursorOn(IKE, 0);
    MapCameraJumpAndTurn();
  }
}

// loads the map of the chapter again, with the units where its script and the player have put them
void SallyReloadMap(Proc802B0BB8 *PROC) {
  BMLoadMap(&lbl_8033A708, 0);
  VmFindFunction("RestoreSallyDisposition");
  VmCallFound();
  EventRunFunction("FinalDisposition", PROC);
}

static inline u8 has_fog(void) {
  return lbl_80375529 == 1 || lbl_80375529 == 2;
}

static inline void update_map(void) {
  MapUpdateUnits(&lbl_802D49F8);
  if (has_fog()) {
    MapSightChange(0);
  }
}

#pragma use_lmw_stmw on
// the player picks a unit of the list or takes it back. a unit that is picked goes to the first free place. returns 0 when that can't
// be: it has to come, it isn't there, or all places are taken
s32 SallyToggleUnit(void *UNUSED_ARGUMENT, void *UNIT) {
  s32 DONE;
  s32 i;
  u8 *PLACE;

  DONE = 0;
  if (!(((Unit802BB9C4 *)UNIT)->FLAGS & UNIT_NOT_SHOWN)) {
    if (((Unit802BB9C4 *)UNIT)->FLAGS & UNIT_FORCED_SALLY) {
      return 0;
    }
    ((Unit802BB9C4 *)UNIT)->FLAGS |= UNIT_NOT_SHOWN;
    update_map();
    DONE = 1;
  } else {
    if (((Unit802BB9C4 *)UNIT)->FLAGS & UNIT_NOT_AVAILABLE) {
      return 0;
    }
    for (i = 0; i < lbl_802F99C0.count; i++) {
      PLACE = (u8 *)KouhoListGet(&lbl_802F99C0, i);
      if (lbl_802D49F8.units[(s8)PLACE[0] + ((s8)PLACE[1] << 6)] == 0) {
        ((Unit802BB9C4 *)UNIT)->FLAGS &= ~UNIT_NOT_SHOWN;
        UnitSetPosition(UNIT, PLACE[0], PLACE[1]);
        UnitUpdatePlace((Unit802BB9C4 *)UNIT);
        update_map();
        DONE = 1;
        break;
      }
    }
  }
  return DONE;
}
#pragma use_lmw_stmw reset

// the window of a unit has closed: back to where it was opened from
void SallyUnitWindowClosed(BMapSallyProc *PROC) {
  WindowsShow(BASES_LIST_OF(PROC));
  ProcGoto(PROC_OF(PROC), PROC->W.RESUME_LABEL);
}

void SallyOpenUnitWindow(BMapSallyProc *PROC) {
  WindowsHide(BASES_LIST_OF(PROC));
  UnitStatusOpen(lbl_802F99A8.UNIT, PROC, 0);
}

// the tiles units can stand on, and the one the player has picked
PORT_ALIGNED(4, PORT_SECTION(".sdata2") const GXColor SALLY_PLACE_COLOR) = {0x00, 0x40, 0xA0, 0xFF};
PORT_ALIGNED(4, PORT_SECTION(".sdata2") const GXColor SALLY_PICKED_COLOR) = {0xA0, 0x40, 0x00, 0xFF};
}

#ifndef __MWERKS__
Overlay8029C248::Overlay8029C248(const f32 &ONE)
  : V8029C298(PORT_2D_LEFT_INT(0), 0, PORT_SCREEN_W(0x260), 0x1C0, SALLY_DEPTH, ONE) {
  ID = SHADE_ID;
  F1E = F1F = F20 = 0;
  F21 = 0x80;
  DRAW_FLAGS |= 0x10;
  MOVE_TICKS = 8;
  OPACITY = 0.0f;
}

void Overlay8029C248::V4(BasesListProc *OWNER) {
  V3(OWNER);
  Gfx2DStateBegin();
  Gfx2DStateTexture(NULL, DRAW_FLAGS | 2);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetRect(0.0f, 0.0f, (s16)(CLIENT_RIGHT - CLIENT_LEFT), (s16)(CLIENT_BOTTOM - CLIENT_TOP));
  Gfx2DSetGXColor(GXColor{F1E, F1F, F20, F21});
  Gfx2DEndDraw();
}
#endif

// opens the line at the bottom that says what to do
static inline void open_sally_help(BMapSallyProc *PROC) {
#ifdef __MWERKS__
  V8029DD78 *LINE;
  V8029DD78 *HELP;
  LINE = (V8029DD78 *)__nw__FUl(sizeof(V8029DD78));
  if (LINE) {
    init_help_line(LINE, SALLY_DEPTH);
  }
  LINE->ID = HELP_LINE_ID;
  LINE->ALIGN = LABEL_CENTER;
  StrAssignChars(&LINE->LABEL, (sptr)(""), strlen(""));
  LINE->DRAW_FLAGS |= 0x10;
  LINE->STYLE = 1;
#else
  BasesHelpWindow *LINE = new BasesHelpWindow(SALLY_DEPTH, 1.0f);
  BasesHelpWindow *HELP;
#endif
  WindowAdd(BASES_LIST_OF(PROC), LINE);
#ifdef __MWERKS__
  HELP = (V8029DD78 *)WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0);
#else
  HELP = static_cast<BasesHelpWindow *>(WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0));
#endif
  if (HELP) {
    HELP->STYLE = 0;
  }
}

static inline void set_help(BasesListProc *OWNER, char *KEY) {
  void *LINE = WindowFind(OWNER, HELP_LINE_ID, 0);
  if (LINE) {
#ifdef __MWERKS__
    LabelSetMessage((sptr)LINE, (sptr)KEY);
#else
    static_cast<BasesHelpWindow *>(LINE)->set_label(KEY);
#endif
  }
}

extern "C" {
#pragma push
#pragma opt_common_subs off
// the list of units has closed, back to the menu. the player can begin the battle from there, too
void SallyUnitListClosed(BMapSallyProc *PROC) {
  switch (lbl_802F99A8.MODE) {
  case PROMPT_YES:
    ProcGoto(PROC_OF(PROC), SALLY_AT_END);
    return;
  }
  ProcUnhold(PROC->W.CURSOR);
  open_sally_help(PROC);
  SallySortUnits();
  ProcWake(PROC_OF(PROC));
}
#pragma pop

// "select members" opens the list of units
void SallyOpenUnitList(BMapSallyProc *PROC) {
  void *LINE;
  UnitListOpenSally((void *)SallyToggleUnit, PROC);
  ProcHold(PROC->W.CURSOR);
  LINE = WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0);
  if (LINE != NULL) {
    WindowRemove(BASES_LIST_OF(PROC), (V80299D84 *)LINE);
  }
}

void SallyGoToBases(void) {
  GameSetNextScene(0xE);
  GameGoToNextScene();
}

// the answer to "back to the base?"
void SallyBasesAnswer(Proc802B0BB8 *PROC) {
  switch (lbl_802F99A8.MODE) {
  case PROMPT_YES:
    ProcGoto(PROC, SALLY_AT_BASES);
    break;
  case PROMPT_NO:
    ProcGoto(PROC, SALLY_AT_MENU);
    break;
  }
}

static inline void ask(Proc802B0BB8 *PROC, const char *QUESTION) {
#ifdef __MWERKS__
  PromptMenu8013CABC *PROMPT = (PromptMenu8013CABC *)PromptNew(MessageGet((char *)QUESTION));

  PROMPT->SHOW_PANEL = 1;
  MenuOpen(PROMPT, PROC, 0);
#else
  port_open_exit_prompt(PROC, MessageGet(QUESTION), "fepor: deployment exit dialog opened");
#endif
}

void SallyAskBases(Proc802B0BB8 *PROC) {
  ask(PROC, "MESS_CONFIRM_BACKTO_BASES");
}

// the answer to "begin the battle?"
void SallyBeginAnswer(u8 *PROC) {
  MapCameraUnlock();
  switch (lbl_802F99A8.MODE) {
  case PROMPT_YES:
    ProcGoto((Proc802B0BB8 *)PROC, SALLY_AT_END);
    break;
  case PROMPT_NO:
    ProcGoto((Proc802B0BB8 *)PROC, ((BMapSallyProc *)PROC)->W.RESUME_LABEL);
    break;
  }
}

void SallyAskBegin(Proc802B0BB8 *PROC) {
  SallyShadeMap(PROC);
  MapCameraLock();
  ask(PROC, "MESS_CONFIRM_EXIT_SALLY");
  set_help(PROC_VIEW_OF(BasesListProc, PROC), "MESS_COMMON_HELP00");
}

// back from the save, the options or the status. each opens with the windows of the preparations hidden
void SallySaveClosed(BMapSallyProc *PROC) {
  WindowsShow(BASES_LIST_OF(PROC));
  MapWindowsHide();
  ProcWake(PROC_OF(PROC));
}

void SallyOpenSave(BMapSallyProc *PROC) {
  WindowsHide(BASES_LIST_OF(PROC));
  lbl_8033A708.SAVE_PLACE = 2;
  FileMenuOpenToSave(PROC);
}

void SallyOptionsClosed(BMapSallyProc *PROC) {
  WindowsShow(BASES_LIST_OF(PROC));
  MapWindowsHide();
  ProcWake(PROC_OF(PROC));
}

void SallyOpenOptions(BMapSallyProc *PROC) {
  WindowsHide(BASES_LIST_OF(PROC));
  ConfigOpen((void *)PROC);
}

void SallyStatusClosed(BMapSallyProc *PROC) {
  WindowsShow(BASES_LIST_OF(PROC));
  MapWindowsHide();
  ProcWake(PROC_OF(PROC));
}

void SallyOpenStatus(BMapSallyProc *PROC) {
  WindowsHide(BASES_LIST_OF(PROC));
  JyokyoOpen((void *)PROC);
}

#pragma push
#pragma opt_common_subs off
// back from the outfit
void SallyOutfitClosed(BMapSallyProc *PROC) {
  open_sally_help(PROC);
  ProcUnhold(PROC->W.CURSOR);
  ProcWake(PROC_OF(PROC));
}
#pragma pop

void SallyOpenOutfit(BMapSallyProc *PROC) {
  void *LINE;

  ProcHold(PROC->W.CURSOR);
  LINE = WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0);
  if (LINE != 0) {
    WindowRemove(BASES_LIST_OF(PROC), (V80299D84 *)LINE);
  }
  OutfitOpen(PROC_OF(PROC));
}

// whether a script has the buttons, as in a lesson
static inline u8 is_scripted(void) {
  u8 SCRIPTED = 0;
  if ((lbl_803753B0 & EVENT_SUSPENDED) && !(lbl_803753B0 & EVENT_PLAYER_PAD)) SCRIPTED = 1;
  return SCRIPTED;
}

// whether the reach of any enemy is marked on the map
static inline u8 any_marked(void) {
  Unit802BB9C4 *UNIT;
  u8 FOUND = 0;
  UNIT = (Unit802BB9C4 *)lbl_802D4744[FACTION_ENEMY].first;
  while (UNIT != NULL) {
    s32 FLAGS = UNIT->FLAGS;
    UNIT = UNIT->NEXT;
    if (FLAGS & UNIT_REACH_MARKED) {
      FOUND = 1;
      break;
    }
  }
  return FOUND;
}

static inline u8 unmark_all(void) {
  Unit802BB9C4 *UNIT;
  u8 FOUND = 0;
  Unit802BB9C4 *NEXT;
  for (UNIT = (Unit802BB9C4 *)lbl_802D4744[FACTION_ENEMY].first; UNIT != NULL; UNIT = NEXT) {
    NEXT = UNIT->NEXT;
    if (UNIT->FLAGS & UNIT_REACH_MARKED) {
      UNIT->FLAGS &= ~UNIT_REACH_MARKED;
      FOUND = 1;
    }
  }
  return FOUND;
}

// shows how far the unit under the cursor gets, once the cursor stands still. not for one of the player's own
static inline void show_reach(void) {
  Unit802BB9C4 *UNIT;

  if (!lbl_80375C9C) {
    SALLY_REACH_UNIT = 0;
    lbl_80375C9C = 1;
  }
  UNIT = UnitAtCursor();
  if (!UNIT && (lbl_803753B0 & MAP_SHOWS_REACH)) {
    MoveLimitViewClose();
  }
  if (is_scripted() || (!(PLAYER_PAD->held & 0xF) && !PLAYER_PAD->status->stickX && !PLAYER_PAD->status->stickY)) {
    if (SALLY_REACH_UNIT != UNIT || !(lbl_803753B0 & MAP_SHOWS_REACH)) {
      SALLY_REACH_UNIT = UNIT;
      if (UNIT == NULL || UNIT->GROUP->FACTION == FACTION_PLAYER) {
        if (lbl_803753B0 & MAP_SHOWS_REACH) {
          MoveLimitViewClose();
        }
      } else {
        UnitMarkReach(UNIT);
        MoveLimitViewOpen();
      }
    }
  }
}

static inline void hide_reach(void) {
  if (lbl_803753B0 & MAP_SHOWS_REACH) {
    MoveLimitViewClose();
  }
}

// a tick of "view the map": a and b mark the reach of an enemy and take the mark back, y opens a unit's window, z goes back to the
// menu and start asks to begin
void SallyViewMapTick(BMapSallyProc *PROC) {
  Unit802BB9C4 *UNIT;
  u32 PRESSED;

  UNIT = UnitAtCursor();
  if (UNIT) {
    if (FactionGetRelation(FACTION_PLAYER, UNIT->GROUP->FACTION) == RELATION_HOSTILE) {
      if (!(UNIT->FLAGS & UNIT_REACH_MARKED)) {
        set_help((BasesListProc *)PROC, "MESS_SALLY_HELP01");
      } else {
        set_help((BasesListProc *)PROC, "MESS_SALLY_HELP02");
      }
    } else {
      set_help((BasesListProc *)PROC, "MESS_SALLY_HELP10");
    }
  } else if (!any_marked()) {
    set_help((BasesListProc *)PROC, "MESS_SALLY_HELP04");
  } else {
    set_help((BasesListProc *)PROC, "MESS_SALLY_HELP05");
  }
  show_reach();
  if (is_scripted()) return;
  PRESSED = PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held);
  if (UNIT && (PRESSED & PAD_KEY_Y)) {
    MapWindowsHide();
    hide_reach();
    MindPickUnitInPlace(&lbl_802F99A8, UNIT);
    SFXPlay("SFX_SYS_SELECT1", 100);
    PROC->W.RESUME_LABEL = SALLY_AT_VIEW_MAP;
    ProcGoto((Proc802B0BB8 *)PROC, SALLY_AT_UNIT_WINDOW);
  } else if (PRESSED & PAD_KEY_A) {
    if (UNIT && FactionGetRelation(FACTION_PLAYER, UNIT->GROUP->FACTION) == RELATION_HOSTILE) {
      if (!(UNIT->FLAGS & UNIT_REACH_MARKED)) {
        UNIT->FLAGS |= UNIT_REACH_MARKED;
        MapUpdateUnits(&lbl_802D49F8);
        UnitMarkReach(UNIT);
        SFXPlay("SFX_SYS_ENEMY_UNIT_SELECT1", 100);
      }
    } else {
      goto cancel;
    }
  } else if (PRESSED & PAD_KEY_B) {
    if (UNIT && FactionGetRelation(FACTION_PLAYER, UNIT->GROUP->FACTION) == RELATION_HOSTILE) {
      if (UNIT->FLAGS & UNIT_REACH_MARKED) {
        UNIT->FLAGS &= ~UNIT_REACH_MARKED;
        MapUpdateUnits(&lbl_802D49F8);
        UnitMarkReach(UNIT);
        SFXPlay("SFX_SYS_ENEMY_UNIT_CANCEL1", 100);
      }
    } else if (!UNIT) {
      if (unmark_all()) {
        SFXPlay("SFX_SYS_ENEMY_UNIT_CANCEL1", 100);
        MapUpdateUnits(&lbl_802D49F8);
      }
    }
  } else if (PRESSED & PAD_KEY_Z) {
  cancel:
    hide_reach();
    SFXPlay("SFX_SYS_CANCEL1", 100);
    ProcGoto((Proc802B0BB8 *)PROC, SALLY_AT_MENU);
  } else if (PRESSED & PAD_KEY_START) {
    hide_reach();
    PROC->W.RESUME_LABEL = SALLY_AT_VIEW_MAP;
    ProcGoto((Proc802B0BB8 *)PROC, SALLY_AT_BEGIN);
  }
}

// lets the map be seen, with the cursor's process at LABEL
static inline void open_map(BMapSallyProc *PROC, void (*DRAW)(Proc802B0BB8 *), s32 LABEL) {
  void *CURSOR;
  MapWindowsSlideIn();
  CtrlInfoHide();
  CURSOR = PROC->W.CURSOR;
  ProcSetOnTick((Proc802B0BB8 *)CURSOR, DRAW);
  ProcGoto((Proc802B0BB8 *)CURSOR, LABEL);
  if (WindowFind(BASES_LIST_OF(PROC), SHADE_ID, 0) != NULL) {
    WindowFadeOut(PROC, WindowFind(BASES_LIST_OF(PROC), SHADE_ID, 0), (void *)1);
  }
}

// "view the map" begins, with a cursor that goes over all tiles
void SallyViewMapBegin(BMapSallyProc *PROC) {
  while (lbl_80375460 != 0) {
    MapCameraUnlock();
  }
  open_map(PROC, 0, SALLY_CURSOR_FREE);
}

static inline u8 map_has_fog(void) {
  u8 FOG = 1;
  if (!(lbl_80375529 == 1 || lbl_80375529 == 2)) {
    FOG = 0;
  }
  return FOG;
}

// two units have changed their places
void SallyPlacesChanged(void) {
  UnitInfoFadeIn();
  MapUpdateUnits(&lbl_802D49F8);
  if (map_has_fog()) {
    MapSightChange(0);
  }
}

static inline Unit802BB9C4 *unit_by_id(u8 ID) {
  if (ID != 0) return &lbl_802BB9C4[ID - 1];
  return 0;
}

// whether a tile is one of the places, and who stands there can be moved
static inline u8 is_place(u8 *MAP, s8 X, s8 Y) {
  u8 FOUND = 0;
  u8 ID = MAP[X + Y * 64];
  s32 i;
  s8 *PLACE;
  if (ID != 0 && (unit_by_id(ID)->FLAGS & UNIT_DONT_MOVE_SALLY)) {
    FOUND = 0;
  } else {
    for (i = 0; i < lbl_802F99C0.count; i++) {
      PLACE = (s8 *)KouhoListGet(&lbl_802F99C0, i);
      if (X == PLACE[0] && Y == PLACE[1]) {
        FOUND = 1;
        break;
      }
    }
  }
  return FOUND;
}

// lets a unit jump to a place
static inline void move_unit(BMapSallyProc *PARENT, Unit802BB9C4 *UNIT, s8 X, s8 Y) {
  SallyMoveProc *MOVE;
  if (UNIT != NULL) {
    if (PARENT != NULL) {
      MOVE = PROC_VIEW_OF(SallyMoveProc, ProcStartBlocking(SALLY_JUMP_SCRIPT, PROC_OF(PARENT)));
    } else {
      MOVE = PROC_VIEW_OF(SallyMoveProc, ProcStart(SALLY_JUMP_SCRIPT, (Proc802B0BB8 *)4));
    }
    MOVE->W.UNIT = UNIT;
    MOVE->W.TARGET_X = X;
    MOVE->W.TARGET_Y = Y;
  }
}

#pragma push
#pragma use_lmw_stmw on
// a tick of "change places" with the first place picked: a on a second one lets the two units change, b goes back to the first
void SallyPickSecondTick(BMapSallyProc *PROC) {
  s32 FROM_Y;
  s32 FROM_X;
  Unit802BB9C4 *UNIT;
  Unit802BB9C4 *PICKED;
  s32 X;
  s32 Y;
  // a named local, it decides the register of UNIT
  s32 FACTION;
  u32 PRESSED;
  u8 *MAP;
  s32 FROM;

  UNIT = UnitAtCursor();
  X = (s32)lbl_8033A708.GRID_X;
  Y = (s32)lbl_8033A708.GRID_Y;
  FROM_X = lbl_802F99A8.X;
  FROM_Y = lbl_802F99A8.Y;
  MAP = lbl_802D49F8.units;
  FROM = (s8)FROM_X;
  FROM += (s8)FROM_Y * 64;
  PICKED = unit_by_id(MAP[FROM]);
  if (UNIT) {
    if (FactionGetRelation(FACTION_PLAYER, UNIT->GROUP->FACTION) == RELATION_HOSTILE) {
      if (!(UNIT->FLAGS & UNIT_REACH_MARKED)) {
        set_help(BASES_LIST_OF(PROC), "MESS_SALLY_HELP01");
      } else {
        set_help(BASES_LIST_OF(PROC), "MESS_SALLY_HELP02");
      }
    } else if (PICKED != UNIT) {
      if (is_place(MAP, X, Y)) {
        set_help(BASES_LIST_OF(PROC), "MESS_SALLY_HELP06");
      } else {
        set_help(BASES_LIST_OF(PROC), "MESS_SALLY_HELP07");
      }
    } else {
      set_help(BASES_LIST_OF(PROC), "MESS_SALLY_HELP08");
    }
  } else if (!any_marked()) {
    set_help(BASES_LIST_OF(PROC), "MESS_SALLY_HELP09");
  } else {
    set_help(BASES_LIST_OF(PROC), "MESS_SALLY_HELP05");
  }
  show_reach();
  if (is_scripted()) return;
  PRESSED = PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held);
  if (UNIT && (PRESSED & PAD_KEY_Y)) {
    MapWindowsHide();
    hide_reach();
    MindPickUnitInPlace(&lbl_802F99A8, UNIT);
    lbl_802F99A8.X = (s8)FROM_X;
    lbl_802F99A8.Y = (s8)FROM_Y;
    SFXPlay("SFX_SYS_SELECT1", 100);
    PROC->W.RESUME_LABEL = SALLY_AT_PICK_SECOND;
    ProcGoto(PROC_OF(PROC), SALLY_AT_UNIT_WINDOW);
  } else if (PRESSED & PAD_KEY_A) {
    if (UNIT && !is_place(MAP, X, Y)) {
      FACTION = UNIT->GROUP->FACTION;
      if (FactionGetRelation(FACTION_PLAYER, FACTION) == RELATION_HOSTILE) {
        if (!(UNIT->FLAGS & UNIT_REACH_MARKED)) {
          UNIT->FLAGS |= UNIT_REACH_MARKED;
          MapUpdateUnits(&lbl_802D49F8);
          UnitMarkReach(UNIT);
          SFXPlay("SFX_SYS_ENEMY_UNIT_SELECT1", 100);
        }
      } else {
        SFXPlay("SFX_SYS_MISS1", 100);
      }
    } else if ((s8)X != FROM_X || (s8)Y != FROM_Y) {
      if (is_place(MAP, X, Y)) {
        UnitInfoFadeOut();
        hide_reach();
        PICKED = unit_by_id(MAP[FROM]);
        move_unit(PROC, PICKED, X, Y);
        move_unit(PROC, UNIT, (s8)FROM_X, (s8)FROM_Y);
        SFXPlay("SFX_SYS_UNIT_CHANGE1", 100);
        ProcWake(PROC_OF(PROC));
      } else {
        goto cancel;
      }
    } else {
      goto cancel;
    }
  } else if (PRESSED & PAD_KEY_B) {
    if (UNIT && !is_place(MAP, X, Y) && FactionGetRelation(FACTION_PLAYER, UNIT->GROUP->FACTION) == RELATION_HOSTILE) {
      if (UNIT->FLAGS & UNIT_REACH_MARKED) {
        UNIT->FLAGS &= ~UNIT_REACH_MARKED;
        MapUpdateUnits(&lbl_802D49F8);
        UnitMarkReach(UNIT);
        SFXPlay("SFX_SYS_ENEMY_UNIT_CANCEL1", 100);
      }
    } else if (!UNIT && unmark_all()) {
      SFXPlay("SFX_SYS_ENEMY_UNIT_CANCEL1", 100);
      MapUpdateUnits(&lbl_802D49F8);
    } else {
      hide_reach();
      SFXPlay("SFX_SYS_CANCEL1", 100);
      BMSetCursor(&lbl_8033A708, (s8)lbl_802F99A8.X, (s8)lbl_802F99A8.Y);
      ProcGoto(PROC_OF(PROC), SALLY_AT_PICK_FIRST);
    }
  } else if (PRESSED & PAD_KEY_Z) {
  cancel:
    hide_reach();
    SFXPlay("SFX_SYS_CANCEL1", 100);
    BMSetCursor(&lbl_8033A708, (s8)lbl_802F99A8.X, (s8)lbl_802F99A8.Y);
    ProcGoto(PROC_OF(PROC), SALLY_AT_MENU);
  } else if (PRESSED & PAD_KEY_START) {
    hide_reach();
    PROC->W.RESUME_LABEL = SALLY_AT_PICK_SECOND;
    ProcGoto(PROC_OF(PROC), SALLY_AT_BEGIN);
  }
}
#pragma pop

// the second place is to be picked, with the cursor on the places
void SallyPickSecondBegin(BMapSallyProc *PROC) {
  open_map(PROC, (void (*)(Proc802B0BB8 *))SallyQueuePlaces, SALLY_CURSOR_ON_PLACES);
}

void SallyQueuePlaces(void *CURSOR) {
  CameraAddDraw(2, (void (*)())SallyDrawPlaces, CURSOR);
}

static inline Unit802BB9C4 *unit_of(u8 ID) {
  return ID ? &lbl_802BB9C4[ID - 1] : 0;
}

// a place gets a blue tile, the one that is picked an orange one. a place whose unit can't be moved stays as it is
static inline void draw_place(s32 X, s32 Y, s32 PICKED_X, s32 PICKED_Y) {
  GXColor PICKED;
  GXColor COLOR;
  u8 ID = lbl_802D49F8.units[X + (Y << 6)];
  if (ID == 0 || !(unit_of(ID)->FLAGS & UNIT_DONT_MOVE_SALLY)) {
    if (X != PICKED_X || Y != PICKED_Y) {
      COLOR = SALLY_PLACE_COLOR;
      DRAW_TILE(X, Y, COLOR);
    } else {
      PICKED = SALLY_PICKED_COLOR;
      DRAW_TILE(X, Y, PICKED);
    }
  }
}

#pragma use_lmw_stmw on
void SallyDrawPlaces(void) {
  s32 PICKED_Y;
  s32 PICKED_X;
  s32 i;
  s8 X;
  s8 Y;

  ColorTileDrawBegin();
  PICKED_X = (s8)lbl_802F99A8.X;
  PICKED_Y = (s8)lbl_802F99A8.Y;
  for (i = 0; i < lbl_802F99C0.count; i++) {
    X = KouhoListGet(&lbl_802F99C0, i)->x;
    draw_place(X, KouhoListGet(&lbl_802F99C0, i)->y, PICKED_X, PICKED_Y);
  }
  GXCacheBlendMode(1, 4, 5, 0);
}

// a tick of "change places": a picks the first place, or marks the reach of an enemy
void SallyPickFirstTick(BMapSallyProc *PROC) {
  register s32 X;
  register s32 Y;
#ifdef __MWERKS__
  register u8 PLACE_X;
  register u8 PLACE_Y;
#else
  s32 PLACE_X;
  s32 PLACE_Y;
#endif
  Unit802BB9C4 *UNIT;
  u32 PRESSED;

  UNIT = UnitAtCursor();
  X = (s32)lbl_8033A708.GRID_X;
  Y = (s32)lbl_8033A708.GRID_Y;
  if (UNIT) {
    if (FactionGetRelation(FACTION_PLAYER, UNIT->GROUP->FACTION) == RELATION_HOSTILE) {
      if (!(UNIT->FLAGS & UNIT_REACH_MARKED)) {
        set_help((BasesListProc *)PROC, "MESS_SALLY_HELP01");
      } else {
        set_help((BasesListProc *)PROC, "MESS_SALLY_HELP02");
      }
    } else if (is_place(lbl_802D49F8.units, X, Y)) {
      set_help((BasesListProc *)PROC, "MESS_SALLY_HELP01");
    } else {
      set_help((BasesListProc *)PROC, "MESS_SALLY_HELP03");
    }
  } else if (!any_marked()) {
    set_help((BasesListProc *)PROC, "MESS_SALLY_HELP04");
  } else {
    set_help((BasesListProc *)PROC, "MESS_SALLY_HELP05");
  }
  show_reach();
  if (is_scripted()) return;
  PRESSED = PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held);
  if (UNIT && (PRESSED & PAD_KEY_Y)) {
    MapWindowsHide();
    hide_reach();
    MindPickUnitInPlace(&lbl_802F99A8, UNIT);
    SFXPlay("SFX_SYS_SELECT1", 100);
    PROC->W.RESUME_LABEL = SALLY_AT_PICK_FIRST;
    ProcGoto((Proc802B0BB8 *)PROC, SALLY_AT_UNIT_WINDOW);
  } else if (PRESSED & PAD_KEY_A) {
    if (UNIT && !is_place(lbl_802D49F8.units, X, Y)) {
      if (FactionGetRelation(FACTION_PLAYER, UNIT->GROUP->FACTION) == RELATION_HOSTILE) {
        if (!(UNIT->FLAGS & UNIT_REACH_MARKED)) {
          UNIT->FLAGS |= UNIT_REACH_MARKED;
          MapUpdateUnits(&lbl_802D49F8);
          UnitMarkReach(UNIT);
          SFXPlay("SFX_SYS_ENEMY_UNIT_SELECT1", 100);
        }
      } else {
        SFXPlay("SFX_SYS_MISS1", 100);
      }
    } else if (is_place(lbl_802D49F8.units, X, Y)) {
#ifdef __MWERKS__
      // the compiler orders the two stores another way when it has to cut X and Y to a byte itself
      asm { mr PLACE_X, X }
      asm { mr PLACE_Y, Y }
#else
      PLACE_X = X;
      PLACE_Y = Y;
#endif
      hide_reach();
      lbl_802F99A8.UX = PLACE_X;
      lbl_802F99A8.UY = PLACE_Y;
      ProcGoto((Proc802B0BB8 *)PROC, SALLY_AT_PICK_SECOND);
      SFXPlay("SFX_SYS_UNIT_SELECT1", 100);
    } else {
      goto cancel;
    }
  } else if (PRESSED & PAD_KEY_B) {
    if (UNIT && !is_place(lbl_802D49F8.units, X, Y) && FactionGetRelation(FACTION_PLAYER, UNIT->GROUP->FACTION) == RELATION_HOSTILE) {
      if (UNIT->FLAGS & UNIT_REACH_MARKED) {
        UNIT->FLAGS &= ~UNIT_REACH_MARKED;
        MapUpdateUnits(&lbl_802D49F8);
        UnitMarkReach(UNIT);
        SFXPlay("SFX_SYS_ENEMY_UNIT_CANCEL1", 100);
      }
    } else if (!UNIT) {
      if (unmark_all()) {
        SFXPlay("SFX_SYS_ENEMY_UNIT_CANCEL1", 100);
        MapUpdateUnits(&lbl_802D49F8);
      }
    }
  } else if (PRESSED & PAD_KEY_Z) {
  cancel:
    hide_reach();
    SFXPlay("SFX_SYS_CANCEL1", 100);
    ProcGoto((Proc802B0BB8 *)PROC, SALLY_AT_MENU);
  } else if (PRESSED & PAD_KEY_START) {
    hide_reach();
    PROC->W.RESUME_LABEL = SALLY_AT_PICK_FIRST;
    ProcGoto((Proc802B0BB8 *)PROC, SALLY_AT_BEGIN);
  }
}
#pragma use_lmw_stmw reset

// "change places" begins, nothing is picked
void SallyPickFirstBegin(BMapSallyProc *PROC) {
  while (lbl_80375460 != 0) {
    MapCameraUnlock();
  }
  open_map(PROC, (void (*)(Proc802B0BB8 *))SallyQueuePlaces, SALLY_CURSOR_ON_PLACES);
  lbl_802F99A8.X = -1;
  lbl_802F99A8.Y = -1;
}

static inline s16 *larger(s16 *A, s16 *B) {
  return (*A < *B) ? B : A;
}

static inline void clear_marks(void) {
  Unit802BB9C4 *UNIT;
  Unit802BB9C4 *NEXT;
  for (UNIT = (Unit802BB9C4 *)lbl_802D4744[FACTION_ENEMY].first; UNIT != NULL; UNIT = NEXT) {
    NEXT = UNIT->NEXT;
    UNIT->FLAGS &= ~UNIT_REACH_MARKED;
  }
}

// the preparations end: the units that stay behind leave the map
void SallyEnd(void *PROC) {
  Unit802BB9C4 *UNIT;
  Unit802BB9C4 *NEXT;
  s16 PLACES_LEFT;

  clear_marks();
  SallySortUnits();
  for (UNIT = (Unit802BB9C4 *)lbl_802D4744[FACTION_PLAYER].first; UNIT != NULL; UNIT = NEXT) {
    NEXT = UNIT->NEXT;
    if (UNIT->FLAGS & UNIT_NOT_SHOWN) {
      UNIT->FLAGS &= ~UNIT_NOT_SHOWN;
      UnitTransferToForce(UNIT, FACTION_ABSENT);
    }
  }
  { s32 PLACES = lbl_802F99C0.count; PLACES_LEFT = PLACES - ForceGetCount(lbl_802D4744); }
  lbl_8033A708.F56 = *larger(&PLACES_LEFT, &lbl_80375128);
  MapWindowsHide();
  MapUpdateUnits(&lbl_802D49F8);
  BasesPicturesRelease();
  ModuleRelease(((BMapSallyProc *)PROC)->W.MODULE);
  while (lbl_80375460) {
    MapCameraUnlock();
  }
  if (PROC != NULL) {
    WindowListDestroy((ElemListObj *)PROC, 0);
  }
  if (!(lbl_803753B0 & EVENT_SUSPENDED)) {
    BGMStop("BGM_SELECT2", 250);
    (*(void (*)(void *, s32))&SoundStop)(BGM_SLOTS, 500);
  }
  MapCameraRestoreLock();
}

#ifdef __MWERKS__
struct ShadeColor {
  u8 r, g, b, a;
  ShadeColor(u8 R, u8 G, u8 B, u8 A) { r = R; g = G; b = B; a = A; }
  ShadeColor &operator=(const ShadeColor &OTHER) {
    if (this != &OTHER) {
      r = OTHER.r;
      g = OTHER.g;
      b = OTHER.b;
      a = OTHER.a;
    }
    return *this;
  }
};

// what new Overlay8029C248(1.0f) does on the host
static inline void init_shade(Overlay8029C248 *SHADE) {
  HELP_LINE_TABLE(SHADE, __vt__9V80299D84);
  SHADE->REFERENCES = 0;
  HELP_LINE_TABLE(SHADE, VTABLE_ADDRESS_8028E1BC(__vt__9V8029C298));
  SHADE->ID = -1;
  SHADE->LEFT = 0;
  SHADE->TOP = 0;
  SHADE->RIGHT = 0x260;
  SHADE->BOTTOM = 0x1C0;
  SHADE->CLIENT_LEFT = 0;
  SHADE->CLIENT_TOP = 0;
  SHADE->CLIENT_RIGHT = 0x260;
  SHADE->CLIENT_BOTTOM = 0x1C0;
  SHADE->ROOT_X = 0;
  SHADE->ROOT_Y = 0;
  SHADE->F1E = 0xFF;
  SHADE->F1F = 0xFF;
  SHADE->F20 = 0xFF;
  SHADE->F21 = 0xFF;
  SHADE->DEPTH = SALLY_DEPTH;
  SHADE->MOVE_TICKS = 0;
  SHADE->ZOOM = 1.0f;
  SHADE->OPACITY = 1.0f;
  SHADE->BRIGHTNESS = 1.0f;
  SHADE->DRAW_FLAGS = 0;
  SHADE->PARENT = 0;
  HELP_LINE_TABLE(SHADE, lbl_8029C248);
}
#endif

// lays a dark sheet over the map
void SallyShadeMap(void *PROC) {
  Overlay8029C248 *SHADE;

  if (WindowFind((BasesListProc *)PROC, SHADE_ID, 0) != NULL) return;
#ifdef __MWERKS__
  SHADE = (Overlay8029C248 *)__nw__FUl(sizeof(Overlay8029C248));
  if (SHADE) {
    init_shade(SHADE);
  }
  SHADE->ID = SHADE_ID;
  *(ShadeColor *)&SHADE->F1E = ShadeColor(0, 0, 0, 0x80);
  SHADE->DRAW_FLAGS |= 0x10;
  SHADE->MOVE_TICKS = 8;
  SHADE->OPACITY = 0.0f;
#else
  SHADE = new Overlay8029C248(1.0f);
#endif
  WindowAdd((BasesListProc *)PROC, SHADE);
  WindowFadeIn(PROC, (void *)SHADE, (void *)1);
}

// back to the menu
void SallyOpenMenuAgain(Proc802B0BB8 *PROC) {
  if (lbl_80375460 == 0) {
    MapCameraLock();
  }
  MapWindowsSlideOut();
  SallyOpenMenu(PROC);
  SallyShadeMap(PROC);
  set_help(PROC_VIEW_OF(BasesListProc, PROC), "MESS_SALLY_HELP00");
}

void SallyOpenMenu(Proc802B0BB8 *PROC) {
#ifdef __MWERKS__
  if (!lbl_80375C9D) {
    lbl_80375CA0 = lbl_80299D30;
    lbl_80375C9D = 1;
  }
  if (!lbl_80375CA4) {
    lbl_80375CA8 = lbl_80299CDC;
    lbl_80375CA4 = 1;
  }
  if (!lbl_80375CAC) {
    lbl_80375CB0 = lbl_80299C88;
    lbl_80375CAC = 1;
  }
  if (!lbl_80375CB4) {
    lbl_80375CB8 = lbl_80299C34;
    lbl_80375CB4 = 1;
  }
  if (!lbl_80375CBC) {
    lbl_80375CC0 = lbl_80299BE0;
    lbl_80375CBC = 1;
  }
  if (!lbl_80375CC4) {
    lbl_80375CC8 = lbl_80299B8C;
    lbl_80375CC4 = 1;
  }
  if (!lbl_80375CCC) {
    lbl_80375CD0 = lbl_80299B38;
    lbl_80375CCC = 1;
  }
  if (!lbl_80375CD4) {
    lbl_80375CD8 = lbl_80299AE4;
    lbl_80375CD4 = 1;
  }
  if (!lbl_80375CDC) {
    lbl_80375CE0 = lbl_80299A90;
    lbl_80375CDC = 1;
  }
  if (!lbl_80375CE4) {
    SALLY_MENU.vt = MENU_VTABLE8028E500(__vt__9V8028E500);
    SALLY_MENU.vt = lbl_802905FC;
    SALLY_MENU.vt = lbl_8029051C;
    SALLY_MENU.name = SALLY_MENU_ITEMS;
    SALLY_MENU.vt = SALLY_MENU_VTABLE;
    lbl_80375CE4 = 1;
  }
#endif
  lbl_802F99A8.MODE = MIND_NONE;
#ifdef __MWERKS__
  MenuOpen(&SALLY_MENU, PROC, 0);
#else
  open_sally_menu(PROC);
#endif
}

// the units that have to come go to the front of the army
static inline void sort_forced(void) {
  Unit802BB9C4 *UNIT;
  Unit802BB9C4 *NEXT;
  Unit802BB9C4 *FIRST;
  FIRST = (Unit802BB9C4 *)lbl_802D4744[FACTION_PLAYER].first;
  for (UNIT = (Unit802BB9C4 *)lbl_802D4744[FACTION_PLAYER].last; UNIT != NULL; UNIT = NEXT) {
    NEXT = UNIT->PREV;
    if (UNIT->FLAGS & UNIT_FORCED_SALLY) {
      UnitTransferToForceFirst(UNIT, FACTION_PLAYER);
      if (UNIT == FIRST) break;
    }
  }
}

// the absent ones join it, not picked yet
static inline void add_absent(void) {
  Unit802BB9C4 *NEXT;
  Unit802BB9C4 *UNIT;
  for (UNIT = (Unit802BB9C4 *)lbl_802D4744[FACTION_ABSENT].first; UNIT != NULL; UNIT = NEXT) {
    NEXT = UNIT->NEXT;
    UnitTransferToForce(UNIT, FACTION_PLAYER);
    UNIT->FLAGS |= UNIT_NOT_SHOWN;
  }
}

// gathers the army for the choice. all units look the way ike does
void SallyGatherArmy(void) {
  Unit802BB9C4 *NEXT;
  Unit802BB9C4 *UNIT;
  Unit802BB9C4 *IKE;

  sort_forced();
  add_absent();
  IKE = (Unit802BB9C4 *)UnitGetByPID("PID_IKE");
  for (UNIT = (Unit802BB9C4 *)lbl_802D4744[FACTION_PLAYER].first; UNIT != NULL; UNIT = NEXT) {
    NEXT = UNIT->NEXT;
    if (UNIT != IKE) {
      UNIT->ANGLE = 50.0f * (IKE->ANGLE / 50.0f);
    }
  }
  update_map();
}

struct BMapSallyCursorWork {
  // the place the cursor is on
  Pos802F99C0 *CURRENT;
};
PROC_VIEW(BMapSallyCursorProc, BMapSallyCursorWork)

#pragma push
#pragma use_lmw_stmw on
#pragma opt_common_subs off
// the preparations begin: the units that were left out before go back to the absent ones, the chapter's places get their links for the
// cursor, and the help line and the music start
void SallyBegin(BMapSallyProc *PROC) {
  Unit802BB9C4 *UNIT;
  Unit802BB9C4 *NEXT;
  s32 COUNT;
  Pos802F99C0 *PLACE;
  s32 i;
  u8 *PLACES;
  BMapSallyCursorProc *CURSOR;
  s32 UNUSED_DOWN;
  s32 UNUSED_RIGHT;
  s32 UNUSED_UP;
  s32 UNUSED_LEFT;

  SALLY_LAST_CHOICE = 0;
  lbl_803753B0 &= ~EVENT_SKIPPED;
  for (UNIT = (Unit802BB9C4 *)lbl_802D4744[FACTION_PLAYER].last; UNIT != NULL; UNIT = NEXT) {
    NEXT = UNIT->PREV;
    if (UNIT->FLAGS & UNIT_NOT_SHOWN) {
      UnitTransferToForceFirst(UNIT, FACTION_ABSENT);
    }
  }
  COUNT = (s8)lbl_8033A708.F544;
  KouhoListClear(&lbl_802F99C0);
  PLACES = (u8 *)lbl_8033A708.F545;
  for (i = 0; i < COUNT; i++) {
    KouhoListAdd(&lbl_802F99C0, (s8)PLACES[i * 2], (s8)PLACES[i * 2 + 1], 0, 0);
  }
  for (i = 0; i < lbl_802F99C0.count; i++) {
    PLACE = KouhoListGet(&lbl_802F99C0, i);
    PlaceLinkLeft(PLACE, &UNUSED_LEFT);
    PlaceLinkUp(PLACE, &UNUSED_UP);
    PlaceLinkRight(PLACE, &UNUSED_RIGHT);
    PlaceLinkDown(PLACE, &UNUSED_DOWN);
  }
  CURSOR = (BMapSallyCursorProc *)ProcStart(SALLY_CURSOR_SCRIPT, PROC_OF(PROC));
  if (CURSOR) {
    CURSOR->W.CURRENT = KouhoListGetCurrent(&lbl_802F99C0);
  }
  PROC->W.CURSOR = (Proc802B0BB8 *)CURSOR;
  PROC->W.CURSOR->FLAGS |= 4;
  ProcEndByName("E_SallyToken");
  open_sally_help(PROC);
  lbl_8033A708.LIST_PAGE = 0;
  lbl_8033A708.LIST_SORT = 0;
  lbl_8033A708.LIST_UNIT = 0;
  if (!(lbl_803753B0 & EVENT_SUSPENDED)) {
    BGMPlayIn(0, "BGM_SELECT2", 100, 1);
  }
  MapCameraKeepLock();
}
#pragma pop

// waits for the pictures
void SallyWaitForPictures(BMapSallyProc *PROC) {
  if (!CacheIsReady(BasesRectsGetPath()) || !BasesPicturesAreReady()) {
    return;
  }
  BasesPicturesLoad();
  PROC->W.MODULE = (struct Hdr80375060 *)ModuleLoad((const char *)BasesRectsGetPath());
  ProcWake(PROC_OF(PROC));
}

void SallyLoadPictures(void) {
  CachePreload(BasesRectsGetPath());
  BasesPicturesPreload();
}

// asks whether the battle is to begin, for the unit list
void SallyAskBeginFromList(Proc802B0BB8 *PROC) {
  ask(PROC, "MESS_CONFIRM_EXIT_SALLY");
}

// whether the preparations run
u8 SallyIsOpen(void) {
  return ProcFind(SALLY_SCRIPT) != 0;
}

void SallyClose(void) {
  void *PROC = ProcFind(SALLY_SCRIPT);
  if (PROC != 0) {
    ProcEnd((Proc802B0BB8 *)PROC);
  }
}

// opens the preparations
BMapSallyProc *SallyOpen(Proc802B0BB8 *PARENT) {
  BMapSallyProc *PROC;

  if (PARENT != NULL) {
    PROC = PROC_VIEW_OF(BMapSallyProc, ProcStartBlocking(SALLY_SCRIPT, PARENT));
  } else {
    PROC = PROC_VIEW_OF(BMapSallyProc, ProcStart(SALLY_SCRIPT, PARENT));
  }
  if (PROC != NULL) {
    WindowListInit(BASES_LIST_OF(PROC));
    PROC->W.MODULE = 0;
  }
  ProcStart(SALLY_TOKEN_SCRIPT, PROC_OF(PROC));
  return PROC;
}

#pragma use_lmw_stmw on
// puts the units that were picked in front of the others, both in their old order
void SallySortUnits(void) {
  UnitList802D4744 SORTED;
  Unit802BB9C4 *NEXT;
  Unit802BB9C4 *REST_NEXT;
  Unit802BB9C4 *SORTED_NEXT;
  u32 NOT_SHOWN;
  Unit802BB9C4 *UNIT;
  Unit802BB9C4 *REST;
  Unit802BB9C4 *MOVED;

  ForceInit(&SORTED, FACTION_PLAYER);
  for (UNIT = (Unit802BB9C4 *)lbl_802D4744[FACTION_PLAYER].first; UNIT != NULL; UNIT = NEXT) {
    NEXT = UNIT->NEXT;
    if (!(UNIT->FLAGS & UNIT_NOT_SHOWN)) {
      ForceRemoveUnit((UnitList802D4744 *)UNIT->GROUP, UNIT);
      ForceAddUnit(&SORTED, UNIT);
    }
  }
  for (REST = (Unit802BB9C4 *)lbl_802D4744[FACTION_PLAYER].first; REST != NULL; REST = REST_NEXT) {
    REST_NEXT = REST->NEXT;
    if (!(REST->FLAGS & UNIT_NOT_SHOWN)) {
      break;
    }
    ForceRemoveUnit((UnitList802D4744 *)REST->GROUP, REST);
    ForceAddUnit(&SORTED, REST);
    REST->FLAGS |= UNIT_NOT_SHOWN;
  }
  // the way through the other list clears the flags
  for (MOVED = (Unit802BB9C4 *)SORTED.first; MOVED != NULL; MOVED = SORTED_NEXT) {
    SORTED_NEXT = MOVED->NEXT;
    NOT_SHOWN = MOVED->FLAGS & UNIT_NOT_SHOWN;
    ForceRemoveUnit((UnitList802D4744 *)MOVED->GROUP, MOVED);
    ForceAddUnit(&lbl_802D4744[FACTION_PLAYER], MOVED);
    if (NOT_SHOWN) {
      MOVED->FLAGS |= UNIT_NOT_SHOWN;
    }
  }
}
#pragma use_lmw_stmw reset

// a unit has reached its new place
void SallyJumpEnd(SallyMoveProc *MOVE) {
  UnitSetPosition((void *)MOVE->W.UNIT, MOVE->W.UTARGET_X, MOVE->W.UTARGET_Y);
  UnitUpdatePlace((Unit802BB9C4 *)MOVE->W.UNIT);
}
}

// the square root of the math library, which the compiler puts in place
static inline s32 fpclassf(f32 X) {
  union { f32 VALUE; u32 BITS; } RAW;
  RAW.VALUE = X;
  switch (RAW.BITS & 0x7F800000) {
  case 0x7F800000:
    if (RAW.BITS & 0x007FFFFF) return 1;
    return 2;
  case 0:
    if (RAW.BITS & 0x007FFFFF) return 5;
    return 3;
  }
  return 4;
}

static inline void take_root(f32 *VALUE) {
  if ((*VALUE) > (0.0f)) {
    f64 GUESS = __frsqrte((f64)(*VALUE));
    GUESS = (0.5) * GUESS * ((3.0) - GUESS * GUESS * (*VALUE));
    GUESS = (0.5) * GUESS * ((3.0) - GUESS * GUESS * (*VALUE));
    GUESS = (0.5) * GUESS * ((3.0) - GUESS * GUESS * (*VALUE));
    *VALUE = (f32)((*VALUE) * GUESS);
    return;
  } else if ((*VALUE) < (0.0)) {
    *VALUE = __float_nan[0];
    return;
  } else if (fpclassf((*VALUE)) == 1) {
    *VALUE = __float_nan[0];
    return;
  }
  return;
}

static inline void span(f32 END, f32 START, f32 *LENGTH, f32 *MIDDLE, f32 *FIRST, f32 *LAST) {
  *FIRST = (f32)(f64)START;
  *LAST = (f32)(f64)END;
  *LENGTH = *LAST - *FIRST;
  *MIDDLE = 0.5f * (*FIRST + *LAST);
}

static inline void twice(f32 VALUE, f32 *RESULT) {
  *RESULT = 2.0f;
  *RESULT *= VALUE;
}

static inline f32 scaled(f32 VALUE, f32 SCALE) {
  return VALUE * SCALE;
}

// the most ticks a jump takes
#define LONGEST_JUMP 48

extern "C" {
// a unit jumps to another place, on a curve through a point above the middle of the way and at most two tiles beside it. the time
// goes from 12 ticks on the spot to 48 for 32 tiles
void SallyJumpBegin(SallyMoveProc *MOVE) {
  f32 MIDDLE_X;
  f32 MIDDLE_Y;
  f32 MIDDLE_Z;
  f32 X0, X1, Y0, Y1, Z0, Z1;
  f32 WAY_X;
  f32 WAY_Y;
  f32 WAY_Z;
  f32 WAY;
  f32 LENGTH;
  f32 SIDE_X;
  f32 SIDE_Y;
  f32 RISE;
  f32 SCALE;
  f32 SIDE;
  f32 CONTROL_X;

  MOVE->W.FROM.x = MOVE->W.UNIT->MODEL_X;
  MOVE->W.FROM.y = MOVE->W.UNIT->MODEL_Y;
  MOVE->W.FROM.z = MapGetHeight(&lbl_802D49F8, MOVE->W.FROM.x, MOVE->W.FROM.y);
  MOVE->W.TO.x = 0.5f + MOVE->W.TARGET_X;
  MOVE->W.TO.y = 0.5f + MOVE->W.TARGET_Y;
  MOVE->W.TO.z = MapGetHeight(&lbl_802D49F8, MOVE->W.TARGET_X, MOVE->W.TARGET_Y);
  span(MOVE->W.TO.x, MOVE->W.FROM.x, &WAY_X, &MIDDLE_X, &X0, &X1);
  span(MOVE->W.TO.y, MOVE->W.FROM.y, &WAY_Y, &MIDDLE_Y, &Y0, &Y1);
  span(MOVE->W.TO.z, MOVE->W.FROM.z, &WAY_Z, &MIDDLE_Z, &Z0, &Z1);
  WAY = WAY_X * WAY_X + WAY_Y * WAY_Y + WAY_Z * WAY_Z;
  take_root(&WAY);
  MOVE->W.DURATION = scaled(12.0f * (32.0f - WAY) + 48.0f * WAY, 1.0f / 32.0f);
  MOVE->W.FRAME = 0;
  SIDE_X = -(MOVE->W.TO.y - MIDDLE_Y);
  SIDE_Y = MOVE->W.TO.x - MIDDLE_X;
  LENGTH = SIDE_X * SIDE_X + SIDE_Y * SIDE_Y;
  take_root(&LENGTH);
  SIDE = LENGTH;
  if (LENGTH > 2.0f) SIDE = 2.0f;
  SCALE = SIDE / LENGTH;
  SIDE_X *= SCALE;
  SIDE_Y *= SCALE;
  CONTROL_X = MIDDLE_X;
  CONTROL_X += SIDE_X;
  MOVE->W.CONTROL.x = CONTROL_X;
  MOVE->W.CONTROL.y = MIDDLE_Y + SIDE_Y;
  twice(SIDE, &RISE);
  MOVE->W.CONTROL.z = MIDDLE_Z - RISE;
  if (MOVE->W.DURATION > LONGEST_JUMP) MOVE->W.DURATION = LONGEST_JUMP;
}

// puts the model of a unit on the curve
static inline void place_on_curve(Unit802BB9C4 **UNIT, Vec *FROM, Vec *CONTROL, Vec *TO, f32 TIME, f32 *FACTOR) {
  f32 X, Y, Z;
  f32 REST;
  Unit802BB9C4 *JUMPER;
  REST = 1.0f - TIME;
  *FACTOR = 2.0f * REST;
  X = FROM->x * (REST * REST) + CONTROL->x * ((*FACTOR) * TIME) + TO->x * (TIME * TIME);
  Y = FROM->y * (REST * REST) + CONTROL->y * ((*FACTOR) * TIME) + TO->y * (TIME * TIME);
  Z = FROM->z * (REST * REST) + CONTROL->z * ((*FACTOR) * TIME) + TO->z * (TIME * TIME);
  JUMPER = *UNIT;
  JUMPER->MODEL_X = X;
  JUMPER->MODEL_Y = Y;
  JUMPER->MODEL_Z = Z;
}

void SallyJumpTick(SallyMoveProc *MOVE) {
  f32 FACTOR;
  f32 TIME = (f32)MOVE->W.FRAME / (f32)MOVE->W.DURATION;
  place_on_curve(&MOVE->W.UNIT, &MOVE->W.FROM, &MOVE->W.CONTROL, &MOVE->W.TO, TIME, &FACTOR);
  if (MOVE->W.FRAME++ == MOVE->W.DURATION) {
    ProcWake(PROC_OF(MOVE));
  }
}

// the cursor goes over all tiles
void SallyCursorFreeTick(void) {
  MapCursorMove();
  MapCursorTick();
}

static inline void go_to_place(BMapSallyCursorProc *CURSOR, Pos802F99C0 *PLACE) {
  CURSOR->W.CURRENT = PLACE;
  BMSetCursor(&lbl_8033A708, PLACE->x, PLACE->y);
}

#pragma use_lmw_stmw on
// the cursor goes from one place to the next with the d-pad, the stick moves it freely
void SallyCursorPlacesTick(BMapSallyCursorProc *PROC) {
  u32 KEYS;
  u8 X = (s32)lbl_8033A708.GRID_X;
  u8 Y = (s32)lbl_8033A708.GRID_Y;
  BMapSallyCursorProc *CURSOR = PROC;

  // whether a script has the buttons. the compiler only gives this the right register in the place of the parameter
  PROC = 0;
  if ((lbl_803753B0 & EVENT_SUSPENDED) && !(lbl_803753B0 & EVENT_PLAYER_PAD)) PROC = (BMapSallyCursorProc *)1;
  if (!(u8)(uptr)PROC) {
    KEYS = PLAYER_PAD->trig;
    if (KEYS & PAD_KEY_LEFT) {
      go_to_place(CURSOR, CURSOR->W.CURRENT->prev);
    }
    if (KEYS & PAD_KEY_UP) {
      go_to_place(CURSOR, CURSOR->W.CURRENT->UP);
    }
    if (KEYS & PAD_KEY_RIGHT) {
      go_to_place(CURSOR, CURSOR->W.CURRENT->next);
    }
    if (KEYS & PAD_KEY_DOWN) {
      go_to_place(CURSOR, CURSOR->W.CURRENT->DOWN);
    }
    if (!(KEYS & (PAD_KEY_LEFT | PAD_KEY_RIGHT | PAD_KEY_DOWN | PAD_KEY_UP))) {
      MapCursorMove();
    }
    if (X != (s8)(s32)lbl_8033A708.GRID_X || Y != (s8)(s32)lbl_8033A708.GRID_Y) {
      SFXPlay("SFX_SYS_CURSOR_MAP_MOVE1", 100);
    }
  }
  MapCursorTick();
}
#pragma use_lmw_stmw reset

// the menu. nothing to do when it opens and when it closes
void SallyMenuOpened(void) {
}

void SallyMenuClosed(void) {
}

// its width, for the words of each language
s32 SallyMenuWidth(void) {
  s32 WIDTH = 0x90;
  switch (SYSTEM_RECORD.lang) {
  case 1:
    WIDTH = 0xb0;
    break;
  case 2:
  case 4:
    WIDTH = 0x80;
    break;
  case 3:
    break;
  }
  return WIDTH;
}

void SallyMenuDrawFrame(Menu802905FC *MODEL, MenuProc *MENU) {
  s32 ROWS;

  ROWS = MENU->W.ITEM_COUNT;
  MODEL->v32(MENU);
  ROWS = ROWS * (s16)MENU->W.MODEL->v20();
  DrawMenuFrame(0, 0, MODEL->v18(), ROWS + 0x20, 2);
}

// draws the cursor, a glow behind the row
void SallyMenuDrawCursor(Menu802905FC *MODEL, MenuProc *MENU) {
  LabelMenuDrawCursor(MODEL, MENU);
  MODEL->v32(MENU);
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(-0.1f);
  Gfx2DStateEnd();
  DrawMenuGlow(MODEL->v18() >> 1, MENU->W.CURSOR_Y + (TextLineHeight(-1, 1.0f) >> 1), (s32)(0.9f * (f32)MODEL->v18()), 0x17, 0xA, 0x28, 1);
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(0.1f);
  Gfx2DStateEnd();
}

s16 SallyMenuX(Menu8028E500 *MODEL) {
  return (s16)((0x260 - MODEL->v18()) >> 1);
}

s32 SallyMenuY(void) {
  return 0x40;
}

// b only closes the help, the preparations can't be left with it
s32 SallyMenuCancel(void) {
  return (u8)HelpIsOpen(&lbl_8033AD68) ? MENU_HELP_CLOSE : MENU_SOUND_MISS;
}

// the buttons of the menu, start is the same as "begin"
s32 SallyMenuInput(Menu8028E500 *MODEL, MenuProc *MENU) {
  MenuItemProc *ITEM;
  u32 PRESSED;

  ITEM = PROC_VIEW_OF(MenuItemProc, ProcByNumber(MENU->W.ITEM_INDICES[MENU->W.CURSOR]));
  if (is_scripted()) {
    return ITEM->W.MODEL->v13(MENU, ITEM);
  }
  PRESSED = PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held);
  SALLY_LAST_CHOICE = ITEM->W.SOURCE_INDEX + SALLY_SELECT_MEMBERS;
  if ((PRESSED & PAD_KEY_A) && !(u8)HelpIsOpen(&lbl_8033AD68)) {
    return ITEM->W.MODEL->v9(MENU, ITEM);
  }
  if (PRESSED & PAD_KEY_B) {
    return MENU->W.MODEL->v6(MENU, ITEM);
  }
  if (PRESSED & PAD_KEY_X) {
    return ITEM->W.MODEL->v10(MENU, ITEM);
  }
  if (PRESSED & PAD_KEY_Y) {
    return MENU->W.MODEL->v7(MENU, ITEM);
  }
  if (PRESSED & PAD_KEY_Z) {
    return ITEM->W.MODEL->v11(MENU, ITEM);
  }
  if ((PRESSED & PAD_KEY_START) && !(u8)HelpIsOpen(&lbl_8033AD68)) {
    PROC_VIEW_OF(BMapSallyProc, (PROC_OF(MENU))->PARENT)->W.RESUME_LABEL = SALLY_AT_MENU;
    lbl_802F99A8.MODE = SALLY_BEGIN;
    return MENU_CLOSE | MENU_SOUND_SELECT;
  }
  return ITEM->W.MODEL->v13(MENU, ITEM);
}

// the entries: the label, the help and the state of each, and what it does. the cursor starts on the one that was picked last

char *SallyBeginLabel(void) {
  return MessageGet("MMM_ENDSALLY");
}

const char *SallyBeginHelp(void) {
  return "MH_BENDSALLY";
}

u8 SallyBeginState(void) {
  return (u8)(SALLY_LAST_CHOICE == SALLY_BEGIN);
}

s32 SallyBeginPick(void *ENTRY, MenuProc *MENU) {
  PROC_VIEW_OF(BMapSallyProc, (PROC_OF(MENU))->PARENT)->W.RESUME_LABEL = SALLY_AT_MENU;
  lbl_802F99A8.MODE = SALLY_BEGIN;
  return MENU_CLOSE | MENU_SOUND_SELECT;
}

#pragma use_lmw_stmw on
// draws the text of an entry in the middle
void SallyItemDraw(Item802905A8 *MODEL, MenuProc *MENU, MenuItemProc *ITEM) {
  const s16 WIDTH = MENU->W.MODEL->v18();
  const s32 TEXT_WIDTH = TextWidth(ITEM->W.MODEL->v4(ITEM), -1, 1.0f);
  MODEL->v17(MENU);
  Gfx2DBeginDraw(6);
  Gfx2DSetTextPosition((WIDTH - TEXT_WIDTH) >> 1, ITEM->W.Y);
  MODEL->v18(ITEM);
  Gfx2DSetText(ITEM->W.MODEL->v4(ITEM));
  Gfx2DEndDraw();
}
#pragma use_lmw_stmw reset

char *SallySaveLabel(void) {
  return MessageGet("MMM_SAVE2");
}

const char *SallySaveHelp(void) {
  return "MH_BSAVE";
}

// the last chapter before the trial maps
#define LAST_CHAPTER_ID 0x1F

// no save on a trial map, or without a memory card
u8 SallySaveState(void) {
  if (lbl_8033A708.CHAPTER > (u32)LAST_CHAPTER_ID) {
    return MENU_ITEM_GREY;
  }
  if (!(lbl_803753B0 & EVENT_SUSPENDED) && (SystemIsValid(&SYSTEM_RECORD) == 0)) {
    return MENU_ITEM_GREY;
  }
  return SALLY_LAST_CHOICE == SALLY_SAVE;
}

s32 SallySavePick(void *ENTRY, MenuProc *MENU, MenuItemProc *ITEM) {
  f32 X;
  f32 Y;

  if (ITEM->W.STATE == MENU_ITEM_GREY) {
#ifdef __MWERKS__
    { s16 LEFT = MENU->W.MODEL->v21(); X = LEFT + ITEM->W.X; }
    { s16 TOP = MENU->W.MODEL->v22(); Y = TOP + ITEM->W.Y; }
#else
    X = MENU->W.X + ITEM->W.X;
    Y = MENU->W.Y + ITEM->W.Y;
#endif
    if (lbl_8033A708.CHAPTER > LAST_CHAPTER_ID) {
      PopupHelpOpen("MH_SAL_TRIAL_SAVE_NG", MENU, X, Y);
    } else if (!(lbl_803753B0 & EVENT_SUSPENDED) && !SystemIsValid(&SYSTEM_RECORD)) {
      PopupHelpOpen("MH_MC_CERTITY_NG", MENU, X, Y);
    }
    return 0;
  }
  lbl_802F99A8.MODE = SALLY_SAVE;
  return MENU_CLOSE | MENU_SOUND_SELECT;
}

char *SallyOptionsLabel(void) {
  return MessageGet("MBM_ENV");
}

const char *SallyOptionsHelp(void) {
  return "MH_BMENV";
}

u8 SallyOptionsState(void) {
  return (u8)(SALLY_LAST_CHOICE == SALLY_OPTIONS);
}

s32 SallyOptionsPick(void) {
  lbl_802F99A8.MODE = SALLY_OPTIONS;
  return MENU_CLOSE | MENU_SOUND_SELECT;
}

char *SallyStatusLabel(void) {
  return MessageGet("MBM_STAT");
}

const char *SallyStatusHelp(void) {
  return "MH_BMJKY";
}

u8 SallyStatusState(void) {
  return (u8)(SALLY_LAST_CHOICE == SALLY_STATUS);
}

s32 SallyStatusPick(void) {
  lbl_802F99A8.MODE = SALLY_STATUS;
  return MENU_CLOSE | MENU_SOUND_SELECT;
}

char *SallyBasesLabel(void) {
  return MessageGet("MMM_TOBASES");
}

const char *SallyBasesHelp(void) {
  return "MH_BTOBASES";
}

// not there in a chapter without a scene in the base before it
u8 SallyBasesState(void) {
  if (IdentFind("Opening1") == NULL) {
    return MENU_ITEM_HIDDEN;
  }
  return SALLY_LAST_CHOICE == SALLY_TO_BASES;
}

s32 SallyBasesPick(void) {
  lbl_802F99A8.MODE = SALLY_TO_BASES;
  return MENU_CLOSE | MENU_SOUND_SELECT;
}

char *SallyOutfitLabel(void) {
  return MessageGet("MMM_ITEM_DISPOS");
}

const char *SallyOutfitHelp(void) {
  return "MH_BOUTFIT";
}

u8 SallyOutfitState(void) {
  return (u8)(SALLY_LAST_CHOICE == SALLY_OUTFIT);
}

s32 SallyOutfitPick(void) {
  lbl_802F99A8.MODE = SALLY_OUTFIT;
  return MENU_CLOSE | MENU_SOUND_SELECT;
}

char *SallyViewMapLabel(void) {
  return MessageGet("MMM_VIEWMAP");
}

const char *SallyViewMapHelp(void) {
  return "MH_BVIEWMAP";
}

u8 SallyViewMapState(void) {
  return (u8)(SALLY_LAST_CHOICE == SALLY_VIEW_MAP);
}

s32 SallyViewMapPick(void) {
  lbl_802F99A8.MODE = SALLY_VIEW_MAP;
  return MENU_CLOSE | MENU_SOUND_SELECT;
}

char *SallyPlacesLabel(void) {
  return MessageGet("MMM_CHDISPOS");
}

const char *SallyPlacesHelp(void) {
  return "MH_BCHDISPOS";
}

u8 SallyPlacesState(void) {
  return (u8)(SALLY_LAST_CHOICE == SALLY_CHANGE_PLACES);
}

s32 SallyPlacesPick(void) {
  lbl_802F99A8.MODE = SALLY_CHANGE_PLACES;
  return MENU_CLOSE | MENU_SOUND_SELECT;
}

char *SallyMembersLabel(void) {
  return MessageGet("MMM_SELSALLY");
}

const char *SallyMembersHelp(void) {
  return "MH_BSELSALLY";
}

// the cursor of the map, a jump, and a token that is there while a script runs before the preparations
PORT_SECTION(".data") ProcWord SALLY_CURSOR_SCRIPT[10] = {
  0x00002003, (ProcWord)"BMapSallyCursorProc",
  0x0000100A,
  // SALLY_CURSOR_FREE
  0x00001001,
  0x0000201A, (ProcWord)&SallyCursorFreeTick,
  // SALLY_CURSOR_ON_PLACES
  0x00011001,
  0x0000201A, (ProcWord)&SallyCursorPlacesTick,
  0x00000000};

PORT_SECTION(".data") ProcWord SALLY_JUMP_SCRIPT[8] = {
  0x0000100A,
  0x00002004, (ProcWord)&SallyJumpEnd,
  0x0000200F, (ProcWord)&SallyJumpBegin,
  0x0000201A, (ProcWord)&SallyJumpTick,
  0x00000000};

PORT_SECTION(".data") ProcWord SALLY_TOKEN_SCRIPT[5] = {0x00002003, (ProcWord)"E_SallyToken", 0x00001007, 0x0000100B, 0x00000000};

#ifdef __MWERKS__
PORT_SECTION(".data") void *SALLY_MENU_ITEMS[10] = {
  &lbl_80375CA0, &lbl_80375CA8, &lbl_80375CB0, &lbl_80375CB8, &lbl_80375CC0, &lbl_80375CC8, &lbl_80375CD0, &lbl_80375CD8,
  &lbl_80375CE0, NULL};
#endif

void WindowsDraw(BasesListProc *OWNER);
extern char BattleSceneFollowCamera[];
// the script of the preparations. the nine words that end in 1200 behind the menu go to the label for each choice
PORT_SECTION(".data") ProcWord SALLY_SCRIPT[138] = {
  0x00002003, (ProcWord)"BMapSallyProc",
  0x54911001,
  0x00002004, (ProcWord)&SallyEnd,
  0x0000100A,
  0x0000200F, (ProcWord)&CtrlInfoHide,
  0x0000200F, (ProcWord)&SallyLoadPictures,
  0x00001206,
  0x0000201A, (ProcWord)&SallyWaitForPictures,
  0x00002005, (ProcWord)&WindowsDraw,
  0x00002011, (ProcWord)&FadeIsBlack,
  0x00022103, 0x000000C8,
  0x00001001,
  0x0000200F, (ProcWord)&SallyBegin,
  0x0000200F, (ProcWord)&SallyGatherArmy,
  // SALLY_AT_MENU
  0x00011001,
  0x0000200F, (ProcWord)&SallyOpenMenuAgain,
  0x00021201,
#ifdef __MWERKS__
  // rule: bytes the packed script command 0x800D1200, dtk relocated it against BattleSceneFollowCamera
  (ProcWord)((char *)&BattleSceneFollowCamera + 0x2F8),
#else
  0x800D1200,
#endif
  0x81021200,
  0x82041200,
  0x83081200,
  0x840B1200,
  0x850E1200,
  0x860F1200,
  0x87101200,
  0x88091200,
  0x54911001,
  // SALLY_AT_PICK_FIRST
  0x00021001,
  0x0000200F, (ProcWord)&SallyPickFirstBegin,
  0x00031001,
  0x0000201A, (ProcWord)&SallyPickFirstTick,
  // SALLY_AT_PICK_SECOND
  0x00061001,
  0x0000200F, (ProcWord)&SallyPickSecondBegin,
  0x00071001,
  0x0000201A, (ProcWord)&SallyPickSecondTick,
  0x0000200F, (ProcWord)&SallyPlacesChanged,
  0x0002100C,
  // SALLY_AT_VIEW_MAP
  0x00041001,
  0x0000200F, (ProcWord)&SallyViewMapBegin,
  0x00051001,
  0x0000201A, (ProcWord)&SallyViewMapTick,
  0x0001100C,
  // SALLY_AT_OUTFIT
  0x00081001,
  0x0000200F, (ProcWord)&SallyOpenOutfit,
  0x0000201A, (ProcWord)&SallyOutfitClosed,
  0x0001100C,
  // SALLY_AT_BEGIN
  0x00091001,
  0x0000200F, (ProcWord)&SallyAskBegin,
  0x000A1001,
  0x0000200F, (ProcWord)&SallyBeginAnswer,
  // SALLY_AT_ASK_BASES
  0x000B1001,
  0x0000200F, (ProcWord)&SallyAskBases,
  0x000C1001,
  0x0000200F, (ProcWord)&SallyBasesAnswer,
  // SALLY_AT_SELECT_MEMBERS
  0x000D1001,
  0x0000200F, (ProcWord)&SallyOpenUnitList,
  0x0000201A, (ProcWord)&SallyUnitListClosed,
  0x0000200F, (ProcWord)&CtrlInfoHide,
  0x0001100C,
  // SALLY_AT_STATUS
  0x000E1001,
  0x00032103, 0x00000032,
  0x00001104,
  0x0000200F, (ProcWord)&SallyOpenStatus,
  0x0000201A, (ProcWord)&SallyStatusClosed,
  0x0000200F, (ProcWord)&CtrlInfoHide,
  0x0001100C,
  // SALLY_AT_OPTIONS
  0x000F1001,
  0x00032103, 0x00000032,
  0x00001104,
  0x0000200F, (ProcWord)&SallyOpenOptions,
  0x0000201A, (ProcWord)&SallyOptionsClosed,
  0x0000200F, (ProcWord)&CtrlInfoHide,
  0x0001100C,
  // SALLY_AT_SAVE
  0x00101001,
  0x00032102, 0x00000085,
  0x00001104,
  0x0000200F, (ProcWord)&SallyOpenSave,
  0x00022103, 0x00000085,
  0x0000201A, (ProcWord)&SallySaveClosed,
  0x0000200F, (ProcWord)&CtrlInfoHide,
  0x0001100C,
  // SALLY_AT_UNIT_WINDOW
  0x00111001,
  0x0000200F, (ProcWord)&SallyOpenUnitWindow,
  0x0000201A, (ProcWord)&SallyUnitWindowClosed,
  0x0000200F, (ProcWord)&CtrlInfoHide,
  0x54911001,
  // SALLY_AT_BASES
  0x00121001,
  0x00032103, 0x0000012C,
  0x00001104,
  0x0000200F, (ProcWord)&SallyGoToBases,
  0x00001023,
  // SALLY_AT_END
  0x00131001,
  0x00000000};

#ifdef __MWERKS__
PORT_SECTION(".data") void *SALLY_MENU_VTABLE[35] = {
  NULL, NULL, (void *)&MenuTitleDefault, (void *)&MenuOpensWithoutCursor, (void *)&SallyMenuDrawFrame, (void *)&SallyMenuOpened, (void *)&SallyMenuClosed,
  (void *)&LabelMenuPlaceWindow, (void *)&SallyMenuCancel, (void *)&MenuToggleHelp, (void *)&MenuPressZNop, (void *)&MenuPressStartNop,
  (void *)&SallyMenuDrawCursor, (void *)&MenuMoveCursor, (void *)&MenuPassLeftRight, (void *)&MenuShowCursorOnInput, (void *)&SallyMenuInput,
  (void *)&MenuGetItem, (void *)&CommandMenuItemsX, (void *)&CommandMenuItemsY, (void *)&SallyMenuWidth, (void *)&MenuHeightDefault,
  (void *)&LabelMenuRowHeight, (void *)&SallyMenuX, (void *)&SallyMenuY, (void *)&LabelMenuOpenTicks, (void *)&LabelMenuCloseTicks,
  (void *)&MenuDepthDefault, (void *)&MapMenuOpenSound, (void *)&MapMenuCloseSound, (void *)&MenuCancelSoundDefault, (void *)&MenuErrorSoundDefault,
  (void *)&MenuSelectSoundDefault, (void *)&MenuCursorSoundDefault, (void *)&LabelMenuTransform};

// the functions of an entry, in the order of the slots of Item802905A8. the ones an entry doesn't say itself are those of every entry
#define SALLY_ITEM(LABEL, HELP, STATE, PICK) \
  NULL, NULL, (void *)&MenuItemMessageDefault, (void *)&LABEL, (void *)&HELP, (void *)&MenuItemHelpMessage, (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, \
  (void *)&STATE, (void *)&MenuItemStateAt, (void *)&SallyItemDraw, (void *)&PICK, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, \
  (void *)&MenuItemLeftRightNop, (void *)&MenuItemIdleNop, (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault, (void *)&LabelMenuItemBegin, \
  (void *)&LabelMenuItemColour

u8 SallyMembersState(void);
s32 SallyMembersPick(void);
PORT_SECTION(".data") void *lbl_80299A90[21] = {SALLY_ITEM(SallyBeginLabel, SallyBeginHelp, SallyBeginState, SallyBeginPick)};
PORT_SECTION(".data") void *lbl_80299AE4[21] = {SALLY_ITEM(SallySaveLabel, SallySaveHelp, SallySaveState, SallySavePick)};
PORT_SECTION(".data") void *lbl_80299B38[21] = {SALLY_ITEM(SallyOptionsLabel, SallyOptionsHelp, SallyOptionsState, SallyOptionsPick)};
PORT_SECTION(".data") void *lbl_80299B8C[21] = {SALLY_ITEM(SallyStatusLabel, SallyStatusHelp, SallyStatusState, SallyStatusPick)};
PORT_SECTION(".data") void *lbl_80299BE0[21] = {SALLY_ITEM(SallyBasesLabel, SallyBasesHelp, SallyBasesState, SallyBasesPick)};
PORT_SECTION(".data") void *lbl_80299C34[21] = {SALLY_ITEM(SallyOutfitLabel, SallyOutfitHelp, SallyOutfitState, SallyOutfitPick)};
PORT_SECTION(".data") void *lbl_80299C88[21] = {SALLY_ITEM(SallyViewMapLabel, SallyViewMapHelp, SallyViewMapState, SallyViewMapPick)};
PORT_SECTION(".data") void *lbl_80299CDC[21] = {SALLY_ITEM(SallyPlacesLabel, SallyPlacesHelp, SallyPlacesState, SallyPlacesPick)};
PORT_SECTION(".data") void *lbl_80299D30[21] = {SALLY_ITEM(SallyMembersLabel, SallyMembersHelp, SallyMembersState, SallyMembersPick)};
#else
u8 SallyMembersState(void);
s32 SallyMembersPick(void);
#endif

PORT_SECTION(".data") void *__vt__9V80299D84[3] = {0x00000000, 0x00000000, 0x00000000};
}

#ifndef __MWERKS__
namespace {
class Menu80299A04 : public Menu802905FC {
public:
  void v2(MenuProc *MENU) override { SallyMenuDrawFrame(this, MENU); }
  void v3(MenuProc *MENU) override { SallyMenuOpened(); }
  void v4(MenuProc *MENU) override { SallyMenuClosed(); }
  s32 v6(MenuProc *MENU, MenuItemProc *ITEM) override { return SallyMenuCancel(); }
  void v10(MenuProc *MENU) override { SallyMenuDrawCursor(this, MENU); }
  u8 v14(MenuProc *MENU) override { return SallyMenuInput(this, MENU); }
  s16 v18() override { return SallyMenuWidth(); }
  s16 v21() override { return SallyMenuX(this); }
  s16 v22() override { return SallyMenuY(); }
  char *v26() override { return MapMenuOpenSound(); }
  char *v27() override { return MapMenuCloseSound(); }
};

class Item80299A90Base : public Item802905A8 {
public:
  void v8(MenuProc *MENU, MenuItemProc *ITEM) override { SallyItemDraw(this, MENU, ITEM); }
};

class Item80299D30 : public Item80299A90Base {
public:
  char *v1() override { return SallyMembersLabel(); }
  char *v2() override { return const_cast<char *>(SallyMembersHelp()); }
  s32 v6() override { return SallyMembersState(); }
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) override { return SallyMembersPick(); }
};

class Item80299CDC : public Item80299A90Base {
public:
  char *v1() override { return SallyPlacesLabel(); }
  char *v2() override { return const_cast<char *>(SallyPlacesHelp()); }
  s32 v6() override { return SallyPlacesState(); }
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) override { return SallyPlacesPick(); }
};

class Item80299C88 : public Item80299A90Base {
public:
  char *v1() override { return SallyViewMapLabel(); }
  char *v2() override { return const_cast<char *>(SallyViewMapHelp()); }
  s32 v6() override { return SallyViewMapState(); }
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) override { return SallyViewMapPick(); }
};

class Item80299C34 : public Item80299A90Base {
public:
  char *v1() override { return SallyOutfitLabel(); }
  char *v2() override { return const_cast<char *>(SallyOutfitHelp()); }
  s32 v6() override { return SallyOutfitState(); }
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) override { return SallyOutfitPick(); }
};

class Item80299BE0 : public Item80299A90Base {
public:
  char *v1() override { return SallyBasesLabel(); }
  char *v2() override { return const_cast<char *>(SallyBasesHelp()); }
  s32 v6() override { return SallyBasesState(); }
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) override { return SallyBasesPick(); }
};

class Item80299B8C : public Item80299A90Base {
public:
  char *v1() override { return SallyStatusLabel(); }
  char *v2() override { return const_cast<char *>(SallyStatusHelp()); }
  s32 v6() override { return SallyStatusState(); }
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) override { return SallyStatusPick(); }
};

class Item80299B38 : public Item80299A90Base {
public:
  char *v1() override { return SallyOptionsLabel(); }
  char *v2() override { return const_cast<char *>(SallyOptionsHelp()); }
  s32 v6() override { return SallyOptionsState(); }
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) override { return SallyOptionsPick(); }
};

class Item80299AE4 : public Item80299A90Base {
public:
  char *v1() override { return SallySaveLabel(); }
  char *v2() override { return const_cast<char *>(SallySaveHelp()); }
  s32 v6() override { return SallySaveState(); }
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) override { return SallySavePick(this, MENU, ITEM); }
};

class Item80299A90 : public Item80299A90Base {
public:
  char *v1() override { return SallyBeginLabel(); }
  char *v2() override { return const_cast<char *>(SallyBeginHelp()); }
  s32 v6() override { return SallyBeginState(); }
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) override { return SallyBeginPick(this, MENU); }
};
}

PORT_C_BEGIN
Item80299D30 lbl_80375CA0;
Item80299CDC lbl_80375CA8;
Item80299C88 lbl_80375CB0;
Item80299C34 lbl_80375CB8;
Item80299BE0 lbl_80375CC0;
Item80299B8C lbl_80375CC8;
Item80299B38 lbl_80375CD0;
Item80299AE4 lbl_80375CD8;
Item80299A90 lbl_80375CE0;
Menu80299A04 SALLY_MENU;
PORT_C_END

static void open_sally_menu(Proc802B0BB8 *PARENT) {
  static Item8028E4B4 *const ITEMS[] = {
    &lbl_80375CA0, &lbl_80375CA8, &lbl_80375CB0, &lbl_80375CB8, &lbl_80375CC0,
    &lbl_80375CC8, &lbl_80375CD0, &lbl_80375CD8, &lbl_80375CE0, NULL
  };
  SALLY_MENU.LIST = ITEMS;
  port_menu_open(&SALLY_MENU, PARENT, 0);
#ifdef FEPOR_RUNTIME
  fepor_input_anchor_next_poll("fepor: deployment menu opened");
#endif
}
#endif
