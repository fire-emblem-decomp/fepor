#include "m2c/m2c_prelude.h"
#include "game/event/event_pad.h"
#include "game/text/text_colors.h"
#include "game/unit/unit_ids.h"
#include "game/save/system_record.h"
#include "game/bases/bases_work.h"
#include "game/native_vtbl.h"
#include "game/unit/unit_record.h"
#include "game/system/proc_record.h"
#include "game/unit/unit_lists.h"
#include "game/system/pad_record.h"
#include "game/map/mind_record.h"
#include "game/menu/help_window_record.h"
#include "game/map/game_state.h"
#include "game/game_new.h"
#include "game/gfx/gfx2d_actions.h"
#include "game/menu/prompt_menu.h"
#include "game/sound/sound_slots.h"
#ifdef __MWERKS__
#include "game/gfx/icon_sheet_class.h"
#endif
#include "game/proto/text_functions.h"
#include "game/proto/unit_functions.h"
#include "game/proto/module_release.h"
#include "game/proto/person_get_yell_level.h"
#include "game/proto/system_functions_apart.h"
#include "game/proto/person_get_name.h"
#include "game/proto/menu_functions.h"
#include "game/proto/menu_functions_apart.h"
#include "game/proto/window_list_destroy.h"
#include "game/proto/bases_functions.h"
#include "game/proto/window_find.h"
#include "game/proto/Prim2D.h"
#include "game/proto/proc.h"
#include "game/proto/text_draw.h"
#include "game/proto/affinity.h"
#include "game/proto/icon_sheet.h"
#include "game/proto/file_cache.h"
#include "game/proto/fade.h"
#include "game/proto/menu_frames.h"
#include "game/proto/event_runner.h"
#include "game/proto/tex_db.h"
#include "game/proto/bases_draw.h"
#include "game/proto/roster.h"
#include "game/proto/sound_manager.h"
#include "game/proto/help_window.h"
#include "game/proto/bases_main.h"
#include "game/proto/outfit.h"
#include "game/proto/support_screen.h"
#pragma cplusplus on
#include "game/proto/text_functions.h"
#include "game/proto/unit_functions.h"
#include "game/proto/module_release.h"
#include "game/proto/person_get_yell_level.h"
#include "game/proto/system_functions_apart.h"
#include "game/proto/person_get_name.h"
#include "game/proto/menu_functions.h"
#include "game/proto/menu_functions_apart.h"
#include "game/proto/window_list_destroy.h"
#include "game/proto/bases_functions.h"
#include "game/proto/window_find.h"
#include "game/proto/Prim2D.h"
#include "game/proto/proc.h"
#include "game/proto/text_draw.h"
#include "game/proto/affinity.h"
#include "game/proto/file_cache.h"
#include "game/proto/fade.h"
#include "game/proto/menu_frames.h"
#include "game/proto/event_runner.h"
#include "game/proto/tex_db.h"
#include "game/proto/bases_draw.h"
#include "game/proto/roster.h"
#include "game/proto/sound_manager.h"
#include "game/proto/help_window.h"
#include "game/proto/bases_main.h"
#include "game/proto/outfit.h"
#include "game/proto/support_screen.h"
#include "game/menu/ui_constructors.h"
#include "game/bases/roster_window.h"
#include "game/bases/support_unit_window.h"
#include "game/bases/support_partner_window.h"
#include "game/bases/bases_help_window.h"
#include "game/menu/menu_prompts.h"
#include "game/menu/window_record_view.h"

// the support screen of the base (BasesYellProc): the units who have partners at the left, the partners of the chosen one
// at the right, and the talk between the two

#pragma pool_strings on
#pragma readonly_strings on
#pragma pool_data off
#pragma force_active off
// the strings before those of this file, in the original's order. the function itself is stripped
static void tu_pool_lbl_80282458(const char **P) {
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
}
#pragma force_active on

enum {
  TITLE_ID = 0x80,
  UNITS_ID,
  PARTNERS_ID
};

// the labels of the script
enum {
  AT_CHOOSE_UNIT = 3,
  AT_CHOOSE_PARTNER = 5,
  AT_ASK = 7,
  AT_STATUS_CLOSED,
  AT_UNIT_LIST_CLOSED,
  AT_LEAVE
};

extern "C" {
#ifdef PORT_GAME_SDK
s32 strlen(const char *);
#endif
#ifdef __MWERKS__
void *__nw__FUl(u32 SIZE);
void __dl__FPv(void *OBJECT);
#endif
void WindowsDraw(BasesListProc *PROC);
void SupportScreenAfterUnitList(BasesListProc *PROC);
void SupportScreenAfterStatus(BasesListProc *PROC);
void SupportScreenEndTalk(BasesYellProc *PROC);
void SupportScreenStartTalk(BasesYellProc *PROC);
void SupportScreenTakeAnswer(BasesListProc *PROC);
void SupportScreenAsk(BasesListProc *PROC);
void SupportScreenChoosePartner(BasesListProc *PROC);
void SupportScreenShowPartners(BasesListProc *PROC);
void SupportScreenUnitChosen(void);
void SupportScreenChooseUnit(BasesListProc *PROC);
void SupportScreenShowUnits(BasesListProc *PROC);
void SupportScreenMakeLists(BasesListProc *PROC);
s32 UnitHasTalkDue(void *RECORD, void *);
void SupportScreenKill(BasesYellProc *PROC);
BasesYellProc *SupportScreenDelete(BasesYellProc *PROC, s16 FLAGS);
void SupportScreenMakeTitle(BasesListProc *PROC);
void SupportScreenPreload(void);
void SupportScreenLoadTexts(BasesYellProc *PROC);
void PartnerListInputHidden(V8029F83C *WINDOW);
void PartnerListInput(V8029F83C *WINDOW);
void PartnerListDrawCursor(V8029F83C *WINDOW, BasesListProc *OWNER);
void PartnerListDraw(V8029F83C *WINDOW, BasesListProc *OWNER);
void PartnerListDrawFrame(V8029F83C *WINDOW, BasesListProc *OWNER);
void PartnerListDrawRow(V8029F83C *WINDOW, s32 X, s32 Y, s32 ALPHA, Unit802BB9C4 *PARTNER, u8 TALK_IS_DUE);

// the texts of the support talks, by the language
PORT_SECTION(".data") void *SUPPORT_TEXT_PATHS[7] = {
  (void *)"mess/yell.m", (void *)"mess/yell.m", (void *)"mess/d_yell.m", (void *)"mess/f_yell.m", (void *)"mess/s_yell.m",
  (void *)"mess/i_yell.m", (void *)"mess/yell.m"
};

PORT_SECTION(".data") ProcWord SUPPORT_SCREEN_SCRIPT[62] = {
  0x00002003, (ProcWord)"BasesYellProc",
  0x00002004, (ProcWord)&SupportScreenKill,
  0x0000100A,
  0x0000200F, (ProcWord)&SupportScreenPreload,
  0x0000201A, (ProcWord)&SupportScreenLoadTexts,
  0x00002005, (ProcWord)&WindowsDraw,
  0x00022103, 0x000000C8,
  0x00001001,
  0x0000200F, (ProcWord)&SupportScreenMakeTitle,
  0x00021001,
  0x0000200F, (ProcWord)&SupportScreenMakeLists,
  0x00031001,
  0x0000200F, (ProcWord)&SupportScreenShowUnits,
  0x0000201A, (ProcWord)&SupportScreenChooseUnit,
  0x00041001,
  0x0000200F, (ProcWord)&SupportScreenUnitChosen,
  0x00051001,
  0x0000200F, (ProcWord)&SupportScreenShowPartners,
  0x0000201A, (ProcWord)&SupportScreenChoosePartner,
  0x00071001,
  0x0000200F, (ProcWord)&SupportScreenAsk,
  0x0000200F, (ProcWord)&SupportScreenTakeAnswer,
  0x00032102, 0x000000C8,
  0x00001104,
  0x0000200F, (ProcWord)&SupportScreenStartTalk,
  0x0000201A, (ProcWord)&SupportScreenEndTalk,
  0x00022103, 0x000000C8,
  0x0003100C,
  0x00081001,
  0x0000200F, (ProcWord)&SupportScreenAfterStatus,
  0x00001104,
  0x0003100C,
  0x00091001,
  0x0000200F, (ProcWord)&SupportScreenAfterUnitList,
  0x0003100C,
  0x000A1001,
  0x00001104,
  0x00032102, 0x000000C8,
  0x00001104,
  0x00000000
};

// pointers to a member function of the unit, for the lists of the player's units and of the absent ones
PORT_SECTION(".data") void *lbl_8029F824[3] = {NULL, (void *)0xFFFFFFFF, (void *)&UnitHasSupports};
PORT_SECTION(".data") void *lbl_8029F830[3] = {NULL, (void *)0xFFFFFFFF, (void *)&UnitHasSupports};

#include "game/menu/window_slots.h"
void PartnerListGetHelpPlace(Pos__10 *PLACE, const V8029F83C *WINDOW);
void *PartnerListDelete(void *WINDOW, s16 FLAGS);
PORT_SECTION(".data") void *__vt__9V8029F83C[15] = {
  NULL, NULL, (void *)&PartnerListDelete, (void *)&WindowFindChild, (void *)&WindowSetOrigin, (void *)&WindowSetClientOrigin,
  (void *)&PartnerListDraw, (void *)&PartnerListDrawCursor, (void *)&PartnerListInput, (void *)&PartnerListInputHidden, (void *)&PartnerListLayOut,
  (void *)&PartnerListGetHelpPlace, (void *)&PartnerListIsTalkDue, (void *)&PartnerListDrawRow, (void *)&PartnerListDrawFrame
};

PORT_SECTION(".data") void *lbl_8029F878[4] = {NULL, NULL, (void *)&SupportScreenDelete, NULL};

// opens the screen and returns its process. PARENT waits for it
void *SupportScreenOpen(void *PARENT) {
  BasesYellProc *PROC;
  if (PARENT != NULL) {
    PROC = PROC_VIEW_OF(BasesYellProc, ProcStartBlocking(SUPPORT_SCREEN_SCRIPT, (Proc802B0BB8 *)PARENT));
  } else {
    PROC = PROC_VIEW_OF(BasesYellProc, ProcStart(SUPPORT_SCREEN_SCRIPT, (Proc802B0BB8 *)PARENT));
  }
  if (PROC != NULL) {
    WindowListInit(BASES_LIST_OF(PROC));
    PROC->W.VTABLE = lbl_8029F878;
    PROC->W.MESSAGES = NULL;
  }
  return PROC;
}

static inline Ctor8016A5D8 *units_window(BasesListProc *PROC) {
  return static_cast<Ctor8016A5D8 *>(WindowFind(PROC, UNITS_ID, 0));
}

static inline V8029F83C *partners_window(BasesListProc *PROC) {
  return static_cast<V8029F83C *>(WindowFind(PROC, PARTNERS_ID, 0));
}

static inline V8029DD20 *title_window(BasesListProc *PROC) {
  return static_cast<V8029DD20 *>(WindowFind(PROC, TITLE_ID, 0));
}

// the hand goes to the unit that was shown last in the list of units
void SupportScreenAfterUnitList(BasesListProc *PROC) {
  RosterSelectUnit(units_window(PROC), (const Unit802BB9C4 *)lbl_8033A708.LIST_UNIT);
}

// the same for the status screen
void SupportScreenAfterStatus(BasesListProc *PROC) {
  RosterSelectUnit(units_window(PROC), (const Unit802BB9C4 *)lbl_8033A708.STATUS_UNIT);
}

// as in PersonGetYellLevel
enum {
  SUPPORT_LEVEL_C = 1,
  SUPPORT_LEVEL_B,
  SUPPORT_LEVEL_A
};
// the letters in full width, and a dash for no support yet
#define LEVEL_A "\x82\x60"
#define LEVEL_B "\x82\x61"
#define LEVEL_C "\x82\x62"
#define LEVEL_NONE "\x81\x7c"

static inline LinkPtr *link_at(s16 i, LinkPtr *ENTRY) {
  if (i >= 0) {
    while (i > 0) {
      ENTRY = ENTRY->NEXT;
      i--;
    }
    return ENTRY;
  }
  while (i < 0) {
    ENTRY = ENTRY->PREV;
    i++;
  }
  return ENTRY;
}

// the partner the hand is on
static inline Unit802BB9C4Person *chosen_partner(const V8029F83C *WINDOW) {
#ifdef __MWERKS__
  return (Unit802BB9C4Person *)link_at(WINDOW->SELECTED, (LinkPtr *)WINDOW->PARTNERS.END.NEXT)->VAL;
#else
  const Link *ENTRY = WINDOW->PARTNERS.END.NEXT;
  for (s16 i = 0; i < WINDOW->SELECTED; ++i) ENTRY = ENTRY->NEXT;
  if (ENTRY == &WINDOW->PARTNERS.END) return NULL;
  return PORT_GADDR(Unit802BB9C4Person *, reinterpret_cast<const LinkS32 *>(ENTRY)->VAL);
#endif
}

// after the talk: both supports go up by a level, and the base with its music comes back
#pragma push
#pragma use_lmw_stmw on
void SupportScreenEndTalk(BasesYellProc *PROC) {
  Ctor8016A5D8 *UNITS;
  V8029F83C *PARTNERS;
  Unit802BB9C4 *UNIT;
  Unit802BB9C4 *PARTNER;
  s8 UNIT_ROW;
  s8 PARTNER_ROW;

  UNITS = static_cast<Ctor8016A5D8 *>(WindowFind(BASES_LIST_OF(PROC), UNITS_ID, 0));
  PARTNERS = partners_window(BASES_LIST_OF(PROC));
  UNIT = RosterSelectedUnit(UNITS);
  PARTNER = UnitGetByPerson(chosen_partner(PARTNERS));
  UNIT_ROW = UnitFindSupportOfUnit(UNIT, PARTNER);
  PARTNER_ROW = UnitFindSupportOfUnit(PARTNER, UNIT);
  UnitAddSupportPoint(UNIT, UNIT_ROW);
  UnitAddSupportPoint(PARTNER, PARTNER_ROW);
  AllWindowsShow();
  // the parent process is a bases rect process
  BasesPictureGo(PROC_VIEW_OF(BasesRectProc, PROC_OF(PROC)->PARENT));
  SoundFadeTo((u8 *)BGM_SLOTS, 100, 250);
  ProcWake(PROC_OF(PROC));
  FadeStart(1, 0);
}

// starts the talk
void SupportScreenStartTalk(BasesYellProc *PROC) {
  Ctor8016A5D8 *UNITS;
  V8029F83C *PARTNERS;
  void *UNIT_PERSON;
  void *PARTNER_PERSON;
  Unit802BB9C4 *UNIT;
  Unit802BB9C4 *PARTNER;

  AllWindowsHide();
  // the parent process is a bases rect process
  BasesPictureStop(PROC_VIEW_OF(BasesRectProc, PROC_OF(PROC)->PARENT));
  UNITS = static_cast<Ctor8016A5D8 *>(WindowFind(BASES_LIST_OF(PROC), UNITS_ID, 0));
  PARTNERS = partners_window(BASES_LIST_OF(PROC));
  UNIT = RosterSelectedUnit(UNITS);
  PARTNER = UnitGetByPerson(chosen_partner(PARTNERS));
  SoundFadeTo((u8 *)BGM_SLOTS, 70, 250);
  PARTNER_PERSON = PARTNER->PERSON;
  UNIT_PERSON = UNIT->PERSON;
  EventRunYell(UNIT_PERSON, PARTNER_PERSON, UnitGetNextSupportLevel((u8 *)UNIT, UnitFindSupportOfUnit(UNIT, PARTNER)), PROC_OF(PROC));
}
#pragma pop

// goes on with the answer
void SupportScreenTakeAnswer(BasesListProc *PROC) {
  WindowFind(PROC, UNITS_ID, 0);
  WindowFind(PROC, PARTNERS_ID, 0);
  switch (lbl_802F99A8.MODE) {
  case PROMPT_NO:
    ProcGoto(PROC_OF(PROC), AT_CHOOSE_PARTNER);
    break;
  case PROMPT_YES:
    break;
  }
}

// asks whether the two shall talk
void SupportScreenAsk(BasesListProc *PROC) {
  V8029F83C *PARTNERS;
  V8029DD20 *TITLE;

  WindowFind(PROC, UNITS_ID, 0);
  PARTNERS = partners_window(PROC);
  TITLE = title_window(PROC);
  MessageSetVariable(0, (char *)PersonGetName(chosen_partner(PARTNERS)));
  set_window_message(TITLE, "MESS_YELL_ASK_YELL");
  TITLE->ALIGN = 0;
  port_open_base_prompt(PROC_OF(PROC), 0x198);
}

// mwcc takes the floats before the text, the same registers as the real (help, proc, text, x, y)
#ifdef __MWERKS__
#define OPEN_HELP(HELP, PROC, X, Y, TEXT) (*(void (*)(Help8033AD68 *, Proc802B0BB8 *, f32, f32, char *))&HelpOpenText)(HELP, PROC, X, Y, TEXT)
#else
#define OPEN_HELP(HELP, PROC, X, Y, TEXT) HelpOpenText(HELP, PROC, (u8 *)(TEXT), X, Y)
#endif

// choosing the partner: A asks for the talk or says why there can't be one, B goes back to the units, Y explains
void SupportScreenChoosePartner(BasesListProc *PROC) {
  V8029F83C *PARTNERS;
  Unit802BB9C4Person *PERSON;
  u32 PRESSED;
  u32 HELD;

  PARTNERS = partners_window(PROC);
  PERSON = chosen_partner(PARTNERS);
  WindowsInput(PROC);
  if (PERSON != chosen_partner(PARTNERS)) {
    PERSON = chosen_partner(PARTNERS);
    if ((u8)HelpIsOpen(&lbl_8033AD68)) {
      const Pos__10 PLACE = PARTNERS->V9();
      HelpGoToText(&lbl_8033AD68, (u8 *)"MH_YELL_SELUNIT", PLACE.x, PLACE.y);
    }
  }
  if (event_has_input()) {
    return;
  }
  HELD = PLAYER_PAD->held;
  PRESSED = HELD & (PLAYER_PAD->prev ^ HELD);
  if ((PRESSED & PAD_KEY_A) && PERSON && !(u8)HelpIsOpen(&lbl_8033AD68)) {
    Unit802BB9C4 *UNIT = PARTNERS->UNIT;
    Unit802BB9C4 *PARTNER = UnitGetByPerson(PERSON);
    const Pos__10 PLACE = PARTNERS->V9();
    f32 X = PLACE.x;
    f32 Y = PLACE.y;
    if (PARTNER == NULL || (PARTNER->GROUP->FACTION != FACTION_PLAYER && PARTNER->GROUP->FACTION != FACTION_ABSENT)) {
      PopupHelpOpen("MH_YELL_NOUNIT_NG", PROC, X, Y);
      return;
    }
    if ((u8)PersonGetYellLevel(UNIT, UnitFindSupportOfUnit(UNIT, PARTNER)) == SUPPORT_LEVEL_A) {
      PopupHelpOpen("MH_YELL_MAXYELL_NG", PROC, X, Y);
      return;
    }
    if (!(u8)PARTNERS->V10(PARTNER)) {
      PopupHelpOpen("MH_YELL_NOREL_NG", PROC, X, Y);
      return;
    }
    ProcGoto(PROC_OF(PROC), AT_ASK);
    SFXPlay("SFX_SYS_SELECT1", 100);
    return;
  }
  if ((PRESSED & PAD_KEY_Y) && PERSON && !(u8)HelpIsOpen(&lbl_8033AD68)) {
    const Pos__10 PLACE = PARTNERS->V9();
    OPEN_HELP(&lbl_8033AD68, PROC_OF(PROC), PLACE.x, PLACE.y, "MH_YELL_SELUNIT");
    lbl_8033AD68.FLAGS |= lbl_803770D4;
    return;
  }
  if ((PRESSED & (PAD_KEY_Y | PAD_KEY_B)) && (u8)HelpIsOpen(&lbl_8033AD68)) {
    HelpClose(&lbl_8033AD68);
    return;
  }
  if ((PRESSED & PAD_KEY_B) && !(u8)HelpIsOpen(&lbl_8033AD68)) {
    Ctor8016A5D8 *UNITS = units_window(PROC);
    Pos__10 HAND = PARTNERS->CURSOR;
    HAND.x = HAND.x + (PARTNERS->LEFT - UNITS->LEFT);
    UNITS->CURSOR_X = HAND.x;
    UNITS->CURSOR_Y = HAND.y;
    ProcGoto(PROC_OF(PROC), AT_CHOOSE_UNIT);
    SFXPlay("SFX_SYS_CANCEL1", 100);
  }
}

static inline void set_title(BasesListProc *PROC, const char *MESSAGE) {
  V8029DD20 *TITLE = title_window(PROC);
  set_window_message(TITLE, MESSAGE);
  TITLE->ALIGN = 1;
}

static inline void set_help_line(BasesListProc *PROC, const char *TEXT) {
  V8029C298 *LINE = WindowFind(PROC, HELP_LINE_ID, 0);
  if (LINE != NULL) {
    set_window_message(LINE, TEXT);
  }
}

// the hand goes to the partners
void SupportScreenShowPartners(BasesListProc *PROC) {
  Ctor8016A5D8 *UNITS = units_window(PROC);
  V8029F83C *PARTNERS = partners_window(PROC);
  UNITS->SHOW_CURSOR = 1;
  PARTNERS->SHOW_CURSOR = 1;
  set_title(PROC, "MESS_YELL_ASK_TGTUNIT");
  WindowRaise(PROC, PARTNERS);
  set_help_line(PROC, MessageGet("MESS_YELL_HELP00"));
}

void SupportScreenUnitChosen(void) {
}

struct PartnerIt {
  Link *ENTRY;
  PartnerIt(Link *POSITION) : ENTRY(POSITION) {}
  PartnerIt(const PartnerIt &OTHER) : ENTRY(OTHER.ENTRY) {}
};

struct PartnerOrder {
  Unit802BB9C4 *UNIT;
  PartnerOrder(Unit802BB9C4 *OF) : UNIT(OF) {}
};

struct PartnerCompare {
  PartnerOrder ORDER;
  PartnerCompare(PartnerOrder BY) : ORDER(BY) {}
};

#ifdef __MWERKS__
PartnerIt LinkListInsert(SupportPartnerList *LIST, const PartnerIt &POSITION, const s32 &VALUE);
// elem_list.h declares it for its own kind of list
#define ERASE_RANGE(LIST, FIRST, LAST) (*(PartnerIt (*)(SupportPartnerList *, PartnerIt, PartnerIt))&ListEraseRange)(LIST, FIRST, LAST)
#else
#define ERASE_RANGE(LIST, FIRST, LAST) ListEraseRange(LIST, FIRST, LAST)
#endif
// sorts by the level of the support and then by its points, the highest first
void PartnerListSort(SupportPartnerList *LIST, PartnerCompare COMPARE);
}

// LIST.END is handed on as SENTINEL
inline void SupportPartnerList::clear(Link *SENTINEL) {
  ERASE_RANGE(this, END.NEXT, SENTINEL);
}

static inline void insert_before(SupportPartnerList *LIST, Link *POSITION, const s32 &PARTNER) {
#ifdef __MWERKS__
  LinkListInsert(LIST, PartnerIt(POSITION), PARTNER);
#else
  port_support_insert(LIST, POSITION, PARTNER);
#endif
}

static inline void append(SupportPartnerList *LIST, Link *SENTINEL, const s32 &PARTNER) {
  insert_before(LIST, SENTINEL, PARTNER);
}

inline void SupportPartnerList::add(const s32 &PARTNER, Link *SENTINEL) {
  append(this, SENTINEL, PARTNER);
}

static inline void sort_partners(SupportPartnerList *LIST, PartnerOrder ORDER) {
  PartnerListSort(LIST, PartnerCompare(ORDER));
}

// makes the list for a unit. INDEX and SENTINEL are only its variables
static inline void show_partners(V8029F83C *WINDOW, Unit802BB9C4 *UNIT, s32 &INDEX, Link *&SENTINEL) {
  u8 i;
  if (WINDOW->UNIT != UNIT) {
    WINDOW->UNIT = UNIT;
    SENTINEL = &WINDOW->PARTNERS.END;
    WINDOW->PARTNERS.clear(SENTINEL);
    for (i = 0; i < UnitGetSupportPartnerCount(UNIT); i++) {
      INDEX = i;
      if ((u32)UnitGetSupportPartner(UNIT, INDEX) != 0) {
        WINDOW->PARTNERS.add(UnitGetSupportPartner(UNIT, INDEX), SENTINEL);
      }
    }
    sort_partners(&WINDOW->PARTNERS, PartnerOrder(UNIT));
  }
}

extern "C" {
static inline Pos__10 unit_place(const Ctor8016A5D8 *UNITS) {
#ifdef __MWERKS__
  return UNITS->V9();
#else
  const CtorSize PLACE = static_cast<const SupportUnitWindow *>(UNITS)->position();
  return Pos__10(PLACE.x, PLACE.y);
#endif
}

static inline u8 can_talk(Ctor8016A5D8 *UNITS, Unit802BB9C4 *UNIT) {
#ifdef __MWERKS__
  return UNITS->can_pick(UNIT);
#else
  return static_cast<SupportUnitWindow *>(UNITS)->eligible(UNIT);
#endif
}

// the two members as the one point they are
static inline const Pos__10 &unit_hand(const Ctor8016A5D8 *UNITS) {
  return *(const Pos__10 *)&UNITS->CURSOR_X;
}

// choosing the unit: A goes on to its partners when one has a talk due, B leaves, X shows the list of units and Y the status
#pragma push
#pragma use_lmw_stmw on
void SupportScreenChooseUnit(BasesListProc *PROC) {
  Ctor8016A5D8 *UNITS;
  V8029F83C *PARTNERS;
  Unit802BB9C4 *UNIT;
  Link *SENTINEL;
  s32 INDEX;

  UNITS = static_cast<Ctor8016A5D8 *>(WindowFind(PROC, UNITS_ID, 0));
  PARTNERS = partners_window(PROC);
  UNIT = RosterSelectedUnit(UNITS);
  WindowsInput(PROC);
  if (UNIT != RosterSelectedUnit(UNITS)) {
    UNIT = RosterSelectedUnit(UNITS);
    show_partners(PARTNERS, UNIT, INDEX, SENTINEL);
    PARTNERS->SELECTED = 0;
    PARTNERS->CURSOR.x = -1;
    PARTNERS->CURSOR.y = -1;
  }
  if (!event_has_input()) {
    s32 PRESSED = PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held);
    if ((PRESSED & PAD_KEY_A) && UNIT) {
      if (!can_talk(UNITS, UNIT)) {
        Pos__10 PLACE;
        PLACE = unit_place(UNITS);
        PopupHelpOpen("MH_YELL_NOYELL_NG", PROC, PLACE.x, PLACE.y);
      } else {
        PARTNERS = partners_window(PROC);
        Pos__10 HAND = unit_hand(UNITS);
        HAND.x = HAND.x + (UNITS->LEFT - PARTNERS->LEFT);
        PARTNERS->CURSOR.x = HAND.x;
        PARTNERS->CURSOR.y = HAND.y;
        ProcWake(PROC_OF(PROC));
        SFXPlay("SFX_SYS_SELECT1", 100);
      }
    } else if ((PRESSED & PAD_KEY_Y) && UNIT) {
      BasesOpenStatus(UNIT, PROC_OF(PROC), 0x01000000);
      ProcGoto(PROC_OF(PROC), AT_STATUS_CLOSED);
    } else if ((PRESSED & PAD_KEY_X) && UNIT) {
      BasesOpenUnitList(UNIT, PROC_OF(PROC));
      ProcGoto(PROC_OF(PROC), AT_UNIT_LIST_CLOSED);
    } else if (PRESSED & PAD_KEY_B) {
      ProcGoto(PROC_OF(PROC), AT_LEAVE);
      SFXPlay("SFX_SYS_CANCEL1", 100);
    }
  }
}

// the hand goes to the units
void SupportScreenShowUnits(BasesListProc *PROC) {
  Ctor8016A5D8 *UNITS;
  V8029F83C *PARTNERS;
  Link *SENTINEL;
  s32 INDEX;

  UNITS = static_cast<Ctor8016A5D8 *>(WindowFind(PROC, UNITS_ID, 0));
  PARTNERS = partners_window(PROC);
  UNITS->SHOW_CURSOR = 1;
  PARTNERS->SHOW_CURSOR = 0;
  show_partners(PARTNERS, RosterSelectedUnit(UNITS), INDEX, SENTINEL);
  PARTNERS->SELECTED = 0;
  PARTNERS->CURSOR.x = -1;
  PARTNERS->CURSOR.y = -1;
  set_title(PROC, "MESS_YELL_ASK_SELUNIT");
  WindowRaise(PROC, UNITS);
  set_help_line(PROC, MessageGet("MESS_YELL_HELP01"));
}
}

#ifdef __MWERKS__
// the unit as the class whose member function the filters point to, UnitHasSupports
struct SupportUnitTest {
  u8 has_partners();
};
typedef u8 (SupportUnitTest::*UnitTest)();

struct UnitFilter {
  UnitTest TEST;
  UnitFilter(UnitTest FUNCTION) : TEST(FUNCTION) {}
};
#define UNIT_FILTER(DATA) UnitFilter(*(UnitTest *)DATA)

static inline u8 passes(Unit802BB9C4 *UNIT, UnitTest TEST) {
  return ((SupportUnitTest *)UNIT->*TEST)();
}

// adds the units of a list who have partners
static inline void add_units(Ctor8016A5D8 *WINDOW, Unit802BB9C4 *UNIT, UnitFilter FILTER) {
  for (; UNIT != NULL; UNIT = UNIT->NEXT) {
    if (passes(UNIT, FILTER.TEST)) {
      RosterAddUnit((u8 *)WINDOW, (u8 *)UNIT);
    }
  }
}
#else
#define UNIT_FILTER(DATA) &UnitHasSupports
static inline void add_units(Ctor8016A5D8 *WINDOW, Unit802BB9C4 *UNIT, s32 (*HAS_PARTNERS)(void *)) {
  for (; UNIT != NULL; UNIT = UNIT->NEXT) {
    if (UNIT->PERSON != NULL && HAS_PARTNERS(UNIT)) {
      WINDOW->append(UNIT);
    }
  }
}
#endif

// an array, because the window constructors take it by reference and a plain constant would be there twice
static const f32 FULL_SCALE[1] = {1.0f};

inline V8029F83C::V8029F83C() : V8029C270(0x140, 0x6C, 0xD8, 0x10A, 0x1F4, FULL_SCALE[0]), UNIT(0), SHOW_CURSOR(1), SELECTED(0),
    CURSOR(-1, -1), ROW_HEIGHT(0x20), MARGIN_X(0x10), MARGIN_Y(0) {
  V8();
}

extern "C" {
// makes the two lists
void SupportScreenMakeLists(BasesListProc *PROC) {
  Ctor8016A5D8 *UNITS;
  V8029F83C *PARTNERS;
  Link *SENTINEL;
  s32 INDEX;

#ifdef __MWERKS__
  UNITS = (Ctor8016A5D8 *)__nw__FUl(sizeof(Ctor8016A5D8));
  if (UNITS != NULL) {
    UNITS = (Ctor8016A5D8 *)SupportUnitListConstruct((VSlots9 *)UNITS, 0x20, 0x6C, 0x120, 0x1F4);
  }
#else
  UNITS = new SupportUnitWindow(0x20, 0x6C, 0x120, 0x1F4);
#endif
  UNITS->ID = UNITS_ID;
  add_units(UNITS, (Unit802BB9C4 *)lbl_802D4744[FACTION_PLAYER].first, UNIT_FILTER(lbl_8029F824));
  add_units(UNITS, (Unit802BB9C4 *)lbl_802D4744[FACTION_ABSENT].first, UNIT_FILTER(lbl_8029F830));
  UNITS->ALLOWS = UnitHasTalkDue;
  UNITS->ALLOWS_ARGUMENT = NULL;
  WindowAdd(PROC, UNITS);
  PARTNERS = new V8029F83C();
  PARTNERS->ID = PARTNERS_ID;
  PARTNERS->SHOW_CURSOR = 0;
  show_partners(PARTNERS, RosterSelectedUnit(UNITS), INDEX, SENTINEL);
  PARTNERS->DRAW_FLAGS |= 0x10;
  WindowAdd(PROC, PARTNERS);
}
#pragma pop

// whether a support talk of the unit is due
s32 UnitHasTalkDue(void *RECORD, void *) {
  s32 COUNT;
  s32 i;
  Unit802BB9C4 *PARTNER;

  COUNT = UnitGetSupportPartnerCount(RECORD);
  for (i = 0; i < COUNT; i++) {
    PARTNER = (Unit802BB9C4 *)UnitGetSupportPartnerUnit(RECORD, i);
    if (PARTNER != NULL) {
      switch (PARTNER->GROUP->FACTION) {
      case FACTION_PLAYER:
      case FACTION_ABSENT:
        if ((u8)UnitSupportTalkIsDue((Unit802BB9C4 *)RECORD, i)) {
          return 1;
        }
        break;
      }
    }
  }
  return 0;
}

#ifdef __MWERKS__
// the process as the class with a virtual destructor that it was
struct YellProcClass {
  u8 PAD[PORT_OFFSET(BasesYellProc, W.VTABLE)];
  virtual void destroy(s32 FLAGS);
};
#endif

void SupportScreenKill(BasesYellProc *PROC) {
  if (PROC->W.MESSAGES != NULL) {
    ModuleRelease((Hdr80375060 *)PROC->W.MESSAGES);
  }
#ifdef __MWERKS__
  ((YellProcClass *)PROC)->destroy(-1);
#else
  SupportScreenDelete(PROC, -1);
#endif
}

// the destructor
BasesYellProc *SupportScreenDelete(BasesYellProc *PROC, s16 FLAGS) {
  if (PROC != NULL) {
    PROC->W.VTABLE = lbl_8029F878;
#ifdef __MWERKS__
    WindowListDestroy((ElemListObj *)PROC, 0);
#else
    port_bases_release(PROC, 0);
#endif
    if (FLAGS > 0) {
      __dl__FPv(PROC);
    }
  }
  return PROC;
}

// the title with the question and the line at the bottom
#pragma push
#pragma opt_common_subs off
void SupportScreenMakeTitle(BasesListProc *PROC) {
  V8029DD20 *TITLE = new V8029DD20(0, 0x28, 0x260, 0x3A, 0x1FE, FULL_SCALE[0], 3);
  TITLE->ID = TITLE_ID;
  TITLE->DRAW_FLAGS |= 0x10;
  TITLE->PLATE = 1;
  TITLE->MARGIN_LEFT = 0x60;
  TITLE->MARGIN_RIGHT = 0x60;
  TITLE->COLOR = 2;
  TITLE->ALIGN = 1;
  set_window_message(TITLE, "MESS_ASK_SELUNIT");
  WindowAdd(PROC, TITLE);
  V8029DD78 *LINE = new V8029DD78(0, 0x190, 0x260, 0x30, 0x64, FULL_SCALE[0]);
  LINE->ID = HELP_LINE_ID;
  LINE->ALIGN = 1;
  StrAssignChars(&LINE->LABEL, (sptr)"", strlen(""));
  LINE->DRAW_FLAGS |= 0x10;
  LINE->STYLE = 1;
  WindowAdd(PROC, LINE);
  set_help_line(PROC, MessageGet("MESS_YELL_HELP01"));
}
#pragma pop

// the texts of the talks are read while the screen opens
void SupportScreenPreload(void) {
  CachePreload(SUPPORT_TEXT_PATHS[(u8)SYSTEM_RECORD.langS]);
}

void SupportScreenLoadTexts(BasesYellProc *PROC) {
  if (CacheIsReady((char *)SUPPORT_TEXT_PATHS[(u8)SYSTEM_RECORD.langS])) {
    PROC->W.MESSAGES = ModuleLoad((const char *)SUPPORT_TEXT_PATHS[(u8)SYSTEM_RECORD.langS]);
    ProcWake(PROC_OF(PROC));
  }
}

void PartnerListInputHidden(V8029F83C *WINDOW) {
  WINDOW->V6();
}

// up and down go around the ends of the list only when they are pressed again
#pragma push
#pragma optimization_level 2
static inline const s16 *selected_of(const V8029F83C *WINDOW) {
  return &WINDOW->SELECTED;
}

static inline void move_hand(V8029F83C *WINDOW, s16 SELECTED, s32 COUNT, s32 &OLD, void *&PAD, u32 &HELD, u32 &TRIGGER, u32 &PRESSED) {
  if (!event_has_input()) {
    PAD = PLAYER_PAD;
    OLD = *selected_of(WINDOW);
    TRIGGER = ((Pad802F9918 *)PAD)->trig;
    HELD = ((Pad802F9918 *)PAD)->held;
    PRESSED = HELD & (((Pad802F9918 *)PAD)->prev ^ HELD);
    if (TRIGGER & PAD_ANY_UP) {
      if (SELECTED == 0) {
        if ((s32)TRIGGER == (s32)PRESSED) {
          WINDOW->SELECTED = COUNT - 1 + OLD;
        }
      } else {
        WINDOW->SELECTED = OLD - 1;
      }
    } else if (TRIGGER & PAD_ANY_DOWN) {
      if (SELECTED == COUNT - 1) {
        if ((s32)TRIGGER == (s32)PRESSED) {
          WINDOW->SELECTED = OLD - (COUNT - 1);
        }
      } else {
        WINDOW->SELECTED = OLD + 1;
      }
    }
    if (OLD != WINDOW->SELECTED) {
      SFXPlay("SFX_SYS_CURSOR_WINDOW_MOVE1", 100);
    }
  }
}

void PartnerListInput(V8029F83C *WINDOW) {
  u32 TRIGGER;
  void *PAD;
  u32 HELD;
  s16 COUNT;
  int LENGTH;
  s32 OLD;
  u32 PRESSED;

  COUNT = WINDOW->PARTNERS.COUNT;
  LENGTH = COUNT;
  move_hand(WINDOW, WINDOW->SELECTED, LENGTH, OLD, PAD, HELD, TRIGGER, PRESSED);
}
#pragma pop

static inline s16 halfway(s16 FROM, s16 TO) {
  return (FROM + TO + 1) >> 1;
}

static inline u8 takes_input(BasesListProc *OWNER) {
  u8 TAKES = 0;
  if (!PROC_OF(OWNER)->HOLD && !PROC_OF(OWNER)->FREEZE) {
    TAKES = 1;
  }
  return TAKES;
}

static inline V8029F83C *top_window(BasesListProc *OWNER) {
  if (OWNER->W.LIST.COUNT) {
    return (V8029F83C *)((const LinkPtr *)OWNER->W.LIST.END.PREV)->VAL;
  }
  return 0;
}

// what puts a line of text in the middle of a row
static inline s16 text_offset(s16 HEIGHT) {
  return (HEIGHT - TextLineHeight(-1, FULL_SCALE[0])) >> 1;
}

static inline void move_depth(f32 DEPTH) {
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(DEPTH);
  Gfx2DStateEnd();
}

// the hand and the glow of its row. the hand gets there over a few ticks
#pragma push
#pragma use_lmw_stmw on
static inline void draw_hand(V8029F83C *WINDOW, BasesListProc *OWNER) {
  s16 Y;
  u8 HAS_INPUT;
  s16 WIDTH;
  s16 X;
  s16 HEIGHT;

  WINDOW->V3(OWNER);
  X = WINDOW->margin_x();
  WIDTH = WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT;
  HEIGHT = WINDOW->row_height();
  // an addition gives other registers
  Y = (s16)WINDOW->SELECTED * HEIGHT - -WINDOW->MARGIN_Y;
  if (WINDOW->CURSOR.y < 0) {
    WINDOW->CURSOR.x = X;
    WINDOW->CURSOR.y = Y;
  } else {
    WINDOW->CURSOR.x = halfway(WINDOW->CURSOR.x, X);
    WINDOW->CURSOR.y = halfway(WINDOW->CURSOR.y, Y);
  }
  if (WINDOW->SHOW_CURSOR != 0 && WINDOW->PARTNERS.COUNT != 0) {
    // the pad works on this window, the last one of its owner
    HAS_INPUT = 0;
    if (takes_input(OWNER) && top_window(OWNER) == WINDOW) {
      HAS_INPUT = 1;
    }
    move_depth(-2.0f);
    DrawMovingHand(WINDOW->CURSOR.x, WINDOW->CURSOR.y + text_offset(WINDOW->row_height()), HAS_INPUT);
    move_depth(3.0f);
    DrawMenuGlow((WIDTH >> 1) + (X - WINDOW->MARGIN_X), Y + (HEIGHT >> 1), WIDTH, 0x18, 0x19, 0x33, HAS_INPUT);
  }
  Gfx2DStateBegin();
  Gfx2DStateClearCall();
  Gfx2DStateBrightness(0x80);
  Gfx2DStateEnd();
}

void PartnerListDrawCursor(V8029F83C *WINDOW, BasesListProc *OWNER) {
  draw_hand(WINDOW, OWNER);
}

#ifdef __MWERKS__
static inline void set_corners(Pt8014071C *START, Pt8014071C *END, s16 X, s16 Y, s16 WIDTH, s16 HEIGHT) {
  START->X = X;
  START->Y = Y;
  END->X = WIDTH;
  END->Y = HEIGHT;
}
#else
static inline void set_corners(Rect16 *RECT, s16 X, s16 Y, s16 WIDTH, s16 HEIGHT) {
  RECT->x0 = X;
  RECT->y0 = Y;
  RECT->x1 = WIDTH;
  RECT->y1 = HEIGHT;
}
#endif

// draws the partners, cut off at the edges of the window
void PartnerListDraw(V8029F83C *WINDOW, BasesListProc *OWNER) {
  Link *ENTRY;
  s32 HEIGHT;
  s32 TOP;
  s16 i;
  s16 ROWS;
  s16 X;
  s16 Y;
  Unit802BB9C4 *PARTNER;

  WINDOW->V12(OWNER);
  WINDOW->V3(OWNER);
#ifdef __MWERKS__
  set_corners(&WINDOW->CLIP_START, &WINDOW->CLIP_END, 0, 0, WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT, WINDOW->CLIENT_BOTTOM - WINDOW->CLIENT_TOP);
  WindowToScreen(window_record(WINDOW), &WINDOW->CLIP_START, &WINDOW->CLIP_START);
  WindowToScreen(window_record(WINDOW), &WINDOW->CLIP_END, &WINDOW->CLIP_END);
#else
  set_corners(&WINDOW->CLIP, 0, 0, WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT, WINDOW->CLIENT_BOTTOM - WINDOW->CLIENT_TOP);
  const CtorSize START = WINDOW->client_position(CtorSize{WINDOW->CLIP.x0, WINDOW->CLIP.y0});
  const CtorSize END = WINDOW->client_position(CtorSize{WINDOW->CLIP.x1, WINDOW->CLIP.y1});
  set_corners(&WINDOW->CLIP, START.x, START.y, END.x, END.y);
#endif
  Gfx2DStateBegin();
#ifdef __MWERKS__
  Gfx2DStateSetCall((Gfx2DStateCall)Gfx2DCallSetClip, &WINDOW->CLIP_START);
#else
  port_gfx2d_clip(&WINDOW->CLIP);
#endif
  Gfx2DStateEnd();
  i = 0;
  TOP = 0;
  HEIGHT = (s16)WINDOW->ROW_HEIGHT;
  ENTRY = WINDOW->PARTNERS.END.NEXT;
  ROWS = ((s16)(WINDOW->CLIENT_BOTTOM - WINDOW->CLIENT_TOP) - WINDOW->MARGIN_Y * 2) / (s16)HEIGHT;
  for (; i < ROWS; i++) {
    X = WINDOW->MARGIN_X;
    Y = TOP + WINDOW->MARGIN_Y;
    if ((u32)i >= WINDOW->PARTNERS.COUNT) {
      break;
    }
    PARTNER = UnitGetByPerson(PORT_GADDR(Unit802BB9C4Person *, reinterpret_cast<LinkS32 *>(ENTRY)->VAL));
    WINDOW->V11(X, Y, -1, PARTNER, PARTNER != NULL ? WINDOW->V10(PARTNER) : 0);
    ENTRY = ENTRY->NEXT;
    TOP += (s16)HEIGHT;
  }
  Gfx2DStateBegin();
  Gfx2DStateClearCall();
  Gfx2DStateBrightness(0x80);
  Gfx2DStateEnd();
}
#pragma pop

#define SUPPORTS_OF_A_UNIT 5

// the frame, and below it how many supports the unit can still have
void PartnerListDrawFrame(V8029F83C *WINDOW, BasesListProc *OWNER) {
  s16 HEIGHT;

  WINDOW->V2(OWNER);
  SupportFrameDraw(0, 0, WINDOW->RIGHT - WINDOW->LEFT, WINDOW->BOTTOM - WINDOW->TOP, 0xE6, 0x10);
  HEIGHT = (s16)(WINDOW->BOTTOM - WINDOW->TOP) + 2;
  SupportCountDraw(0, HEIGHT, SUPPORTS_OF_A_UNIT - UnitGetSupportLevelSum(WINDOW->UNIT), 0x10);
}

// those of the army are on the map or not, or dead
#define NOT_IN_ARMY(UNIT, FACTION) (((FACTION) = (UNIT)->GROUP->FACTION) != FACTION_PLAYER && (FACTION) != FACTION_ABSENT && \
  (FACTION) != FACTION_DEAD && (FACTION) != FACTION_FEIGNED_DEATH)

#ifdef __MWERKS__
#define DRAW_ICON(X, Y, ICON) (*(void (*)(IconSheet8005A498Native *, s32, s32, u8))&IconSheetDraw)(lbl_802FA7E8, X, Y, ICON)
#else
#define DRAW_ICON(X, Y, ICON) IconSheetDraw(lbl_802FA7E8, X, Y, ICON)
#endif

#define LEVEL_WIDTH 20

struct LevelColumn {
  s32 X;
  LevelColumn(s16 ROW_X, s16 WIDTH) {
    X = WIDTH - LEVEL_WIDTH;
    X = ROW_X + X;
  }
};

// a row: the affinity, the name and the level of the support, in white when a talk is due. "???" for a partner who hasn't joined yet
#pragma push
#pragma use_lmw_stmw on
#pragma opt_dead_assignments off
#pragma opt_lifetimes off
void PartnerListDrawRow(V8029F83C *WINDOW, s32 X, s32 Y, s32 ALPHA, Unit802BB9C4 *PARTNER, u8 TALK_IS_DUE) {
  s8 INDEX;
  s32 CENTER;
  s16 WIDTH_A;
  s16 WIDTH;
  Unit802BB9C4 *UNIT;
  s16 LEVEL_X;
  s32 COLOR;
  s16 TEXT_Y;
  s16 WIDTH_B;
  s16 WIDTH_C;
  s16 WIDTH_NONE;
  s16 HEIGHT;
  u8 FACTION;

  UNIT = WINDOW->unit();
  HEIGHT = WINDOW->row_height();
  WIDTH = (s16)(WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT) - WINDOW->MARGIN_X * 2;
  COLOR = TALK_IS_DUE != 0;
  Gfx2DStateBegin();
  Gfx2DStateTexture(0, WINDOW->DRAW_FLAGS | 0x13);
  Gfx2DStateEnd();
  TEXT_Y = (HEIGHT - TextLineHeight(-1, FULL_SCALE[0])) >> 1;
  if (PARTNER != NULL && !NOT_IN_ARMY(PARTNER, FACTION)) {
    WIDTH_A = TextWidth(LEVEL_A, -1, FULL_SCALE[0]);
    WIDTH_B = TextWidth(LEVEL_B, -1, FULL_SCALE[0]);
    WIDTH_C = TextWidth(LEVEL_C, -1, FULL_SCALE[0]);
    WIDTH_NONE = TextWidth(LEVEL_NONE, -1, FULL_SCALE[0]);
    INDEX = UnitFindSupportOfUnit(UNIT, PARTNER);
    CENTER = (LEVEL_WIDTH - WIDTH_A) >> 1;
    LevelColumn COLUMN(X, WIDTH);
    LEVEL_X = CENTER + COLUMN.X;
    if ((u8)PersonGetYellLevel(UNIT, INDEX) == SUPPORT_LEVEL_A) {
      COLOR = TEXT_GREEN_PULSING;
      TextQueue(LEVEL_X, Y + TEXT_Y, COLOR, "#E%s", LEVEL_A);
    } else {
      WIDTH_B = ((LEVEL_WIDTH - WIDTH_B) >> 1) + COLUMN.X;
      if ((u8)PersonGetYellLevel(UNIT, INDEX) == SUPPORT_LEVEL_B) {
        TextQueue(WIDTH_B, Y + TEXT_Y, COLOR, "#E%s", LEVEL_B);
      } else {
        WIDTH_C = ((LEVEL_WIDTH - WIDTH_C) >> 1) + COLUMN.X;
        if ((u8)PersonGetYellLevel(UNIT, INDEX) == SUPPORT_LEVEL_C) {
          TextQueue(WIDTH_C, Y + TEXT_Y, COLOR, "#E%s", LEVEL_C);
        } else {
          TextQueue(((LEVEL_WIDTH - WIDTH_NONE) >> 1) + COLUMN.X, Y + TEXT_Y, COLOR, "#E%s", LEVEL_NONE);
        }
      }
    }
  }
  if (PARTNER == NULL || NOT_IN_ARMY(PARTNER, FACTION)) {
    TextQueue(X + 0x18, Y + TEXT_Y, TEXT_GREY, "\x81\x48\x81\x48\x81\x48");
  } else {
    u8 ICON;
    char *NAME;
    s32 ROW_Y;
    s16 ROW_X;
    ICON = AffinityGetIcon(PARTNER->PERSON->AFFINITY);
    NAME = (char *)PersonGetName(PARTNER->PERSON);
    ROW_X = X;
    ROW_Y = (s16)Y + TEXT_Y;
    TextQueue(ROW_X + 0x18, ROW_Y, COLOR, "#E%s", NAME, ROW_X + 0x18);
    DRAW_ICON(ROW_X, ROW_Y, ICON);
  }
}
#pragma pop

#pragma force_active off
// the strings behind those of this file
static void tu_pool_lbl_80282458_end(const char **P) {
  P[0] = "Memory allocation failure";
  P[1] = "basic_string::length error.  Resizing out of range\012";
}
#pragma force_active on
}

#ifndef __MWERKS__
V8029F83C::~V8029F83C() {
  Link *ENTRY = PARTNERS.END.NEXT;
  while (ENTRY != &PARTNERS.END) {
    Link *NEXT = ENTRY->NEXT;
    __dl__FPv(ENTRY);
    ENTRY = NEXT;
  }
}

void V8029F83C::V8() {
  CLIENT_LEFT = 3;
  CLIENT_TOP = 5;
  CLIENT_RIGHT = (s16)(RIGHT - LEFT) - 3;
  CLIENT_BOTTOM = (s16)(BOTTOM - TOP) - 5;
}

Pos__10 V8029F83C::V9() const {
  Pos__10 PLACE;
  PartnerListGetHelpPlace(&PLACE, this);
  return PLACE;
}

void V8029F83C::V6() {
  if (PARTNERS.COUNT == 0) return;
  PartnerListInput(this);
}

void V8029F83C::V7(BasesListProc *) {
  V6();
}

void V8029F83C::V4(BasesListProc *OWNER) {
  PartnerListDraw(this, OWNER);
}

void V8029F83C::V5(BasesListProc *OWNER) {
  PartnerListDrawCursor(this, OWNER);
}

s32 V8029F83C::V10(Unit802BB9C4 *PARTNER) {
  return PartnerListIsTalkDue(this, PARTNER);
}

void V8029F83C::V11(s32 X, s32 Y, s32 ALPHA, Unit802BB9C4 *PARTNER, s32 TALK_IS_DUE) {
  PartnerListDrawRow(this, X, Y, ALPHA, PARTNER, TALK_IS_DUE);
}

void V8029F83C::V12(BasesListProc *OWNER) {
  PartnerListDrawFrame(this, OWNER);
}
#endif
