#include "m2c/m2c_prelude.h"
#include "game/menu/menu_model_cxx.h"
#include "game/menu/class_tags.h"
#include "game/event/event_pad.h"
#include "game/map/mind_ids.h"
#include "game/unit/unit_ids.h"
#include "game/save/system_record.h"
#include "game/bases/bases_work.h"
#include "game/menu/menu_work.h"
#include "game/menu/menu_item_work.h"
#include "game/menu/menu_window_vtbl.h"
#include "game/map/map_overlay_vtbl.h"
#include "game/native_vtbl.h"
#include "game/menu/ref_window_vtbl.h"
#include "game/unit/unit_record.h"
#include "game/system/proc_record.h"
#include "game/unit/unit_lists.h"
#include "game/system/pad_record.h"
#include "game/map/mind_record.h"
#include "game/map/target_list.h"
#include "game/menu/help_window_record.h"
#include "game/map/map_camera_lock.h"
#include "game/map/auxiliary_last_entry.h"
#include "game/map/auxiliary_reach_unit.h"
#include "game/map/game_state.h"
#include "game/window_and_item_vtbl.h"
#include "game/menu/menu_vtables.h"
#include "game/game_new.h"
#include "game/map/map_grids.h"
#include "game/menu/menu_prompts.h"
#include "game/menu/prompt_menu.h"
#include "game/proto/window_find.h"
#ifdef __MWERKS__
#include "game/map/auxiliary_menu_object.h"
PORT_LAYOUT(AuxiliaryMenuStorage, PORT_OFFSET(Obj80376660, vt4) == 4 && sizeof(Obj80376660) == 8)
#else
static void open_auxiliary_menu(Proc802B0BB8 *PARENT);
#endif
PORT_C_BEGIN
#include "game/proto/text_functions.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/map_functions.h"
#include "game/proto/menu_functions.h"
#include "game/proto/menu_functions_apart.h"
#include "game/proto/window_list_destroy.h"
#include "game/proto/menu_providers.h"
#include "game/proto/Prim2D.h"
#include "game/proto/proc.h"
#include "game/proto/text_draw.h"
#include "game/proto/map_camera.h"
#include "game/proto/map_route.h"
#include "game/proto/menu.h"
#include "game/proto/unit_action.h"
#include "game/proto/kouho_selector.h"
#include "game/proto/move_limit_view.h"
#include "game/proto/map_item_menus.h"
#include "game/proto/unit_status.h"
#include "game/proto/fade.h"
#include "game/proto/menu_frames.h"
#include "game/proto/tex_db.h"
#include "game/proto/map_cursor.h"
#include "game/proto/dispos.h"
#include "game/proto/unit_list.h"
#include "game/proto/prompt.h"
#include "game/proto/bm_state.h"
#include "game/proto/sound_manager.h"
#include "game/proto/help_window.h"
#include "game/proto/jyokyo.h"
#include "game/proto/config_screen.h"
#include "game/proto/auxiliary.h"
#ifndef __MWERKS__
#include "game/proto/outfit.h"
#include "game/proto/bases_draw.h"
#endif
PORT_C_END
#pragma cplusplus on
#include "game/proto/text_functions.h"
#include "game/proto/menu_functions.h"
#include "game/proto/menu_functions_apart.h"
#include "game/proto/window_list_destroy.h"
#include "game/proto/menu.h"
#include "game/proto/prompt.h"
#include "game/menu/ui_constructors.h"
#include "game/map/map_overlay.h"
#include "game/bases/help_line.h"
#include "game/str_lifecycle.h"
#undef NULL
#define NULL 0
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
#pragma use_lmw_stmw on

// the strings in the order the original has them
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
  P[44] = "BMapAuxiliaryCursorProc";
  P[45] = "BMapAuxiliaryProc";
  P[46] = "MESS_CONFIRM_EXIT_AUXILIARY";
  P[47] = "MESS_COMMON_HELP00";
  P[48] = "MESS_AUXILIARY_HELP01";
  P[49] = "MESS_AUXILIARY_HELP02";
  P[50] = "MESS_AUXILIARY_HELP03";
  P[51] = "MESS_AUXILIARY_HELP04";
  P[52] = "MESS_AUXILIARY_HELP05";
  P[53] = "SFX_SYS_SELECT1";
  P[54] = "SFX_SYS_ENEMY_UNIT_SELECT1";
  P[55] = "SFX_SYS_ENEMY_UNIT_CANCEL1";
  P[56] = "SFX_SYS_CANCEL1";
  P[57] = "MESS_AUXILIARY_HELP00";
  P[58] = "SFX_SYS_WINDOW_OPEN1";
  P[59] = "SFX_SYS_WINDOW_CLOSE1";
  P[60] = "DefaultMenu";
  P[61] = "SFX_SYS_MISS1";
  P[62] = "SFX_SYS_CURSOR_WINDOW_MOVE1";
  P[63] = "MMM_ENDSALLY";
  P[64] = "MH_BENDSALLY";
  P[65] = "N/A";
  P[66] = "DefaultMenuItem";
  P[67] = "MBM_ENV";
  P[68] = "MH_BMENV";
  P[69] = "MBM_STAT";
  P[70] = "MH_BMJKY";
  P[71] = "MMM_ITEM_DISPOS";
  P[72] = "MH_BOUTFIT";
  P[73] = "MMM_VIEWMAP";
  P[74] = "MH_BVIEWMAP";
  P[75] = "MMM_CHDISPOS";
  P[76] = "MH_BCHDISPOS";
  P[77] = "MH_AUX_CHDISPOS_NG";
  P[78] = "MMM_SELAUXILIARY";
  P[79] = "MH_BSELAUXILIARY";
  P[80] = "\203w\203\213\203v\203f\203t\203H\203\213\203g\217\356\225\361";
  P[81] = "string constructor: n > max_size\012";
  P[82] = "basic_string::length error.  Resizing out of range\012";
  P[83] = "Memory allocation failure";
}

extern "C" {
extern ProcWord AUXILIARY_TILES_SCRIPT[];
extern ProcWord AUXILIARY_SCRIPT[];
#ifdef __MWERKS__
extern void *lbl_802A43BC[];
extern void *lbl_802A454C[];
extern void *lbl_802A45D8[];
extern void *lbl_802A462C[];
extern void *lbl_802A4680[];
extern void *lbl_802A46D4[];
extern void *lbl_802A4728[];
extern void *lbl_802A477C[];
extern void *lbl_802A47D0[];
void *__nw__FUl(u32 SIZE);
struct Alloc;
StrRaw *__ct__3StrFPCcRC5Alloc(StrRaw *STRING, const char *TEXT, const struct Alloc *ALLOCATOR);
StrRaw *__dt__3StrFv(StrRaw *STRING, s16 FLAGS);
BasesOutfitProc *OutfitOpen(Proc802B0BB8 *PARENT);
void *BasesRectsGetPath(void);
s32 BasesPicturesAreReady(void);
void BasesPicturesLoad(void);
void BasesPicturesPreload(void);
void BasesPicturesRelease(void);
#endif
#ifdef PORT_GAME_SDK
u32 strlen(const char *TEXT);
#endif
// whether AUXILIARY_REACH_UNIT has been set up
extern s8 lbl_80376624;
void CtrlInfoHide(void);
void WindowsDraw(BasesListProc *PROC);
void *ModuleLoad(const char *KEY);
void ModuleRelease(void *MODULE);
void CachePreload(void *KEY);
u8 CacheIsReady(void *KEY);

void LabelMenuDrawCursor(void *MODEL, MenuProc *MENU);
void AuxiliaryOpenMenu(BMapAuxiliaryProc *PROC);
void AuxiliaryAddShade(BMapAuxiliaryProc *PROC);
void AuxiliarySortUnits(void);
s32 AuxiliaryBeginPick(Item8028E4B4 *ITEM, MenuProc *MENU);
u8 AuxiliaryUnitsState(void);
s32 AuxiliaryUnitsPick(void);

// the entries of the menu, in the order they have in it. MODE has the one that was picked
enum AuxiliaryEntry {
  ENTRY_PICK_UNITS = 0x80,
  ENTRY_CHANGE_PLACES,
  ENTRY_VIEW_MAP,
  ENTRY_OUTFIT,
  ENTRY_STATUS,
  ENTRY_OPTIONS,
  ENTRY_BEGIN
};

// the labels of the script
enum AuxiliaryLabel {
  AT_MENU = 1,
  AT_MAP,
  AT_OUTFIT = 4,
  AT_ASK_BEGIN,
  AT_ASKED,
  AT_PICK_UNITS,
  AT_STATUS,
  AT_OPTIONS,
  AT_UNIT_STATUS,
  AT_END
};

// the id of the dark layer over the map behind the menu
#define SHADE_ID 0x40

#pragma force_active on

// asks whether everything is ready
void AuxiliaryAskBegin(Proc802B0BB8 *PARENT) {
#ifdef __MWERKS__
  PromptMenu8013CABC *PROMPT;

  PROMPT = (PromptMenu8013CABC *)PromptNew(MessageGet("MESS_CONFIRM_EXIT_AUXILIARY"));
  PROMPT->SHOW_PANEL = 1;
  MenuOpen(PROMPT, PARENT, 0);
#else
  port_open_exit_prompt(PARENT, MessageGet("MESS_CONFIRM_EXIT_AUXILIARY"), "fepor: auxiliary exit dialog opened");
#endif
}

// whether the screen is open
s32 AuxiliaryIsOpen(void) {
  return ProcFind(AUXILIARY_SCRIPT) != 0;
}

// opens the screen that puts units of the player on the map in the middle of a chapter. PLACES names the tiles they come to, and with a
// PARENT that process waits for it. NULL when nobody is left
u8 *AuxiliaryOpen(char *PLACES, void *PARENT) {
  BMapAuxiliaryProc *PROC;
  u8 ALLOCATOR[4];

  if (ForceGetCount(&lbl_802D4744[FACTION_ABSENT]) == 0) {
    return NULL;
  }
  if (PARENT != NULL) {
    PROC = PROC_VIEW_OF(BMapAuxiliaryProc, ProcStartBlocking(AUXILIARY_SCRIPT, (Proc802B0BB8 *)PARENT));
  } else {
    PROC = PROC_VIEW_OF(BMapAuxiliaryProc, ProcStart(AUXILIARY_SCRIPT, (Proc802B0BB8 *)PARENT));
  }
  if (PROC != NULL) {
    WindowListInit(BASES_LIST_OF(PROC));
    __ct__3StrFPCcRC5Alloc(&PROC->W.STRING, "", (struct Alloc *)ALLOCATOR);
    PROC->W.MODULE = 0;
  }
  StrAssignChars(&PROC->W.STRING, (sptr)PLACES, strlen(PLACES));
  return (u8 *)PROC;
}

#define UNIT_FLAGS_OF(UNIT) (((Unit802BB9C4 *)(UNIT))->FLAGS)

// a on a unit of the list, which takes part or doesn't any more. 1 when that changed, 0 for a unit that can't or with all tiles taken
s32 AuxiliaryPickUnit(void *LIST, void *PICKED) {
  s32 FLAGS;
  s32 CHANGED;
  s32 COUNT;
  Unit802BB9C4 *UNIT;
  s32 UNIT_FLAGS;

  CHANGED = 0;
  FLAGS = UNIT_FLAGS_OF(PICKED);
  if (FLAGS & UNIT_AUXILIARY) {
    UNIT_FLAGS_OF(PICKED) = FLAGS & ~UNIT_AUXILIARY;
    return 1;
  }
  if (FLAGS & UNIT_NOT_AVAILABLE) {
    return 0;
  }
  COUNT = 0;
  UNIT = (Unit802BB9C4 *)lbl_802D4744[FACTION_ABSENT].first;
  while (UNIT != NULL) {
    UNIT_FLAGS = UNIT_FLAGS_OF(UNIT);
    UNIT = UNIT->NEXT;
    if (UNIT_FLAGS & UNIT_AUXILIARY) {
      COUNT++;
    }
  }
  if (COUNT < lbl_802F99C0.count) {
    UNIT_FLAGS_OF(PICKED) |= UNIT_AUXILIARY;
    CHANGED = 1;
  }
  return CHANGED;
}

// after the status of a unit on the map
void AuxiliaryStatusClosed(BMapAuxiliaryProc *PROC) {
  WindowsShow(BASES_LIST_OF(PROC));
  ProcGoto(PROC_OF(PROC), PROC->W.RESUME_LABEL);
}

void AuxiliaryOpenStatus(BMapAuxiliaryProc *PROC) {
  WindowsHide(BASES_LIST_OF(PROC));
  UnitStatusOpen(lbl_802F99A8.UNIT, PROC, 0);
}

// the empty line at the bottom that says what to do
static inline void add_help_line(BMapAuxiliaryProc *PROC) {
  V8029DD78 *LINE;
  V8029DD78 *ADDED;

#ifdef __MWERKS__
  LINE = (V8029DD78 *)__nw__FUl(sizeof(V8029DD78));
  if (LINE != NULL) {
    init_help_line(LINE, 0x316);
  }
#else
  LINE = new V8029DD78(0, 0x190, 0x260, 0x30, 0x316, 1.0f);
#endif
  LINE->ID = HELP_LINE_ID;
  LINE->ALIGN = LABEL_CENTER;
  StrAssignChars(&LINE->LABEL, (sptr)"", strlen(""));
  LINE->DRAW_FLAGS |= 0x10;
  LINE->STYLE = 1;
  WindowAdd(BASES_LIST_OF(PROC), LINE);
  ADDED = (V8029DD78 *)WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0);
  if (ADDED != NULL) {
    ADDED->STYLE = 0;
  }
}

#pragma push
#pragma opt_common_subs off
// after the list of units. the units that take part go to the front
void AuxiliaryUnitsPicked(BMapAuxiliaryProc *PROC) {
  switch (lbl_802F99A8.MODE) {
  case 0x81:
    ProcGoto(PROC_OF(PROC), AT_END);
    break;
  default:
    ProcUnhold(PROC->W.MENU);
    add_help_line(PROC);
    AuxiliarySortUnits();
    ProcWake(PROC_OF(PROC));
    break;
  }
}
#pragma pop

// the list of units has a help line of its own
void AuxiliaryOpenUnits(BMapAuxiliaryProc *PROC) {
  struct V8029C298 *LINE;

  UnitListOpenAuxiliary((void *)AuxiliaryPickUnit, PROC);
  ProcHold(PROC->W.MENU);
  LINE = WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0);
  if (LINE != NULL) {
    WindowRemove(BASES_LIST_OF(PROC), LINE);
  }
}

// the answer to the question
void AuxiliaryAnswer(BMapAuxiliaryProc *PROC) {
  MapCameraUnlock();
  switch (lbl_802F99A8.MODE) {
  case PROMPT_YES:
    ProcGoto(PROC_OF(PROC), AT_END);
    break;
  case PROMPT_NO:
    ProcGoto(PROC_OF(PROC), PROC->W.RESUME_LABEL);
    break;
  }
}

static inline void set_help_line(BMapAuxiliaryProc *PROC, const char *MESSAGE) {
  struct V8029C298 *LINE = WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0);
  if (LINE != NULL) {
    set_window_message(LINE, MESSAGE);
  }
}

void AuxiliaryAsk(BMapAuxiliaryProc *PROC) {
  AuxiliaryAddShade(PROC);
  MapCameraLock();
  AuxiliaryAskBegin(PROC_OF(PROC));
  set_help_line(PROC, "MESS_COMMON_HELP00");
}

void AuxiliaryOptionsClosed(BMapAuxiliaryProc *PROC) {
  WindowsShow(BASES_LIST_OF(PROC));
  MapWindowsHide();
  ProcWake(PROC_OF(PROC));
}

// opens the options
void AuxiliaryOpenOptions(BMapAuxiliaryProc *PROC) {
  WindowsHide(BASES_LIST_OF(PROC));
  ConfigOpen(PROC);
}

void AuxiliaryJyokyoClosed(BMapAuxiliaryProc *PROC) {
  WindowsShow(BASES_LIST_OF(PROC));
  MapWindowsHide();
  ProcWake(PROC_OF(PROC));
}

// opens the status of the chapter
void AuxiliaryOpenJyokyo(BMapAuxiliaryProc *PROC) {
  WindowsHide(BASES_LIST_OF(PROC));
  JyokyoOpen(PROC);
}

#pragma push
#pragma opt_common_subs off
// after the outfit
void AuxiliaryOutfitClosed(BMapAuxiliaryProc *PROC) {
  add_help_line(PROC);
  ProcUnhold(PROC->W.MENU);
  ProcWake(PROC_OF(PROC));
}
#pragma pop

void AuxiliaryOpenOutfit(BMapAuxiliaryProc *PROC) {
  struct V8029C298 *LINE;

  ProcHold(PROC->W.MENU);
  LINE = WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0);
  if (LINE != NULL) {
    WindowRemove(BASES_LIST_OF(PROC), LINE);
  }
  OutfitOpen(PROC_OF(PROC));
}

// is the reach of any enemy shown
static inline u8 any_reach_marked(void) {
  u8 MARKED = 0;
  Unit802BB9C4 *UNIT = (Unit802BB9C4 *)lbl_802D4744[FACTION_ENEMY].first;
  while (UNIT != NULL) {
    u32 FLAGS = UNIT->FLAGS;
    UNIT = UNIT->NEXT;
    if (FLAGS & UNIT_REACH_MARKED) {
      MARKED = 1;
      break;
    }
  }
  return MARKED;
}

static inline u8 clear_reach_marks(void) {
  Unit802BB9C4 *UNIT = (Unit802BB9C4 *)lbl_802D4744[FACTION_ENEMY].first;
  u8 CLEARED = 0;
  while (UNIT != NULL) {
    Unit802BB9C4 *NEXT = UNIT->NEXT;
    if (UNIT->FLAGS & UNIT_REACH_MARKED) {
      UNIT->FLAGS &= ~UNIT_REACH_MARKED;
      CLEARED = 1;
    }
    UNIT = NEXT;
  }
  return CLEARED;
}

// while the cursor rests, the reach of the unit under it is shown
static inline void show_reach_at_cursor(void) {
  Unit802BB9C4 *UNIT;
  if (lbl_80376624 == 0) {
    AUXILIARY_REACH_UNIT = NULL;
    lbl_80376624 = 1;
  }
  UNIT = UnitAtCursor();
  if (UNIT == NULL && (lbl_803753B0 & MAP_SHOWS_REACH)) {
    MoveLimitViewClose();
  }
  if (event_has_input() || (!(PLAYER_PAD->held & 0xF) && PLAYER_PAD->status->stickX == 0 && PLAYER_PAD->status->stickY == 0)) {
    if (AUXILIARY_REACH_UNIT != UNIT || !(lbl_803753B0 & MAP_SHOWS_REACH)) {
      AUXILIARY_REACH_UNIT = UNIT;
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

// the player looks at the map: a and b set and clear the mark of an enemy's reach, y opens the status of a unit, start the question,
// and z, or a on anything else, goes back to the menu
void AuxiliaryMapInput(BMapAuxiliaryProc *PROC) {
  Unit802BB9C4 *UNIT;
  u32 TRIG;

  UNIT = UnitAtCursor();
  if (UNIT != NULL) {
    if (FactionGetRelation(FACTION_PLAYER, UNIT->GROUP->FACTION) == 1) {
      if (!(UNIT->FLAGS & UNIT_REACH_MARKED)) {
        set_help_line(PROC, "MESS_AUXILIARY_HELP01");
      } else {
        set_help_line(PROC, "MESS_AUXILIARY_HELP02");
      }
    } else {
      set_help_line(PROC, "MESS_AUXILIARY_HELP03");
    }
  } else if (!any_reach_marked()) {
    set_help_line(PROC, "MESS_AUXILIARY_HELP04");
  } else {
    set_help_line(PROC, "MESS_AUXILIARY_HELP05");
  }
  show_reach_at_cursor();
  if (event_has_input()) {
    return;
  }
  TRIG = PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held);
  if (UNIT != NULL && (TRIG & PAD_KEY_Y)) {
    MapWindowsHide();
    hide_reach();
    MindPickUnitInPlace(&lbl_802F99A8, UNIT);
    SFXPlay("SFX_SYS_SELECT1", 100);
    PROC->W.RESUME_LABEL = AT_MAP;
    ProcGoto(PROC_OF(PROC), AT_UNIT_STATUS);
  } else if (TRIG & PAD_KEY_A) {
    if (UNIT != NULL && FactionGetRelation(FACTION_PLAYER, UNIT->GROUP->FACTION) == 1) {
      if (!(UNIT->FLAGS & UNIT_REACH_MARKED)) {
        UNIT->FLAGS |= UNIT_REACH_MARKED;
        MapUpdateUnits(&lbl_802D49F8);
        UnitMarkReach(UNIT);
        SFXPlay("SFX_SYS_ENEMY_UNIT_SELECT1", 100);
      }
    } else {
      goto back_to_menu;
    }
  } else if (TRIG & PAD_KEY_B) {
    if (UNIT != NULL && FactionGetRelation(FACTION_PLAYER, UNIT->GROUP->FACTION) == 1) {
      if (UNIT->FLAGS & UNIT_REACH_MARKED) {
        UNIT->FLAGS &= ~UNIT_REACH_MARKED;
        MapUpdateUnits(&lbl_802D49F8);
        UnitMarkReach(UNIT);
        SFXPlay("SFX_SYS_ENEMY_UNIT_CANCEL1", 100);
      }
    } else if (UNIT == NULL) {
      if (clear_reach_marks()) {
        SFXPlay("SFX_SYS_ENEMY_UNIT_CANCEL1", 100);
        MapUpdateUnits(&lbl_802D49F8);
      }
    }
  } else if (TRIG & PAD_KEY_Z) {
  back_to_menu:
    hide_reach();
    SFXPlay("SFX_SYS_CANCEL1", 100);
    ProcGoto(PROC_OF(PROC), AT_MENU);
  } else if (TRIG & PAD_KEY_START) {
    hide_reach();
    PROC->W.RESUME_LABEL = AT_MAP;
    ProcGoto(PROC_OF(PROC), AT_ASK_BEGIN);
  }
}

// the camera is the player's again
static inline void free_camera(void) {
  while (lbl_80375460 != 0) {
    MapCameraUnlock();
  }
}

void AuxiliaryShowMap(BMapAuxiliaryProc *PROC) {
  free_camera();
  MapWindowsSlideIn();
  CtrlInfoHide();
  if (WindowFind(BASES_LIST_OF(PROC), SHADE_ID, 0) != NULL) {
    WindowFadeOut(PROC, WindowFind(BASES_LIST_OF(PROC), SHADE_ID, 0), (void *)1);
  }
}

// opens the menu over the map
void AuxiliaryShowMenu(BMapAuxiliaryProc *PROC) {
  if (lbl_80375460 == 0) {
    MapCameraLock();
  }
  MapWindowsSlideOut();
  AuxiliaryOpenMenu(PROC);
  AuxiliaryAddShade(PROC);
  set_help_line(PROC, "MESS_AUXILIARY_HELP00");
}

#ifdef __MWERKS__
// the seven entries and the menu, each built the first time and followed by the byte that says so
extern s8 lbl_80376625;
extern void *lbl_80376628;
extern s8 lbl_8037662C;
extern void *lbl_80376630;
extern s8 lbl_80376634;
extern void *lbl_80376638;
extern s8 lbl_8037663C;
extern void *lbl_80376640;
extern s8 lbl_80376644;
extern void *lbl_80376648;
extern s8 lbl_8037664C;
extern void *lbl_80376650;
extern s8 lbl_80376654;
extern void *lbl_80376658;
extern s8 lbl_8037665C;

// one constructor for each class, a derived one runs that of its base first and each stores its own table
static inline void construct_8028E500(Obj80376660 *MENU) { MENU->vt4 = MENU_VTABLE8028E500(__vt__9V8028E500); }
static inline void construct_802905FC(Obj80376660 *MENU) { construct_8028E500(MENU); MENU->vt4 = lbl_802905FC; }
static inline void construct_8029051C(Obj80376660 *MENU) { construct_802905FC(MENU); MENU->vt4 = lbl_8029051C; }
static inline void construct_menu(Obj80376660 *MENU) { construct_8029051C(MENU); MENU->vt0 = lbl_802A43BC; MENU->vt4 = lbl_802A454C; }
#define CONSTRUCT_ENTRY(DONE, ENTRY, TABLE) if (DONE == 0) { ENTRY = TABLE; DONE = 1; }
#endif

void AuxiliaryOpenMenu(BMapAuxiliaryProc *PROC) {
#ifdef __MWERKS__
  CONSTRUCT_ENTRY(lbl_80376625, lbl_80376628, lbl_802A47D0)
  CONSTRUCT_ENTRY(lbl_8037662C, lbl_80376630, lbl_802A477C)
  CONSTRUCT_ENTRY(lbl_80376634, lbl_80376638, lbl_802A4728)
  CONSTRUCT_ENTRY(lbl_8037663C, lbl_80376640, lbl_802A46D4)
  CONSTRUCT_ENTRY(lbl_80376644, lbl_80376648, lbl_802A4680)
  CONSTRUCT_ENTRY(lbl_8037664C, lbl_80376650, lbl_802A462C)
  CONSTRUCT_ENTRY(lbl_80376654, lbl_80376658, lbl_802A45D8)
  if (lbl_8037665C == 0) {
    construct_menu(&lbl_80376660);
    lbl_8037665C = 1;
  }
#endif
  lbl_802F99A8.MODE = 0;
#ifdef __MWERKS__
  MenuOpen(&lbl_80376660, PROC_OF(PROC), 0);
#else
  open_auxiliary_menu(PROC_OF(PROC));
#endif
}

#ifdef __MWERKS__
struct Color {
  u8 r, g, b, a;
  Color(u8 R, u8 G, u8 B, u8 A) : r(R), g(G), b(B), a(A) {}
  Color &operator=(const Color &OTHER) {
    if (this != &OTHER) {
      r = OTHER.r;
      g = OTHER.g;
      b = OTHER.b;
      a = OTHER.a;
    }
    return *this;
  }
};

// the window class of the shade, its table stands in another file
static inline void construct_80299D84(Overlay8029C248 *WINDOW) {
  *(void **)WINDOW = __vt__9V80299D84;
  WINDOW->REFERENCES = 0;
}
static inline void construct_8029C298(Overlay8029C248 *WINDOW) {
  construct_80299D84(WINDOW);
  *(void **)WINDOW = __vt__9V8029C298;
  WINDOW->ID = -1;
  WINDOW->LEFT = 0;
  WINDOW->TOP = 0;
  WINDOW->RIGHT = 0x260;
  WINDOW->BOTTOM = 0x1C0;
  WINDOW->CLIENT_LEFT = 0;
  WINDOW->CLIENT_TOP = 0;
  WINDOW->CLIENT_RIGHT = 0x260;
  WINDOW->CLIENT_BOTTOM = 0x1C0;
  WINDOW->ROOT_X = 0;
  WINDOW->ROOT_Y = 0;
  WINDOW->F1E = 0xFF;
  WINDOW->F1F = 0xFF;
  WINDOW->F20 = 0xFF;
  WINDOW->F21 = 0xFF;
  WINDOW->DEPTH = 0x316;
  WINDOW->MOVE_TICKS = 0;
  WINDOW->ZOOM = 1.0f;
  WINDOW->OPACITY = 1.0f;
  WINDOW->BRIGHTNESS = 1.0f;
  WINDOW->DRAW_FLAGS = 0;
  WINDOW->PARENT = 0;
}
static inline void construct_8029C248(Overlay8029C248 *WINDOW) {
  construct_8029C298(WINDOW);
  *(void **)WINDOW = lbl_8029C248;
}
#endif

// makes the map darker behind the menu
void AuxiliaryAddShade(BMapAuxiliaryProc *PROC) {
  Overlay8029C248 *SHADE;

  if (WindowFind(BASES_LIST_OF(PROC), SHADE_ID, 0) == NULL) {
#ifdef __MWERKS__
    SHADE = (Overlay8029C248 *)__nw__FUl(sizeof(Overlay8029C248));
    if (SHADE != NULL) {
      construct_8029C248(SHADE);
    }
    SHADE->ID = SHADE_ID;
    *(Color *)&SHADE->F1E = Color(0, 0, 0, 0x80);
    SHADE->DRAW_FLAGS |= 0x10;
    SHADE->MOVE_TICKS = 8;
    SHADE->OPACITY = 0.0f;
#else
    SHADE = new Overlay8029C248(1.0f);
#endif
    WindowAdd(BASES_LIST_OF(PROC), SHADE);
    WindowFadeIn(PROC, SHADE, (void *)1);
  }
}

// the screen closes, and the units that were picked come to their tiles
void AuxiliaryClose(BMapAuxiliaryProc *PROC) {
  Unit802BB9C4 *NEXT;
  Unit802BB9C4 *UNIT;

  UNIT = (Unit802BB9C4 *)lbl_802D4744[FACTION_ENEMY].first;
  while (UNIT != NULL) {
    NEXT = UNIT->NEXT;
    UNIT->FLAGS &= ~UNIT_REACH_MARKED;
    UNIT = NEXT;
  }
  AuxiliarySortUnits();
  DisposAuxiliaries(StrChars(&PROC->W.STRING));
  MapWindowsHide();
  MapUpdateUnits(&lbl_802D49F8);
  BasesPicturesRelease();
  ModuleRelease(PROC->W.MODULE);
  free_camera();
  if (PROC != NULL) {
    __dt__3StrFv(&PROC->W.STRING, -1);
    WindowListDestroy((struct ElemListObj *)PROC, 0);
  }
  MapCameraRestoreLock();
}

// a tile as DisposGetTiles gives it
struct Tile {
  u8 X;
  u8 Y;
};

#pragma push
#pragma opt_common_subs off
// opens the screen: the tiles are marked, and the menu is not there yet
void AuxiliaryMakeWindows(BMapAuxiliaryProc *PROC) {
  s32 COUNT;
  s32 i;
  Tile TILES[64];

  AUXILIARY_LAST_ENTRY = 0;
  lbl_803753B0 &= ~EVENT_SKIPPED;
  COUNT = DisposGetTiles(StrChars(&PROC->W.STRING), (s8 *)TILES);
  KouhoListClear(&lbl_802F99C0);
  for (i = 0; i < COUNT; i++) {
    KouhoListAdd(&lbl_802F99C0, TILES[i].X, TILES[i].Y, 0, 0);
  }
  PROC->W.MENU = ProcStart(AUXILIARY_TILES_SCRIPT, PROC_OF(PROC));
  PROC->W.MENU->FLAGS |= 4;
  add_help_line(PROC);
  lbl_8033A708.LIST_PAGE = 0;
  lbl_8033A708.LIST_SORT = 0;
  lbl_8033A708.LIST_UNIT = 0;
  MapCameraKeepLock();
}
#pragma pop

// waits for the files
void AuxiliaryLoad(BMapAuxiliaryProc *PROC) {
  if (!CacheIsReady(BasesRectsGetPath()) || BasesPicturesAreReady() == 0) {
    return;
  }
  BasesPicturesLoad();
  PROC->W.MODULE = (struct Hdr80375060 *)ModuleLoad((const char *)BasesRectsGetPath());
  ProcWake(PROC_OF(PROC));
}

void AuxiliaryPreload(void) {
  CachePreload(BasesRectsGetPath());
  BasesPicturesPreload();
}

// sorts the units that are not on the map: those that take part first, then the others, each in the order they had
void AuxiliarySortUnits(void) {
  UnitList802D4744 SORTED;
  Unit802BB9C4 *NEXT;
  UnitList802D4744 *ABSENT;
  Unit802BB9C4 *OTHER;
  Unit802BB9C4 *PICKED;
  Unit802BB9C4 *UNIT;

  ForceInit(&SORTED, FACTION_ABSENT);
  ABSENT = &lbl_802D4744[FACTION_ABSENT];
  for (PICKED = (Unit802BB9C4 *)ABSENT->first; PICKED != NULL; PICKED = NEXT) {
    NEXT = PICKED->NEXT;
    if (PICKED->FLAGS & UNIT_AUXILIARY) {
      ForceRemoveUnit(PICKED->GROUP, PICKED);
      ForceAddUnit(&SORTED, PICKED);
    }
  }
  for (OTHER = (Unit802BB9C4 *)ABSENT->first; OTHER != NULL; OTHER = NEXT) {
    NEXT = OTHER->NEXT;
    if (OTHER->FLAGS & UNIT_AUXILIARY) {
      break;
    }
    ForceRemoveUnit(OTHER->GROUP, OTHER);
    ForceAddUnit(&SORTED, OTHER);
  }
  for (UNIT = (Unit802BB9C4 *)SORTED.first; UNIT != NULL; UNIT = NEXT) {
    NEXT = UNIT->NEXT;
    ForceRemoveUnit(UNIT->GROUP, UNIT);
    ForceAddUnit(ABSENT, UNIT);
  }
}

// the marks on the tiles, drawn on every tick
void AuxiliaryDrawTiles(void) {
  MapCursorMove();
  MapCursorTick();
}

// the menu over the map
void AuxiliaryMenuOpened(void) {
}

void AuxiliaryMenuClosed(void) {
}

// its width, by the length of the entries in the language
s32 AuxiliaryMenuWidth(void) {
  s32 WIDTH = 0x90;
  switch (SYSTEM_RECORD.lang) {
  case LANGUAGE_ENGLISH:
    WIDTH = 0xB0;
    break;
  case LANGUAGE_GERMAN:
  case LANGUAGE_SPANISH:
    WIDTH = 0x80;
    break;
  case LANGUAGE_FRENCH:
    break;
  }
  return WIDTH;
}

void AuxiliaryMenuDraw(Menu802905FC *MODEL, MenuProc *MENU) {
  s32 HEIGHT = MENU->W.ITEM_COUNT;
  MODEL->v32(MENU);
  HEIGHT = HEIGHT * (s16)MENU->W.MODEL->v20();
  DrawMenuFrame(0, 0, MODEL->v18(), HEIGHT + 0x20, 2);
}

// the glow on the entry the hand is on
void AuxiliaryMenuDrawCursor(Menu802905FC *MODEL, MenuProc *MENU) {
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

s16 AuxiliaryMenuX(Menu8028E500 *MODEL) {
  return (0x260 - MODEL->v18()) >> 1;
}

s32 AuxiliaryMenuY(void) {
  return 0x60;
}

static inline bool event_has_buttons(void) {
  return (lbl_803753B0 & EVENT_SUSPENDED) && !(lbl_803753B0 & EVENT_PLAYER_PAD);
}

// the buttons of the menu. start is the same as the last entry
s32 AuxiliaryMenuInput(Menu8028E500 *MODEL, MenuProc *MENU) {
  MenuItemProc *ENTRY;
  u32 TRIG;

  ENTRY = (MenuItemProc *)ProcByNumber(MENU->W.ITEM_INDICES[MENU->W.CURSOR]);
  if (event_has_buttons()) {
    return ENTRY->W.MODEL->v13(MENU, ENTRY);
  }
  TRIG = PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held);
  AUXILIARY_LAST_ENTRY = ENTRY->W.SOURCE_INDEX + ENTRY_PICK_UNITS;
  if ((TRIG & PAD_KEY_A) && !(u8)HelpIsOpen(&lbl_8033AD68)) {
    return ENTRY->W.MODEL->v9(MENU, ENTRY);
  } else if (TRIG & PAD_KEY_B) {
    return MENU->W.MODEL->v6(MENU, ENTRY);
  } else if (TRIG & PAD_KEY_X) {
    return ENTRY->W.MODEL->v10(MENU, ENTRY);
  } else if (TRIG & PAD_KEY_Y) {
    return MENU->W.MODEL->v7(MENU, ENTRY);
  } else if (TRIG & PAD_KEY_Z) {
    return ENTRY->W.MODEL->v11(MENU, ENTRY);
  } else if ((TRIG & PAD_KEY_START) && !(u8)HelpIsOpen(&lbl_8033AD68)) {
    PROC_VIEW_OF(BMapAuxiliaryProc, PROC_OF(MENU)->PARENT)->W.RESUME_LABEL = AT_MENU;
    lbl_802F99A8.MODE = ENTRY_BEGIN;
    return MENU_CLOSE | MENU_SOUND_SELECT;
  } else {
    return ENTRY->W.MODEL->v13(MENU, ENTRY);
  }
}

char *AuxiliaryBeginLabel(void) {
  return MessageGet("MMM_ENDSALLY");
}

char *AuxiliaryBeginHelp(void) {
  return "MH_BENDSALLY";
}

// the cursor starts on the entry it was on
u8 AuxiliaryBeginState(void) {
  return AUXILIARY_LAST_ENTRY == ENTRY_BEGIN;
}

s32 AuxiliaryBeginPick(Item8028E4B4 *ITEM, MenuProc *MENU) {
  BMapAuxiliaryProc *PARENT = PROC_VIEW_OF(BMapAuxiliaryProc, PROC_OF(MENU)->PARENT);
  PARENT->W.RESUME_LABEL = AT_MENU;
  lbl_802F99A8.MODE = ENTRY_BEGIN;
  return MENU_CLOSE | MENU_SOUND_SELECT;
}

// an entry with its text in the middle
void AuxiliaryEntryDraw(Item802905A8 *ITEM, MenuProc *MENU, MenuItemProc *ENTRY) {
  const s16 WIDTH = MENU->W.MODEL->v18();
  const s32 TEXT_WIDTH = TextWidth(ENTRY->W.MODEL->v4(ENTRY), -1, 1.0f);
  ITEM->v17(MENU);
  Gfx2DBeginDraw(6);
  Gfx2DSetTextPosition((WIDTH - TEXT_WIDTH) >> 1, ENTRY->W.Y);
  ITEM->v18(ENTRY);
  Gfx2DSetText(ENTRY->W.MODEL->v4(ENTRY));
  Gfx2DEndDraw();
}

char *AuxiliaryOptionsLabel(void) {
  return MessageGet("MBM_ENV");
}

char *AuxiliaryOptionsHelp(void) {
  return "MH_BMENV";
}

u8 AuxiliaryOptionsState(void) {
  return AUXILIARY_LAST_ENTRY == ENTRY_OPTIONS;
}

s32 AuxiliaryOptionsPick(void) {
  lbl_802F99A8.MODE = ENTRY_OPTIONS;
  return MENU_CLOSE | MENU_SOUND_SELECT;
}

char *AuxiliaryJyokyoLabel(void) {
  return MessageGet("MBM_STAT");
}

char *AuxiliaryJyokyoHelp(void) {
  return "MH_BMJKY";
}

u8 AuxiliaryJyokyoState(void) {
  return AUXILIARY_LAST_ENTRY == ENTRY_STATUS;
}

s32 AuxiliaryJyokyoPick(void) {
  lbl_802F99A8.MODE = ENTRY_STATUS;
  return MENU_CLOSE | MENU_SOUND_SELECT;
}

char *AuxiliaryOutfitLabel(void) {
  return MessageGet("MMM_ITEM_DISPOS");
}

char *AuxiliaryOutfitHelp(void) {
  return "MH_BOUTFIT";
}

u8 AuxiliaryOutfitState(void) {
  return AUXILIARY_LAST_ENTRY == ENTRY_OUTFIT;
}

s32 AuxiliaryOutfitPick(void) {
  lbl_802F99A8.MODE = ENTRY_OUTFIT;
  return MENU_CLOSE | MENU_SOUND_SELECT;
}

char *AuxiliaryViewMapLabel(void) {
  return MessageGet("MMM_VIEWMAP");
}

char *AuxiliaryViewMapHelp(void) {
  return "MH_BVIEWMAP";
}

u8 AuxiliaryViewMapState(void) {
  return AUXILIARY_LAST_ENTRY == ENTRY_VIEW_MAP;
}

s32 AuxiliaryViewMapPick(void) {
  lbl_802F99A8.MODE = ENTRY_VIEW_MAP;
  return MENU_CLOSE | MENU_SOUND_SELECT;
}

char *AuxiliaryPlacesLabel(void) {
  return MessageGet("MMM_CHDISPOS");
}

char *AuxiliaryPlacesHelp(void) {
  return "MH_BCHDISPOS";
}

// the units can't change their places on this screen
s32 AuxiliaryPlacesState(void) {
  return MENU_ITEM_GREY;
}

// mwcc declares the floats first so the text is evaluated before them, the same registers as the real order. the host abi orders
// registers by position
#ifdef __MWERKS__
void PopupHelpOpen(f32 X, f32 Y, char *TEXT, MenuProc *PARENT);
#define OPEN_POPUP(TEXT, PARENT, X, Y) PopupHelpOpen(X, Y, TEXT, PARENT)
#else
#define OPEN_POPUP(TEXT, PARENT, X, Y) PopupHelpOpen(TEXT, PARENT, X, Y)
#endif
s32 AuxiliaryPlacesPick(Item8028E4B4 *ITEM, MenuProc *MENU, MenuItemProc *ENTRY) {
  OPEN_POPUP("MH_AUX_CHDISPOS_NG", MENU, MENU->W.X + ENTRY->W.X, MENU->W.Y + ENTRY->W.Y);
  return MENU_SOUND_MISS;
}

char *AuxiliaryUnitsLabel(void) {
  return MessageGet("MMM_SELAUXILIARY");
}

char *AuxiliaryUnitsHelp(void) {
  return "MH_BSELAUXILIARY";
}

// draws the marks on the tiles while the screen is open
PORT_SECTION(".data") ProcWord AUXILIARY_TILES_SCRIPT[7] = {
  0x00002003, (ProcWord)"BMapAuxiliaryCursorProc",
  0x00001023,
  0x0000100A,
  0x0000201A, (ProcWord)&AuxiliaryDrawTiles,
  0x00000000
};

#ifdef __MWERKS__
// the entries of the menu
PORT_SECTION(".data") void *lbl_802A43BC[8] = {
  &lbl_80376628, &lbl_80376630, &lbl_80376638, &lbl_80376640, &lbl_80376648, &lbl_80376650, &lbl_80376658, 0
};
#endif

// the screen. a jump by the MODE of lbl_802F99A8 follows the menu, one line for each entry
PORT_SECTION(".data") ProcWord AUXILIARY_SCRIPT[92] = {
  0x00002003, (ProcWord)"BMapAuxiliaryProc",
  0x54911001,
  0x00002004, (ProcWord)&AuxiliaryClose,
  0x0000100A,
  0x0000200F, (ProcWord)&CtrlInfoHide,
  0x0000200F, (ProcWord)&AuxiliaryPreload,
  0x00001206,
  0x0000201A, (ProcWord)&AuxiliaryLoad,
  0x00002005, (ProcWord)&WindowsDraw,
  0x00002011, (ProcWord)&FadeIsBlack,
  0x00022103, 0x000000C8,
  // the files are there
  0x00001001,
  0x0000200F, (ProcWord)&AuxiliaryMakeWindows,
  // the menu
  0x00011001,
  0x0000200F, (ProcWord)&AuxiliaryShowMenu,
  0x00021201,
#ifdef __MWERKS__
  // rule: bytes the script word is a packed command that dtk relocated against a function, mwcc needs the symbol form
  (ProcWord)((char *)&DialogDrawCursor + 0xF8),
#else
  0x80071200,
#endif
  0x82021200,
  0x83041200,
  0x84081200,
  0x85091200,
  0x86051200,
  0x54911001,
  // the player looks at the map
  0x00021001,
  0x0000200F, (ProcWord)&AuxiliaryShowMap,
  // comes back to the map after the status of a unit
  0x00031001,
  0x0000201A, (ProcWord)&AuxiliaryMapInput,
  0x0001100C,
  // the outfit
  0x00041001,
  0x0000200F, (ProcWord)&AuxiliaryOpenOutfit,
  0x0000201A, (ProcWord)&AuxiliaryOutfitClosed,
  0x0001100C,
  // asks whether to begin
  0x00051001,
  0x0000200F, (ProcWord)&AuxiliaryAsk,
  // the answer
  0x00061001,
  0x0000200F, (ProcWord)&AuxiliaryAnswer,
  // picks the units that come
  0x00071001,
  0x0000200F, (ProcWord)&AuxiliaryOpenUnits,
  0x0000201A, (ProcWord)&AuxiliaryUnitsPicked,
  0x0000200F, (ProcWord)&CtrlInfoHide,
  0x0001100C,
  // the status of the chapter
  0x00081001,
  0x00032103, 0x00000032,
  0x00001104,
  0x0000200F, (ProcWord)&AuxiliaryOpenJyokyo,
  0x0000201A, (ProcWord)&AuxiliaryJyokyoClosed,
  0x0000200F, (ProcWord)&CtrlInfoHide,
  0x0001100C,
  // the options
  0x00091001,
  0x00032103, 0x00000032,
  0x00001104,
  0x0000200F, (ProcWord)&AuxiliaryOpenOptions,
  0x0000201A, (ProcWord)&AuxiliaryOptionsClosed,
  0x0000200F, (ProcWord)&CtrlInfoHide,
  0x0001100C,
  // the status of a unit on the map
  0x000A1001,
  0x0000200F, (ProcWord)&AuxiliaryOpenStatus,
  0x0000201A, (ProcWord)&AuxiliaryStatusClosed,
  0x0000200F, (ProcWord)&CtrlInfoHide,
  0x54911001,
  // the units come, and the chapter goes on
  0x000B1001,
  0x00000000
};

#ifdef __MWERKS__
// the class of the menu
PORT_SECTION(".data") void *lbl_802A454C[35] = {
  0, 0, (void *)MenuTitleDefault, (void *)MenuOpensWithoutCursor,
  (void *)AuxiliaryMenuDraw, (void *)AuxiliaryMenuOpened, (void *)AuxiliaryMenuClosed, (void *)LabelMenuPlaceWindow,
  (void *)MenuCancel, (void *)MenuToggleHelp, (void *)MenuPressZNop, (void *)MenuPressStartNop,
  (void *)AuxiliaryMenuDrawCursor, (void *)MenuMoveCursor, (void *)MenuPassLeftRight, (void *)MenuShowCursorOnInput,
  (void *)AuxiliaryMenuInput, (void *)MenuGetItem, (void *)CommandMenuItemsX, (void *)CommandMenuItemsY,
  (void *)AuxiliaryMenuWidth, (void *)MenuHeightDefault, (void *)LabelMenuRowHeight, (void *)AuxiliaryMenuX,
  (void *)AuxiliaryMenuY, (void *)LabelMenuOpenTicks, (void *)LabelMenuCloseTicks, (void *)MenuDepthDefault,
  (void *)MapMenuOpenSound, (void *)MapMenuCloseSound, (void *)MenuCancelSoundDefault, (void *)MenuErrorSoundDefault,
  (void *)MenuSelectSoundDefault, (void *)MenuCursorSoundDefault, (void *)LabelMenuTransform
};

// the classes of its entries, which differ in their name, their help text, how they are at the start and what a does
#define ENTRY_CLASS(LABEL, HELP, STATE, PRESSED) \
  0, 0, (void *)MenuItemMessageDefault, (void *)LABEL, \
  (void *)HELP, (void *)MenuItemHelpMessage, (void *)MenuItemTextDefault, (void *)MenuItemIconDefault, \
  (void *)STATE, (void *)MenuItemStateAt, (void *)AuxiliaryEntryDraw, (void *)PRESSED, \
  (void *)MenuItemPressXNop, (void *)MenuItemPressZNop, (void *)MenuItemLeftRightNop, (void *)MenuItemIdleNop, \
  (void *)MenuItemEnterNop, (void *)MenuItemLeaveNop, (void *)MenuItemSlotDefault, (void *)LabelMenuItemBegin, \
  (void *)LabelMenuItemColour

PORT_SECTION(".data") void *lbl_802A45D8[21] = {
  ENTRY_CLASS(AuxiliaryBeginLabel, AuxiliaryBeginHelp, AuxiliaryBeginState, AuxiliaryBeginPick)
};
PORT_SECTION(".data") void *lbl_802A462C[21] = {
  ENTRY_CLASS(AuxiliaryOptionsLabel, AuxiliaryOptionsHelp, AuxiliaryOptionsState, AuxiliaryOptionsPick)
};
PORT_SECTION(".data") void *lbl_802A4680[21] = {
  ENTRY_CLASS(AuxiliaryJyokyoLabel, AuxiliaryJyokyoHelp, AuxiliaryJyokyoState, AuxiliaryJyokyoPick)
};
PORT_SECTION(".data") void *lbl_802A46D4[21] = {
  ENTRY_CLASS(AuxiliaryOutfitLabel, AuxiliaryOutfitHelp, AuxiliaryOutfitState, AuxiliaryOutfitPick)
};
PORT_SECTION(".data") void *lbl_802A4728[21] = {
  ENTRY_CLASS(AuxiliaryViewMapLabel, AuxiliaryViewMapHelp, AuxiliaryViewMapState, AuxiliaryViewMapPick)
};
PORT_SECTION(".data") void *lbl_802A477C[21] = {
  ENTRY_CLASS(AuxiliaryPlacesLabel, AuxiliaryPlacesHelp, AuxiliaryPlacesState, AuxiliaryPlacesPick)
};
PORT_SECTION(".data") void *lbl_802A47D0[22] = {
  ENTRY_CLASS(AuxiliaryUnitsLabel, AuxiliaryUnitsHelp, AuxiliaryUnitsState, AuxiliaryUnitsPick), 0
};
#endif
}

#ifndef __MWERKS__
namespace {
class Menu802A454C : public Menu802905FC {
public:
  void v2(MenuProc *MENU) override { AuxiliaryMenuDraw(this, MENU); }
  void v3(MenuProc *MENU) override { AuxiliaryMenuOpened(); }
  void v4(MenuProc *MENU) override { AuxiliaryMenuClosed(); }
  void v10(MenuProc *MENU) override { AuxiliaryMenuDrawCursor(this, MENU); }
  u8 v14(MenuProc *MENU) override { return AuxiliaryMenuInput(this, MENU); }
  s16 v18() override { return AuxiliaryMenuWidth(); }
  s16 v21() override { return AuxiliaryMenuX(this); }
  s16 v22() override { return AuxiliaryMenuY(); }
  char *v26() override { return MapMenuOpenSound(); }
  char *v27() override { return MapMenuCloseSound(); }
};

class Item802A45D8Base : public Item802905A8 {
public:
  void v8(MenuProc *MENU, MenuItemProc *ITEM) override { AuxiliaryEntryDraw(this, MENU, ITEM); }
};

class Item802A47D0 : public Item802A45D8Base {
public:
  char *v1() override { return AuxiliaryUnitsLabel(); }
  char *v2() override { return AuxiliaryUnitsHelp(); }
  s32 v6() override { return AuxiliaryUnitsState(); }
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) override { return AuxiliaryUnitsPick(); }
};

class Item802A477C : public Item802A45D8Base {
public:
  char *v1() override { return AuxiliaryPlacesLabel(); }
  char *v2() override { return AuxiliaryPlacesHelp(); }
  s32 v6() override { return AuxiliaryPlacesState(); }
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) override { return AuxiliaryPlacesPick(this, MENU, ITEM); }
};

class Item802A4728 : public Item802A45D8Base {
public:
  char *v1() override { return AuxiliaryViewMapLabel(); }
  char *v2() override { return AuxiliaryViewMapHelp(); }
  s32 v6() override { return AuxiliaryViewMapState(); }
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) override { return AuxiliaryViewMapPick(); }
};

class Item802A46D4 : public Item802A45D8Base {
public:
  char *v1() override { return AuxiliaryOutfitLabel(); }
  char *v2() override { return AuxiliaryOutfitHelp(); }
  s32 v6() override { return AuxiliaryOutfitState(); }
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) override { return AuxiliaryOutfitPick(); }
};

class Item802A4680 : public Item802A45D8Base {
public:
  char *v1() override { return AuxiliaryJyokyoLabel(); }
  char *v2() override { return AuxiliaryJyokyoHelp(); }
  s32 v6() override { return AuxiliaryJyokyoState(); }
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) override { return AuxiliaryJyokyoPick(); }
};

class Item802A462C : public Item802A45D8Base {
public:
  char *v1() override { return AuxiliaryOptionsLabel(); }
  char *v2() override { return AuxiliaryOptionsHelp(); }
  s32 v6() override { return AuxiliaryOptionsState(); }
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) override { return AuxiliaryOptionsPick(); }
};

class Item802A45D8 : public Item802A45D8Base {
public:
  char *v1() override { return AuxiliaryBeginLabel(); }
  char *v2() override { return AuxiliaryBeginHelp(); }
  s32 v6() override { return AuxiliaryBeginState(); }
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) override { return AuxiliaryBeginPick(this, MENU); }
};
}

PORT_C_BEGIN
Item802A47D0 lbl_80376628;
Item802A477C lbl_80376630;
Item802A4728 lbl_80376638;
Item802A46D4 lbl_80376640;
Item802A4680 lbl_80376648;
Item802A462C lbl_80376650;
Item802A45D8 lbl_80376658;
Menu802A454C lbl_80376660;
PORT_C_END

static void open_auxiliary_menu(Proc802B0BB8 *PARENT) {
  static Item8028E4B4 *const ITEMS[] = {
    &lbl_80376628, &lbl_80376630, &lbl_80376638, &lbl_80376640,
    &lbl_80376648, &lbl_80376650, &lbl_80376658, NULL
  };
  lbl_80376660.LIST = ITEMS;
  port_menu_open(&lbl_80376660, PARENT, 0);
}
#endif
