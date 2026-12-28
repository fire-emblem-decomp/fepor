#include "m2c/m2c_prelude.h"
#include "game/proto/bases_functions.h"
#include "game/proto/item_functions.h"
#include "game/bases/forge_color_table.h"
#include "game/native_vtbl.h"
#include "game/proto/window_slides.h"
#include "game/menu/prompt_menu.h"
#include "game/menu/menu_prompts.h"
#ifndef __MWERKS__
#include "game/bases/support_unit_window.h"
#endif
#include "game/menu/ref_window_vtbl.h"
#include "game/item/item_slot.h"
#include "game/system/proc_record.h"
#include "game/widget_and_panel_vtbl.h"
#include "game/visitor_and_preview_vtbl.h"
#include "game/window_and_item_vtbl.h"
#ifndef __MWERKS__
#include "game/bases/forge_catalog_window.h"
#endif
#include "game/proto/event_functions.h"
#include "game/proto/event_functions_apart_2.h"
#include "game/game_new.h"
#include "game/event/event_pad.h"
#include "game/bases/forge_ids.h"
#include "game/item/item_ids.h"
#include "game/unit/unit_ids.h"
#include "game/bases/bases_work.h"
#include "game/proto/prompt.h"
#include "game/proto/forge.h"
#include "game/proto/text_functions.h"
#include "game/proto/proc.h"
#include "game/proto/army.h"
#include "game/proto/tex_db.h"
#include "game/proto/forge_lists.h"
#include "game/proto/unit_summary.h"
#include "game/proto/window_opacity.h"
#include "game/proto/sound_manager.h"
#include "game/proto/bases_main.h"
#include "game/proto/outfit.h"
#include "game/menu/window_names.h"
#include "game/item/item_record.h"
#include "game/res_name.h"
#include "game/unit/unit_record.h"
#include "game/map/game_state.h"
#include "game/map/mind_record.h"
#include "game/system/pad_record.h"
#include "game/system/game_flags.h"
#include "game/save/system_record.h"
#include "game/menu/help_window_record.h"
#include "game/unit/unit_lists.h"
#include "game/item/convoy_items.h"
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
  P[23] = "BasesForgeShopProc";
  P[24] = "MESS_FSHOP_NAME";
  P[25] = "MESS_FSHOP_WELCOME";
  P[26] = "MESS_FSHOP_ASK_KIND";
  P[27] = "MESS_FSHOP_ASK_TYPE";
  P[28] = "MESS_FSHOP_ASK_BASE";
  P[29] = "MESS_FSHOP_ASK_PARAMS";
  P[30] = "MESS_FSHOP_ASK_CONFIRM";
  P[31] = "MESS_FSHOP_THANKS_NEXT";
  P[32] = "MESS_FSHOP_ASK_NAMED";
  P[33] = "MESS_FSHOP_NAMED";
  P[34] = "MESS_FSHOP_ASK_COLORED";
  P[35] = "MESS_FSHOP_ASK_WHOM";
  P[36] = "MESS_FSHOP_ASK_WHOM_CONFIRM";
  P[37] = "MESS_FSHOP_ASK_WAREHOUSE";
  P[38] = "MESS_FSHOP_NOMONEY_NG";
  P[39] = "MESS_FSHOP_NOMONEY_NG_NEXT";
  P[40] = "MESS_FSHOP_ITEMMAX_NG";
  P[41] = "MESS_FSHOP_ITEMMAX_NG_NEXT";
  P[42] = "MESS_FSHOP_ANIMAL_NG";
  P[43] = "MESS_FSHOP_ANIMAL_NG_NEXT";
  P[44] = "MESS_FSHOP_THANKS";
  P[45] = "MESS_FSHOP_ASK_ABORT";
  P[46] = "MESS_FSHOP_THANKS_ABORT";
  P[47] = "MESS_FSHOP_CAPACITY_NG";
  P[48] = "MESS_FSHOP_CAPACITY_NG_NEXT";
  P[49] = "MESS_FSHOP_WHMAX_NG";
  P[50] = "MESS_FSHOP_WHMAX_NG_NEXT";
  P[51] = "MESS_FSHOP_HELP00";
  P[52] = "MESS_FSHOP_HELP01";
  P[53] = "MESS_FSHOP_HELP02";
  P[54] = "MESS_FSHOP_HELP03";
  P[55] = "MESS_FSHOP_HELP04";
  P[56] = "MESS_FSHOP_HELP05";
  P[57] = "MESS_FSHOP_HELP06";
  P[58] = "MESS_FSHOP_HELP07";
  P[59] = "MESS_FSHOP_HELP08";
  P[60] = "MESS_FSHOP_EXIT";
  P[61] = "SFX_SYS_MSG_OK1";
  P[62] = "SFX_SYS_SELECT1";
  P[63] = "MH_IWAREHOUSE_F00";
  P[64] = "SFX_SYS_CANCEL1";
  P[65] = "SFX_SYS_MISS1";
  P[66] = "basic_string::length error.  Resizing out of range\012";
  P[67] = "Memory allocation failure";
}
extern ProcWord lbl_802A16F8[];
extern ForgeShopText lbl_802A19B8;

#include "game/proto/item.h"
#include "game/bases/bases_help_window.h"
PORT_C_BEGIN
#include "game/proto/window_find.h"
char *ItemSlotGetName(ItemSlot *SLOT);
BasesListProc *WindowListInit(BasesListProc *PROC);
void WindowsDraw(BasesListProc *PROC);
void WindowRaise(BasesListProc *PROC, void *WINDOW);
void *MenuOpen(void *PROMPT, Proc802B0BB8 *PARENT, u8 LAYER);
PORT_C_END

// windows slide in from the right edge and out to it
#define OFF_SCREEN 0x260

// the line at the bottom
static inline void set_forge_help(BasesForgeProc *PROC, const char *KEY) {
  struct V8029C298 *HELP = WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0);
  if (HELP != NULL) {
    set_window_message(HELP, KEY);
  }
}

static inline u32 pressed_buttons(void) {
  return PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held);
}

// yes or no, to what the shopkeeper asks
static inline void ask_forge(BasesForgeProc *PROC) {
  port_open_shop_prompt(PROC_OF(PROC), NULL, NULL);
  set_forge_help(PROC, PROC->W.TEXTS->HELP[FORGE_HELP_CONFIRM]);
}

/* tu file ForgeOpen */
#pragma push
// tu gap rodata
#pragma force_active on
// opens the forge
BasesForgeProc *ForgeOpen(Proc802B0BB8 *PARENT) {
  BasesForgeProc *PROC;
  if (PARENT != NULL) {
    PROC = PROC_VIEW_OF(BasesForgeProc, ProcStartBlocking(lbl_802A16F8, PARENT));
  } else {
    PROC = PROC_VIEW_OF(BasesForgeProc, ProcStart(lbl_802A16F8, PARENT));
  }
  if (PROC != NULL) {
    WindowListInit(BASES_LIST_OF(PROC));
    PROC->W.WINDOWS[FORGE_FAMILIES] = NULL;
    PROC->W.WINDOWS[FORGE_WEAPONS] = NULL;
    PROC->W.WINDOWS[FORGE_STATS] = NULL;
    PROC->W.WINDOWS[FORGE_ITEM] = NULL;
    PROC->W.WINDOWS[FORGE_MODEL] = NULL;
    PROC->W.WINDOWS[FORGE_BUYERS] = NULL;
    PROC->W.WINDOWS[FORGE_COLORS] = NULL;
    PROC->W.BAG = NULL;
    PROC->W.CONVOY = NULL;
    PROC->W.TEXTS = &lbl_802A19B8;
  }
  return PROC;
}
#pragma pop

/* tu file ForgeDraw */
#pragma push
#pragma force_active on
// draws the forge on every tick
void ForgeDraw(BasesListProc *PROC) {
    WindowsDraw(PROC);
}
#pragma pop

/* tu file ForgeClose */
#pragma push
#pragma cplusplus on

#include "game/menu/ui_constructors.h"
#include "game/bases/bases_help_window.h"
#include "game/menu/window_size_work.h"
#include "game/bases/forge_catalog_window.h"
#include "game/bases/forge_item_window.h"
#include "game/bases/roster_window.h"
#include "game/menu/refwin.h"
#include "game/pos_xy.h"

#include "game/bases/forge_preview_window.h"
// without the host's own constructor mwcc makes it where the window is made, as the original has it
#ifdef __MWERKS__
inline
#endif
V802A0350::V802A0350() : V8029C298(OFF_SCREEN, 0xA8, 0x108, 0x78, 0x1F4, lbl_80379480) {
  WEAPON = 0;
  MODEL = 0;
  SHOW_FRAME = 1;
  FILE = 0;
  V8();
}

static inline void release_forge_window(void *&WINDOW) {
  V80299D84 *HELD = (V80299D84 *)WINDOW;
  if (HELD != 0) {
    if (--HELD->REFERENCES == 0) {
      delete HELD;
    }
    WINDOW = 0;
  }
}

static inline void slide_out(void *PROC, V8029C298 *WINDOW, const Pos &POSITION, s32 BLOCKING) {
  WindowSlideOut(PROC, WINDOW, &POSITION, BLOCKING);
}

static inline void slide(void *PROC, V8029C298 *WINDOW, const Pos &POSITION, s32 BLOCKING) {
  WindowSlide(PROC, WINDOW, &POSITION, BLOCKING);
}

static inline void slide_in(void *PROC, V8029C298 *WINDOW, const Pos &POSITION, s32 BLOCKING) {
  WindowSlideIn(PROC, WINDOW, &POSITION, BLOCKING);
}

extern "C" {
void *WindowListDestroy(void *PROC, s16 DELETES);
#include "game/event/talk_state.h"

#pragma push
#pragma force_active on
// runs when the forge ends
void ForgeClose(BasesForgeProc *PROC) {
  BasesForgeProc *FORGE = PROC;
  TALK_STATE[0] &= ~0x10;
  if (PROC != NULL) {
    release_forge_window(FORGE->W.WINDOWS[FORGE_FAMILIES]);
    release_forge_window(FORGE->W.WINDOWS[FORGE_WEAPONS]);
    release_forge_window(FORGE->W.WINDOWS[FORGE_STATS]);
    release_forge_window(FORGE->W.WINDOWS[FORGE_ITEM]);
    release_forge_window(FORGE->W.WINDOWS[FORGE_MODEL]);
    release_forge_window(FORGE->W.WINDOWS[FORGE_BUYERS]);
    release_forge_window(FORGE->W.WINDOWS[FORGE_COLORS]);
    release_forge_window(FORGE->W.BAG);
    release_forge_window(FORGE->W.CONVOY);
#ifdef __MWERKS__
    WindowListDestroy(PROC, 0);
#else
    port_bases_release(PROC, 0);
#endif
  }
}
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file ForgeLeaveWait */
#pragma push
#pragma force_active on
// waits for a or b after the goodbye
void ForgeLeaveWait(Proc802B0BB8 *PROC) {
  s32 HELD;

  if (!event_has_input()) {
    HELD = PLAYER_PAD->held;
    if (HELD & (PLAYER_PAD->prev ^ HELD) & (PAD_KEY_A | PAD_KEY_B)) {
      SFXPlay("SFX_SYS_MSG_OK1", 100);
      ProcWake(PROC);
    }
  }
}
#pragma pop

/* tu file ForgeSayThanks */
#pragma push
#pragma force_active on
// the goodbye after a weapon was made
void ForgeSayThanks(BasesForgeProc *PROC) {
  TalkContinueForScript(PROC->W.TEXTS->THANKS);
  set_forge_help(PROC, PROC->W.TEXTS->HELP[FORGE_HELP_THANKS]);
}
#pragma pop

/* tu file ForgeSayGoodbye */
#pragma push
#pragma force_active on
// the goodbye without one
void ForgeSayGoodbye(BasesForgeProc *PROC) {
  TalkContinueForScript(PROC->W.TEXTS->THANKS_ABORT);
  set_forge_help(PROC, PROC->W.TEXTS->HELP[FORGE_HELP_THANKS]);
}
#pragma pop

/* tu file ForgeUnitListClosed */
#pragma push
#pragma cplusplus on

#include "game/bases/support_unit_window.h"

extern "C" {
#pragma push
#pragma force_active on
// back from the unit list: the hand goes to the unit that was picked there
void ForgeUnitListClosed(BasesForgeProc *PROC) {
  Ctor8016A5D8 *BUYERS;
  Ctor80195C0C *BAG;

  BUYERS = static_cast<Ctor8016A5D8 *>(PROC->W.WINDOWS[FORGE_BUYERS]);
  BAG = static_cast<Ctor80195C0C *>(WindowFind(BASES_LIST_OF(PROC), FORGE_BAG_ID, 0));
  RosterSelectUnit(BUYERS, static_cast<const Unit802BB9C4 *>(lbl_8033A708.LIST_UNIT));
  BAG->set_unit(RosterSelectedUnit(BUYERS));
  ProcGoto(PROC_OF(PROC), PROC->W.RESUME_LABEL);
}
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file ForgeStatusClosed */
#pragma push
#pragma cplusplus on
extern "C" {
#pragma push
#pragma force_active on
// back from the status screen: the hand goes to the unit it showed last
void ForgeStatusClosed(BasesForgeProc *PROC) {
  Ctor8016A5D8 *BUYERS = static_cast<Ctor8016A5D8 *>(PROC->W.WINDOWS[FORGE_BUYERS]);
  Ctor80195C0C *BAG = static_cast<Ctor80195C0C *>(WindowFind(BASES_LIST_OF(PROC), FORGE_BAG_ID, 0));
  RosterSelectUnit(BUYERS, static_cast<const Unit802BB9C4 *>(lbl_8033A708.STATUS_UNIT));
  BAG->set_unit(RosterSelectedUnit(BUYERS));
}
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file ForgeResume */
#pragma push
#pragma force_active on
void ForgeResume(BasesForgeProc *PROC) {
  ProcGoto(PROC_OF(PROC), PROC->W.RESUME_LABEL);
}
#pragma pop

/* tu file ForgeConvoyFull */
#pragma push
#pragma force_active on
// the convoy is full. after a or b the forge asks who else gets the weapon, and so do the next three for their reasons
void ForgeConvoyFull(BasesForgeProc *PROC) {
  s32 HELD;

  WindowRaise(BASES_LIST_OF(PROC), WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0));
  if (!event_has_input()) {
    HELD = PLAYER_PAD->held;
    if (HELD & (PLAYER_PAD->prev ^ HELD) & (PAD_KEY_A | PAD_KEY_B)) {
      WindowRaise(BASES_LIST_OF(PROC), PROC->W.WINDOWS[FORGE_BUYERS]);
      TalkContinueForScript(PROC->W.TEXTS->WHMAX_NG_NEXT);
      SFXPlay("SFX_SYS_MSG_OK1", 100);
      ProcWake(PROC_OF(PROC));
    }
  }
}
#pragma pop

/* tu file ForgeNoRoom */
#pragma push
#pragma force_active on
// nobody has room for a weapon, so the forge says goodbye
void ForgeNoRoom(BasesForgeProc *PROC) {
  u32 HELD;

  WindowRaise(BASES_LIST_OF(PROC), WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0));
  if (event_has_input()) {
    return;
  }
  HELD = PLAYER_PAD->held;
  if (HELD & (PLAYER_PAD->prev ^ HELD) & (PAD_KEY_A | PAD_KEY_B)) {
    TalkContinueForScript(PROC->W.TEXTS->CAPACITY_NG_NEXT);
    SFXPlay("SFX_SYS_MSG_OK1", 100);
    set_forge_help(PROC, PROC->W.TEXTS->HELP[FORGE_HELP_THANKS]);
    ProcWake(PROC_OF(PROC));
  }
}
#pragma pop

/* tu file ForgeLaguz */
#pragma push
#pragma force_active on
// a laguz can't use weapons
void ForgeLaguz(BasesForgeProc *PROC) {
  WindowRaise(BASES_LIST_OF(PROC), WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0));
  if (event_has_input()) {
    return;
  }
  if (PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held) & (PAD_KEY_A | PAD_KEY_B)) {
    WindowRaise(BASES_LIST_OF(PROC), PROC->W.WINDOWS[FORGE_BUYERS]);
    TalkContinueForScript(PROC->W.TEXTS->ANIMAL_NG_NEXT);
    set_forge_help(PROC, PROC->W.TEXTS->HELP[FORGE_HELP_BUYERS]);
    SFXPlay("SFX_SYS_MSG_OK1", 100);
    ProcWake(PROC_OF(PROC));
  }
}
#pragma pop

/* tu file ForgeBagFull */
#pragma push
#pragma force_active on
// the bag is full
void ForgeBagFull(BasesForgeProc *PROC) {
  WindowRaise(BASES_LIST_OF(PROC), WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0));
  if (event_has_input()) {
    return;
  }
  if (PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held) & (PAD_KEY_A | PAD_KEY_B)) {
    WindowRaise(BASES_LIST_OF(PROC), PROC->W.WINDOWS[FORGE_BUYERS]);
    TalkContinueForScript(PROC->W.TEXTS->ITEMMAX_NG_NEXT);
    set_forge_help(PROC, PROC->W.TEXTS->HELP[FORGE_HELP_BUYERS]);
    SFXPlay("SFX_SYS_MSG_OK1", 100);
    ProcWake(PROC_OF(PROC));
  }
}
#pragma pop

/* tu file ForgeNoMoneyForStats */
#pragma push
#pragma cplusplus on

static inline bool event_takes_input(void) {
  return (lbl_803753B0 & EVENT_SUSPENDED) && !(lbl_803753B0 & EVENT_PLAYER_PAD);
}
#pragma force_active on
// not enough money for the stats, back to them
extern "C" void ForgeNoMoneyForStats(BasesForgeProc *PROC) {
  u32 PRESSED;
  WindowRaise(BASES_LIST_OF(PROC), WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0));
  PRESSED = pressed_buttons();
  if (!event_takes_input() && (PRESSED & (PAD_KEY_A | PAD_KEY_B))) {
    WindowRaise(BASES_LIST_OF(PROC), PROC->W.WINDOWS[FORGE_STATS]);
    SFXPlay("SFX_SYS_MSG_OK1", 100);
    ProcWake(PROC_OF(PROC));
  }
}
#pragma pop

/* tu file ForgeNoMoneyForWeapon */
#pragma push
#pragma force_active on
// nor for the weapon, back to the choice of one
void ForgeNoMoneyForWeapon(BasesForgeProc *PROC) {
  WindowRaise(BASES_LIST_OF(PROC), WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0));
  if (!event_has_input()) {
    u32 HELD = PLAYER_PAD->held;
    if (HELD & (PLAYER_PAD->prev ^ HELD) & (PAD_KEY_A | PAD_KEY_B)) {
      WindowRaise(BASES_LIST_OF(PROC), WindowFind(BASES_LIST_OF(PROC), FORGE_WEAPONS_ID, 0));
      SFXPlay("SFX_SYS_MSG_OK1", 100);
      ProcWake(PROC_OF(PROC));
    }
  }
}
#pragma pop

/* tu file ForgeGiven */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on

extern "C" {
void WindowRemove(BasesListProc *PROC, V80299D84 *WINDOW);

#pragma push
#pragma force_active on
// somebody has the weapon: all windows go
void ForgeGiven(BasesForgeProc *PROC) {
  V8029C298 *BUYERS = (V8029C298 *)PROC->W.WINDOWS[FORGE_BUYERS];
  V8029C298 *ITEM = WindowFind(BASES_LIST_OF(PROC), FORGE_ITEM_ID, 0);
  V8029C298 *SUMMARY = WindowFind(BASES_LIST_OF(PROC), FORGE_SUMMARY_ID, 0);
  V8029C298 *BAG = WindowFind(BASES_LIST_OF(PROC), FORGE_BAG_ID, 0);
  V8029C298 *CONVOY = WindowFind(BASES_LIST_OF(PROC), FORGE_CONVOY_ID, 0);
  WindowRemove(BASES_LIST_OF(PROC), BUYERS);
  slide_out(PROC, ITEM, Pos(OFF_SCREEN, ITEM->TOP), 0);
  if (SUMMARY != NULL) {
    slide_out(PROC, SUMMARY, Pos(OFF_SCREEN, SUMMARY->TOP), 0);
  }
  if (BAG != NULL) {
    slide_out(PROC, BAG, Pos(OFF_SCREEN, BAG->TOP), 0);
  }
  if ((V8029C298 *)PROC->W.BAG != NULL) {
    V8029C298 *HELD = (V8029C298 *)PROC->W.BAG;
    if (--HELD->REFERENCES == 0) {
      delete HELD;
    }
    PROC->W.BAG = 0;
  }
  if (CONVOY != NULL) {
    slide_out(PROC, CONVOY, Pos(OFF_SCREEN, CONVOY->TOP), 0);
  }
  if ((V8029C298 *)PROC->W.CONVOY != NULL) {
    V8029C298 *HELD = (V8029C298 *)PROC->W.CONVOY;
    if (--HELD->REFERENCES == 0) {
      delete HELD;
    }
    PROC->W.CONVOY = 0;
  }
  ProcGoto(PROC_OF(PROC), FORGE_AT_THANKS);
}
#pragma pop
#pragma force_active off
}
#pragma pop

PORT_C_ENTRY void ForgeShowBuyers(BasesForgeProc *PROC);

/* tu file ForgeTakeConvoyAnswer */
#pragma push
#ifdef __MWERKS__
void *UnitGiveItem(void *UNIT, void *ITEM);
u8 BMHasConvoy(void *STATE);
#else
PORT_C_ENTRY s32 UnitGiveItem(Unit802BB9C4 *UNIT, ItemSlot *ITEM);
PORT_C_ENTRY s32 BMHasConvoy(void *STATE);
#endif

// gives the finished weapon to the unit the hand is on, or to the convoy. one weapon for each visit to the base
static inline void give_weapon(struct V8029BAD0 *BUYERS, ItemSlot *WEAPON) {
  if (BUYERS->SELECTED != ROSTER_CONVOY) {
    UnitGiveItem(RosterSelectedUnit(BUYERS), WEAPON);
  } else if (BMHasConvoy(&lbl_8033A708)) {
    ConvoyAdd(CONVOY_ITEMS, WEAPON);
  }
  lbl_8033A708.F51 = 1;
}

#pragma force_active on
// the answer to "send it to the convoy"
void ForgeTakeConvoyAnswer(BasesForgeProc *PROC) {
    s16 POSITION[2];
    struct V802A0278 *CONVOY;
    struct V8029BAD0 *BUYERS;
    ItemSlot *WEAPON;

    CONVOY = (struct V802A0278 *)PROC->W.CONVOY;
    switch (lbl_802F99A8.MODE) {
    case PROMPT_YES:
        BUYERS = (struct V8029BAD0 *)PROC->W.WINDOWS[FORGE_BUYERS];
        WEAPON = &((ForgeItemWindow *)PROC->W.WINDOWS[FORGE_STATS])->ITEM;
        give_weapon(BUYERS, WEAPON);
        break;
    case PROMPT_NO:
        POSITION[0] = CONVOY->LEFT;
        POSITION[1] = 0x108;
        WindowSlide(PROC, CONVOY, POSITION, 0);
        CONVOY->MODE = 1;
        TalkContinueForScript(PROC->W.TEXTS->ASK_WHOM);
        ForgeShowBuyers(PROC);
        set_forge_help(PROC, PROC->W.TEXTS->HELP[FORGE_HELP_BUYERS]);
        ProcGoto(PROC_OF(PROC), FORGE_AT_CHOOSE_BUYER);
        break;
    }
}
#pragma pop

/* tu file ForgeAskConvoy */
#pragma push
#pragma force_active on
void ForgeAskConvoy(BasesForgeProc *PROC) {
  ask_forge(PROC);
}
#pragma pop

/* tu file ForgeConfirmConvoy */
#pragma push
#pragma cplusplus on

extern "C" {
// the weapon large and the first thing to look at, for a question about it
static inline void show_item_large(V802A0384 *ITEM) {
  ITEM->RIGHT = ITEM->LEFT + 0x108;
  ITEM->MARGIN_X = 0x14;
  ITEM->MARGIN_Y = 0;
  ITEM->V8();
}

#pragma push
#pragma force_active on
// asks whether the weapon goes to the convoy
void ForgeConfirmConvoy(BasesForgeProc *PROC) {
  V8029BAD0 *BUYERS = static_cast<V8029BAD0 *>(PROC->W.WINDOWS[FORGE_BUYERS]);
  V802A0384 *ITEM = static_cast<V802A0384 *>(WindowFind(BASES_LIST_OF(PROC), FORGE_ITEM_ID, 0));
  V802A0278 *CONVOY = static_cast<V802A0278 *>(PROC->W.CONVOY);
  slide_out(PROC, BUYERS, Pos(OFF_SCREEN, BUYERS->TOP), 0);
  slide_in(PROC, ITEM, Pos(0x138, 0x74), 0);
  show_item_large(ITEM);
  ITEM->SHOW_FRAME = 1;
  ITEM->ARROW = 2;
  slide(PROC, CONVOY, Pos(CONVOY->LEFT, 0xA7), 0);
  CONVOY->MODE = 0;
  TalkContinueForScript(PROC->W.TEXTS->ASK_WAREHOUSE);
}
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file ForgeTakeUnitAnswer */
#pragma push
#include "game/bases/window_point_pair.h"

#pragma force_active on
// the answer to "give it to this unit"
void ForgeTakeUnitAnswer(BasesForgeProc *PROC) {
  struct V8029C298 *SUMMARY;
  struct V8029BAD0 *BUYERS;
  ItemSlot *WEAPON;
  Pair8014071C POSITION;

  SUMMARY = WindowFind(BASES_LIST_OF(PROC), FORGE_SUMMARY_ID, 0);
  switch (lbl_802F99A8.MODE) {
  case PROMPT_YES:
    BUYERS = (struct V8029BAD0 *)PROC->W.WINDOWS[FORGE_BUYERS];
    WEAPON = &((ForgeItemWindow *)PROC->W.WINDOWS[FORGE_STATS])->ITEM;
    give_weapon(BUYERS, WEAPON);
    break;
  case PROMPT_NO:
    { s16 TOP = SUMMARY->TOP; POSITION.a = OFF_SCREEN; POSITION.b = TOP; }
    WindowSlideOut(PROC, SUMMARY, &POSITION, 0);
    TalkContinueForScript(PROC->W.TEXTS->ASK_WHOM);
    ForgeShowBuyers(PROC);
    set_forge_help(PROC, PROC->W.TEXTS->HELP[FORGE_HELP_CHOOSE]);
    ProcGoto(PROC_OF(PROC), FORGE_AT_CHOOSE_BUYER);
    break;
  }
}
#pragma pop

/* tu file ForgeAskUnit */
#pragma push
#pragma force_active on
void ForgeAskUnit(BasesForgeProc *PROC) {
  ask_forge(PROC);
}
#pragma pop

/* tu file ForgeConfirmUnit */
/* tu file ForgeChooseBuyer */
/* tu file ForgeShowBuyers */
/* tu file ForgeMakeBuyers */
/* tu file ForgeHideColors */
/* tu file ForgeChooseColor */
/* tu file ForgeShowColors */
/* tu file ForgeMakeColors */
/* tu file ForgeTakeName */
/* tu file ForgeEnterName */
/* tu file ForgeTakeNameAnswer */
/* tu file ForgeAskName */
/* tu file ForgeShowForged */
/* tu file ForgeSetForged */
/* tu file ForgeThanksWait */
/* tu file ForgeTakeCostAnswer */
/* tu file ForgeAskCost */
/* tu file ForgeSayCost */
/* tu file ForgeChangeStats */
/* tu file ForgeShowStats */
/* tu file ForgeMakeStats */
/* tu file ForgeNothing */
/* tu file ForgeTakeWeaponAnswer */
/* tu file ForgeAskWeapon */
/* tu file ForgeShowWeapon */
/* tu file ForgeChooseWeapon */
/* tu file ForgeAskType */
/* tu file ForgeMakeWeapons */
/* tu file ForgeDimFamilies */
/* tu file ForgeChooseFamily */
/* tu file ForgeShowFamilies */
/* tu file ForgeCheckRoom */
/* tu file ForgeTakeWelcomeAnswer */
/* tu file ForgeAskWelcome */
/* tu file ForgeWelcome */
/* tu file ForgeInit */
#pragma push
/* tu file ForgeConfirmUnit */
#pragma push
#pragma cplusplus on

#pragma force_active on
extern "C" {
// asks whether the weapon goes to this unit, with a window about it
void ForgeConfirmUnit(BasesForgeProc *PROC) {
  V8029BA44 *SUMMARY;
  V8029BAD0 *BUYERS = static_cast<V8029BAD0 *>(PROC->W.WINDOWS[FORGE_BUYERS]);
  V802A0384 *ITEM = static_cast<V802A0384 *>(WindowFind(BASES_LIST_OF(PROC), FORGE_ITEM_ID, 0));

  slide_out(PROC, BUYERS, Pos(OFF_SCREEN, BUYERS->TOP), 0);
  slide_in(PROC, ITEM, Pos(0x138, 0x74), 0);
  show_item_large(ITEM);
  ITEM->SHOW_FRAME = 1;
  ITEM->ARROW = 2;
  SUMMARY = new V8029BA44(OFF_SCREEN, 0xA7, 0x108, 0x55, 0x190, 0x1003A, lbl_80379480);
  SUMMARY->ID = FORGE_SUMMARY_ID;
  SUMMARY->MOVE_TICKS = 8;
  SUMMARY->DRAW_FLAGS |= 0x10;
#ifdef __MWERKS__
  UnitSummarySetUnit(SUMMARY, (u8 *)RosterSelectedUnit(BUYERS));
#else
  UnitSummarySetUnit(SUMMARY, RosterSelectedUnit(BUYERS));
#endif
  WindowAdd(BASES_LIST_OF(PROC), SUMMARY);
  slide_in(PROC, SUMMARY, Pos(0x138, SUMMARY->TOP), 0);
  TalkContinueForScript(PROC->W.TEXTS->ASK_WHOM_CONFIRM);
}
#pragma force_active off
}
#pragma pop

/* tu file ForgeChooseBuyer */
#pragma push
#pragma cplusplus on

#ifdef __MWERKS__
#include "game/pt_word.h"
// slots 8 and 9 of a grid of the forge and slot 9 of the list of units: the help text of the choice, and where the help window
// points to
struct GridHelp {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual char *help_text();
  virtual Pt help_position() const;
};
#endif

extern "C" {
void WindowsInput(BasesListProc *PROC);
u8 UnitGetWeaponCount(Unit802BB9C4 *UNIT);
u8 UnitGetItemCount(Unit802BB9C4 *UNIT);
extern const f32 lbl_80379484;
}

static inline Unit802BB9C4 *selected_buyer(Ctor8016A5D8 *BUYERS) { return RosterSelectedUnit(BUYERS); }

#define SHOP_WINDOW(WINDOW) static_cast<V8029C298 *>(WINDOW)

#pragma force_active on
// the choice of who gets the weapon. the bag follows the hand, on the convoy row the convoy's window takes its place. a picks, y
// opens the status screen, x the unit list, b goes back to the colour or to the name
extern "C" void ForgeChooseBuyer(BasesForgeProc *PROC) {
  V802A0384 *ITEM;
  Unit802BB9C4 *UNIT;
  Ctor8016A5D8 *BUYERS;

  BUYERS = static_cast<Ctor8016A5D8 *>(PROC->W.WINDOWS[FORGE_BUYERS]);
  ITEM = static_cast<V802A0384 *>(WindowFind(BASES_LIST_OF(PROC), FORGE_ITEM_ID, 0));
  UNIT = selected_buyer(BUYERS);

  WindowsInput(BASES_LIST_OF(PROC));
  if (UNIT != RosterSelectedUnit(BUYERS)) {
    if (UNIT != 0 && RosterSelectedUnit(BUYERS) != 0) {
      Unit802BB9C4 *NOW = RosterSelectedUnit(BUYERS);
      static_cast<Ctor80195C0C *>(PROC->W.BAG)->set_unit(NOW);
    } else if (UNIT != 0 && RosterSelectedUnit(BUYERS) == 0) {
      slide_out(PROC, SHOP_WINDOW(PROC->W.BAG), Pos(OFF_SCREEN, SHOP_WINDOW(PROC->W.BAG)->TOP), 1);
      if (BMHasConvoy(&lbl_8033A708)) {
        WindowAdd(BASES_LIST_OF(PROC), SHOP_WINDOW(PROC->W.CONVOY));
        slide_in(PROC, SHOP_WINDOW(PROC->W.CONVOY), Pos(0x134, SHOP_WINDOW(PROC->W.CONVOY)->TOP), 0);
      }
      WindowRaise(BASES_LIST_OF(PROC), BUYERS);
    } else {
      WindowAdd(BASES_LIST_OF(PROC), SHOP_WINDOW(PROC->W.BAG));
      slide_in(PROC, SHOP_WINDOW(PROC->W.BAG), Pos(0x138, SHOP_WINDOW(PROC->W.BAG)->TOP), 1);
      static_cast<Ctor80195C0C *>(PROC->W.BAG)->set_unit(RosterSelectedUnit(BUYERS));
      if (BMHasConvoy(&lbl_8033A708)) {
        slide_out(PROC, SHOP_WINDOW(PROC->W.CONVOY), Pos(OFF_SCREEN, SHOP_WINDOW(PROC->W.CONVOY)->TOP), 0);
      }
      WindowRaise(BASES_LIST_OF(PROC), BUYERS);
    }
    UNIT = RosterSelectedUnit(BUYERS);
  }
  ITEM->UNIT = UNIT;
  if (!event_has_input()) {
    u32 HELD = PLAYER_PAD->held;
    u32 PRESSED = HELD & (PLAYER_PAD->prev ^ HELD);

    if ((PRESSED & PAD_KEY_A) && UNIT != 0) {
      ItemSlot *WEAPON = static_cast<ItemSlot *>(ITEM->ITEM);
      SFXPlay("SFX_SYS_SELECT1", 100);
      if ((*ItemGetFlags(WEAPON) & (ITEM_WEAPON | ITEM_STAFF)) && UnitGetWeaponCount(UNIT) >= 4) {
        TalkContinueForScript(PROC->W.TEXTS->ITEMMAX_NG);
        set_forge_help(PROC, PROC->W.TEXTS->HELP[FORGE_HELP_REFUSED]);
        ProcGoto(PROC_OF(PROC), FORGE_AT_BAG_FULL);
      } else if ((*ItemGetFlags(WEAPON) & (ITEM_TOOL | ITEM_ACCESSORY)) && UnitGetItemCount(UNIT) >= 4) {
        TalkContinueForScript(PROC->W.TEXTS->ITEMMAX_NG);
        set_forge_help(PROC, PROC->W.TEXTS->HELP[FORGE_HELP_REFUSED]);
        ProcGoto(PROC_OF(PROC), FORGE_AT_BAG_FULL);
      } else {
        ProcGoto(PROC_OF(PROC), FORGE_AT_CONFIRM_UNIT);
      }
    } else if ((PRESSED & PAD_KEY_A) && UNIT == 0 && BUYERS->SELECTED == ROSTER_CONVOY) {
      if (!BMHasConvoy(&lbl_8033A708)) {
#ifdef __MWERKS__
        Pt POINT;
        POINT = ((GridHelp *)BUYERS)->help_position();
        PopupHelpOpen("MH_IWAREHOUSE_F00", PROC, POINT.v[0], POINT.v[1]);
#else
        const CtorSize POINT = BUYERS->client_position(CtorSize{BUYERS->MARGIN_X, (s16)(BUYERS->CLIENT_BOTTOM - BUYERS->CLIENT_TOP)});
        PopupHelpOpen("MH_IWAREHOUSE_F00", PROC, POINT.x, POINT.y);
#endif
      } else {
        SFXPlay("SFX_SYS_SELECT1", 100);
        if (ConvoyFindFree(CONVOY_ITEMS) < 0) {
          TalkContinueForScript(PROC->W.TEXTS->WHMAX_NG);
          // the line of the colours in place of the one for a refusal
          set_forge_help(PROC, PROC->W.TEXTS->HELP[FORGE_HELP_COLORS]);
          ProcGoto(PROC_OF(PROC), FORGE_AT_CONVOY_FULL);
        } else {
          ProcGoto(PROC_OF(PROC), FORGE_AT_CONFIRM_CONVOY);
        }
      }
    } else if ((PRESSED & PAD_KEY_Y) && UNIT != 0) {
      BasesOpenStatus(UNIT, PROC_OF(PROC), 0x1000000);
      PROC->W.RESUME_LABEL = FORGE_AT_CHOOSE_BUYER;
      ProcGoto(PROC_OF(PROC), FORGE_AT_STATUS_CLOSED);
    } else if ((PRESSED & PAD_KEY_X) && UNIT != 0) {
      BasesOpenUnitList(UNIT, PROC_OF(PROC));
      PROC->W.RESUME_LABEL = FORGE_AT_CHOOSE_BUYER;
      ProcGoto(PROC_OF(PROC), FORGE_AT_UNIT_LIST_CLOSED);
    } else if (PRESSED & PAD_KEY_B) {
      slide_out(PROC, BUYERS, Pos(OFF_SCREEN, BUYERS->TOP), 0);
      if (WindowFind(BASES_LIST_OF(PROC), FORGE_BAG_ID, 0)) {
        slide_out(PROC, SHOP_WINDOW(PROC->W.BAG), Pos(OFF_SCREEN, SHOP_WINDOW(PROC->W.BAG)->TOP), 0);
      }
      release_forge_window(PROC->W.BAG);
      if (WindowFind(BASES_LIST_OF(PROC), FORGE_CONVOY_ID, 0)) {
        slide_out(PROC, SHOP_WINDOW(PROC->W.CONVOY), Pos(OFF_SCREEN, SHOP_WINDOW(PROC->W.CONVOY)->TOP), 0);
      }
      release_forge_window(PROC->W.CONVOY);
      show_item_large(ITEM);
      ITEM->SHOW_FRAME = 1;
      ITEM->OPACITY = lbl_80379484;
      ITEM->ARROW = 0;
      ITEM->UNIT = 0;
      if (SHOP_WINDOW(PROC->W.WINDOWS[FORGE_COLORS])) {
        ProcGoto(PROC_OF(PROC), FORGE_AT_SHOW_COLORS);
      } else {
        ProcGoto(PROC_OF(PROC), FORGE_AT_ASK_NAME);
      }
      SFXPlay("SFX_SYS_CANCEL1", 100);
    }
  }
}
#pragma pop

/* tu file ForgeShowBuyers */
#pragma push
#pragma cplusplus on

extern "C" {
#ifdef __MWERKS__
void *__nw__FUl(u32 SIZE);
Ctor80195C0C *__ct__12Ctor80195C0CFlll(void *BAG, s32 X, s32 Y, s32 LAYER);
Ctor80195C0C *BagShopItemsNew(void *BAG, s32 X, s32 Y, s32 LAYER);
void RosterAddUnit(Ctor8016A5D8 *BUYERS, Unit802BB9C4 *UNIT);

static inline void add_army(Ctor8016A5D8 *BUYERS, s32 ARMY) {
  for (Unit802BB9C4 *UNIT = (Unit802BB9C4 *)lbl_802D4744[ARMY].first; UNIT != NULL; UNIT = UNIT->NEXT) {
    RosterAddUnit(BUYERS, UNIT);
  }
}

// new Ctor80195C0C and new ShopItemWindow, with the constructors as functions of other units
#define NEW_BAG(BAG, CONSTRUCTOR) \
  { \
    BAG = (Ctor80195C0C *)__nw__FUl(sizeof(Ctor80195C0C)); \
    if (BAG) BAG = CONSTRUCTOR(BAG, OFF_SCREEN, 0x108, 0x1F4); \
  }
#endif
}

static inline void show_item_small(V802A0384 *ITEM) {
  ITEM->RIGHT = ITEM->LEFT + 0xE8;
  ITEM->MARGIN_X = 8;
  ITEM->MARGIN_Y = 0;
  ITEM->V8();
}

#pragma force_active on
extern "C" {
// shows the units with the bag of the one the hand is on, or with the convoy, and the weapon small above them
void ForgeShowBuyers(BasesForgeProc *PROC) {
  V8029BAD0 *BUYERS;

  BUYERS = static_cast<V8029BAD0 *>(WindowFind(BASES_LIST_OF(PROC), FORGE_BUYERS_ID, 0));
  if (BUYERS == NULL) {
    BUYERS = static_cast<V8029BAD0 *>(PROC->W.WINDOWS[FORGE_BUYERS]);
    WindowAdd(BASES_LIST_OF(PROC), BUYERS);
  }
  if (BUYERS->LEFT != 0x118) {
    Pos POSITION(0x118, BUYERS->TOP);
    WindowSlideIn(PROC, BUYERS, &POSITION, 0);
  }
  BUYERS->SHOW_CURSOR = 1;
  if (BUYERS->SELECTED != ROSTER_CONVOY) {
    Ctor80195C0C *BAG = static_cast<Ctor80195C0C *>(WindowFind(BASES_LIST_OF(PROC), FORGE_BAG_ID, 0));
    if (BAG == NULL) {
      BAG = static_cast<Ctor80195C0C *>(PROC->W.BAG);
      WindowAdd(BASES_LIST_OF(PROC), BAG);
    }
    BAG->set_unit(RosterSelectedUnit(BUYERS));
    if (BAG->LEFT != 0x138) {
      Pos POSITION(0x138, BAG->TOP);
      WindowSlideIn(PROC, BAG, &POSITION, 0);
    }
  } else if (BMHasConvoy(&lbl_8033A708)) {
    V802A0278 *CONVOY = static_cast<V802A0278 *>(WindowFind(BASES_LIST_OF(PROC), FORGE_CONVOY_ID, 0));
    if (CONVOY == NULL) {
      CONVOY = static_cast<V802A0278 *>(PROC->W.CONVOY);
      WindowAdd(BASES_LIST_OF(PROC), CONVOY);
    }
    if (CONVOY->LEFT != 0x134) {
      Pos POSITION(0x134, CONVOY->TOP);
      WindowSlideIn(PROC, CONVOY, &POSITION, 0);
    }
  }
  V802A0384 *ITEM = static_cast<V802A0384 *>(WindowFind(BASES_LIST_OF(PROC), FORGE_ITEM_ID, 0));
  if (ITEM->SHOW_FRAME) {
    Pos POSITION(0x14C, 0x30);
    WindowSlide(PROC, ITEM, &POSITION, 0);
  }
  show_item_small(ITEM);
  ITEM->SHOW_FRAME = 0;
  ITEM->ARROW = 0;
  WindowRaise(BASES_LIST_OF(PROC), BUYERS);
  set_forge_help(PROC, PROC->W.TEXTS->HELP[FORGE_HELP_BUYERS]);
}
#pragma force_active off
}
#pragma pop

/* tu file ForgeMakeBuyers */
#pragma push
#pragma cplusplus on

// a window that got no memory ends the game on a pc, the console writes to low memory and goes on
#ifdef __MWERKS__
#define HAS_BAG(PROC) 1
#else
#define HAS_BAG(PROC) ((PROC)->W.BAG != NULL)
#endif

static inline void move_window(V8029C298 *WINDOW, const Pos &POSITION) {
  s16 X = POSITION.x;
  WINDOW->RIGHT = X + (s16)(WINDOW->RIGHT - WINDOW->LEFT);
  WINDOW->LEFT = X;
  s16 Y = POSITION.y;
  WINDOW->BOTTOM = Y + (s16)(WINDOW->BOTTOM - WINDOW->TOP);
  WINDOW->TOP = Y;
}

#pragma force_active on
extern "C" {
// the question who gets the weapon: makes the units of the army with a row for the convoy, the bag with the half it goes into,
// and the convoy
void ForgeMakeBuyers(BasesForgeProc *PROC) {
  ItemSlot *WEAPON = &static_cast<ForgeItemWindow *>(PROC->W.WINDOWS[FORGE_STATS])->ITEM;
  V802A0384 *ITEM;
  V8029BAD0 *BUYERS;

  ITEM = static_cast<V802A0384 *>(WindowFind(BASES_LIST_OF(PROC), FORGE_ITEM_ID, 0));
  if (ITEM == NULL) {
    ITEM = static_cast<V802A0384 *>(PROC->W.WINDOWS[FORGE_ITEM]);
    WindowAdd(BASES_LIST_OF(PROC), ITEM);
    move_window(ITEM, Pos(ITEM->LEFT, 0x30));
    slide_in(PROC, ITEM, Pos(0x14C, 0x30), 0);
  } else {
    slide(PROC, ITEM, Pos(0x14C, 0x30), 0);
  }
  show_item_small(ITEM);
  ITEM->SHOW_FRAME = 0;
  ITEM->ARROW = 0;

  BUYERS = (V8029BAD0 *)PROC->W.WINDOWS[FORGE_BUYERS];
  if ((V8029BAD0 *)PROC->W.WINDOWS[FORGE_BUYERS] == NULL) {
#ifdef __MWERKS__
    PROC->W.WINDOWS[FORGE_BUYERS] = new V8029BAD0(Pos(OFF_SCREEN, 0x6C), Pos(0x128, 0x9A), 0x1F4);
#else
    PROC->W.WINDOWS[FORGE_BUYERS] = new V8029BAD0(CtorSize{OFF_SCREEN, 0x6C}, CtorSize{0x128, 0x9A}, 0x1F4);
#endif
    if ((V8029BAD0 *)PROC->W.WINDOWS[FORGE_BUYERS]) {
      ((V8029BAD0 *)PROC->W.WINDOWS[FORGE_BUYERS])->REFERENCES++;
    }
    BUYERS = (V8029BAD0 *)PROC->W.WINDOWS[FORGE_BUYERS];
#ifndef __MWERKS__
    if (BUYERS == NULL) return;
#endif
    BUYERS->ID = FORGE_BUYERS_ID;
    BUYERS->MOVE_TICKS = 8;
    BUYERS->ROW_HEIGHT = 0x1A;
    BUYERS->MARGIN_Y = 2;
#ifdef __MWERKS__
    BUYERS->set_visible_rows(4);
#else
    BUYERS->SHOWN_ROWS = 4;
#endif
    BUYERS->COLUMNS = 2;
#ifdef __MWERKS__
    add_army(BUYERS, FACTION_PLAYER);
    add_army(BUYERS, FACTION_ABSENT);
#else
    BUYERS->append_group(FACTION_PLAYER);
    BUYERS->append_group(FACTION_ABSENT);
#endif
    if (lbl_802F99A8.UNIT) {
      RosterSelectUnit(BUYERS, lbl_802F99A8.UNIT);
    }
  }
  BUYERS->SHOW_CURSOR = 0;
  WindowAdd(BASES_LIST_OF(PROC), BUYERS);
  if (BUYERS->LEFT != 0x118) {
    slide_in(PROC, BUYERS, Pos(0x118, BUYERS->TOP), 0);
  }

  if (*ItemGetFlags(WEAPON) & (ITEM_WEAPON | ITEM_STAFF)) {
    Ctor80195C0C *BAG;
#ifdef __MWERKS__
    NEW_BAG(BAG, __ct__12Ctor80195C0CFlll)
#else
    BAG = new Ctor80195C0C(OFF_SCREEN, 0x108, 0x1F4);
#endif
    PROC->W.BAG = BAG;
  } else {
    Ctor80195C0C *BAG;
#ifdef __MWERKS__
    NEW_BAG(BAG, BagShopItemsNew)
#else
    BAG = new ShopItemWindow(OFF_SCREEN, 0x108, 0x1F4);
#endif
    PROC->W.BAG = BAG;
  }
  if ((Ctor80195C0C *)PROC->W.BAG) {
    ((Ctor80195C0C *)PROC->W.BAG)->REFERENCES++;
  }
  if (HAS_BAG(PROC)) {
    ((Ctor80195C0C *)PROC->W.BAG)->ID = FORGE_BAG_ID;
    ((Ctor80195C0C *)PROC->W.BAG)->MOVE_TICKS = 8;
    ((Ctor80195C0C *)PROC->W.BAG)->SHOW_CURSOR = 0;
  }

  PROC->W.CONVOY = new V802A0278();
  if ((V802A0278 *)PROC->W.CONVOY) {
    ((V802A0278 *)PROC->W.CONVOY)->REFERENCES++;
  }
  ((V802A0278 *)PROC->W.CONVOY)->ID = FORGE_CONVOY_ID;
  ((V802A0278 *)PROC->W.CONVOY)->MOVE_TICKS = 8;
  ((V802A0278 *)PROC->W.CONVOY)->SELECTED = WEAPON->ITEM;
  ((V802A0278 *)PROC->W.CONVOY)->MODE = 1;
  WindowRaise(BASES_LIST_OF(PROC), BUYERS);
  if (BUYERS->SELECTED != ROSTER_CONVOY && HAS_BAG(PROC)) {
    WindowAdd(BASES_LIST_OF(PROC), (Ctor80195C0C *)PROC->W.BAG);
    ((Ctor80195C0C *)PROC->W.BAG)->set_unit(RosterSelectedUnit(BUYERS));
    if (((Ctor80195C0C *)PROC->W.BAG)->LEFT != 0x138) {
      slide_in(PROC, (Ctor80195C0C *)PROC->W.BAG, Pos(0x138, ((Ctor80195C0C *)PROC->W.BAG)->TOP), 0);
    }
  } else if (BMHasConvoy(&lbl_8033A708)) {
    WindowAdd(BASES_LIST_OF(PROC), (V802A0278 *)PROC->W.CONVOY);
    if (((V802A0278 *)PROC->W.CONVOY)->LEFT != 0x134) {
      slide_in(PROC, (V802A0278 *)PROC->W.CONVOY, Pos(0x134, ((V802A0278 *)PROC->W.CONVOY)->TOP), 0);
    }
  }
  TalkContinueForScript(PROC->W.TEXTS->ASK_WHOM);
  set_forge_help(PROC, PROC->W.TEXTS->HELP[FORGE_HELP_BUYERS]);
}
#pragma force_active off
}
#pragma pop

/* tu file ForgeHideColors */
#pragma push
static inline void set_pair(Pair8014071C *PAIR, s16 X, s16 Y) {
  PAIR->a = X;
  PAIR->b = Y;
}

#pragma force_active on
// the colour is chosen: the model and the colours go
void ForgeHideColors(BasesForgeProc *PROC) {
  struct V8029C298 *WINDOW;
  Pair8014071C MODEL_END;
  Pair8014071C COLORS_END;

  WINDOW = (struct V8029C298 *)PROC->W.WINDOWS[FORGE_MODEL];
  set_pair(&MODEL_END, OFF_SCREEN, WINDOW->TOP);
  WindowSlideOut(PROC, WINDOW, &MODEL_END, 0);
  WINDOW = (struct V8029C298 *)PROC->W.WINDOWS[FORGE_COLORS];
  set_pair(&COLORS_END, OFF_SCREEN, WINDOW->TOP);
  WindowSlideOut(PROC, WINDOW, &COLORS_END, 0);
}
#pragma pop

/* tu file ForgeChooseColor */
#pragma push
#pragma cplusplus on
#include "game/gxcolor.h"
#include "game/proto/help_window.h"
#include "game/bases/forge_color_window.h"

// the help text of a window's choice, and the corner of the help window
#ifdef __MWERKS__
struct ColorsHelp {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual char *help_text();
  virtual Pt help_position();
};
#define COLORS_HELP_TEXT(COLORS) ((ColorsHelp *)(COLORS))->help_text()
#define COLORS_HELP_POSITION(COLORS) ((ColorsHelp *)(COLORS))->help_position()
#else
PORT_C_ENTRY char *ForgeColorsGetHelpText(V802A16C4 *COLORS);
#define COLORS_HELP_TEXT(COLORS) ForgeColorsGetHelpText(COLORS)
#define COLORS_HELP_POSITION(COLORS) help_point((COLORS)->help_position())

struct Pt {
  s16 v[2];
};

static inline Pt help_point(CtorSize POSITION) {
  Pt POINT = {{POSITION.x, POSITION.y}};
  return POINT;
}
#endif

static inline s16 color_row(const V802A16C4 *WINDOW) { return WINDOW->ROW; }

#pragma force_active on
extern "C" {
// the choice of a colour, which shows on the model at once. a on "end" goes on, start goes to it, b gives the weapon up for a
// new name, y opens the help
void ForgeChooseColor(BasesForgeProc *PROC) {
  ItemSlot *WEAPON;
  V802A0350 *MODEL;
#define COLORS ((V802A16C4 *)PROC->W.WINDOWS[FORGE_COLORS])
  s16 ROW;
  u32 HELD;
  u32 PRESSED;
  MODEL = (V802A0350 *)PROC->W.WINDOWS[FORGE_MODEL];
  WEAPON = const_cast<ItemSlot *>(MODEL->WEAPON);
  ROW = color_row(COLORS);
  COLORS->SHOW_CURSOR = 1;
  WindowsInput(BASES_LIST_OF(PROC));
  if (ROW != color_row(COLORS)) {
    ROW = color_row(COLORS);
    if ((u8)HelpIsOpen(&lbl_8033AD68)) {
      Pt POINT;
      POINT = COLORS_HELP_POSITION(COLORS);
      HelpGoToText(&lbl_8033AD68, (u8 *)COLORS_HELP_TEXT(COLORS), (f32)POINT.v[0], (f32)POINT.v[1]);
    }
  }
  {
    // -1 is no colour, the first of the table
    s32 INDEX = COLORS->COLOR + 1;
    GXColor COLOR = ForgeColorTable[INDEX];
    ItemSetForgeColor(WEAPON, COLOR.r, COLOR.g, COLOR.b, COLOR.a);
  }
  if (event_has_input()) {
    return;
  }
  HELD = PLAYER_PAD->held;
  PRESSED = HELD & (PLAYER_PAD->prev ^ HELD);
  if ((PRESSED & PAD_KEY_A) && !(u8)HelpIsOpen(&lbl_8033AD68)) {
    switch (ROW) {
    case FORGE_COLOR_PALETTE:
      SFXPlay("SFX_SYS_MISS1", 100);
      break;
    case FORGE_COLOR_NONE:
      COLORS->COLOR = -1;
      SFXPlay("SFX_SYS_SELECT1", 100);
      break;
    case FORGE_COLOR_END:
      SFXPlay("SFX_SYS_SELECT1", 100);
      ProcWake(PROC_OF(PROC));
      break;
    }
    return;
  }
  if ((PRESSED & PAD_KEY_START) && !(u8)HelpIsOpen(&lbl_8033AD68)) {
    COLORS->ROW = FORGE_COLOR_END;
    return;
  }
  if ((PRESSED & PAD_KEY_Y) && !(u8)HelpIsOpen(&lbl_8033AD68)) {
    Pt POINT;
    POINT = COLORS_HELP_POSITION(COLORS);
    HelpOpenText(&lbl_8033AD68, PROC_OF(PROC), (u8 *)COLORS_HELP_TEXT(COLORS), (f32)POINT.v[0], (f32)POINT.v[1]);
    lbl_8033AD68.FLAGS |= lbl_803770D4;
    return;
  }
  if ((PRESSED & (PAD_KEY_B | PAD_KEY_Y)) && (u8)HelpIsOpen(&lbl_8033AD68)) {
    HelpClose(&lbl_8033AD68);
    return;
  }
  if ((PRESSED & PAD_KEY_B) && !(u8)HelpIsOpen(&lbl_8033AD68)) {
    SFXPlay("SFX_SYS_CANCEL1", 100);
    {
      V8029C298 *WINDOW = (V8029C298 *)PROC->W.WINDOWS[FORGE_ITEM];
      slide_out(PROC, WINDOW, Pos(OFF_SCREEN, WINDOW->TOP), 0);
    }
    {
      V8029C298 *WINDOW = (V8029C298 *)PROC->W.WINDOWS[FORGE_COLORS];
      slide_out(PROC, WINDOW, Pos(OFF_SCREEN, WINDOW->TOP), 0);
    }
    if (COLORS != 0) {
      V802A16C4 *WINDOW = COLORS;
      if (--WINDOW->REFERENCES == 0) {
        delete WINDOW;
      }
      PROC->W.WINDOWS[FORGE_COLORS] = 0;
    }
    slide_out(PROC, (V8029C298 *)MODEL, Pos(OFF_SCREEN, ((V8029C298 *)PROC->W.WINDOWS[FORGE_MODEL])->TOP), 0);
    ProcGoto(PROC_OF(PROC), FORGE_AT_ENTER_NAME);
  }
}
#undef COLORS
#pragma force_active off
}
#pragma pop

/* tu file ForgeShowColors */
#pragma push
#pragma cplusplus on

#pragma force_active on
extern "C" {
// shows the weapon, its model and the colours
void ForgeShowColors(BasesForgeProc *PROC) {
  V8029C298 *WINDOW;

  WINDOW = WindowFind(BASES_LIST_OF(PROC), FORGE_ITEM_ID, 0);
  if (WINDOW == NULL) {
    WINDOW = ((V8029C298 *)PROC->W.WINDOWS[FORGE_ITEM]);
    WindowAdd(BASES_LIST_OF(PROC), WINDOW);
  }
  if (WINDOW->LEFT != 0x138) {
    Pos POSITION(0x138, 0x74);
    WindowSlideIn(PROC, WINDOW, &POSITION, 0);
  }
  WINDOW = WindowFind(BASES_LIST_OF(PROC), FORGE_MODEL_ID, 0);
  if (WINDOW == NULL) {
    WINDOW = ((V8029C298 *)PROC->W.WINDOWS[FORGE_MODEL]);
    WindowAdd(BASES_LIST_OF(PROC), WINDOW);
  }
  if (WINDOW->LEFT != 0x138) {
    Pos POSITION(0x138, WINDOW->TOP);
    WindowSlideIn(PROC, WINDOW, &POSITION, 0);
  }
  WINDOW = WindowFind(BASES_LIST_OF(PROC), FORGE_COLORS_ID, 0);
  if (WINDOW == NULL) {
    WINDOW = ((V8029C298 *)PROC->W.WINDOWS[FORGE_COLORS]);
    WindowAdd(BASES_LIST_OF(PROC), WINDOW);
  }
  if (WINDOW->LEFT != 0x138) {
    Pos POSITION(0x138, WINDOW->TOP);
    WindowSlideIn(PROC, WINDOW, &POSITION, 0);
  }
  WindowRaise(BASES_LIST_OF(PROC), WINDOW);
  TalkContinueForScript(PROC->W.TEXTS->ASK_COLORED);
  set_forge_help(PROC, PROC->W.TEXTS->HELP[FORGE_HELP_COLORS]);
}
#pragma force_active off
}
#pragma pop

/* tu file ForgeMakeColors */
#pragma push
#pragma cplusplus on
#ifndef __MWERKS__
PORT_C_ENTRY void ForgeColorsLayout(void);

PORT_C_ENTRY void ForgeColorsInput(V802A16C4 *WINDOW);

V802A16C4::~V802A16C4() = default;

void V802A16C4::V6() { ForgeColorsInput(this); }

void V802A16C4::V7(BasesListProc *) { V6(); }

void V802A16C4::V8() { ForgeColorsLayout(); }
#endif
#pragma force_active on
// makes the window of the colours
extern "C" void ForgeMakeColors(BasesForgeProc *PROC) {
  PROC->W.WINDOWS[FORGE_COLORS] = new V802A16C4();
  if (((V802A16C4 *)PROC->W.WINDOWS[FORGE_COLORS])) ((V802A16C4 *)PROC->W.WINDOWS[FORGE_COLORS])->REFERENCES++;
  ((V802A16C4 *)PROC->W.WINDOWS[FORGE_COLORS])->ID = FORGE_COLORS_ID;
  ((V802A16C4 *)PROC->W.WINDOWS[FORGE_COLORS])->SHOW_CURSOR = 0;
  ((V802A16C4 *)PROC->W.WINDOWS[FORGE_COLORS])->MOVE_TICKS = 8;
  set_forge_help(PROC, PROC->W.TEXTS->HELP[FORGE_HELP_COLORS]);
}
#pragma pop

/* tu file ForgeTakeName */
#pragma push
#ifdef __MWERKS__
PORT_C_BEGIN
char *ItemGetName(const ItemRec *ITEM);
PORT_C_END
#else
#include "game/proto/item_accessors.h"
#endif

#ifdef PORT_GAME_SDK
s32 strcmp(const char *, const char *);
#endif
PORT_C_BEGIN
// the name as it was entered
extern u8 lbl_8033BC6C[];
PORT_C_END
#define FORGE_NAME_LENGTH 20

// a weapon that has its usual name doesn't keep one of its own
static inline void drop_usual_name(ForgeItemWindow *STATS) {
  const ItemRec *ITEM = STATS->ITEM.ITEM;
  char *NAME = ItemSlotGetName(&STATS->ITEM);
  if (strcmp((char *)ItemGetName(ITEM), NAME) == 0) {
    ItemClearForgeName(&STATS->ITEM);
  }
}

// the same. with the two locals the other way round, as the registers of the original show
static inline void drop_usual_name_swapped(ForgeItemWindow *STATS) {
  char *NAME;
  const ItemRec *ITEM;
  ITEM = STATS->ITEM.ITEM;
  NAME = ItemSlotGetName(&STATS->ITEM);
  if (strcmp((char *)ItemGetName(ITEM), NAME) == 0) {
    ItemClearForgeName(&STATS->ITEM);
  }
}

#pragma force_active on
// takes the name from the keyboard. magic has no colour and goes on with the buyers
void ForgeTakeName(BasesForgeProc *PROC) {
  ForgeItemWindow *STATS = (ForgeItemWindow *)PROC->W.WINDOWS[FORGE_STATS];

  TalkResume();
  ItemSetForgeName(&STATS->ITEM, lbl_8033BC6C);
  switch (lbl_802F99A8.MODE) {
  case 0:
    drop_usual_name(STATS);
    ProcGoto(PROC_OF(PROC), FORGE_AT_ASK_NAME);
    break;
  default:
    drop_usual_name_swapped(STATS);
    if (((struct V8029B814 *)PROC->W.WINDOWS[FORGE_FAMILIES])->SELECTED == FORGE_FAMILY_MAGIC) {
      ProcGoto(PROC_OF(PROC), FORGE_AT_MAKE_BUYERS);
    }
    break;
  }
}
#pragma pop

/* tu file ForgeEnterName */
#pragma push
#ifdef PORT_GAME_SDK
char *strncpy(char *, const char *, u32);
#endif

#pragma cplusplus on
extern "C" {
#pragma push
#pragma force_active on
// opens the keyboard with the name the weapon has now
void ForgeEnterName(BasesForgeProc *PROC) {
  u8 ICON;
  ForgeItemWindow *STATS = (ForgeItemWindow *)PROC->W.WINDOWS[FORGE_STATS];
  const ItemRec *ITEM;

  strncpy((*(char (*)[])&(*(char (*)[])&lbl_8033BC6C)), ItemSlotGetName(&STATS->ITEM), FORGE_NAME_LENGTH);
  (*(char (*)[])&(*(char (*)[])&lbl_8033BC6C))[FORGE_NAME_LENGTH] = 0;
  ITEM = STATS->ITEM.ITEM;
  ICON = ITEM != NULL ? ITEM->ICON : 0;
  TextEditorOpenWithIcon((*(char (*)[])&(*(char (*)[])&lbl_8033BC6C)), (const char *)ItemGetName(ITEM), ICON + 0x61, PROC);
  TalkContinueForScript(PROC->W.TEXTS->NAMED);
  set_forge_help(PROC, PROC->W.TEXTS->HELP[FORGE_HELP_CHOOSE]);
}
#pragma pop
}
#pragma pop

/* tu file ForgeTakeNameAnswer */
#pragma push
static inline s16 chosen_family(BasesForgeProc *PROC) {
  return ((struct V8029B814 *)PROC->W.WINDOWS[FORGE_FAMILIES])->SELECTED;
}

static inline void slide_out_to(BasesForgeProc *PROC, struct V8029C298 *WINDOW, s16 X, s16 Y) {
    Pair8014071C POSITION;
    POSITION.a = X;
    POSITION.b = Y;
    WindowSlideOut(PROC, WINDOW, &POSITION, 0);
}

static inline void slide_off(BasesForgeProc *PROC, struct V8029C298 *WINDOW) {
    slide_out_to(PROC, WINDOW, OFF_SCREEN, WINDOW->TOP);
}

#pragma force_active on
// the answer to "give it a name"
void ForgeTakeNameAnswer(BasesForgeProc *PROC) {
    switch (lbl_802F99A8.MODE) {
    case PROMPT_YES:
        slide_off(PROC, (struct V8029C298 *)PROC->W.WINDOWS[FORGE_ITEM]);
        slide_off(PROC, (struct V8029C298 *)PROC->W.WINDOWS[FORGE_STATS]);
        if (chosen_family(PROC) != FORGE_FAMILY_MAGIC) {
            slide_off(PROC, (struct V8029C298 *)PROC->W.WINDOWS[FORGE_MODEL]);
        }
        break;
    case PROMPT_NO:
        if (chosen_family(PROC) != FORGE_FAMILY_MAGIC) {
            slide_off(PROC, (struct V8029C298 *)PROC->W.WINDOWS[FORGE_MODEL]);
        }
        slide_off(PROC, (struct V8029C298 *)PROC->W.WINDOWS[FORGE_STATS]);
        ProcGoto(PROC_OF(PROC), FORGE_AT_MAKE_BUYERS);
        break;
    }
}
#pragma pop

/* tu file ForgeAskName */
#pragma push
#pragma force_active on
// asks whether the weapon gets a name. the question is further to the left in japanese
void ForgeAskName(BasesForgeProc *PROC) {
#ifdef __MWERKS__
  PromptMenu8013CABC *PROMPT;
  PROMPT = (PromptMenu8013CABC *)PromptNewSmall(0, 0);
  switch (SYSTEM_RECORD.lang) {
  case LANGUAGE_JAPANESE:
    PROMPT->X = 0x178;
    PROMPT->Y = 0x3C;
    break;
  default:
    PROMPT->X = 0x198;
    PROMPT->Y = 0x3C;
    break;
  }
  PROMPT->SHOW_PANEL = 1;
  MenuOpen(PROMPT, PROC_OF(PROC), 0);
#else
  const s16 X = SYSTEM_RECORD.lang == LANGUAGE_JAPANESE ? 0x178 : 0x198;
  port_open_positioned_prompt(process_of(PROC), NULL, NULL, X, 0x3C, 1, 1);
#endif
  set_forge_help(PROC, PROC->W.TEXTS->HELP[FORGE_HELP_CONFIRM]);
}
#pragma pop

/* tu file ForgeShowForged */
#pragma push
#pragma force_active on
// shows the finished weapon for the question about its name
void ForgeShowForged(BasesForgeProc *PROC) {
  Pair8014071C ITEM_POSITION;
  Pair8014071C STATS_POSITION;
  Pair8014071C MODEL_POSITION;
  struct V8029C298 *WINDOW;
  s16 TOP;

  WINDOW = WindowFind(BASES_LIST_OF(PROC), FORGE_ITEM_ID, 0);
  if (!WINDOW) {
    WINDOW = ((struct V8029C298 *)PROC->W.WINDOWS[FORGE_ITEM]);
    WindowAdd(BASES_LIST_OF(PROC), WINDOW);
  }
  if (WINDOW->LEFT != 0x138) {
    ITEM_POSITION.a = 0x138;
    ITEM_POSITION.b = 0x74;
    WindowSlideIn(PROC, WINDOW, &ITEM_POSITION, 0);
  }
  WINDOW = WindowFind(BASES_LIST_OF(PROC), FORGE_STATS_ID, 0);
  if (!WINDOW) {
    WINDOW = ((struct V8029C298 *)PROC->W.WINDOWS[FORGE_STATS]);
    WindowAdd(BASES_LIST_OF(PROC), WINDOW);
  }
  if (WINDOW->LEFT != 0x138) {
    TOP = WINDOW->TOP;
    STATS_POSITION.a = 0x138;
    STATS_POSITION.b = TOP;
    WindowSlideIn(PROC, WINDOW, &STATS_POSITION, 0);
  }
  if (((struct V8029B814 *)PROC->W.WINDOWS[FORGE_FAMILIES])->SELECTED != FORGE_FAMILY_MAGIC) {
    WINDOW = WindowFind(BASES_LIST_OF(PROC), FORGE_MODEL_ID, 0);
    if (!WINDOW) {
      WINDOW = ((struct V8029C298 *)PROC->W.WINDOWS[FORGE_MODEL]);
      WindowAdd(BASES_LIST_OF(PROC), WINDOW);
    }
    if (WINDOW->LEFT != 0x138) {
      TOP = WINDOW->TOP;
      MODEL_POSITION.a = 0x138;
      MODEL_POSITION.b = TOP;
      WindowSlideIn(PROC, WINDOW, &MODEL_POSITION, 0);
    }
  }
  TalkContinueForScript(PROC->W.TEXTS->ASK_NAMED);
}
#pragma pop

/* tu file ForgeSetForged */
#pragma push
// puts the model of a weapon in its window, NULL takes it out
#define SHOW_MODEL(WINDOW, WEAPON) ForgePreviewSetWeapon((struct V802A0350 *)(WINDOW), WEAPON)

#pragma force_active on
// the weapon is made: the windows show it from now on in place of the one it was made from
void ForgeSetForged(BasesForgeProc *PROC) {
    ForgeItemWindow *STATS;

    STATS = (ForgeItemWindow *)PROC->W.WINDOWS[FORGE_STATS];
    STATS->SHOW_CURSOR = 0;
    if ((s16) ((struct V8029B814 *)PROC->W.WINDOWS[FORGE_FAMILIES])->SELECTED != FORGE_FAMILY_MAGIC) {
        SHOW_MODEL(PROC->W.WINDOWS[FORGE_MODEL], &STATS->ITEM);
    }
    ((struct V802A0384 *)PROC->W.WINDOWS[FORGE_ITEM])->ITEM = &STATS->ITEM;
}
#pragma pop

/* tu file ForgeThanksWait */
#pragma push
#pragma force_active on
// waits for a or b after the thanks for the money
void ForgeThanksWait(Proc802B0BB8 *PROC) {
  s32 HELD;

  if (!event_has_input()) {
    HELD = PLAYER_PAD->held;
    if (HELD & (PLAYER_PAD->prev ^ HELD) & (PAD_KEY_A | PAD_KEY_B)) {
      SFXPlay("SFX_SYS_MSG_OK1", 100);
      ProcWake(PROC);
    }
  }
}
#pragma pop

/* tu file ForgeTakeCostAnswer */
#pragma push
PORT_C_BEGIN
void BMSetMoney(void *STATE, s32 MONEY);
#ifdef __MWERKS__
void WindowResize(Proc802B0BB8 *PROC, struct V8029C298 *WINDOW, const BasesWindowSizePoint *SIZE, u8 BLOCKING);
#endif
PORT_C_END

static inline s8 forge_steps(const ForgeItemWindow *STATS, s32 STAT) { return STATS->ADJUSTMENT[STAT]; }

// gives the weapon the stats of the window. the inline with its own pointer to the item gives the original's registers
static inline void forge_stats(ForgeItemWindow *STATS) {
  ItemSlot *WEAPON = &STATS->ITEM;
  ItemSetForgeMight(WEAPON, forge_steps(STATS, FORGE_ATTACK));
  ItemSetForgeHit(WEAPON, forge_steps(STATS, FORGE_HIT));
  ItemSetForgeCritical(WEAPON, forge_steps(STATS, FORGE_CRITICAL));
  ItemSetForgeWeight(WEAPON, forge_steps(STATS, FORGE_WEIGHT));
}

#pragma force_active on
// the answer to "it'll cost you": the money is paid and the weapon gets its stats. the frame of the stats joins the model above
void ForgeTakeCostAnswer(BasesForgeProc *PROC) {
  Pair8014071C PRICE_END;
  Pair8014071C STATS_POSITION;
  BasesWindowSizePoint SIZE;
  ForgeItemWindow *STATS;
  struct V802A02EC *PRICE;
  struct V8029C298 *MODEL;
  ItemSlot *WEAPON;

  STATS = (ForgeItemWindow *)PROC->W.WINDOWS[FORGE_STATS];
  switch (lbl_802F99A8.MODE) {
  case PROMPT_YES:
    TalkContinueForScript(PROC->W.TEXTS->THANKS_NEXT);
    set_forge_help(PROC, PROC->W.TEXTS->HELP[FORGE_HELP_REFUSED]);
    PRICE = (struct V802A02EC *)WindowFind(BASES_LIST_OF(PROC), FORGE_PRICE_ID, 0);
    BMSetMoney(&lbl_8033A708, lbl_8033A708.GOLD - PRICE->PRICE);
    forge_stats(STATS);
    WEAPON = &STATS->ITEM;
    // they are part of the weapon now
    STATS->ADJUSTMENT[FORGE_WEIGHT] = 0;
    STATS->ADJUSTMENT[FORGE_CRITICAL] = 0;
    STATS->ADJUSTMENT[FORGE_HIT] = 0;
    STATS->ADJUSTMENT[FORGE_ATTACK] = 0;
    STATS->SHOW_CURSOR = 0;
    STATS->EDITING = 0;
    {
      s16 TOP = PRICE->TOP;
      PRICE_END.a = OFF_SCREEN;
      PRICE_END.b = TOP;
    }
    WindowSlideOut(PROC, PRICE, &PRICE_END, 0);
    if (((struct V8029B814 *)PROC->W.WINDOWS[FORGE_FAMILIES])->SELECTED != FORGE_FAMILY_MAGIC) {
      STATS->SHOW_FRAME = 0;
      STATS_POSITION.a = STATS->LEFT;
      STATS_POSITION.b = 0x108;
      WindowSlide(PROC, STATS, &STATS_POSITION, 0);
      MODEL = (struct V8029C298 *)PROC->W.WINDOWS[FORGE_MODEL];
      ((struct V802A0350 *)MODEL)->SHOW_FRAME = 1;
      SIZE.X = MODEL->RIGHT - MODEL->LEFT;
      SIZE.Y = 0xE0;
#ifdef __MWERKS__
      WindowResize(PROC_OF(PROC), MODEL, &SIZE, 0);
#else
      WindowResize(PROC_OF(PROC), MODEL, SIZE, 0);
#endif
      SHOW_MODEL(MODEL, WEAPON);
    }
    ((struct V802A0384 *)PROC->W.WINDOWS[FORGE_ITEM])->ITEM = &STATS->ITEM;
    break;
  case PROMPT_NO:
    ProcGoto(PROC_OF(PROC), FORGE_AT_SHOW_STATS);
    break;
  }
}
#pragma pop

/* tu file ForgeAskCost */
#pragma push
#pragma force_active on
void ForgeAskCost(BasesForgeProc *PROC) {
  ask_forge(PROC);
}
#pragma pop

/* tu file ForgeSayCost */
#pragma push
#pragma cplusplus on
extern "C" {
#pragma push
#pragma force_active on
// says what the weapon costs
void ForgeSayCost(BasesForgeProc *PROC) {
  V802A02EC *PRICE = (V802A02EC *)WindowFind(BASES_LIST_OF(PROC), FORGE_PRICE_ID, 0);
  ((ForgeItemWindow *)PROC->W.WINDOWS[FORGE_STATS])->SHOW_CURSOR = 0;
  MessageSetVariableNumber(0, PRICE->PRICE);
  TalkContinueForScript(PROC->W.TEXTS->ASK_CONFIRM);
}
#pragma pop
}
#pragma pop

/* tu file ForgeChangeStats */
#pragma push
#pragma cplusplus on

#ifdef __MWERKS__
#define GRID_HELP_POSITION(GRID) ((GridHelp *)(GRID))->help_position()
#define STATS_HELP_TEXT(STATS) ((GridHelp *)(STATS))->help_text()
#else
#define GRID_HELP_POSITION(GRID) help_point((GRID)->V9_80135A54())
#define STATS_HELP_TEXT(STATS) (STATS)->help()
#endif

extern "C" {
void WindowFadeOut(void *PROC, void *WINDOW, void *BLOCKING);
}
#ifdef __MWERKS__
extern "C" {
u16 ItemGetWorth(const ItemSlot *WEAPON);
}
#else
#include "game/proto/item_accessors.h"
#endif
#include "game/bases/forge_base_weapon.h"
extern "C" {
// the weapon that the new one is made from
#define BASE_WEAPON (&FORGE_BASE_WEAPON)
// the four stats before the hand went into one of them, for b
extern u8 lbl_803764E8[8];
}

#define STATS ((ForgeItemWindow *)PROC->W.WINDOWS[FORGE_STATS])
static inline s16 stats_row(const ForgeItemWindow *WINDOW) { return WINDOW->SELECTED; }

#pragma force_active on
// the choice of the stats. a goes into one, where up and down change it, and out again, b undoes the change or goes back to the
// weapons, start goes to "end", where a asks for the money. the price follows each change
extern "C" void ForgeChangeStats(BasesForgeProc *PROC) {
  V802A02EC *PRICE;
  s16 ROW;
  s32 COST;
  u32 PRESSED;
  u32 PRESSED_A;

  PRICE = static_cast<V802A02EC *>(WindowFind(BASES_LIST_OF(PROC), FORGE_PRICE_ID, 0));
  ROW = stats_row(STATS);
  STATS->SHOW_CURSOR = 1;
#ifdef __MWERKS__
  WindowsInput(BASES_LIST_OF(PROC));
#else
  STATS->V7(BASES_LIST_OF(PROC));
#endif
  if (ROW != stats_row(STATS) && (u8)HelpIsOpen(&lbl_8033AD68)) {
    Pt POINT;
    POINT = GRID_HELP_POSITION(STATS);
    HelpGoToText(&lbl_8033AD68, (u8 *)STATS_HELP_TEXT(STATS), POINT.v[0], POINT.v[1]);
  }
  {
    ForgeItemWindow *WINDOW = STATS;
    COST = ItemGetForgePrice(WINDOW->ITEM.ITEM, WINDOW->ITEM.USES, forge_steps(WINDOW, FORGE_ATTACK), forge_steps(WINDOW, FORGE_HIT),
      forge_steps(WINDOW, FORGE_CRITICAL), forge_steps(WINDOW, FORGE_WEIGHT));
  }
  {
    u16 WORTH = ItemGetWorth(BASE_WEAPON);
    COST = WORTH + COST;
  }
  PRICE->PRICE = COST;
  if (!event_has_input()) {
    u32 HELD = PLAYER_PAD->held;
    PRESSED = HELD & (PLAYER_PAD->prev ^ HELD);
    PRESSED_A = PRESSED & PAD_KEY_A;
    if (PRESSED_A && !(u8)HelpIsOpen(&lbl_8033AD68) && STATS->SELECTED != FORGE_END) {
      ForgeItemWindow *WINDOW = STATS;
      switch (WINDOW->MODE) {
      case FORGE_PICKS_ROW:
        lbl_803764E8[FORGE_ATTACK] = WINDOW->ADJUSTMENT[FORGE_ATTACK];
        lbl_803764E8[FORGE_HIT] = WINDOW->ADJUSTMENT[FORGE_HIT];
        lbl_803764E8[FORGE_CRITICAL] = WINDOW->ADJUSTMENT[FORGE_CRITICAL];
        lbl_803764E8[FORGE_WEIGHT] = WINDOW->ADJUSTMENT[FORGE_WEIGHT];
        WINDOW->MODE = FORGE_CHANGES_STAT;
        set_forge_help(PROC, PROC->W.TEXTS->HELP[FORGE_HELP_CHANGE_STAT]);
        break;
      case FORGE_CHANGES_STAT:
        WINDOW->MODE = FORGE_PICKS_ROW;
        set_forge_help(PROC, PROC->W.TEXTS->HELP[FORGE_HELP_STATS]);
        break;
      }
      SFXPlay("SFX_SYS_SELECT1", 100);
    } else if (PRESSED_A && !(u8)HelpIsOpen(&lbl_8033AD68) && STATS->SELECTED == FORGE_END) {
      if (COST > lbl_8033A708.GOLD) {
        SFXPlay("SFX_SYS_MISS1", 100);
        TalkContinueForScript(PROC->W.TEXTS->NOMONEY_NG);
        set_forge_help(PROC, PROC->W.TEXTS->HELP[FORGE_HELP_REFUSED]);
        ProcGoto(PROC_OF(PROC), FORGE_AT_NO_MONEY_FOR_STATS);
      } else {
        SFXPlay("SFX_SYS_SELECT1", 100);
        ProcWake(PROC_OF(PROC));
      }
    } else if ((PRESSED & PAD_KEY_START) && !(u8)HelpIsOpen(&lbl_8033AD68)) {
      ForgeItemWindow *WINDOW = STATS;
      switch (WINDOW->MODE) {
      case FORGE_CHANGES_STAT:
        WINDOW->MODE = FORGE_PICKS_ROW;
        set_forge_help(PROC, PROC->W.TEXTS->HELP[FORGE_HELP_STATS]);
        break;
      }
      STATS->SELECTED = FORGE_END;
      SFXPlay("SFX_SYS_SELECT1", 100);
    } else if ((PRESSED & PAD_KEY_Y) && !(u8)HelpIsOpen(&lbl_8033AD68)) {
      Pt POINT;
      POINT = GRID_HELP_POSITION(STATS);
      HelpOpenText(&lbl_8033AD68, PROC_OF(PROC), (u8 *)STATS_HELP_TEXT(STATS), POINT.v[0], POINT.v[1]);
      lbl_8033AD68.FLAGS |= lbl_803770D4;
    } else if ((PRESSED & (PAD_KEY_B | PAD_KEY_Y)) && (u8)HelpIsOpen(&lbl_8033AD68)) {
      HelpClose(&lbl_8033AD68);
    } else if ((PRESSED & PAD_KEY_B) && !(u8)HelpIsOpen(&lbl_8033AD68)) {
      ForgeItemWindow *WINDOW = STATS;
      if (WINDOW->MODE == FORGE_CHANGES_STAT) {
        WINDOW->ADJUSTMENT[FORGE_ATTACK] = lbl_803764E8[FORGE_ATTACK];
        WINDOW->ADJUSTMENT[FORGE_HIT] = lbl_803764E8[FORGE_HIT];
        WINDOW->ADJUSTMENT[FORGE_CRITICAL] = lbl_803764E8[FORGE_CRITICAL];
        WINDOW->ADJUSTMENT[FORGE_WEIGHT] = lbl_803764E8[FORGE_WEIGHT];
        STATS->MODE = FORGE_PICKS_ROW;
        set_forge_help(PROC, PROC->W.TEXTS->HELP[FORGE_HELP_STATS]);
        SFXPlay("SFX_SYS_CANCEL1", 100);
      } else {
        SFXPlay("SFX_SYS_CANCEL1", 100);
        WindowFadeOut(PROC, STATS, 0);
        release_forge_window(PROC->W.WINDOWS[FORGE_STATS]);
        ProcGoto(PROC_OF(PROC), FORGE_AT_CONFIRM_WEAPON);
      }
    }
  }
}
#undef STATS
#pragma pop

/* tu file ForgeShowStats */
#pragma push
PORT_C_BEGIN
void WindowFadeIn(void *PROC, void *WINDOW, void *BLOCKING);
PORT_C_END

#pragma force_active on
// asks how strong the weapon shall be, with the stats on top
void ForgeShowStats(BasesForgeProc *PROC) {
    struct V8029C298 *STATS;

    STATS = WindowFind(BASES_LIST_OF(PROC), FORGE_STATS_ID, 0);
    if (STATS == NULL) {
        STATS = (struct V8029C298 *)PROC->W.WINDOWS[FORGE_STATS];
        WindowAdd(BASES_LIST_OF(PROC), STATS);
    }
    if (lbl_80379480 != WindowOpacity(STATS)) {
        WindowFadeIn(PROC, STATS, NULL);
    }
    WindowRaise(BASES_LIST_OF(PROC), STATS);
    TalkContinueForScript(PROC->W.TEXTS->ASK_PARAMS);
    switch (((ForgeItemWindow *)STATS)->MODE) {
    case FORGE_PICKS_ROW:
        set_forge_help(PROC, PROC->W.TEXTS->HELP[FORGE_HELP_STATS]);
        break;
    case FORGE_CHANGES_STAT:
        set_forge_help(PROC, PROC->W.TEXTS->HELP[FORGE_HELP_CHANGE_STAT]);
        break;
    }
}
#pragma pop

/* tu file ForgeMakeStats */
#pragma push
#ifdef __MWERKS__
ForgeItemWindow *ForgeStatsNew(void *WINDOW, s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 LAYER);
#endif

#pragma force_active on
// makes the window of the stats, over the model
void ForgeMakeStats(BasesForgeProc *PROC) {
#ifdef __MWERKS__
  ForgeItemWindow *WINDOW;
  WINDOW = __nw__FUl(sizeof(ForgeItemWindow));
  if (WINDOW != NULL) {
    WINDOW = ForgeStatsNew(WINDOW, 0x138, 0xA8, 0x108, 0x78, 0x190);
  }
#else
  ForgeItemWindow *WINDOW = ForgeStatsNew(0x138, 0xA8, 0x108, 0x78, 0x190);
  if (WINDOW == NULL) {
    return;
  }
#endif
  PROC->W.WINDOWS[FORGE_STATS] = WINDOW;
  if (((ForgeItemWindow *)PROC->W.WINDOWS[FORGE_STATS]) != NULL) {
    ((ForgeItemWindow *)PROC->W.WINDOWS[FORGE_STATS])->REFERENCES++;
  }
  ((ForgeItemWindow *)PROC->W.WINDOWS[FORGE_STATS])->ID = FORGE_STATS_ID;
  ((ForgeItemWindow *)PROC->W.WINDOWS[FORGE_STATS])->SHOW_CURSOR = 0;
  ((ForgeItemWindow *)PROC->W.WINDOWS[FORGE_STATS])->MOVE_TICKS = 8;
  ForgeStatSetItem((ForgeItemWindow *)PROC->W.WINDOWS[FORGE_STATS], BASE_WEAPON);
  WindowAdd(BASES_LIST_OF(PROC), (ForgeItemWindow *)PROC->W.WINDOWS[FORGE_STATS]);
  WindowFadeIn(PROC, (ForgeItemWindow *)PROC->W.WINDOWS[FORGE_STATS], NULL);
  set_forge_help(PROC, PROC->W.TEXTS->HELP[FORGE_HELP_STATS]);
}
#pragma pop

/* tu file ForgeNothing */
#pragma push
#pragma force_active on
void ForgeNothing(void) {

}
#pragma pop

/* tu file ForgeTakeWeaponAnswer */
#pragma push
#pragma cplusplus on

extern "C" {
static inline s16 family_choice(BasesForgeProc *PROC) {
  return ((V8029B814 *)PROC->W.WINDOWS[FORGE_FAMILIES])->SELECTED;
}

static inline void move_out(BasesForgeProc *PROC, V8029C298 *WINDOW) {
  slide_out(PROC, WINDOW, Pos(OFF_SCREEN, WINDOW->TOP), 0);
}

static inline void move_in(BasesForgeProc *PROC, V8029C298 *WINDOW, s16 X) {
  WindowAdd(BASES_LIST_OF(PROC), WINDOW);
  slide_in(PROC, WINDOW, Pos(X, WINDOW->TOP), 0);
}
}

#pragma force_active on
extern "C" {
// the answer to "make it based on this weapon". no goes back to the weapons
void ForgeTakeWeaponAnswer(BasesForgeProc *PROC) {
  V8029C298 *WEAPONS;

  switch (lbl_802F99A8.MODE) {
  case PROMPT_NO:
    move_out(PROC, static_cast<V8029C298 *>(PROC->W.WINDOWS[FORGE_ITEM]));
    release_forge_window(PROC->W.WINDOWS[FORGE_ITEM]);
    if (family_choice(PROC) != FORGE_FAMILY_MAGIC) {
      SHOW_MODEL(PROC->W.WINDOWS[FORGE_MODEL], 0);
      move_out(PROC, static_cast<V8029C298 *>(PROC->W.WINDOWS[FORGE_MODEL]));
      release_forge_window(PROC->W.WINDOWS[FORGE_MODEL]);
    }
    move_in(PROC, static_cast<V8029C298 *>(PROC->W.WINDOWS[FORGE_FAMILIES]), 0x138);
    WEAPONS = static_cast<V8029C298 *>(PROC->W.WINDOWS[FORGE_WEAPONS]);
    WEAPONS->MOVE_TICKS = 8;
    move_in(PROC, WEAPONS, 0x118);
    WindowRaise(BASES_LIST_OF(PROC), WEAPONS);
    TalkContinueForScript(PROC->W.TEXTS->ASK_TYPE);
    set_forge_help(PROC, PROC->W.TEXTS->HELP[FORGE_HELP_CHOOSE]);
    ProcGoto(PROC_OF(PROC), FORGE_AT_CHOOSE_WEAPON);
    break;
  case PROMPT_YES:
    break;
  }
}
#pragma force_active off
}
#pragma pop

/* tu file ForgeAskWeapon */
#pragma push
#pragma force_active on
void ForgeAskWeapon(BasesForgeProc *PROC) {
  ask_forge(PROC);
}
#pragma pop

/* tu file ForgeShowWeapon */
#pragma push
#pragma cplusplus on
#include "game/proto/file_cache.h"
#include "game/proto/GActor.h"
#ifndef __MWERKS__
V802A0350::~V802A0350() {
  if (MODEL) {
    ActorDelete(MODEL);
  }
  if (FILE) {
    CacheRelease(FILE);
  }
}

void V802A0350::V8() {
  MARGIN_X = 0;
  MARGIN_Y = 0;
  CLIENT_LEFT = 2;
  CLIENT_TOP = 8;
  CLIENT_RIGHT = (s16)(RIGHT - LEFT) - 2;
  CLIENT_BOTTOM = (s16)(BOTTOM - TOP) - 8;
}
#endif

#pragma force_active on
extern "C" {
// shows the chosen weapon with its model and asks whether to start from it
void ForgeShowWeapon(BasesForgeProc *PROC) {
#define ITEM_WINDOW ((V802A0384 *)PROC->W.WINDOWS[FORGE_ITEM])
#define MODEL_WINDOW ((V802A0350 *)PROC->W.WINDOWS[FORGE_MODEL])
  if (ITEM_WINDOW == NULL) {
    PROC->W.WINDOWS[FORGE_ITEM] = new V802A0384();
    if (ITEM_WINDOW) {
      ITEM_WINDOW->REFERENCES++;
    }
    ITEM_WINDOW->ID = FORGE_ITEM_ID;
    ITEM_WINDOW->MOVE_TICKS = 8;
    ITEM_WINDOW->SHOW_FRAME = 1;
    ITEM_WINDOW->ARROW = 0;
    ITEM_WINDOW->ITEM = BASE_WEAPON;
  }
  if (WindowFind(BASES_LIST_OF(PROC), FORGE_ITEM_ID, 0) == NULL) {
    WindowAdd(BASES_LIST_OF(PROC), ITEM_WINDOW);
  }
  ITEM_WINDOW->ITEM = BASE_WEAPON;
  if (ITEM_WINDOW->LEFT != 0x138) {
    Pos POSITION(0x138, ITEM_WINDOW->TOP);
    WindowSlideIn(PROC, ITEM_WINDOW, &POSITION.x, 0);
  }
  if (((V8029B814 *)PROC->W.WINDOWS[FORGE_FAMILIES])->SELECTED != FORGE_FAMILY_MAGIC) {
    if (MODEL_WINDOW == NULL) {
      PROC->W.WINDOWS[FORGE_MODEL] = new V802A0350();
      if (MODEL_WINDOW) {
        MODEL_WINDOW->REFERENCES++;
      }
      MODEL_WINDOW->ID = FORGE_MODEL_ID;
      MODEL_WINDOW->MOVE_TICKS = 8;
    }
    SHOW_MODEL(MODEL_WINDOW, BASE_WEAPON);
    if (WindowFind(BASES_LIST_OF(PROC), FORGE_MODEL_ID, 0) == NULL) {
      WindowAdd(BASES_LIST_OF(PROC), MODEL_WINDOW);
    }
    if (MODEL_WINDOW->LEFT != 0x138) {
      Pos POSITION(0x138, MODEL_WINDOW->TOP);
      WindowSlideIn(PROC, MODEL_WINDOW, &POSITION.x, 0);
    }
  }
  TalkContinueForScript(PROC->W.TEXTS->ASK_BASE);
#undef ITEM_WINDOW
#undef MODEL_WINDOW
}
#pragma force_active off
}
#pragma pop

/* tu file ForgeChooseWeapon */
#pragma push
#pragma cplusplus on
extern "C" {
s32 ItemSlotSetItem(void *SLOT, void *ITEM);
void WindowClose(void *PROC, void *WINDOW, void *BLOCKING, s32 FADE);
#ifdef __MWERKS__
void *ForgeCatalogSelected(void *WINDOW);
#define SELECTED_WEAPON(WINDOW) ((ItemRec *)ForgeCatalogSelected(WINDOW))
#else
#define SELECTED_WEAPON(WINDOW) const_cast<ItemRec *>(((ForgeCatalogWindow *)(WINDOW))->selected())
#endif
}

#pragma force_active on
extern "C" {
// the choice of the weapon to start from. a goes on when there is enough gold, b closes the window over the families, y opens
// the help about the weapon
void ForgeChooseWeapon(BasesForgeProc *PROC) {
#define WEAPONS ((V8029B814 *)PROC->W.WINDOWS[FORGE_WEAPONS])
  V802A02EC *PRICE;
  ItemRec *WEAPON;
  u32 HELD;
  u32 PRESSED;

  PRICE = static_cast<V802A02EC *>(WindowFind(BASES_LIST_OF(PROC), FORGE_PRICE_ID, 0));
  WEAPON = SELECTED_WEAPON(WEAPONS);
  WEAPONS->SHOW_CURSOR = 1;
  WindowsInput(BASES_LIST_OF(PROC));
  if (WEAPON != SELECTED_WEAPON(WEAPONS)) {
    WEAPON = SELECTED_WEAPON(WEAPONS);
    if (BASE_WEAPON->ITEM != WEAPON) {
      ItemSlotSetItem(BASE_WEAPON, WEAPON);
    }
    if ((u8)HelpIsOpen(&lbl_8033AD68)) {
      Pt POINT;
      POINT = GRID_HELP_POSITION(WEAPONS);
      HelpGoToItem(&lbl_8033AD68, BASE_WEAPON, (f32)POINT.v[0], (f32)POINT.v[1]);
    }
  }
  if (BASE_WEAPON->ITEM != WEAPON) {
    ItemSlotSetItem(BASE_WEAPON, WEAPON);
  }
  PRICE->PRICE = ItemGetWorth(BASE_WEAPON);
  if (event_has_input()) {
    return;
  }
  HELD = PLAYER_PAD->held;
  PRESSED = HELD & (PLAYER_PAD->prev ^ HELD);
  if ((PRESSED & PAD_KEY_A) && !(u8)HelpIsOpen(&lbl_8033AD68)) {
    if (PRICE->PRICE > lbl_8033A708.GOLD) {
      const char *KEY;
      V8029C298 *HELP;
      SFXPlay("SFX_SYS_MISS1", 100);
      TalkContinueForScript(PROC->W.TEXTS->NOMONEY_NG);
      KEY = PROC->W.TEXTS->HELP[FORGE_HELP_REFUSED];
      HELP = WindowFind(BASES_LIST_OF(PROC), HELP_LINE_ID, 0);
      if (HELP != 0) {
        set_window_message(HELP, KEY);
      }
      ProcGoto(PROC_OF(PROC), FORGE_AT_NO_MONEY_FOR_WEAPON);
      return;
    }
    SFXPlay("SFX_SYS_SELECT1", 100);
    {
      V8029C298 *WINDOW = (V8029C298 *)PROC->W.WINDOWS[FORGE_FAMILIES];
      slide_out(PROC, WINDOW, Pos(OFF_SCREEN, WINDOW->TOP), 0);
    }
    {
      V8029C298 *WINDOW = (V8029C298 *)PROC->W.WINDOWS[FORGE_WEAPONS];
      WINDOW->MOVE_TICKS = 8;
      slide_out(PROC, WINDOW, Pos(OFF_SCREEN, WINDOW->TOP), 0);
    }
    ProcWake(PROC_OF(PROC));
    return;
  }
  if ((PRESSED & PAD_KEY_Y) && !(u8)HelpIsOpen(&lbl_8033AD68)) {
    Pt POINT;
    POINT = GRID_HELP_POSITION(WEAPONS);
    HelpOpenItem(&lbl_8033AD68, PROC_OF(PROC), BASE_WEAPON, (f32)POINT.v[0], (f32)POINT.v[1]);
    lbl_8033AD68.FLAGS |= lbl_803770D4;
    return;
  }
  if ((PRESSED & (PAD_KEY_B | PAD_KEY_Y)) && (u8)HelpIsOpen(&lbl_8033AD68)) {
    HelpClose(&lbl_8033AD68);
    return;
  }
  if ((PRESSED & PAD_KEY_B) && !(u8)HelpIsOpen(&lbl_8033AD68)) {
    WEAPONS->MOVE_TICKS = 4;
    WindowClose(PROC, WEAPONS, NULL, 1);
    if (WEAPONS != NULL) {
      V8029B814 *WINDOW = WEAPONS;
      if (--WINDOW->REFERENCES == 0) {
        delete WINDOW;
      }
      PROC->W.WINDOWS[FORGE_WEAPONS] = 0;
    }
    {
      V8029C298 *WINDOW = (V8029C298 *)PROC->W.WINDOWS[FORGE_FAMILIES];
      WINDOW->BRIGHTNESS = lbl_80379480;
      WindowRaise(BASES_LIST_OF(PROC), WINDOW);
    }
    ProcGoto(PROC_OF(PROC), FORGE_AT_CHOOSE_FAMILY);
    SFXPlay("SFX_SYS_CANCEL1", 100);
  }
#undef WEAPONS
}
#pragma force_active off
}
#pragma pop

/* tu file ForgeAskType */
#pragma push
#pragma force_active on
void ForgeAskType(BasesForgeProc *PROC) {
  TalkContinueForScript(PROC->W.TEXTS->ASK_TYPE);
  set_forge_help(PROC, PROC->W.TEXTS->HELP[FORGE_HELP_CHOOSE]);
}
#pragma pop

/* tu file ForgeMakeWeapons */
#pragma push
#ifdef __MWERKS__
struct ForgeCatalogWindow *ForgeCatalogConstruct(void *WINDOW, s32 FAMILY, s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 LAYER);
void GridFitHeight(struct V8029B814 *WINDOW);
#else
PORT_C_ENTRY void GridFitHeight(V8029B814 *WINDOW);
#endif
PORT_C_BEGIN
void WindowOpen(void *PROC, void *WINDOW, s32 BLOCKING, s32 FADE);
PORT_C_END

#pragma force_active on
// opens the weapons of the family over the window of the families, a bit further to the left and down
void ForgeMakeWeapons(BasesForgeProc *PROC) {
#ifdef __MWERKS__
#define WEAPONS ((struct V8029B814 *)PROC->W.WINDOWS[FORGE_WEAPONS])
  struct V8029B814 *FAMILIES = (struct V8029B814 *)PROC->W.WINDOWS[FORGE_FAMILIES];
  s16 X = FAMILIES->LEFT - 0x20;
  s16 Y = FAMILIES->TOP + 0x20;
  struct ForgeCatalogWindow *WINDOW = __nw__FUl(sizeof(struct ForgeCatalogWindow));
  if (WINDOW) {
    WINDOW = ForgeCatalogConstruct(WINDOW, FAMILIES->SELECTED, X, Y, 0x118, 0xD0, 0x1F4);
  }
  PROC->W.WINDOWS[FORGE_WEAPONS] = WINDOW;
  if (WEAPONS) {
    WEAPONS->REFERENCES++;
  }
  WEAPONS->ID = FORGE_WEAPONS_ID;
  WEAPONS->ROW_HEIGHT = 0x30;
  GridFitHeight(WEAPONS);
  WEAPONS->MOVE_TICKS = 4;
  WEAPONS->SHOW_CURSOR = 0;
  WindowAdd(BASES_LIST_OF(PROC), WEAPONS);
  WindowOpen(PROC, WEAPONS, 0, 1);
#undef WEAPONS
#else
  ForgeFamilyWindow *FAMILIES = static_cast<ForgeFamilyWindow *>(PROC->W.WINDOWS[FORGE_FAMILIES]);
  ForgeCatalogWindow *WINDOW = ForgeCatalogConstruct(FAMILIES->SELECTED, FAMILIES->LEFT - 0x20, FAMILIES->TOP + 0x20, 0x118, 0xD0, 0x1F4);
  PROC->W.WINDOWS[FORGE_WEAPONS] = WINDOW;
  if (WINDOW == NULL) return;
  WINDOW->ID = FORGE_WEAPONS_ID;
  WINDOW->ROW_HEIGHT = 0x30;
  GridFitHeight(WINDOW);
  WINDOW->MOVE_TICKS = 4;
  WINDOW->SHOW_CURSOR = 0;
  port_bases_append(&PROC->W.CHILDREN.LIST, WINDOW);
  WINDOW->REFERENCES += 2;
  WindowOpen(PROC, WINDOW, 0, 1);
#endif
}
#pragma pop

/* tu file ForgeDimFamilies */
#pragma push
#pragma cplusplus on

#pragma force_active on
// the window of the families goes dark behind the weapons
extern "C" void ForgeDimFamilies(BasesForgeProc *PROC) {
  static_cast<V8029C298 *>(PROC->W.WINDOWS[FORGE_FAMILIES])->BRIGHTNESS = 0.5f;
}
#pragma pop

/* tu file ForgeChooseFamily */
#pragma push
#pragma cplusplus on
#ifdef __MWERKS__
#define FAMILIES_HELP_TEXT(FAMILIES) ((GridHelp *)(FAMILIES))->help_text()
#else
#include "game/bases/forge_list_table.h"
#define FAMILIES_HELP_TEXT(FAMILIES) static_cast<const char *>(lbl_8029B738[(FAMILIES)->SELECTED])
#endif

#pragma force_active on
extern "C" {
// the choice of the family. a picks, b leaves the forge, y opens the help
void ForgeChooseFamily(BasesForgeProc *PROC) {
  V8029B814 *FAMILIES;
  V802A02EC *PRICE;
  s32 FAMILY;
  u32 HELD;
  u32 PRESSED;

  FAMILIES = static_cast<V8029B814 *>(PROC->W.WINDOWS[FORGE_FAMILIES]);
  PRICE = static_cast<V802A02EC *>(WindowFind(BASES_LIST_OF(PROC), FORGE_PRICE_ID, 0));
  FAMILY = FAMILIES->SELECTED;
  FAMILIES->SHOW_CURSOR = 1;
  WindowsInput(BASES_LIST_OF(PROC));
  if (FAMILY != FAMILIES->SELECTED && (u8)HelpIsOpen(&lbl_8033AD68)) {
    Pt POINT;
    POINT = GRID_HELP_POSITION(FAMILIES);
    HelpGoToText(&lbl_8033AD68, (u8 *)FAMILIES_HELP_TEXT(FAMILIES), (f32)POINT.v[0], (f32)POINT.v[1]);
  }
  // no price yet
  PRICE->PRICE = -1;
  if (event_has_input()) {
    return;
  }
  HELD = PLAYER_PAD->held;
  PRESSED = HELD & (PLAYER_PAD->prev ^ HELD);
  if ((PRESSED & PAD_KEY_A) && !(u8)HelpIsOpen(&lbl_8033AD68)) {
    SFXPlay("SFX_SYS_SELECT1", 100);
    ProcWake(PROC_OF(PROC));
    return;
  }
  if ((PRESSED & PAD_KEY_Y) && !(u8)HelpIsOpen(&lbl_8033AD68)) {
    Pt POINT;
    POINT = GRID_HELP_POSITION(FAMILIES);
    HelpOpenText(&lbl_8033AD68, PROC_OF(PROC), (u8 *)FAMILIES_HELP_TEXT(FAMILIES), (f32)POINT.v[0], (f32)POINT.v[1]);
    lbl_8033AD68.FLAGS |= lbl_803770D4;
    return;
  }
  if ((PRESSED & (PAD_KEY_B | PAD_KEY_Y)) && (u8)HelpIsOpen(&lbl_8033AD68)) {
    HelpClose(&lbl_8033AD68);
    return;
  }
  if ((PRESSED & PAD_KEY_B) && !(u8)HelpIsOpen(&lbl_8033AD68)) {
    FAMILIES->SHOW_CURSOR = 0;
    slide_out(PROC, PRICE, Pos(OFF_SCREEN, PRICE->TOP), 0);
    ProcGoto(PROC_OF(PROC), FORGE_AT_NOTHING_FORGED);
    SFXPlay("SFX_SYS_CANCEL1", 100);
  }
}
#pragma force_active off
}
#pragma pop

/* tu file ForgeShowFamilies */
#pragma push
#pragma cplusplus on
#pragma force_active on
extern "C" {
// shows the families, and the price with the gold there is
void ForgeShowFamilies(BasesForgeProc *PROC) {
  V802A02EC *PRICE;
  V8029C298 *FAMILIES;

  FAMILIES = WindowFind(BASES_LIST_OF(PROC), FORGE_FAMILIES_ID, 0);
  if (FAMILIES == NULL) {
    FAMILIES = ((V8029C298 *)PROC->W.WINDOWS[FORGE_FAMILIES]);
    WindowAdd(BASES_LIST_OF(PROC), FAMILIES);
  }
  if (FAMILIES->LEFT != 0x138) {
    Pos POSITION(0x138, FAMILIES->TOP);
    WindowSlideIn(PROC, FAMILIES, &POSITION, 0);
  }
  PRICE = new V802A02EC();
  PRICE->ID = FORGE_PRICE_ID;
  PRICE->MOVE_TICKS = 8;
  WindowAdd(BASES_LIST_OF(PROC), PRICE);
  {
    Pos POSITION(0x158, PRICE->TOP);
    WindowSlideIn(PROC, PRICE, &POSITION, 0);
  }
  WindowRaise(BASES_LIST_OF(PROC), FAMILIES);
  set_forge_help(PROC, PROC->W.TEXTS->HELP[FORGE_HELP_CHOOSE]);
}
#pragma force_active off
}
#pragma pop

/* tu file ForgeCheckRoom */
#pragma push
static inline Unit802BB9C4 *unit_by_id(u8 ID) {
  if (ID) return &lbl_802BB9C4[ID - 1];
  return NULL;
}

#pragma force_active on
// starts the choice, if any unit of the army or the convoy has room for the weapon
void ForgeCheckRoom(BasesForgeProc *PROC) {
  u8 IN_ARMY[0x10];
  u8 HAS_ROOM = 0;
  s32 i;
  Unit802BB9C4 *UNIT;

  FactionMaskSet(1, 0, 0, 0, 0, 1, 0, 0, IN_ARMY);
  for (i = 1; i <= 0x9F; i++) {
    UNIT = unit_by_id(i);
    if (UNIT->PERSON && IN_ARMY[UNIT->GROUP->FACTION] && UnitGetWeaponCount(UNIT) < 4) {
      HAS_ROOM = 1;
      break;
    }
  }
  if (!HAS_ROOM && ConvoyFindFree(CONVOY_ITEMS) >= 0) {
    HAS_ROOM = 1;
  }
  if (HAS_ROOM) {
    TalkContinueForScript(PROC->W.TEXTS->ASK_KIND);
    return;
  }
  TalkContinueForScript(PROC->W.TEXTS->CAPACITY_NG);
  set_forge_help(PROC, PROC->W.TEXTS->HELP[FORGE_HELP_REFUSED]);
  ProcGoto(PROC_OF(PROC), FORGE_AT_NO_ROOM);
}
#pragma pop

/* tu file ForgeTakeWelcomeAnswer */
#pragma push
#pragma force_active on
// the answer to "would you like a special weapon"
void ForgeTakeWelcomeAnswer(BasesForgeProc *PROC) {
  switch (lbl_802F99A8.MODE) {
  case PROMPT_NO:
    TalkContinueForScript(PROC->W.TEXTS->THANKS_ABORT);
    set_forge_help(PROC, PROC->W.TEXTS->HELP[FORGE_HELP_THANKS]);
    ProcGoto(PROC_OF(PROC), FORGE_AT_LEAVE);
    break;
  case PROMPT_YES:
    break;
  }
}
#pragma pop

/* tu file ForgeAskWelcome */
#pragma push
#pragma force_active on
void ForgeAskWelcome(BasesForgeProc *PROC) {
  ask_forge(PROC);
}
#pragma pop

/* tu file ForgeWelcome */
#pragma push
#ifdef __MWERKS__
void *ForgeFamiliesNew(void *WINDOW, s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 LAYER);
#endif

#pragma force_active on
// makes the window of the families and says welcome
void ForgeWelcome(BasesForgeProc *PROC) {
#ifdef __MWERKS__
#define FAMILIES ((struct V8029B814 *)PROC->W.WINDOWS[FORGE_FAMILIES])
  void *WINDOW;

  WINDOW = __nw__FUl(sizeof(struct V8029B814));
  if (WINDOW != NULL) {
    WINDOW = ForgeFamiliesNew(WINDOW, 0x138, 0x6C, 0x108, 0xD0, 0x226);
  }
  PROC->W.WINDOWS[FORGE_FAMILIES] = WINDOW;
  if (FAMILIES != NULL) {
    FAMILIES->REFERENCES++;
  }
  FAMILIES->ID = FORGE_FAMILIES_ID;
  FAMILIES->ROW_HEIGHT = 0x38;
  GridFitHeight(FAMILIES);
  FAMILIES->MOVE_TICKS = 8;
  FAMILIES->SHOW_CURSOR = 0;
  WindowAdd(BASES_LIST_OF(PROC), FAMILIES);
#undef FAMILIES
#else
  ForgeFamilyWindow *WINDOW = ForgeFamiliesNew(0x138, 0x6C, 0x108, 0xD0, 0x226);
  PROC->W.WINDOWS[FORGE_FAMILIES] = WINDOW;
  if (WINDOW == NULL) return;
  WINDOW->ID = FORGE_FAMILIES_ID;
  WINDOW->ROW_HEIGHT = 0x38;
  GridFitHeight(WINDOW);
  WINDOW->MOVE_TICKS = 8;
  WINDOW->SHOW_CURSOR = 0;
  port_bases_append(&PROC->W.CHILDREN.LIST, WINDOW);
  WINDOW->REFERENCES += 2;
#endif
  TalkOpen((char *)PROC->W.TEXTS->WELCOME, PROC_OF(PROC));
  set_forge_help(PROC, PROC->W.TEXTS->HELP[FORGE_HELP_WELCOME]);
}
#pragma pop

/* tu file ForgeInit */
#pragma push
#pragma cplusplus on
#pragma opt_common_subs off

extern "C" {
#ifdef PORT_GAME_SDK
s32 strlen(const char *);
#endif
}

#pragma force_active on
extern "C" {
// the start: makes the line at the bottom
void ForgeInit(BasesForgeProc *PROC) {
  V8029DD78 *HELP = new V8029DD78(0, 0x190, 0x260, 0x30, 0x5A, lbl_80379480);
  HELP->ID = HELP_LINE_ID;
  HELP->ALIGN = LABEL_CENTER;
  StrAssignChars(&HELP->LABEL, (sptr)"", strlen(""));
  HELP->DRAW_FLAGS |= 0x10;
  HELP->STYLE = 1;
  WindowAdd(BASES_LIST_OF(PROC), HELP);
  set_forge_help(PROC, PROC->W.TEXTS->HELP[FORGE_HELP_WELCOME]);
}
#pragma force_active off
}
#pragma pop
#pragma pop
#pragma push
#pragma force_active on
// the forge. each label of ForgeLabel is a step, a question is three commands: what it is about, the question and the answer
PORT_SECTION(".data") ProcWord lbl_802A16F8[176] = {
  0x00002003, (ProcWord)"BasesForgeShopProc",
  0x00012103, 0x00000000,
  0x00002004, (ProcWord)&ForgeClose,
  0x0000100A,
  0x00002005, (ProcWord)&ForgeDraw,
  0x00022103, 0x000000C8,
  0x00001001,
  0x0000200F, (ProcWord)&ForgeInit,
  // FORGE_AT_WELCOME
  0x00011001,
  0x0000200F, (ProcWord)&ForgeWelcome,
  0x00001104,
  0x0000200F, (ProcWord)&ForgeAskWelcome,
  0x0000200F, (ProcWord)&ForgeTakeWelcomeAnswer,
  0x0000200F, (ProcWord)&ForgeCheckRoom,
  // FORGE_AT_SHOW_FAMILIES
  0x00021001,
  0x0000200F, (ProcWord)&ForgeShowFamilies,
  // FORGE_AT_CHOOSE_FAMILY
  0x00031001,
  0x0000201A, (ProcWord)&ForgeChooseFamily,
  // FORGE_AT_FAMILY_CHOSEN
  0x00041001,
  0x0000200F, (ProcWord)&ForgeDimFamilies,
  // FORGE_AT_SHOW_WEAPONS
  0x00051001,
  0x0000200F, (ProcWord)&ForgeMakeWeapons,
  // FORGE_AT_ASK_WEAPON
  0x00061001,
  0x0000200F, (ProcWord)&ForgeAskType,
  // FORGE_AT_CHOOSE_WEAPON
  0x00071001,
  0x0000201A, (ProcWord)&ForgeChooseWeapon,
  // FORGE_AT_CONFIRM_WEAPON
  0x00081001,
  0x0000200F, (ProcWord)&ForgeShowWeapon,
  0x0000200F, (ProcWord)&ForgeAskWeapon,
  0x0000200F, (ProcWord)&ForgeTakeWeaponAnswer,
  // FORGE_AT_NOTHING
  0x00091001,
  0x0000200F, (ProcWord)&ForgeNothing,
  // FORGE_AT_MAKE_STATS
  0x000A1001,
  0x0000200F, (ProcWord)&ForgeMakeStats,
  // FORGE_AT_SHOW_STATS
  0x000B1001,
  0x0000200F, (ProcWord)&ForgeShowStats,
  // FORGE_AT_CHANGE_STATS
  0x000C1001,
  0x0000201A, (ProcWord)&ForgeChangeStats,
  0x0000200F, (ProcWord)&ForgeSayCost,
  0x0000200F, (ProcWord)&ForgeAskCost,
  0x0000200F, (ProcWord)&ForgeTakeCostAnswer,
  0x0000201A, (ProcWord)&ForgeThanksWait,
  // FORGE_AT_FORGED
  0x000D1001,
  0x0000200F, (ProcWord)&ForgeSetForged,
  // FORGE_AT_ASK_NAME
  0x000E1001,
  0x0000200F, (ProcWord)&ForgeShowForged,
  0x0000200F, (ProcWord)&ForgeAskName,
  // FORGE_AT_TAKE_NAME_ANSWER
  0x000F1001,
  0x0000200F, (ProcWord)&ForgeTakeNameAnswer,
  // FORGE_AT_ENTER_NAME
  0x00101001,
  0x0000200F, (ProcWord)&ForgeEnterName,
  // FORGE_AT_NAMED
  0x00111001,
  0x0000200F, (ProcWord)&ForgeTakeName,
  // FORGE_AT_MAKE_COLORS
  0x00121001,
  0x0000200F, (ProcWord)&ForgeMakeColors,
  // FORGE_AT_SHOW_COLORS
  0x00131001,
  0x0000200F, (ProcWord)&ForgeShowColors,
  // FORGE_AT_CHOOSE_COLOR
  0x00141001,
  0x0000201A, (ProcWord)&ForgeChooseColor,
  // FORGE_AT_COLOR_CHOSEN
  0x00151001,
  0x0000200F, (ProcWord)&ForgeHideColors,
  // FORGE_AT_MAKE_BUYERS
  0x00161001,
  0x0000200F, (ProcWord)&ForgeMakeBuyers,
  // FORGE_AT_SHOW_BUYERS
  0x00171001,
  0x0000200F, (ProcWord)&ForgeShowBuyers,
  // FORGE_AT_CHOOSE_BUYER
  0x00181001,
  0x0000201A, (ProcWord)&ForgeChooseBuyer,
  // FORGE_AT_CONFIRM_UNIT
  0x001A1001,
  0x0000200F, (ProcWord)&ForgeConfirmUnit,
  0x0000200F, (ProcWord)&ForgeAskUnit,
  0x0000200F, (ProcWord)&ForgeTakeUnitAnswer,
  0x0019100C, // to FORGE_AT_GIVEN
  // FORGE_AT_CONFIRM_CONVOY
  0x001B1001,
  0x0000200F, (ProcWord)&ForgeConfirmConvoy,
  0x0000200F, (ProcWord)&ForgeAskConvoy,
  0x0000200F, (ProcWord)&ForgeTakeConvoyAnswer,
  0x0019100C, // to FORGE_AT_GIVEN
  // FORGE_AT_GIVEN
  0x00191001,
  0x0000200F, (ProcWord)&ForgeGiven,
  0x0026100C, // to FORGE_AT_THANKS
  // FORGE_AT_STATUS_CLOSED
  0x00221001,
  0x0000200F, (ProcWord)&ForgeStatusClosed,
  0x00001104,
  0x0000200F, (ProcWord)&ForgeResume,
  0x0022100C, // to FORGE_AT_STATUS_CLOSED
  // FORGE_AT_UNIT_LIST_CLOSED
  0x00231001,
  0x0000200F, (ProcWord)&ForgeUnitListClosed,
  0x0023100C, // to FORGE_AT_UNIT_LIST_CLOSED
  // FORGE_AT_NO_MONEY_FOR_WEAPON
  0x001C1001,
  0x0000201A, (ProcWord)&ForgeNoMoneyForWeapon,
  0x0006100C, // to FORGE_AT_ASK_WEAPON
  // FORGE_AT_NO_MONEY_FOR_STATS
  0x001D1001,
  0x0000201A, (ProcWord)&ForgeNoMoneyForStats,
  0x000B100C, // to FORGE_AT_SHOW_STATS
  // FORGE_AT_BAG_FULL
  0x001E1001,
  0x0000201A, (ProcWord)&ForgeBagFull,
  0x0017100C, // to FORGE_AT_SHOW_BUYERS
  // FORGE_AT_LAGUZ
  0x001F1001,
  0x0000201A, (ProcWord)&ForgeLaguz,
  0x0017100C, // to FORGE_AT_SHOW_BUYERS
  // FORGE_AT_NO_ROOM
  0x00201001,
  0x0000201A, (ProcWord)&ForgeNoRoom,
  0x0025100C, // to FORGE_AT_LEAVE
  // FORGE_AT_CONVOY_FULL
  0x00211001,
  0x0000201A, (ProcWord)&ForgeConvoyFull,
  0x0017100C, // to FORGE_AT_SHOW_BUYERS
  // FORGE_AT_NOTHING_FORGED
  0x00241001,
  0x0000200F, (ProcWord)&ForgeSayGoodbye,
  0x0025100C, // to FORGE_AT_LEAVE
  // FORGE_AT_THANKS
  0x00261001,
  0x0000200F, (ProcWord)&ForgeSayThanks,
  // FORGE_AT_LEAVE
  0x00251001,
  0x0000201A, (ProcWord)&ForgeLeaveWait,
  0x00032102, 0x000000C8,
  0x00001104,
  0x00000000
};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") ForgeShopText lbl_802A19B8 = {
  "MESS_FSHOP_NAME",
  "MESS_FSHOP_WELCOME",
  "MESS_FSHOP_ASK_KIND",
  "MESS_FSHOP_ASK_TYPE",
  "MESS_FSHOP_ASK_BASE",
  "MESS_FSHOP_ASK_PARAMS",
  "MESS_FSHOP_ASK_CONFIRM",
  "MESS_FSHOP_THANKS_NEXT",
  "MESS_FSHOP_ASK_NAMED",
  "MESS_FSHOP_NAMED",
  "MESS_FSHOP_ASK_COLORED",
  "MESS_FSHOP_ASK_WHOM",
  "MESS_FSHOP_ASK_WHOM_CONFIRM",
  "MESS_FSHOP_ASK_WAREHOUSE",
  "MESS_FSHOP_NOMONEY_NG",
  "MESS_FSHOP_NOMONEY_NG_NEXT",
  "MESS_FSHOP_ITEMMAX_NG",
  "MESS_FSHOP_ITEMMAX_NG_NEXT",
  "MESS_FSHOP_ANIMAL_NG",
  "MESS_FSHOP_ANIMAL_NG_NEXT",
  "MESS_FSHOP_THANKS",
  "MESS_FSHOP_ASK_ABORT",
  "MESS_FSHOP_THANKS_ABORT",
  "MESS_FSHOP_CAPACITY_NG",
  "MESS_FSHOP_CAPACITY_NG_NEXT",
  "MESS_FSHOP_WHMAX_NG",
  "MESS_FSHOP_WHMAX_NG_NEXT",
  {
    "MESS_FSHOP_HELP00",
    "MESS_FSHOP_HELP01",
    "MESS_FSHOP_HELP02",
    "MESS_FSHOP_HELP03",
    "MESS_FSHOP_HELP04",
    "MESS_FSHOP_HELP05",
    "MESS_FSHOP_HELP06",
    "MESS_FSHOP_HELP07",
    "MESS_FSHOP_HELP08",
  },
  "MESS_FSHOP_EXIT",
  NULL
};
#pragma pop
