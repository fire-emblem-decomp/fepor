#include "m2c/m2c_prelude.h"
#include "game/event/event_pad.h"
#include "game/map/game_state.h"
#include "game/bases/bases_work.h"
#include "game/window_and_item_vtbl.h"
#include "game/byte_pointer_vtbl.h"
#include "game/menu/menu_work.h"
#include "game/menu/menu_item_work.h"
#include "game/menu/menu_item_vtbl.h"
#include "game/menu/menu_vtables.h"
#include "game/visitor_and_preview_vtbl.h"
#include "game/bases/bag_vtables.h"
#include "game/bases/bases_window_vtbl.h"
#include "game/menu/framed_menu_vtbl.h"
#include "game/native_vtbl.h"
#include "game/bases/help_line_vtbl.h"
#include "game/bases/base_skill_list_anim_work.h"
#include "game/menu/ref_window_vtbl.h"
#include "game/system/proc_record.h"
#include "game/unit/unit_record.h"
#include "game/unit/unit_lists.h"
#include "game/system/pad_record.h"
#include "game/map/mind_record.h"
#include "game/item/convoy_items.h"
#include "game/menu/help_window_record.h"
#include "game/battle/battle_ids.h"
#include "game/battle/battle_record.h"
#include "game/bases/skill_choice_items.h"
#include "game/game_new.h"
#include "game/menu/prompt_menu.h"
#include "game/unit/skill_ids.h"
#include "game/text/text_colors.h"
#include "game/unit/unit_ids.h"
#include "game/proto/text_functions.h"
#include "game/proto/system_functions.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_get_max_hp.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/item_functions.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/menu_functions.h"
#include "game/proto/menu_functions_apart.h"
#include "game/proto/window_list_destroy.h"
#include "game/proto/battle_functions.h"
#include "game/proto/window_slides.h"
#include "game/proto/proc.h"
#include "game/proto/text_draw.h"
#include "game/proto/army.h"
#include "game/proto/menu.h"
#include "game/proto/unit_action.h"
#include "game/proto/unit_stats.h"
#include "game/proto/tex_db.h"
#include "game/proto/skill_text.h"
#include "game/proto/unit_summary.h"
#include "game/proto/window_opacity.h"
#include "game/proto/sound_manager.h"
#include "game/proto/bm_state.h"
#include "game/proto/help_window.h"
#include "game/proto/bases_main.h"
#include "game/proto/outfit.h"
#include "game/proto/text_color_get.h"
#include "game/proto/base_skill_list.h"
#include "game/proto/bonus_exp.h"
#include "game/proto/educate.h"
#include "game/proto/class_change.h"
#include "game/proto/window_find.h"
#pragma cplusplus on
#include "game/menu/ui_constructors.h"
#include "game/bases/add_help_line.h"
#include "game/bases/bases_help_window.h"
#include "game/bases/roster_window.h"
#include "game/bases/skill_list_window.h"
#include "game/bases/menu_items_bases.h"
#include "game/menu/menu_prompts.h"
#include "game/bases/base_skill_window.h"
#include "game/bases/base_skill_window_name.h"
#include "game/bases/bonus_exp_window.h"
#include "game/menu/framed_menu_record.h"
#include "game/bases/support_unit_window.h"
#include "game/vslots.h"
#include "game/proto/menu_functions.h"
#include "game/proto/menu_functions_apart.h"
#include "game/proto/window_list_destroy.h"
#ifndef __MWERKS__
#include "game/bases/bases_menu_port.h"
#endif
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
// some of the helpers that make a window are longer than what is inlined by default
#pragma inline_max_size(1024)

// "manage" in the base (BasesEducateProc), two screens over the same process: bonus experience for a unit, and the skills a unit
// has, to assign and to remove. MODE of lbl_802F99A8 says which one the base menu asked for

// the strings of the file and those before it, in the original's order. the function itself is stripped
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
  P[28] = "BasesEducateProc";
  P[29] = "MMM_DROP_SKL";
  P[30] = "MMM_DENIAL";
  P[31] = "";
  P[32] = "MESS_EDU_SKL_HELP03";
  P[33] = "SFX_SYS_SELECT1";
  P[34] = "SFX_SYS_CANCEL1";
  P[35] = "MESS_EDU_SKL_SELSKILL";
  P[36] = "MESS_EDU_SKL_HELP02";
  P[37] = "SFX_SYS_CAPACITY_RESET1";
  P[38] = "MMM_GET_SKL";
  P[39] = "MH_EDU_SKL_DUP_NG";
  P[40] = "MH_EDU_SKL_CAPACITY_NG";
  P[41] = "MESS_EDU_SKL_HELP01";
  P[42] = "MESS_OUTFIT_SELECTUNIT";
  P[43] = "MESS_EDU_EXP_ASSIGN_NOW";
  P[44] = "MESS_EDU_EXP_HELP04";
  P[45] = "MESS_EDU_EXP_BONUS_CONFIRM";
  P[46] = "MH_EDU_EXP_ASSIGN";
  P[47] = "MESS_EDU_EXP_HELP01";
  P[48] = "MESS_EDU_EXP_HELP03";
  P[49] = "MH_EDU_EXP_LIMIT_NG";
  P[50] = "MH_EDU_EXP_BONUS_NG";
  P[51] = "MESS_EDU_EXP_HELP02";
  P[52] = "MESS_EDU_HELP00";
  P[53] = "MH_BGETOFFSKILL";
  P[54] = "MH_EDU_SKL_GETOFF_NG";
  P[55] = "N/A";
  P[56] = "DefaultMenuItem";
  P[57] = "MH_BGETONSKILL";
  P[58] = "MH_EDU_SKL_SKILLNUM_NG";
  P[59] = "MH_EDU_SKL_NODSKILL_NG";
  P[60] = "Memory allocation failure";
  P[61] = "basic_string::length error.  Resizing out of range\012";
}

// WINDOWS of the process. the process holds a reference to each
typedef enum EducateWindow {
  EDU_ROSTER,
  EDU_SUMMARY,
  // "select a unit"
  EDU_SELECT_UNIT,
  EDU_STATS,
  EDU_RANKS,
  // how much experience to give
  EDU_AMOUNT,
  // the skills of the unit
  EDU_SKILLS,
  // the unit with its face
  EDU_PANEL,
  // the skills it can learn, and the scroll that is used up for the one under the hand
  EDU_LEARNABLE,
  EDU_SCROLL,
  EDU_WINDOWS
} EducateWindow;

typedef enum EducateWindowId {
  AMOUNT_TITLE_ID = 0x80,
  SKILLS_TITLE_ID = 0x82,
  ROSTER_ID = 0x100,
  // the summary in one screen, the unit with its face in the other
  SUMMARY_ID,
  SELECT_UNIT_ID,
  STATS_ID,
  RANKS_ID,
  AMOUNT_ID,
  SKILLS_ID,
  LEARNABLE_ID,
  SKILL_INFO_ID,
  SCROLL_ID
} EducateWindowId;

// the labels of the script EducateScript
typedef enum EducateLabel {
  // bonus experience
  EXP_AT_START = 1,
  EXP_AT_MAKE_WINDOWS,
  EXP_AT_SHOW_UNITS,
  EXP_AT_CHOOSE_UNIT,
  EXP_AT_MAKE_AMOUNT,
  EXP_AT_SHOW_AMOUNT,
  EXP_AT_CHOOSE_AMOUNT,
  EXP_AT_ASK,
  EXP_AT_GIVE,
  EXP_AT_GIVEN,
  // the way back into the screen after a promotion, which had closed it
  EXP_AT_REOPEN,
  EXP_AT_LEAVE,
  // skills
  SKL_AT_START,
  SKL_AT_MAKE_WINDOWS,
  SKL_AT_SHOW_UNITS,
  SKL_AT_CHOOSE_UNIT,
  SKL_AT_MENU,
  SKL_AT_MAKE_LEARNABLE,
  SKL_AT_SHOW_LEARNABLE,
  SKL_AT_CHOOSE_LEARNABLE,
  SKL_AT_ASK_LEARN,
  SKL_AT_LEARN,
  SKL_AT_START_REMOVE,
  SKL_AT_SHOW_REMOVE,
  SKL_AT_CHOOSE_REMOVE,
  SKL_AT_ASK_REMOVE,
  SKL_AT_REMOVE,
  SKL_AT_LEAVE,
  // back from the status screen or from the unit list
  EDU_AT_STATUS_CLOSED,
  EDU_AT_UNIT_LIST_CLOSED,
  EDU_AT_END
} EducateLabel;

// MODE of lbl_802F99A8 after the menu with the two entries for skills
#define SKILL_MENU_ASSIGN 0x82
#define SKILL_MENU_REMOVE 0x83

// why no skill can be assigned, REASON of the menu entry
#define ASSIGN_FULL -1
#define ASSIGN_NO_CAPACITY -2
#define ASSIGN_NONE_LEFT -3

// how many skills of its own a unit can have
#define SKILL_SLOTS 5u

// windows come in from an edge of the screen and go out to it
#define OFF_RIGHT 0x260
#define TITLE_HIDDEN -0x3A
#define TITLE_TOP 0x28

// how dark the windows behind a question are
#define DIMMED 0.3f

struct Pos : CtorSize {
  Pos(s32 X, s32 Y) { x = X; y = Y; }
};

extern "C" {
extern ProcWord EducateScript[];
extern u8 lbl_80376524;
extern const f32 lbl_803796E0;
void WindowsDraw(BasesListProc *PROC);
void *SkillGetCostItem(void *SKILL);
void *SkillListSelected(Ctor801C189C *LIST);
s32 EducateCanGetExp(Unit802BB9C4 *UNIT);
#ifdef PORT_GAME_SDK
u32 strlen(const char *TEXT);
#endif
#ifdef __MWERKS__
void *__nw__FUl(u32 SIZE);
void __dl__FPv(void *BLOCK);
void RosterAddUnit(Ctor8016A5D8 *ROSTER, Unit802BB9C4 *UNIT);
u8 SkillCanLearn(void *SKILL, Unit802BB9C4 *UNIT);
extern u8 lbl_802A1FA0[];
#endif
}
#ifndef __MWERKS__
#include "game/proto/skill_can_learn.h"
#endif

// the two entries of the menu for skills. both labels start at the left edge of the row, the other items of this family centre
// theirs
#ifndef __MWERKS__
void port_item_draw_left(Item8029C0EC *SELF, MenuProc *MENU, MenuItemProc *ITEM);
#endif

class Item802A1FFC : public Item8029C0EC {
public:
  char *v1() MENU_OVERRIDE;
  char *v2() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  void v8(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE MENU_BODY({ port_item_draw_left(this, MENU, ITEM); });
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
  // ASSIGN_FULL and the others, 0 when a skill can be assigned
  s8 REASON;
};

class Item802A1FAC : public Item8029C0EC {
public:
  char *v1() MENU_OVERRIDE;
  char *v2() MENU_OVERRIDE;
  s32 v6() MENU_OVERRIDE;
  void v8(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE MENU_BODY({ port_item_draw_left(this, MENU, ITEM); });
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
};

#define FIND_WINDOW(PROC, ID) WindowFind(BASES_LIST_OF(PROC), ID, 0)

static inline void add_window(BasesEducateProc *PROC, V80299D84 *WINDOW) {
  WindowAdd(BASES_LIST_OF(PROC), WINDOW);
}

static inline void slide_in(BasesEducateProc *PROC, V8029C298 *WINDOW, const Pos &POSITION, u8 WAIT = 0) {
  WindowSlideIn(PROC, WINDOW, &POSITION, WAIT);
}

static inline void slide_out(BasesEducateProc *PROC, V8029C298 *WINDOW, const Pos &POSITION, u8 WAIT = 0) {
  WindowSlideOut(PROC, WINDOW, &POSITION, WAIT);
}

static inline void slide(BasesEducateProc *PROC, V8029C298 *WINDOW, const Pos &POSITION) {
  WindowSlide(PROC, WINDOW, &POSITION, 0);
}

static inline void set_help_line(BasesEducateProc *PROC, const char *KEY) {
  V8029C298 *HELP = FIND_WINDOW(PROC, HELP_LINE_ID);
  if (HELP != NULL) {
    set_window_message(HELP, KEY);
  }
}

static inline void clear_label(V8029DDA4 *WINDOW) {
  StrAssignChars(&WINDOW->LABEL, (sptr)"", strlen(""));
}

static inline u32 pressed_buttons(void) {
  return PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held);
}

// the original has the place of a help window in front of its text
#ifdef __MWERKS__
#define OPEN_HELP(HELP, PROC, X, Y, TEXT) (*(void (*)(Help8033AD68 *, Proc802B0BB8 *, f32, f32, char *))&HelpOpenText)(HELP, PROC, X, Y, TEXT)
#define POPUP_HELP(X, Y, MESSAGE, PARENT) (*(void (*)(f32, f32, char *, void *))&PopupHelpOpen)(X, Y, MESSAGE, PARENT)
#else
#define OPEN_HELP(HELP, PROC, X, Y, TEXT) HelpOpenText(HELP, PROC, (u8 *)(TEXT), X, Y)
#define POPUP_HELP(X, Y, MESSAGE, PARENT) PopupHelpOpen(MESSAGE, PARENT, X, Y)
#endif

static inline void release(void *&SLOT) {
  if (SLOT != NULL) {
    V80299D84 *WINDOW = static_cast<V80299D84 *>(SLOT);
    if (--WINDOW->REFERENCES == 0) {
      delete WINDOW;
    }
    SLOT = NULL;
  }
}

// the slots with their classes
#define ROSTER(PROC) static_cast<Ctor8017B9D0 *>((PROC)->W.WINDOWS[EDU_ROSTER])
#define SUMMARY(PROC) static_cast<V8029BA44 *>((PROC)->W.WINDOWS[EDU_SUMMARY])
#define SELECT_UNIT(PROC) static_cast<V8029C1E0 *>((PROC)->W.WINDOWS[EDU_SELECT_UNIT])
#define STATS(PROC) static_cast<V8029BA14 *>((PROC)->W.WINDOWS[EDU_STATS])
#define RANKS(PROC) static_cast<V8029B9B8 *>((PROC)->W.WINDOWS[EDU_RANKS])
#define AMOUNT(PROC) static_cast<Ctor801C1AC4 *>((PROC)->W.WINDOWS[EDU_AMOUNT])
#define SKILLS(PROC) static_cast<V8029F56C *>((PROC)->W.WINDOWS[EDU_SKILLS])
#define PANEL(PROC) static_cast<V8029B990 *>((PROC)->W.WINDOWS[EDU_PANEL])
#define LEARNABLE(PROC) static_cast<EducationItemList *>((PROC)->W.WINDOWS[EDU_LEARNABLE])
#define SCROLL(PROC) static_cast<V802A02BC *>((PROC)->W.WINDOWS[EDU_SCROLL])

// the skill under the hand
#define SELECTED_LEARNABLE(PROC) static_cast<SkillAnimEntry *>(SkillListSelected(LEARNABLE(PROC)))

template<class Window>
static inline void add_reference(void *&SLOT, Window *) {
  if (static_cast<Window *>(SLOT) != NULL) {
    static_cast<Window *>(SLOT)->REFERENCES++;
  }
}

// puts a new window in a slot
template<class Window>
static inline void hold(void *&SLOT, Window *WINDOW) {
  SLOT = WINDOW;
  add_reference(SLOT, WINDOW);
}

// the window of a slot, which goes back on the screen when it isn't there
static inline V8029C298 *shown_window(BasesEducateProc *PROC, s16 ID, void *const *SLOT) {
  V8029C298 *WINDOW = FIND_WINDOW(PROC, ID);
  if (WINDOW == NULL) {
    WINDOW = static_cast<V8029C298 *>(*SLOT);
    add_window(PROC, WINDOW);
  }
  return WINDOW;
}

static inline void set_summary_unit(V8029BA44 *WINDOW, Unit802BB9C4 *UNIT) {
#ifdef __MWERKS__
  UnitSummarySetUnit(WINDOW, (u8 *)UNIT);
#else
  UnitSummarySetUnit(WINDOW, UNIT);
#endif
}

static inline void show_skills_of(V8029F56C *SKILLS, Unit802BB9C4 *UNIT) {
  SKILLS->UNIT = UNIT;
  BaseSkillListClampCursor(SKILLS);
  SKILLS->CAPACITY = UnitGetTakenCapacity(UNIT);
}

// moves the hand to the unit that was looked at last on the other screen, and shows it in the windows
static inline void show_picked(BasesEducateProc *PROC, void *PICKED) {
  V8029B9B8 *UNIT_RANKS;
  Unit802BB9C4 *UNIT;
  V8029BA14 *UNIT_STATS;
  Ctor8017B9D0 *UNITS;
  V8029F56C *LIST;

  UNITS = ROSTER(PROC);
  RosterSelectUnit(UNITS, (Unit802BB9C4 *)PICKED);
  UNIT = RosterSelectedUnit(UNITS);
  switch (PROC->W.RESUME_LABEL) {
  case EXP_AT_CHOOSE_UNIT:
    UNIT_STATS = STATS(PROC);
    UNIT_RANKS = RANKS(PROC);
    set_summary_unit(SUMMARY(PROC), UNIT);
    UnitStatsNoHpSetUnit(UNIT_STATS, UNIT);
    UNIT_RANKS->UNIT = UNIT;
    break;
  case SKL_AT_CHOOSE_UNIT:
    PANEL(PROC)->UNIT = UNIT;
    LIST = SKILLS(PROC);
    show_skills_of(LIST, UNIT);
    break;
  }
}

#pragma use_lmw_stmw on
#pragma force_active on
extern "C" {
void EducateUnitListClosed(BasesEducateProc *PROC) {
  show_picked(PROC, lbl_8033A708.LIST_UNIT);
  ProcGoto(PROC_OF(PROC), PROC->W.RESUME_LABEL);
}

void EducateStatusClosed(BasesEducateProc *PROC) {
  show_picked(PROC, lbl_8033A708.STATUS_UNIT);
}

void EducateResume(BasesEducateProc *PROC) {
  ProcGoto(PROC_OF(PROC), PROC->W.RESUME_LABEL);
}

// the skill screen is left
void EducateSkillsLeave(BasesEducateProc *PROC) {
  WindowRemove(BASES_LIST_OF(PROC), ROSTER(PROC));
  WindowRemove(BASES_LIST_OF(PROC), PANEL(PROC));
  WindowRemove(BASES_LIST_OF(PROC), SELECT_UNIT(PROC));
  WindowRemove(BASES_LIST_OF(PROC), SKILLS(PROC));
  release(PROC->W.WINDOWS[EDU_ROSTER]);
  release(PROC->W.WINDOWS[EDU_PANEL]);
  release(PROC->W.WINDOWS[EDU_SELECT_UNIT]);
  release(PROC->W.WINDOWS[EDU_SKILLS]);
}

// a skill is gone: goes on with the next one, or back to the menu when none is left that can be removed
void EducateRemoveDone(BasesEducateProc *PROC) {
  V8029F56C *LIST = SKILLS(PROC);
  V8029C298 *TITLE = FIND_WINDOW(PROC, SKILLS_TITLE_ID);
  V8029C298 *INFO = FIND_WINDOW(PROC, SKILL_INFO_ID);

  BaseSkillListClampCursor(LIST);
  if (BaseSkillListCountRemovable(LIST) == 0) {
    slide_out(PROC, TITLE, Pos(TITLE->LEFT, TITLE_HIDDEN));
    slide_out(PROC, INFO, Pos(OFF_RIGHT, INFO->TOP), 1);
    ProcGoto(PROC_OF(PROC), SKL_AT_MENU);
    return;
  }
  LIST->HAS_CURSOR = 1;
  TITLE->BRIGHTNESS = 1.0f;
  INFO->BRIGHTNESS = 1.0f;
}

// takes the skill away, in an animation of the list
void EducateRemove(BasesEducateProc *PROC) {
  V8029C298 *WINDOW;
  V8029F56C *LIST;
  void *SKILL;

  WINDOW = FIND_WINDOW(PROC, SKILLS_TITLE_ID);
  WINDOW->BRIGHTNESS = DIMMED;
  WINDOW = FIND_WINDOW(PROC, SKILL_INFO_ID);
  WINDOW->BRIGHTNESS = DIMMED;
  SKILL = SkillGet(lbl_802F99A8.VALUE);
  LIST = SKILLS(PROC);
  LIST->HAS_CURSOR = 0;
  BaseSkillListForget(LIST, SKILL, PROC);
}

// the answer to "remove it"
void EducateRemoveAnswer(BasesEducateProc *PROC) {
  switch (lbl_802F99A8.MODE) {
  case PROMPT_YES:
    ProcWake(PROC_OF(PROC));
    break;
  case PROMPT_NO:
    ProcGoto(PROC_OF(PROC), SKL_AT_SHOW_REMOVE);
    break;
  }
}
}

// a prompt over the title at the top of the screen. 0 for a word or for WIDTH is the usual one
static inline void open_prompt(BasesEducateProc *PROC, const char *ACCEPT, const char *DENY, s16 X, s16 WIDTH) {
#ifdef __MWERKS__
  Item8029BBF4 *ITEM;
  s32 i;
  Menu8029BDD0 *PROMPT = (Menu8029BDD0 *)PromptNewSmall(ACCEPT, DENY);
  if (WIDTH != 0) {
    PROMPT->WIDTH = WIDTH;
  }
  PROMPT->X = X;
  PROMPT->Y = 0x38;
  PROMPT->SHOW_PANEL = 1;
  for (i = 0; PROMPT->v15(i) != NULL; i++) {
    ITEM = static_cast<Item8029BBF4 *>(PROMPT->v15(i));
    ITEM->set_color(2);
    ITEM->clear_flags(3);
  }
  MenuOpen(PROMPT, PROC_OF(PROC), 0);
#else
  port_open_sized_prompt(process_of(PROC), ACCEPT, DENY, X, 0x38, WIDTH != 0 ? WIDTH : 0xC8, 2, 0);
#endif
}

// the question with "assign" or "remove", and "quit"
static inline void ask_about_skill(BasesEducateProc *PROC, const char *ACCEPT) {
  open_prompt(PROC, ACCEPT, "MMM_DENIAL", 0x148, 0xE8);
  clear_label(static_cast<V8029DD4C *>(FIND_WINDOW(PROC, SKILLS_TITLE_ID)));
  set_help_line(PROC, "MESS_EDU_SKL_HELP03");
}

// where the help window points to
template<class Window>
static inline Pos__10 help_place(Window *WINDOW) {
#ifdef __MWERKS__
  return WINDOW->V9();
#else
  const CtorSize POSITION = WINDOW->selection_position();
  return Pos__10(POSITION.x, POSITION.y);
#endif
}

extern "C" {
void EducateRemoveAsk(BasesEducateProc *PROC) {
  const char *ACCEPT = "MMM_DROP_SKL";
  ask_about_skill(PROC, ACCEPT);
}

// the choice of a skill to remove. y opens and closes its help, b goes back to the menu
void EducateRemoveInput(BasesEducateProc *PROC) {
  V8029F56C *LIST = SKILLS(PROC);
  V8029B874 *INFO = static_cast<V8029B874 *>(FIND_WINDOW(PROC, SKILL_INFO_ID));
  SkillAnimEntry *SKILL = BaseSkillListSelectedSkill(LIST);
  u32 PRESSED;
  V8029C298 *TITLE;
  Pos__10 HAND;
  Pos__10 HELP_HAND;

  WindowsInput(BASES_LIST_OF(PROC));
  // an open help follows the hand
  if (SKILL != BaseSkillListSelectedSkill(LIST)) {
    SKILL = BaseSkillListSelectedSkill(LIST);
    if ((u8)HelpIsOpen(&lbl_8033AD68)) {
      if (SKILL != NULL) {
        HAND = LIST->V9();
        HelpGoToText(&lbl_8033AD68, (u8 *)SkillGetHelp(SKILL), HAND.x, HAND.y);
      } else {
        HelpClose(&lbl_8033AD68);
      }
    }
  }
  INFO->SKILL = SKILL;
  if (event_has_input()) {
    return;
  }
  PRESSED = pressed_buttons();
  if ((PRESSED & PAD_KEY_A) && SKILL != NULL && !(u8)HelpIsOpen(&lbl_8033AD68)) {
    lbl_802F99A8.VALUE = SKILL->ID;
    SFXPlay("SFX_SYS_SELECT1", 100);
    ProcWake(PROC_OF(PROC));
    return;
  }
  if ((PRESSED & PAD_KEY_Y) && !(u8)HelpIsOpen(&lbl_8033AD68) && SKILL != NULL) {
    HELP_HAND = LIST->V9();
    HelpOpenText(&lbl_8033AD68, PROC_OF(PROC), (u8 *)SkillGetHelp(SKILL), HELP_HAND.x, HELP_HAND.y);
    lbl_8033AD68.FLAGS |= lbl_803770D4;
    return;
  }
  if ((PRESSED & (PAD_KEY_Y | PAD_KEY_B)) && (u8)HelpIsOpen(&lbl_8033AD68)) {
    HelpClose(&lbl_8033AD68);
    return;
  }
  if ((PRESSED & PAD_KEY_B) && !(u8)HelpIsOpen(&lbl_8033AD68)) {
    slide_out(PROC, INFO, Pos(OFF_RIGHT, INFO->TOP), 1);
    TITLE = FIND_WINDOW(PROC, SKILLS_TITLE_ID);
    slide_out(PROC, TITLE, Pos(TITLE->LEFT, TITLE_HIDDEN));
    SFXPlay("SFX_SYS_CANCEL1", 100);
    ProcGoto(PROC_OF(PROC), SKL_AT_MENU);
  }
}

// the unit's skills, with the description of the one under the hand
void EducateRemoveShow(BasesEducateProc *PROC) {
  V8029F56C *LIST = SKILLS(PROC);
  V8029C298 *INFO;
  V8029C298 *TITLE;

  INFO = FIND_WINDOW(PROC, SKILL_INFO_ID);
  if (INFO->LEFT != 0x148) {
    slide_in(PROC, INFO, Pos(0x148, INFO->TOP));
  }
  TITLE = FIND_WINDOW(PROC, SKILLS_TITLE_ID);
  if (TITLE->TOP < TITLE_TOP) {
    slide_in(PROC, TITLE, Pos(TITLE->LEFT, TITLE_TOP));
  }
  set_window_message(TITLE, "MESS_EDU_SKL_SELSKILL");
  WindowRaise(BASES_LIST_OF(PROC), LIST);
  set_help_line(PROC, "MESS_EDU_SKL_HELP02");
}
}

// "select skills", still above the screen
static inline V8029DD4C *new_skills_title(void) {
  V8029DD4C *TITLE = new V8029DD4C(0, TITLE_HIDDEN, 0x260, 0x3A, 0x258, lbl_803796D8);
  TITLE->ID = SKILLS_TITLE_ID;
  TITLE->DRAW_FLAGS |= 0x10;
  TITLE->MARGIN_LEFT = 0x130;
  return TITLE;
}

static inline void add_skills_title(BasesEducateProc *PROC, V8029DD4C *TITLE) {
  set_window_message(TITLE, "MESS_EDU_SKL_SELSKILL");
  TITLE->MOVE_TICKS = 8;
  add_window(PROC, TITLE);
}

extern "C" {
// "remove" in the menu: the units go away and the unit's skills move up, with the hand on one of them
void EducateRemoveOpen(BasesEducateProc *PROC) {
  V8029C298 *UNITS = FIND_WINDOW(PROC, ROSTER_ID);
  V8029F56C *LIST;
  V8029B874 *INFO;
  V8029DD4C *TITLE;

  slide_out(PROC, UNITS, Pos(UNITS->LEFT, -(s16)(UNITS->BOTTOM - UNITS->TOP)));
  LIST = SKILLS(PROC);
  BaseSkillListClampCursor(LIST);
  LIST->HAS_CURSOR = 1;
  if (LIST->TOP != 0x7C) {
    slide(PROC, LIST, Pos(LIST->LEFT, 0x7C));
  }
  INFO = new V8029B874(OFF_RIGHT, 0x7C, 0x108, 0xF2, 0x1E0, lbl_803796D8);
  INFO->ID = SKILL_INFO_ID;
  INFO->MOVE_TICKS = 8;
  INFO->DRAW_FLAGS |= 0x10;
  INFO->SKILL = BaseSkillListSelectedSkill(LIST);
  add_window(PROC, INFO);
  TITLE = new_skills_title();
  TITLE->COLOR = TEXT_BLACK;
  TITLE->ALIGN = LABEL_CENTER;
  add_skills_title(PROC, TITLE);
  WindowRaise(BASES_LIST_OF(PROC), LIST);
  SFXPlay("SFX_SYS_CAPACITY_RESET1", 100);
}

// a skill is learned: goes on with the next one, or back to the menu when the unit can't learn any more
void EducateLearnDone(BasesEducateProc *PROC) {
  Unit802BB9C4 *UNIT;
  u8 DONE;
  V8029C298 *TITLE;
  V8029C298 *INFO;

  TITLE = FIND_WINDOW(PROC, SKILLS_TITLE_ID);
  INFO = FIND_WINDOW(PROC, SKILL_INFO_ID);
  slide_out(PROC, INFO, Pos(OFF_RIGHT, INFO->TOP));
  UNIT = lbl_802F99A8.UNIT;
  if (BaseSkillListCountOwn(PROC->W.WINDOWS[EDU_SKILLS]) >= SKILL_SLOTS) {
    DONE = 1;
  } else {
    u8 CAPACITY = UNIT->CLASS->CAPACITY;
    if (CAPACITY <= UnitGetTakenCapacity(UNIT)) {
      DONE = 1;
    } else {
      s32 i;
      DONE = 1;
      for (i = 0; i < SKILL_COUNT; i++) {
        Tbl80375488 *SKILL = (Tbl80375488 *)SkillGet(i);
        if (SKILL->ICON != 0 && (u8)SkillCanLearn(SKILL, UNIT)) {
          DONE = 0;
          break;
        }
      }
    }
  }
  if (DONE) {
    slide_out(PROC, TITLE, Pos(TITLE->LEFT, TITLE_HIDDEN));
    ProcGoto(PROC_OF(PROC), SKL_AT_MENU);
  } else {
    TITLE->BRIGHTNESS = 1.0f;
    INFO->BRIGHTNESS = 1.0f;
  }
}
}

static inline Unit802BB9C4 *unit_at(u8 INDEX) {
  return INDEX ? &lbl_802BB9C4[INDEX - 1] : 0;
}

extern "C" {
// gives the unit the skill, in an animation of the list, and takes the scroll for it from the unit, the convoy or whoever has it
void EducateLearn(BasesEducateProc *PROC) {
  void *SKILL;
  Unit802BB9C4 *UNIT;
  ItemRec *ITEM;
  s32 i;
  Unit802BB9C4 *OTHER;
  u8 FACTIONS[0x10];
  V8029C298 *WINDOW;

  WINDOW = FIND_WINDOW(PROC, SKILLS_TITLE_ID);
  WINDOW->BRIGHTNESS = DIMMED;
  WINDOW = FIND_WINDOW(PROC, SKILL_INFO_ID);
  WINDOW->BRIGHTNESS = DIMMED;
  FIND_WINDOW(PROC, SCROLL_ID);
  SKILL = SkillGet(lbl_802F99A8.VALUE);
  BaseSkillListLearn(PROC->W.WINDOWS[EDU_SKILLS], SKILL, PROC);

  UNIT = lbl_802F99A8.UNIT;
  ITEM = (ItemRec *)SkillGetCostItem(SKILL);
  if (ITEM == NULL) {
    return;
  }
  if (UnitFindItemSlot(UNIT, ITEM) >= 0) {
    UnitDelItem(UNIT, UnitSearchItem((sptr)UNIT, (uptr)ITEM));
    return;
  }
  if ((u8)BMHasConvoy(&lbl_8033A708) && ConvoyFind(CONVOY_ITEMS, ITEM) >= 0) {
    ConvoyRemove(CONVOY_ITEMS, ConvoyFind(CONVOY_ITEMS, ITEM));
    return;
  }
  FactionMaskSet(1, 0, 0, 0, 0, 1, 0, 0, FACTIONS);
  for (i = 1; i <= 0x9F; i++) {
    OTHER = unit_at(i);
    if (OTHER->KEY != 0 && FACTIONS[OTHER->GROUP->FACTION] != 0 && UnitFindItemSlot(OTHER, ITEM) >= 0) {
      UnitDelItem(OTHER, UnitSearchItem((sptr)OTHER, (uptr)ITEM));
      return;
    }
  }
}

// the answer to "assign it"
void EducateLearnAnswer(BasesEducateProc *PROC) {
  V8029C298 *INFO = FIND_WINDOW(PROC, SKILL_INFO_ID);

  switch (lbl_802F99A8.MODE) {
  case PROMPT_YES:
    ProcWake(PROC_OF(PROC));
    break;
  case PROMPT_NO:
    slide_out(PROC, INFO, Pos(OFF_RIGHT, INFO->TOP));
    ProcGoto(PROC_OF(PROC), SKL_AT_SHOW_LEARNABLE);
    break;
  }
}

// asks whether to assign it, with its description
void EducateLearnAsk(BasesEducateProc *PROC) {
  V8029B874 *INFO = new V8029B874(OFF_RIGHT, 0x7C, 0x108, 0xF2, 0x1E0, lbl_803796D8);
  void *SKILL = SkillGet(lbl_802F99A8.VALUE);
  INFO->ID = SKILL_INFO_ID;
  INFO->MOVE_TICKS = 8;
  INFO->DRAW_FLAGS |= 0x10;
  INFO->SKILL = SKILL;
  add_window(PROC, INFO);
  slide_in(PROC, INFO, Pos(0x148, INFO->TOP));
  ask_about_skill(PROC, "MMM_GET_SKL");
}

// the choice of a skill to assign, which the unit must not have and must have the capacity for. y opens and closes its help, b goes
// back to the menu
void EducateLearnInput(BasesEducateProc *PROC) {
  Unit802BB9C4 *UNIT = lbl_802F99A8.UNIT;
  SkillAnimEntry *SKILL = SELECTED_LEARNABLE(PROC);
  u32 PRESSED;
  s32 CAPACITY_LEFT;
  Pos__10 HAND;
  Pos__10 NOTE_HAND;
  Pos__10 NOTE_HAND2;
  Pos__10 HELP_HAND;

  WindowsInput(BASES_LIST_OF(PROC));
  // an open help follows the hand
  if (SKILL != SELECTED_LEARNABLE(PROC)) {
    SKILL = SELECTED_LEARNABLE(PROC);
    if ((u8)HelpIsOpen(&lbl_8033AD68)) {
      if (SKILL != NULL) {
        HAND = help_place(LEARNABLE(PROC));
        HelpGoToText(&lbl_8033AD68, (u8 *)SkillGetHelp(SKILL), HAND.x, HAND.y);
      } else {
        HelpClose(&lbl_8033AD68);
      }
    }
  }
  if (event_has_input()) {
    return;
  }
  PRESSED = pressed_buttons();
  SCROLL(PROC)->SKILL = SKILL;
  if ((PRESSED & PAD_KEY_A) && SKILL != NULL && !(u8)HelpIsOpen(&lbl_8033AD68)) {
    CAPACITY_LEFT = UNIT->CLASS->CAPACITY;
    CAPACITY_LEFT -= UnitGetTakenCapacity(UNIT);
    if (UnitTstSkill(UNIT->SKILLS, SKILL->ID)) {
      NOTE_HAND = help_place(LEARNABLE(PROC));
      PopupHelpOpen("MH_EDU_SKL_DUP_NG", PROC, NOTE_HAND.x, NOTE_HAND.y);
      return;
    }
    if (CAPACITY_LEFT < SKILL->COST) {
      NOTE_HAND2 = help_place(LEARNABLE(PROC));
      PopupHelpOpen("MH_EDU_SKL_CAPACITY_NG", PROC, NOTE_HAND2.x, NOTE_HAND2.y);
      return;
    }
    lbl_802F99A8.VALUE = SKILL->ID;
    slide_out(PROC, LEARNABLE(PROC), Pos(OFF_RIGHT, LEARNABLE(PROC)->TOP));
    slide_out(PROC, SCROLL(PROC), Pos(OFF_RIGHT, SCROLL(PROC)->TOP));
    SFXPlay("SFX_SYS_SELECT1", 100);
    ProcWake(PROC_OF(PROC));
    return;
  }
  if ((PRESSED & PAD_KEY_Y) && !(u8)HelpIsOpen(&lbl_8033AD68) && SKILL != NULL) {
    HELP_HAND = help_place(LEARNABLE(PROC));
    HelpOpenText(&lbl_8033AD68, PROC_OF(PROC), (u8 *)SkillGetHelp(SKILL), HELP_HAND.x, HELP_HAND.y);
    lbl_8033AD68.FLAGS |= lbl_803770D4;
    return;
  }
  if ((PRESSED & (PAD_KEY_Y | PAD_KEY_B)) && (u8)HelpIsOpen(&lbl_8033AD68)) {
    HelpClose(&lbl_8033AD68);
    return;
  }
  if ((PRESSED & PAD_KEY_B) && !(u8)HelpIsOpen(&lbl_8033AD68)) {
    V8029C298 *TITLE;
    slide_out(PROC, LEARNABLE(PROC), Pos(OFF_RIGHT, LEARNABLE(PROC)->TOP), 1);
    release(PROC->W.WINDOWS[EDU_LEARNABLE]);
    slide_out(PROC, SCROLL(PROC), Pos(OFF_RIGHT, SCROLL(PROC)->TOP));
    release(PROC->W.WINDOWS[EDU_SCROLL]);
    TITLE = FIND_WINDOW(PROC, SKILLS_TITLE_ID);
    slide_out(PROC, TITLE, Pos(TITLE->LEFT, TITLE_HIDDEN));
    SFXPlay("SFX_SYS_CANCEL1", 100);
    ProcGoto(PROC_OF(PROC), SKL_AT_MENU);
  }
}

// shows the skills the unit can learn, with the scroll below
void EducateLearnShow(BasesEducateProc *PROC) {
  V8029C298 *LIST = shown_window(PROC, LEARNABLE_ID, &PROC->W.WINDOWS[EDU_LEARNABLE]);
  V8029C298 *WINDOW;

  if (LIST->LEFT != 0x148) {
    slide_in(PROC, LIST, Pos(0x148, LIST->TOP));
  }
  WINDOW = shown_window(PROC, SCROLL_ID, &PROC->W.WINDOWS[EDU_SCROLL]);
  if (WINDOW->LEFT != 0x14C) {
    slide_in(PROC, WINDOW, Pos(0x14C, WINDOW->TOP));
  }
  WINDOW = FIND_WINDOW(PROC, SKILLS_TITLE_ID);
  if (WINDOW->TOP != TITLE_TOP) {
    slide_in(PROC, WINDOW, Pos(WINDOW->LEFT, TITLE_TOP));
  }
  set_window_message(WINDOW, "MESS_EDU_SKL_SELSKILL");
  WindowRaise(BASES_LIST_OF(PROC), LIST);
  set_help_line(PROC, "MESS_EDU_SKL_HELP02");
}
}

#ifdef __MWERKS__
// the original goes through the skills with a predicate, SkillCanLearn bound to the unit
struct SkillRow;
typedef u8 (SkillRow::*SkillTest)(Unit802BB9C4 *);
struct SkillPredicate {
  SkillTest TEST;
  Unit802BB9C4 *UNIT;
  SkillPredicate(SkillTest TEST_, Unit802BB9C4 *UNIT_) : TEST(TEST_), UNIT(UNIT_) {}
};
struct SkillLink {
  Link *NODE;
  SkillLink() {}
  SkillLink(Link *P) { NODE = P; }
};
extern "C" {
extern SkillTest lbl_802A1F94;
void LinkListInsert(SkillLink *INSERTED, CtorList *LIST, SkillLink *POSITION, SkillAnimEntry *const *VALUE);
EducationItemList *LearnableListConstruct(EducationItemList *LIST, s32 X, s32 Y, s32 HEIGHT, s32 LAYER);
}

static inline u8 can_learn(SkillPredicate PREDICATE, SkillAnimEntry *SKILL) {
  return ((SkillRow *)SKILL->*PREDICATE.TEST)(PREDICATE.UNIT);
}

static inline void push_back(CtorList *LIST, SkillAnimEntry *const &SKILL) {
  SkillLink INSERTED;
  SkillLink POSITION;
  POSITION.NODE = &LIST->END;
  LinkListInsert(&INSERTED, LIST, &POSITION, &SKILL);
}

static inline void append(CtorList *LIST, SkillAnimEntry *SKILL) {
  push_back(LIST, SKILL);
}

static inline void add_learnable(EducationItemList *LIST, SkillPredicate PREDICATE) {
  s32 i;
  for (i = 0; i < SKILL_COUNT; i++) {
    SkillAnimEntry *SKILL = (SkillAnimEntry *)SkillGet(i);
    if (can_learn(PREDICATE, SKILL)) {
      append(&LIST->ENTRIES, SKILL);
    }
  }
}
#endif

extern "C" {
// "assign" in the menu: the units go away, the unit's skills move up and the ones it can learn are listed
void EducateLearnOpen(BasesEducateProc *PROC) {
  V8029C298 *UNITS = FIND_WINDOW(PROC, ROSTER_ID);
  V8029F56C *LIST;
  Unit802BB9C4 *UNIT;
  V8029DD4C *TITLE;

  slide_out(PROC, UNITS, Pos(UNITS->LEFT, -(s16)(UNITS->BOTTOM - UNITS->TOP)));
  LIST = SKILLS(PROC);
  BaseSkillListClampCursor(LIST);
  LIST->HAS_CURSOR = 0;
  if (LIST->TOP != 0x7C) {
    slide(PROC, LIST, Pos(LIST->LEFT, 0x7C));
  }

  UNIT = lbl_802F99A8.UNIT;
#ifdef __MWERKS__
  void *BLOCK;
  hold(PROC->W.WINDOWS[EDU_LEARNABLE], (EducationItemList *)((BLOCK = __nw__FUl(sizeof(EducationItemList))) ?
    (void)(BLOCK = LearnableListConstruct((EducationItemList *)BLOCK, OFF_RIGHT, 0x68, 0xE2, 0x1E0)) : (void)0, BLOCK));
#else
  EducationItemList *LEARN = new EducationItemList(OFF_RIGHT, 0x68, 0xE2, 0x1E0);
  if (LEARN == NULL) {
    return;
  }
  hold(PROC->W.WINDOWS[EDU_LEARNABLE], LEARN);
#endif
  LEARNABLE(PROC)->ID = LEARNABLE_ID;
  LEARNABLE(PROC)->MOVE_TICKS = 8;
  LEARNABLE(PROC)->DRAW_FLAGS |= 0x10;
  LEARNABLE(PROC)->UNIT = UNIT;
#ifdef __MWERKS__
  add_learnable(LEARNABLE(PROC), SkillPredicate(lbl_802A1F94, UNIT));
#else
  for (s32 i = 0; i < SKILL_COUNT; i++) {
    Tbl80375488 *SKILL = static_cast<Tbl80375488 *>(SkillGet(i));
    if ((u8)SkillCanLearn(SKILL, UNIT)) {
      port_bases_append(&LEARN->ENTRIES, SKILL);
    }
  }
#endif
  add_window(PROC, LEARNABLE(PROC));

  hold(PROC->W.WINDOWS[EDU_SCROLL], new V802A02BC());
  SCROLL(PROC)->ID = SCROLL_ID;
  SCROLL(PROC)->MOVE_TICKS = 8;
  SCROLL(PROC)->DRAW_FLAGS |= 0x10;
  add_window(PROC, SCROLL(PROC));

  TITLE = new_skills_title();
  TITLE->ALIGN = LABEL_CENTER;
  TITLE->COLOR = TEXT_BLACK;
  add_skills_title(PROC, TITLE);
  WindowRaise(BASES_LIST_OF(PROC), LEARNABLE(PROC));
  SFXPlay("SFX_SYS_CAPACITY_RESET1", 100);
}
}

#ifdef __MWERKS__
extern "C" {
extern void *SkillMenuItems[];
extern u8 lbl_802A1FAC[];
extern u8 lbl_802A1FFC[];
// set once the two entries of the menu are built
extern s8 lbl_80376510;
extern s8 lbl_8037651C;
}

// the constructor of an entry sets the table of each of its classes
static inline void init_item(volatile Obj480376514 *ITEM) { ITEM->vt = lbl_8028E4B4; }
static inline void init_left_item(volatile Obj480376514 *ITEM) {
  init_item(ITEM);
  ITEM->vt = VTABLE_ADDRESS_8028E1BC(lbl_8029C0EC);
}
static inline void init_assign(volatile Obj480376514 *ITEM) {
  init_left_item(ITEM);
  ITEM->vt = STATIC_VTABLE(lbl_802A1FFC);
}
static inline void init_remove(Obj480376514 *ITEM) { ITEM->vt = STATIC_VTABLE(lbl_802A1FAC); }

// new Menu8029C13C(SkillMenuItems)
static inline MenuFontNative *new_skill_menu(void) {
  if (lbl_80376510 == 0) {
    init_assign(&SkillAssignItem);
    lbl_80376510 = 1;
  }
  if (lbl_8037651C == 0) {
    init_remove(&SkillRemoveItem);
    lbl_8037651C = 1;
  }
  MenuFontNative *MENU = (MenuFontNative *)__nw__FUl(sizeof(MenuFontNative));
  if (MENU != NULL) {
    MENU->DISPATCH = MENU_VTABLE8028E500(__vt__9V8028E500);
    MENU->ITEMS = (Item8028E4B4 *const *)SkillMenuItems;
    MENU->DISPATCH = VTABLE_ADDRESS_8028EBE0(__vt__9V8029C13C);
    MENU->X = 0;
    MENU->Y = 0;
    MENU->WIDTH = 0x80;
    MENU->HEIGHT = 0;
    MENU->MARGIN_X = 2;
    MENU->MARGIN_Y = 0xC;
    MENU->SHIFT_X = 0x10;
    MENU->SHIFT_Y = 0;
    MENU->DEPTH = 0.0f;
    MENU->ROW_HEIGHT = 0x20;
    MENU->FADE = 4;
  }
  return MENU;
}
#else
static inline Menu8029C13C *new_skill_menu(void) {
  static Item802A1FFC ASSIGN;
  static Item802A1FAC REMOVE;
  static Item8028E4B4 *const ITEMS[] = {&ASSIGN, &REMOVE, NULL};
  Menu8029C13C *MENU = new Menu8029C13C(ITEMS);
  MENU->HEIGHT = 0;
  MENU->MARGIN_X = 2;
  MENU->MARGIN_Y = 0xC;
  return MENU;
}
#endif

extern "C" {
// the menu with "assign" and "remove" for the unit that was picked
void EducateSkillMenuOpen(BasesEducateProc *PROC) {
  V8029C298 *UNITS = shown_window(PROC, ROSTER_ID, &PROC->W.WINDOWS[EDU_ROSTER]);
  V8029F56C *LIST;

  if (UNITS->TOP != 0x10) {
    slide_in(PROC, UNITS, Pos(UNITS->LEFT, 0x10));
  }
  static_cast<Ctor8017B9D0 *>(UNITS)->SHOW_MARKED = 0;
  UNITS->BRIGHTNESS = 0.5f;
  LIST = SKILLS(PROC);
  LIST->HAS_CURSOR = 0;
  if (LIST->TOP != 0x94) {
    slide(PROC, LIST, Pos(LIST->LEFT, 0x94));
  }

#ifdef __MWERKS__
  MenuFontNative *MENU = new_skill_menu();
#else
  Menu8029C13C *MENU = new_skill_menu();
#endif
  MENU->WIDTH = 0x78;
  MENU->X = 0x181;
  MENU->Y = 0xB4;
  MENU->SHIFT_X = 0x1C;
  MENU->DEPTH = 200.0f;
#ifdef __MWERKS__
  MENU->FADE = 4;
  MenuOpen(MENU, PROC_OF(PROC), 0);
#else
  port_menu_open(MENU, process_of(PROC), 0);
#endif
  set_help_line(PROC, "MESS_EDU_SKL_HELP02");
}

// the choice of a unit in the skill screen. y opens its status, x the unit list and b leaves
void EducateSkillsInput(BasesEducateProc *PROC) {
  Unit802BB9C4 *UNIT = RosterSelectedUnit(ROSTER(PROC));
  u32 PRESSED;

  WindowsInput(BASES_LIST_OF(PROC));
  if (UNIT != RosterSelectedUnit(ROSTER(PROC))) {
    UNIT = RosterSelectedUnit(ROSTER(PROC));
    PANEL(PROC)->UNIT = UNIT;
    show_skills_of(SKILLS(PROC), UNIT);
  }
  if (event_has_input()) {
    return;
  }
  PRESSED = pressed_buttons();
  if ((PRESSED & PAD_KEY_A) && UNIT != NULL) {
    MindPickUnitInPlace(&lbl_802F99A8, UNIT);
    ROSTER(PROC)->BRIGHTNESS = 0.5f;
    slide_out(PROC, PANEL(PROC), Pos(OFF_RIGHT, PANEL(PROC)->TOP));
    WindowFadeOut(PROC, SELECT_UNIT(PROC), 0);
    SKILLS(PROC)->HEADER = SKILLS_HEADER_PANEL;
    ProcGoto(PROC_OF(PROC), SKL_AT_MENU);
    SFXPlay("SFX_SYS_SELECT1", 100);
    return;
  }
  if ((PRESSED & PAD_KEY_Y) && UNIT != NULL) {
    BasesOpenStatus(UNIT, PROC_OF(PROC), 0x1000000);
    PROC->W.RESUME_LABEL = SKL_AT_CHOOSE_UNIT;
    ProcGoto(PROC_OF(PROC), EDU_AT_STATUS_CLOSED);
    return;
  }
  if ((PRESSED & PAD_KEY_X) && UNIT != NULL) {
    BasesOpenUnitList(UNIT, PROC_OF(PROC));
    PROC->W.RESUME_LABEL = SKL_AT_CHOOSE_UNIT;
    ProcGoto(PROC_OF(PROC), EDU_AT_UNIT_LIST_CLOSED);
    return;
  }
  if (PRESSED & PAD_KEY_B) {
    ProcGoto(PROC_OF(PROC), SKL_AT_LEAVE);
    SFXPlay("SFX_SYS_CANCEL1", 100);
  }
}

// shows the roster with the unit under the hand and its skills
void EducateSkillsShow(BasesEducateProc *PROC) {
  V8029C298 *UNITS = shown_window(PROC, ROSTER_ID, &PROC->W.WINDOWS[EDU_ROSTER]);
  V8029C298 *WINDOW;

  if (UNITS->TOP != 0x10) {
    slide_in(PROC, UNITS, Pos(UNITS->LEFT, 0x10));
  }
  static_cast<Ctor8017B9D0 *>(UNITS)->SHOW_MARKED = 0;
  UNITS->BRIGHTNESS = 1.0f;
  WINDOW = shown_window(PROC, SUMMARY_ID, &PROC->W.WINDOWS[EDU_PANEL]);
  if (WINDOW->LEFT != 0x148) {
    slide_in(PROC, WINDOW, Pos(0x148, WINDOW->TOP));
  }
  WINDOW = shown_window(PROC, SELECT_UNIT_ID, &PROC->W.WINDOWS[EDU_SELECT_UNIT]);
  if (WindowOpacity(WINDOW) < 1.0f) {
    WindowFadeIn(PROC, WINDOW, 0);
  }
  WINDOW = shown_window(PROC, SKILLS_ID, &PROC->W.WINDOWS[EDU_SKILLS]);
  if (WINDOW->TOP != 0x94) {
    slide(PROC, WINDOW, Pos(WINDOW->LEFT, 0x94));
  }
  static_cast<V8029F56C *>(WINDOW)->HEADER = SKILLS_HEADER_NONE;
  static_cast<V8029F56C *>(WINDOW)->HAS_CURSOR = 0;
  WindowRaise(BASES_LIST_OF(PROC), UNITS);
  set_help_line(PROC, "MESS_EDU_SKL_HELP01");
}
}

// the roster has the player's units and those that are absent, in three columns with four rows
static inline void add_army(Ctor8017B9D0 *UNITS, s32 FACTION) {
#ifdef __MWERKS__
  Unit802BB9C4 *UNIT;
  for (UNIT = (Unit802BB9C4 *)lbl_802D4744[FACTION].first; UNIT != NULL; UNIT = UNIT->NEXT) {
    RosterAddUnit(UNITS, UNIT);
  }
#else
  UNITS->append_group(FACTION);
#endif
}

static inline void set_up_roster(BasesEducateProc *PROC) {
  ROSTER(PROC)->MOVE_TICKS = 8;
  ROSTER(PROC)->MARGIN_Y = 8;
  ROSTER(PROC)->ID = ROSTER_ID;
  ROSTER(PROC)->ROW_HEIGHT = 0x1C;
#ifdef __MWERKS__
  ROSTER(PROC)->set_visible_rows(4);
#else
  ROSTER(PROC)->SHOWN_ROWS = 4;
#endif
  ROSTER(PROC)->COLUMNS = 3;
  add_army(ROSTER(PROC), FACTION_PLAYER);
  add_army(ROSTER(PROC), FACTION_ABSENT);
}

// only units that can still get experience can be picked
static inline void allow_learners(Ctor8017B9D0 *UNITS) {
#ifdef __MWERKS__
  UNITS->ALLOWS = (s32 (*)(void *, void *))EducateCanGetExp;
#else
  UNITS->ALLOWS = [](void *UNIT, void *) { return EducateCanGetExp(static_cast<Unit802BB9C4 *>(UNIT)); };
#endif
  UNITS->ALLOWS_ARGUMENT = 0;
}

struct Tint {
  u8 r, g, b, a;
  Tint(const GXColor &COLOR) { r = COLOR.r; g = COLOR.g; b = COLOR.b; a = COLOR.a; }
};

static inline void set_text_color(V8029C1E0 *WINDOW, const Tint &COLOR) {
  if ((void *)&WINDOW->TEXT_COLOR != (void *)&COLOR) {
    WINDOW->TEXT_COLOR.r = COLOR.r;
    WINDOW->TEXT_COLOR.g = COLOR.g;
    WINDOW->TEXT_COLOR.b = COLOR.b;
    WINDOW->TEXT_COLOR.a = COLOR.a;
  }
}

// "select a unit", which fades in
static inline void make_select_unit(BasesEducateProc *PROC, s16 X) {
  hold(PROC->W.WINDOWS[EDU_SELECT_UNIT], new V8029C1E0(X, 0xA8, lbl_803796D8));
  SELECT_UNIT(PROC)->MOVE_TICKS = 8;
  SELECT_UNIT(PROC)->ID = SELECT_UNIT_ID;
  SELECT_UNIT(PROC)->DRAW_FLAGS |= 0x10;
  set_text_color(SELECT_UNIT(PROC), Tint(*TextColorGet(TEXT_BLACK)));
  SELECT_UNIT(PROC)->OPACITY = 0.0f;
  SELECT_UNIT(PROC)->TEXT = "MESS_OUTFIT_SELECTUNIT";
}

extern "C" {
// makes the windows of the skill screen
void EducateSkillsMakeWindows(BasesEducateProc *PROC) {
  WindowRemove(BASES_LIST_OF(PROC), FIND_WINDOW(PROC, 0x80));
  WindowRemove(BASES_LIST_OF(PROC), FIND_WINDOW(PROC, 0x81));
  hold(PROC->W.WINDOWS[EDU_ROSTER], new Ctor8017B9D0(0x38, 0x10, 0x1F0, 0x90, 0x226));
#ifndef __MWERKS__
  if (ROSTER(PROC) == NULL) return;
#endif
  set_up_roster(PROC);
  add_window(PROC, ROSTER(PROC));

  make_select_unit(PROC, 0x138);
  add_window(PROC, SELECT_UNIT(PROC));

  hold(PROC->W.WINDOWS[EDU_PANEL], new V8029B990(0x148, 0x11C, 0x108, 0x50, 0x1F4, lbl_803796D8));
  PANEL(PROC)->ID = SUMMARY_ID;
  PANEL(PROC)->MOVE_TICKS = 8;
  PANEL(PROC)->DRAW_FLAGS |= 0x10;
  PANEL(PROC)->UNIT = RosterSelectedUnit(ROSTER(PROC));
  add_window(PROC, PANEL(PROC));

  hold(PROC->W.WINDOWS[EDU_SKILLS], new V8029F56C(0x10, 0x94, 0x128, 0xF2, 0x1F4, lbl_803796D8, lbl_803796E0));
  SKILLS(PROC)->ID = SKILLS_ID;
  SKILLS(PROC)->MOVE_TICKS = 8;
  SKILLS(PROC)->DRAW_FLAGS |= 0x10;
  Unit802BB9C4 *UNIT = RosterSelectedUnit(ROSTER(PROC));
  show_skills_of(SKILLS(PROC), UNIT);
  add_window(PROC, SKILLS(PROC));
}
}

static inline void move_to(V8029C298 *WINDOW, const Pos &POSITION) {
  WINDOW->RIGHT = POSITION.x + (s16)(WINDOW->RIGHT - WINDOW->LEFT);
  WINDOW->LEFT = POSITION.x;
  WINDOW->BOTTOM = POSITION.y + (s16)(WINDOW->BOTTOM - WINDOW->TOP);
  WINDOW->TOP = POSITION.y;
}

// puts a new window in a slot and moves it out of the left edge
template<class Window>
static inline void hold_hidden(void *&SLOT, Window *WINDOW) {
  SLOT = WINDOW;
  move_to(static_cast<Window *>(SLOT), Pos(-(s16)(static_cast<Window *>(SLOT)->RIGHT - static_cast<Window *>(SLOT)->LEFT),
    static_cast<Window *>(SLOT)->TOP));
  add_reference(SLOT, WINDOW);
}

static inline void add_amount_title(BasesEducateProc *PROC, s16 TOP, const char *KEY) {
  V8029DD20 *TITLE = new V8029DD20(0, TOP, 0x260, 0x3A, 0x1F4, lbl_803796D8);
  TITLE->ID = AMOUNT_TITLE_ID;
  TITLE->MOVE_TICKS = 8;
  TITLE->MARGIN_LEFT = 0x10;
  TITLE->PLATE = 1;
  TITLE->DRAW_FLAGS |= 0x10;
  TITLE->COLOR = TEXT_BLACK;
  TITLE->ALIGN = LABEL_CENTER;
  set_window_message(TITLE, KEY);
  add_window(PROC, TITLE);
}

static inline void make_amount(BasesEducateProc *PROC) {
  hold(PROC->W.WINDOWS[EDU_AMOUNT], new Ctor801C1AC4(OFF_RIGHT, 0x78, 0x1C2));
  AMOUNT(PROC)->ID = AMOUNT_ID;
  AMOUNT(PROC)->MOVE_TICKS = 8;
  AMOUNT(PROC)->DRAW_FLAGS |= 0x10;
}

extern "C" {
// makes the windows of the experience screen as they were when the unit got experience and was promoted
void EducateExpReopen(BasesEducateProc *PROC) {
  Unit802BB9C4 *UNIT = lbl_802F99A8.UNIT;
  V8029C298 *HELP = FIND_WINDOW(PROC, HELP_LINE_ID);

  if (HELP != NULL) {
    WindowRemove(BASES_LIST_OF(PROC), HELP);
  }
  hold(PROC->W.WINDOWS[EDU_ROSTER], new Ctor8017B9D0(0x38, -0x90, 0x1F0, 0x90, 0x226));
#ifndef __MWERKS__
  if (ROSTER(PROC) == NULL) return;
#endif
  set_up_roster(PROC);
  RosterSelectUnit(ROSTER(PROC), UNIT);
  ROSTER(PROC)->TOP_ROW = lbl_802F99A8.VALUE2;
  allow_learners(ROSTER(PROC));
  ROSTER(PROC)->BRIGHTNESS = 0.5f;

  make_select_unit(PROC, 0x130);

  hold_hidden(PROC->W.WINDOWS[EDU_SUMMARY], new V8029BA44(0x20, 0x98, 0x108, 0x55, 0x1F4, 0x1003C, lbl_803796D8));
  SUMMARY(PROC)->ID = SUMMARY_ID;
  SUMMARY(PROC)->MOVE_TICKS = 8;
  SUMMARY(PROC)->MODEL_LEFT = 1;
  SUMMARY(PROC)->DRAW_FLAGS |= 0x10;
  set_summary_unit(SUMMARY(PROC), RosterSelectedUnit(ROSTER(PROC)));
  ROSTER(PROC)->BRIGHTNESS = DIMMED;

  hold_hidden(PROC->W.WINDOWS[EDU_STATS], new V8029BA14(0x20, 0xF8, 0x108, 0x95, 0x1F4, lbl_803796D8));
  STATS(PROC)->ID = STATS_ID;
  STATS(PROC)->MOVE_TICKS = 8;
  STATS(PROC)->DRAW_FLAGS |= 0x10;
  UnitStatsNoHpSetUnit(STATS(PROC), RosterSelectedUnit(ROSTER(PROC)));
  STATS(PROC)->BRIGHTNESS = DIMMED;

  hold(PROC->W.WINDOWS[EDU_RANKS], new V8029B9B8(OFF_RIGHT, 0x110, 0x110, 0x7D, 0x1F4, lbl_803796D8));
  RANKS(PROC)->ID = RANKS_ID;
  RANKS(PROC)->MOVE_TICKS = 8;
  RANKS(PROC)->DRAW_FLAGS |= 0x10;
  RANKS(PROC)->UNIT = RosterSelectedUnit(ROSTER(PROC));
  RANKS(PROC)->BRIGHTNESS = DIMMED;

  add_amount_title(PROC, TITLE_TOP, "MESS_EDU_EXP_ASSIGN_NOW");
  make_amount(PROC);
  AMOUNT(PROC)->UNIT = UNIT;
  set_help_line(PROC, "MESS_EDU_EXP_HELP04");
}

// whether a unit can get at least one point: it isn't at its last level and there is enough bonus experience
s32 EducateCanGetExp(Unit802BB9C4 *UNIT) {
  s32 BONUS;
  if (!UnitGetExpRoom(UNIT)) {
    return 0;
  }
  BONUS = lbl_8033A708.BEXP;
  return UnitGetExpCost(UNIT, 1) <= BONUS ? 1 : 0;
}

// the experience screen is left
void EducateExpLeave(BasesEducateProc *PROC) {
  WindowRemove(BASES_LIST_OF(PROC), ROSTER(PROC));
  WindowRemove(BASES_LIST_OF(PROC), SUMMARY(PROC));
  WindowRemove(BASES_LIST_OF(PROC), SELECT_UNIT(PROC));
  WindowRemove(BASES_LIST_OF(PROC), STATS(PROC));
  WindowRemove(BASES_LIST_OF(PROC), RANKS(PROC));
  release(PROC->W.WINDOWS[EDU_ROSTER]);
  release(PROC->W.WINDOWS[EDU_SUMMARY]);
  release(PROC->W.WINDOWS[EDU_SELECT_UNIT]);
  release(PROC->W.WINDOWS[EDU_STATS]);
  release(PROC->W.WINDOWS[EDU_RANKS]);
}

// the experience is given and the unit has what came with it: shows it again. it can get more as long as it isn't at its last level
// and there is bonus experience left
void EducateExpGiven(BasesEducateProc *PROC) {
  Unit802BB9C4 *UNIT;
  V8029C298 *UNIT_SUMMARY = SUMMARY(PROC);
  V8029C298 *UNIT_STATS = STATS(PROC);
  V8029C298 *UNIT_RANKS = RANKS(PROC);

  UNIT_SUMMARY->BRIGHTNESS = 1.0f;
  UNIT_STATS->BRIGHTNESS = 1.0f;
  UNIT_RANKS->BRIGHTNESS = 1.0f;
  AMOUNT(PROC)->BRIGHTNESS = 1.0f;
  UNIT = lbl_802F99A8.UNIT;
  add_help_line(BASES_LIST_OF(PROC), 0x5A);
  UnitSetHP(UNIT, UnitGetMaxHP(UNIT));
  AMOUNT(PROC)->EXP = 0;
  if (!(u8)BonusExpCanRaise(AMOUNT(PROC))) {
    V8029C298 *TITLE = FIND_WINDOW(PROC, AMOUNT_TITLE_ID);
    slide_out(PROC, TITLE, Pos(TITLE->LEFT, TITLE_HIDDEN));
    release(PROC->W.WINDOWS[EDU_AMOUNT]);
    SFXPlay("SFX_SYS_CANCEL1", 100);
    ProcGoto(PROC_OF(PROC), EXP_AT_SHOW_UNITS);
    return;
  }
  add_window(PROC, UNIT_SUMMARY);
  slide_in(PROC, UNIT_SUMMARY, Pos(0x20, UNIT_SUMMARY->TOP));
  add_window(PROC, UNIT_STATS);
  slide_in(PROC, UNIT_STATS, Pos(0x20, UNIT_STATS->TOP));
  add_window(PROC, UNIT_RANKS);
  slide_in(PROC, UNIT_RANKS, Pos(0x134, UNIT_RANKS->TOP));
  add_window(PROC, AMOUNT(PROC));
  slide_in(PROC, AMOUNT(PROC), Pos(0x118, AMOUNT(PROC)->TOP), 1);
  WindowRaise(BASES_LIST_OF(PROC), PROC->W.WINDOWS[EDU_AMOUNT]);
}

// the experience bar is through: goes on to the promotion when one is due
void EducateExpPromote(BasesEducateProc *PROC) {
  Unit802BB9C4 *UNIT = lbl_802F99A8.UNIT;
  BattleWriteBack(&lbl_8033AEAC);
  if (lbl_8033AEAC.flagsS & BATTLE_CLASS_CHANGE_DUE) {
    ClassChangeOpenAtExp((sptr)UNIT, PROC);
  }
}

// pays for the experience and gives it to the unit, with the bar and the level up as after a fight
void EducateExpGive(BasesEducateProc *PROC) {
  Glb8033A708 *STATE;
  Unit802BB9C4 *UNIT;
  s32 BONUS;
  Ctor801C1AC4 *WINDOW;
  V8029C298 *HELP;
  s32 EXP;

  set_window_message(FIND_WINDOW(PROC, AMOUNT_TITLE_ID), "MESS_EDU_EXP_ASSIGN_NOW");
  WINDOW = AMOUNT(PROC);
  UNIT = lbl_802F99A8.UNIT;
  STATE = &lbl_8033A708;
  BONUS = STATE->BEXP;
  EXP = WINDOW->EXP;
  STATE->BEXP = BONUS - BonusExpGetCost(WINDOW, EXP);
  BattleGiveExp(&lbl_8033AEAC, (sptr)UNIT, WINDOW->EXP, (sptr)PROC, 0);
  lbl_8033A708.REPO_EXP = 0;
  HELP = FIND_WINDOW(PROC, HELP_LINE_ID);
  if (HELP != NULL) {
    WindowRemove(BASES_LIST_OF(PROC), HELP);
  }
}

// the answer to "add n points"
void EducateExpAnswer(BasesEducateProc *PROC) {
  V8029C298 *UNIT_SUMMARY = SUMMARY(PROC);
  V8029C298 *UNIT_STATS = STATS(PROC);
  V8029C298 *UNIT_RANKS = RANKS(PROC);

  switch (lbl_802F99A8.MODE) {
  case PROMPT_YES:
    slide_out(PROC, UNIT_SUMMARY, Pos(-(s16)(UNIT_SUMMARY->RIGHT - UNIT_SUMMARY->LEFT), UNIT_SUMMARY->TOP), 1);
    slide_out(PROC, UNIT_STATS, Pos(-(s16)(UNIT_STATS->RIGHT - UNIT_STATS->LEFT), UNIT_STATS->TOP));
    slide_out(PROC, UNIT_RANKS, Pos(OFF_RIGHT, UNIT_RANKS->TOP));
    slide_out(PROC, AMOUNT(PROC), Pos(OFF_RIGHT, AMOUNT(PROC)->TOP));
    ProcWake(PROC_OF(PROC));
    break;
  case PROMPT_NO:
    UNIT_SUMMARY->BRIGHTNESS = 1.0f;
    UNIT_STATS->BRIGHTNESS = 1.0f;
    UNIT_RANKS->BRIGHTNESS = 1.0f;
    ProcGoto(PROC_OF(PROC), EXP_AT_SHOW_AMOUNT);
    break;
  }
}

// asks whether to give that much, over the title
void EducateExpAsk(BasesEducateProc *PROC) {
  {
    V8029BA14 *UNIT_STATS = STATS(PROC);
    V8029B9B8 *UNIT_RANKS = RANKS(PROC);
    V8029BA44 *UNIT_SUMMARY = SUMMARY(PROC);
    UNIT_SUMMARY->BRIGHTNESS = DIMMED;
    UNIT_STATS->BRIGHTNESS = DIMMED;
    UNIT_RANKS->BRIGHTNESS = DIMMED;
  }
  open_prompt(PROC, 0, 0, 0x198, 0);
  set_help_line(PROC, "MESS_EDU_EXP_HELP04");
}

// the choice of how much to give, the window itself takes the directions. y opens and closes the help, b goes back to the units
void EducateAmountInput(BasesEducateProc *PROC) {
  V8029DD20 *TITLE = static_cast<V8029DD20 *>(FIND_WINDOW(PROC, AMOUNT_TITLE_ID));
  u32 PRESSED;
  Pos__10 HAND;

  WindowsInput(BASES_LIST_OF(PROC));
  if (event_has_input()) {
    return;
  }
  PRESSED = pressed_buttons();
  if ((PRESSED & PAD_KEY_A) && AMOUNT(PROC)->bonus() && !(u8)HelpIsOpen(&lbl_8033AD68)) {
    MessageSetVariableNumber(0, AMOUNT(PROC)->EXP);
    set_window_message(TITLE, "MESS_EDU_EXP_BONUS_CONFIRM");
    SFXPlay("SFX_SYS_SELECT1", 100);
    ProcWake(PROC_OF(PROC));
    return;
  }
  if ((PRESSED & PAD_KEY_Y) && !(u8)HelpIsOpen(&lbl_8033AD68)) {
    HAND = help_place(AMOUNT(PROC));
    OPEN_HELP(&lbl_8033AD68, PROC_OF(PROC), HAND.x, HAND.y, "MH_EDU_EXP_ASSIGN");
    lbl_8033AD68.FLAGS |= lbl_803770D4;
    return;
  }
  if ((PRESSED & (PAD_KEY_Y | PAD_KEY_B)) && (u8)HelpIsOpen(&lbl_8033AD68)) {
    HelpClose(&lbl_8033AD68);
    return;
  }
  if ((PRESSED & PAD_KEY_B) && !(u8)HelpIsOpen(&lbl_8033AD68)) {
    slide_out(PROC, TITLE, Pos(TITLE->LEFT, TITLE_HIDDEN));
    slide_out(PROC, AMOUNT(PROC), Pos(OFF_RIGHT, AMOUNT(PROC)->TOP), 1);
    release(PROC->W.WINDOWS[EDU_AMOUNT]);
    SFXPlay("SFX_SYS_CANCEL1", 100);
    ProcGoto(PROC_OF(PROC), EXP_AT_SHOW_UNITS);
  }
}

// shows the title and the window for the amount
void EducateAmountShow(BasesEducateProc *PROC) {
  V8029DD20 *TITLE = static_cast<V8029DD20 *>(FIND_WINDOW(PROC, AMOUNT_TITLE_ID));
  Ctor801C1AC4 *WINDOW;

  if (TITLE->TOP < TITLE_TOP) {
    slide_in(PROC, TITLE, Pos(TITLE->LEFT, TITLE_TOP));
  }
  TITLE->ALIGN = LABEL_CENTER;
  set_window_message(TITLE, "MESS_EDU_EXP_HELP01");
  WINDOW = AMOUNT(PROC);
  if (WINDOW->LEFT != 0x118) {
    slide_in(PROC, WINDOW, Pos(0x118, WINDOW->TOP));
  }
  WindowRaise(BASES_LIST_OF(PROC), PROC->W.WINDOWS[EDU_AMOUNT]);
  set_help_line(PROC, "MESS_EDU_EXP_HELP03");
}

// makes the window for the amount, 0 at first
void EducateAmountOpen(BasesEducateProc *PROC) {
  add_amount_title(PROC, TITLE_HIDDEN, "MESS_EDU_EXP_HELP01");
  make_amount(PROC);
  AMOUNT(PROC)->UNIT = lbl_802F99A8.UNIT;
  add_window(PROC, AMOUNT(PROC));
  WindowRaise(BASES_LIST_OF(PROC), AMOUNT(PROC));
}

// the choice of a unit in the experience screen. y opens its status, x the unit list and b leaves
void EducateExpInput(BasesEducateProc *PROC) {
  Unit802BB9C4 *UNIT = RosterSelectedUnit(ROSTER(PROC));
  u32 PRESSED;
  s32 BONUS;
  Pos__10 HAND;
  Pos__10 HAND2;

  WindowsInput(BASES_LIST_OF(PROC));
  if (UNIT != RosterSelectedUnit(ROSTER(PROC))) {
    UNIT = RosterSelectedUnit(ROSTER(PROC));
    set_summary_unit(SUMMARY(PROC), UNIT);
    UnitStatsNoHpSetUnit(STATS(PROC), UNIT);
    RANKS(PROC)->UNIT = UNIT;
  }
  if (event_has_input()) {
    return;
  }
  PRESSED = pressed_buttons();
  if ((PRESSED & PAD_KEY_A) && UNIT != NULL) {
    if (!UnitGetExpRoom(UNIT)) {
      HAND = help_place(ROSTER(PROC));
      PopupHelpOpen("MH_EDU_EXP_LIMIT_NG", PROC, HAND.x, HAND.y);
      return;
    }
    BONUS = lbl_8033A708.BEXP;
    if (BONUS < UnitGetExpCost(UNIT, 1)) {
      HAND2 = help_place(ROSTER(PROC));
      PopupHelpOpen("MH_EDU_EXP_BONUS_NG", PROC, HAND2.x, HAND2.y);
      return;
    }
    MindPickUnitInPlace(&lbl_802F99A8, UNIT);
    // the roster comes back scrolled as it was, also after a promotion
    lbl_802F99A8.VALUE2 = ROSTER(PROC)->TOP_ROW;
    ROSTER(PROC)->BRIGHTNESS = 0.5f;
    slide_out(PROC, ROSTER(PROC), Pos(ROSTER(PROC)->LEFT, -(s16)(ROSTER(PROC)->BOTTOM - ROSTER(PROC)->TOP)));
    WindowFadeOut(PROC, SELECT_UNIT(PROC), 0);
    ProcGoto(PROC_OF(PROC), EXP_AT_MAKE_AMOUNT);
    SFXPlay("SFX_SYS_SELECT1", 100);
    return;
  }
  if ((PRESSED & PAD_KEY_Y) && UNIT != NULL) {
    BasesOpenStatus(UNIT, PROC_OF(PROC), 0x1000000);
    PROC->W.RESUME_LABEL = EXP_AT_CHOOSE_UNIT;
    ProcGoto(PROC_OF(PROC), EDU_AT_STATUS_CLOSED);
    return;
  }
  if ((PRESSED & PAD_KEY_X) && UNIT != NULL) {
    BasesOpenUnitList(UNIT, PROC_OF(PROC));
    PROC->W.RESUME_LABEL = EXP_AT_CHOOSE_UNIT;
    ProcGoto(PROC_OF(PROC), EDU_AT_UNIT_LIST_CLOSED);
    return;
  }
  if (PRESSED & PAD_KEY_B) {
    ProcGoto(PROC_OF(PROC), EXP_AT_LEAVE);
    SFXPlay("SFX_SYS_CANCEL1", 100);
  }
}

// shows the roster and all about the unit under the hand
void EducateExpShow(BasesEducateProc *PROC) {
  Ctor8017B9D0 *UNITS = static_cast<Ctor8017B9D0 *>(shown_window(PROC, ROSTER_ID, &PROC->W.WINDOWS[EDU_ROSTER]));
  V8029BA44 *UNIT_SUMMARY;
  V8029C298 *WINDOW;

  if (UNITS->TOP != 0x10) {
    slide_in(PROC, UNITS, Pos(UNITS->LEFT, 0x10));
  }
  UNITS->SHOW_MARKED = 0;
  UNITS->BRIGHTNESS = 1.0f;
  UNIT_SUMMARY = static_cast<V8029BA44 *>(shown_window(PROC, SUMMARY_ID, &PROC->W.WINDOWS[EDU_SUMMARY]));
  UNIT_SUMMARY->SHOWS = SUMMARY_MODEL | SUMMARY_CLASS | SUMMARY_LEVEL | SUMMARY_EXP | SUMMARY_HP;
  UNIT_SUMMARY->V8();
  if (UNIT_SUMMARY->LEFT != 0x20) {
    slide_in(PROC, UNIT_SUMMARY, Pos(0x20, UNIT_SUMMARY->TOP));
  }
  WINDOW = shown_window(PROC, SELECT_UNIT_ID, &PROC->W.WINDOWS[EDU_SELECT_UNIT]);
  if (WindowOpacity(WINDOW) < 1.0f) {
    WindowFadeIn(PROC, WINDOW, 0);
  }
  WINDOW = shown_window(PROC, STATS_ID, &PROC->W.WINDOWS[EDU_STATS]);
  if (WINDOW->LEFT != 0x20) {
    slide_in(PROC, WINDOW, Pos(0x20, WINDOW->TOP));
  }
  WINDOW = shown_window(PROC, RANKS_ID, &PROC->W.WINDOWS[EDU_RANKS]);
  if (WINDOW->LEFT != 0x134) {
    slide_in(PROC, WINDOW, Pos(0x134, WINDOW->TOP));
  }
  WindowRaise(BASES_LIST_OF(PROC), UNITS);
  set_help_line(PROC, "MESS_EDU_EXP_HELP02");
}

// makes the windows of the experience screen
void EducateExpMakeWindows(BasesEducateProc *PROC) {
  WindowRemove(BASES_LIST_OF(PROC), FIND_WINDOW(PROC, 0x80));
  WindowRemove(BASES_LIST_OF(PROC), FIND_WINDOW(PROC, 0x81));
  hold(PROC->W.WINDOWS[EDU_ROSTER], new Ctor8017B9D0(0x38, 0x10, 0x1F0, 0x90, 0x226));
#ifndef __MWERKS__
  if (ROSTER(PROC) == NULL) return;
#endif
  set_up_roster(PROC);
  allow_learners(ROSTER(PROC));
  add_window(PROC, ROSTER(PROC));

  make_select_unit(PROC, 0x130);
  add_window(PROC, SELECT_UNIT(PROC));

  hold(PROC->W.WINDOWS[EDU_SUMMARY], new V8029BA44(0x20, 0x98, 0x108, 0x55, 0x1F4, 0x1003C, lbl_803796D8));
  SUMMARY(PROC)->ID = SUMMARY_ID;
  SUMMARY(PROC)->MOVE_TICKS = 8;
  SUMMARY(PROC)->MODEL_LEFT = 1;
  SUMMARY(PROC)->DRAW_FLAGS |= 0x10;
  set_summary_unit(SUMMARY(PROC), RosterSelectedUnit(ROSTER(PROC)));
  add_window(PROC, SUMMARY(PROC));

  hold(PROC->W.WINDOWS[EDU_STATS], new V8029BA14(0x20, 0xF8, 0x108, 0x95, 0x1F4, lbl_803796D8));
  STATS(PROC)->ID = STATS_ID;
  STATS(PROC)->MOVE_TICKS = 8;
  STATS(PROC)->DRAW_FLAGS |= 0x10;
  UnitStatsNoHpSetUnit(STATS(PROC), RosterSelectedUnit(ROSTER(PROC)));
  add_window(PROC, STATS(PROC));

  hold(PROC->W.WINDOWS[EDU_RANKS], new V8029B9B8(0x134, 0x110, 0x110, 0x7D, 0x1F4, lbl_803796D8));
  RANKS(PROC)->ID = RANKS_ID;
  RANKS(PROC)->MOVE_TICKS = 8;
  RANKS(PROC)->DRAW_FLAGS |= 0x10;
  RANKS(PROC)->UNIT = RosterSelectedUnit(ROSTER(PROC));
  add_window(PROC, RANKS(PROC));
  WindowRaise(BASES_LIST_OF(PROC), ROSTER(PROC));
}

BasesEducateProc *EducateDestroy(BasesEducateProc *PROC, s16 FLAGS);

// the end of the process
void EducateEnd(BasesEducateProc *PROC) {
#ifdef __MWERKS__
  ((VSlots1Pad *)PROC)->v0(-1);
#else
  // slot 0 of the process table lbl_802A1FA0 is EducateDestroy, a host process has no table at 0x40
  EducateDestroy(PROC, -1);
#endif
}

// the destructor of the work area: lets go of all windows. FLAGS above 0 frees the block too, which no process does
BasesEducateProc *EducateDestroy(BasesEducateProc *PROC, s16 FLAGS) {
  if (PROC != NULL) {
    PROC->W.VTABLE = STATIC_VTABLE(lbl_802A1FA0);
    release(PROC->W.WINDOWS[EDU_ROSTER]);
    release(PROC->W.WINDOWS[EDU_SUMMARY]);
    release(PROC->W.WINDOWS[EDU_SELECT_UNIT]);
    release(PROC->W.WINDOWS[EDU_STATS]);
    release(PROC->W.WINDOWS[EDU_RANKS]);
    release(PROC->W.WINDOWS[EDU_AMOUNT]);
    release(PROC->W.WINDOWS[EDU_SKILLS]);
    release(PROC->W.WINDOWS[EDU_PANEL]);
    release(PROC->W.WINDOWS[EDU_LEARNABLE]);
    release(PROC->W.WINDOWS[EDU_SCROLL]);
#ifdef __MWERKS__
    WindowListDestroy((struct ElemListObj *)PROC, 0);
#else
    port_bases_release(PROC, 0);
#endif
    if (FLAGS > 0) {
      __dl__FPv(PROC);
    }
  }
  return PROC;
}

// adds the line at the bottom. the screens put their own words there
void EducateMakeHelpLine(BasesEducateProc *PROC) {
  add_help_line(BASES_LIST_OF(PROC), 0x5A);
  set_help_line(PROC, "MESS_EDU_HELP00");
}
}

static inline void init_work(BasesEducateProc *PROC) {
  WindowListInit(BASES_LIST_OF(PROC));
  PROC->W.VTABLE = STATIC_VTABLE(lbl_802A1FA0);
  PROC->W.WINDOWS[EDU_ROSTER] = NULL;
  PROC->W.WINDOWS[EDU_SUMMARY] = NULL;
  PROC->W.WINDOWS[EDU_SELECT_UNIT] = NULL;
  PROC->W.WINDOWS[EDU_STATS] = NULL;
  PROC->W.WINDOWS[EDU_RANKS] = NULL;
  PROC->W.WINDOWS[EDU_AMOUNT] = NULL;
  PROC->W.WINDOWS[EDU_SKILLS] = NULL;
  PROC->W.WINDOWS[EDU_PANEL] = NULL;
  PROC->W.WINDOWS[EDU_LEARNABLE] = NULL;
  PROC->W.WINDOWS[EDU_SCROLL] = NULL;
  lbl_80376524 = 0x80;
}

extern "C" {
// opens the experience screen again where it was before the promotion of lbl_802F99A8.UNIT
BasesEducateProc *EducateReopenAfterPromotion(Proc802B0BB8 *PARENT) {
  BasesEducateProc *PROC;
  lbl_802F99A8.MODE = 0x80;
  PROC = PROC_VIEW_OF(BasesEducateProc, ProcStartBlocking(EducateScript, PARENT));
  if (PROC != NULL) {
    init_work(PROC);
  }
  ProcGoto(PROC_OF(PROC), EXP_AT_REOPEN);
  return PROC;
}

// opens one of the two screens, MODE of lbl_802F99A8 is 0x80 for the experience and 0x81 for the skills
BasesEducateProc *EducateOpen(Proc802B0BB8 *PARENT) {
  BasesEducateProc *PROC = PROC_VIEW_OF(BasesEducateProc, ProcStartBlocking(EducateScript, PARENT));
  if (PROC != NULL) {
    init_work(PROC);
  }
  return PROC;
}

// "remove" in the menu: its name, its help, whether it can be picked and what it does
char *SkillRemoveLabel(void) {
  return MessageGet("MMM_DROP_SKL");
}

char *SkillRemoveHelp(void) {
  return "MH_BGETOFFSKILL";
}

u8 SkillRemoveState(void) {
  u32 REMOVABLE = BaseSkillListCountRemovable((Rec8017D710 *)FIND_WINDOW((BasesEducateProc *)ProcFind(EducateScript), SKILLS_ID));
  s32 STATE = MENU_ITEM_GREY;
  if (REMOVABLE != 0) {
    STATE = MENU_ITEM_NORMAL;
  }
  return STATE;
}

s32 SkillRemovePick(struct Item802A1FAC *MODEL, MenuProc *MENU, MenuItemProc *ITEM) {
  if (ITEM->W.STATE == MENU_ITEM_GREY) {
    POPUP_HELP(MENU->W.X + ITEM->W.X, MENU->W.Y + ITEM->W.Y, "MH_EDU_SKL_GETOFF_NG", MENU);
    return 0;
  }
  lbl_802F99A8.MODE = SKILL_MENU_REMOVE;
  return MENU_CLOSE | MENU_SOUND_SELECT;
}

// "assign" the same way
char *SkillAssignLabel(void) {
  return MessageGet("MMM_GET_SKL");
}

char *SkillAssignHelp(void) {
  return "MH_BGETONSKILL";
}

s32 SkillAssignState(Item802A1FFC *MODEL) {
  Unit802BB9C4 *UNIT;
  u8 FOUND;
  u8 CAPACITY;
  s32 i;
  Tbl80375488 *SKILL;
  void *PROC;

  MODEL->REASON = 0;
  PROC = ProcFind(EducateScript);
  UNIT = lbl_802F99A8.UNIT;
  if (BaseSkillListCountOwn(FIND_WINDOW((BasesEducateProc *)PROC, SKILLS_ID)) >= SKILL_SLOTS) {
    MODEL->REASON = ASSIGN_FULL;
    return MENU_ITEM_GREY;
  }
  CAPACITY = UNIT->CLASS->CAPACITY;
  if (CAPACITY <= UnitGetTakenCapacity(UNIT)) {
    MODEL->REASON = ASSIGN_NO_CAPACITY;
    return MENU_ITEM_GREY;
  }
  FOUND = 0;
  for (i = 0; i < SKILL_COUNT; i++) {
    SKILL = (Tbl80375488 *)SkillGet(i);
    if (SKILL->ICON != 0 && (u8)SkillCanLearn(SKILL, UNIT)) {
      FOUND = 1;
      break;
    }
  }
  if (!FOUND) {
    MODEL->REASON = ASSIGN_NONE_LEFT;
    return MENU_ITEM_GREY;
  }
  return MENU_ITEM_NORMAL;
}

s32 SkillAssignPick(Item802A1FFC *MODEL, MenuProc *MENU, MenuItemProc *ITEM) {
  f32 X;
  f32 Y;

  if (ITEM->W.STATE == MENU_ITEM_GREY) {
    X = MENU->W.X + ITEM->W.X;
    Y = MENU->W.Y + ITEM->W.Y;
    switch (MODEL->REASON) {
    case ASSIGN_FULL:
      PopupHelpOpen("MH_EDU_SKL_SKILLNUM_NG", MENU, X, Y);
      break;
    case ASSIGN_NO_CAPACITY:
      PopupHelpOpen("MH_EDU_SKL_CAPACITY_NG", MENU, X, Y);
      break;
    case ASSIGN_NONE_LEFT:
      PopupHelpOpen("MH_EDU_SKL_NODSKILL_NG", MENU, X, Y);
      break;
    }
    return 0;
  }
  lbl_802F99A8.MODE = SKILL_MENU_ASSIGN;
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
}

#ifdef __MWERKS__
extern "C" void __ct__12Ctor801C189CFRC3PosRC3Possll();
// the constructor of the list of skills to learn
extern "C" EducationItemList *LearnableListConstruct(EducationItemList *LIST, s32 X, s32 Y, s32 HEIGHT, s32 LAYER) {
  (*(void (*)(EducationItemList *, const Pos &, const Pos &, s32))&__ct__12Ctor801C189CFRC3PosRC3Possll)(LIST, Pos(X, Y), Pos(0x108, HEIGHT), LAYER);
  *(void **)LIST = lbl_8029B8A8;
  LIST->UNIT = 0;
  LIST->V8();
  return LIST;
}

// callers pass three arguments, the last two only hold the place of the window
Ctor801C189C::Ctor801C189C(const Pos &POSITION, const Pos &SIZE, s16 LAYER, s32 X, s32 Y)
  : V8029C270(X = POSITION.x, Y = POSITION.y, SIZE, LAYER, lbl_803796D8),
#else
char *Item802A1FFC::v1() { return SkillAssignLabel(); }
char *Item802A1FFC::v2() { return SkillAssignHelp(); }
s32 Item802A1FFC::v6() { return SkillAssignState(this); }
s32 Item802A1FFC::v9(MenuProc *MENU, MenuItemProc *ITEM) { return SkillAssignPick(this, MENU, ITEM); }
char *Item802A1FAC::v1() { return SkillRemoveLabel(); }
char *Item802A1FAC::v2() { return SkillRemoveHelp(); }
s32 Item802A1FAC::v6() { return SkillRemoveState(); }
s32 Item802A1FAC::v9(MenuProc *MENU, MenuItemProc *ITEM) { return SkillRemovePick(this, MENU, ITEM); }

EducationItemList::EducationItemList(s16 X, s16 Y, s16 HEIGHT, s16 LAYER)
  : Ctor801C189C(CtorSize{X, Y}, CtorSize{0x108, HEIGHT}, LAYER), UNIT(NULL) {
  V8();
}

Ctor801C189C::~Ctor801C189C() {}

void Ctor801C189C::V8() {
  CLIENT_LEFT = 2;
  CLIENT_TOP = 0xC;
  CLIENT_RIGHT = (s16)(RIGHT - LEFT) - CLIENT_LEFT;
  CLIENT_BOTTOM = (s16)(BOTTOM - TOP) - CLIENT_TOP;
  const s16 WIDTH = CLIENT_RIGHT - CLIENT_LEFT;
  const s16 HEIGHT = CLIENT_BOTTOM - CLIENT_TOP;
  UP_ARROW.set_position(WIDTH >> 1, 0, 0);
  DOWN_ARROW.set_position(WIDTH >> 1, HEIGHT, 0);
  SCROLLBAR = replace_window_scrollbar(*this, SCROLLBAR, WIDTH - 0xB, HEIGHT, 1);
}

Ctor801C189C::Ctor801C189C(const CtorSize &POSITION, const CtorSize &SIZE, s16 LAYER)
  : V8029C270(POSITION.x, POSITION.y, SIZE, LAYER, lbl_803796D8),
#endif
    SCROLLBAR(0), SHOW_CURSOR(1), SELECTED(0), CURSOR_X(-1), CURSOR_Y(-1), TOP_ROW(0), COLUMNS(1), SLIDE(lbl_803796E0),
    MARGIN_X(0x18), MARGIN_Y(0), ALLOWS(0), UP_ARROW(2, lbl_803796D8, lbl_803796E0), DOWN_ARROW(3, lbl_803796D8, lbl_803796E0) {
  V8();
}

#ifndef __MWERKS__
Ctor801C1AC4::~Ctor801C1AC4() = default;

void Ctor801C1AC4::V8() {
  const s16 WIDTH = RIGHT - LEFT;
  const s16 HEIGHT = BOTTOM - TOP;
  const f32 CENTER = 0.666666687f * HEIGHT;
  CLIENT_LEFT = 3;
  CLIENT_TOP = 5;
  CLIENT_RIGHT = WIDTH - CLIENT_LEFT;
  CLIENT_BOTTOM = HEIGHT - CLIENT_TOP;
  UP_ARROW.set_position(WIDTH >> 2, (s16)(CENTER - 38.0f), 0);
  DOWN_ARROW.set_position(WIDTH >> 2, (s16)(CENTER + 28.0f), 0);
}
#endif

// the window for the amount, it starts at 0
Ctor801C1AC4::Ctor801C1AC4(s16 X, s16 Y, s16 LAYER)
  : V8029C298(X, Y, 0x130, 0x90, LAYER, lbl_803796D8), EXP_LEFT(lbl_8033A708.BEXP), EXP(0), UNIT(0),
    UP_ARROW(2, lbl_803796D8, lbl_803796E0), DOWN_ARROW(3, lbl_803796D8, lbl_803796E0) {
  V8();
}

extern "C" {

PORT_SECTION(".data") void *SkillMenuItems[3] = {(void *)&SkillAssignItem, (void *)&SkillRemoveItem, 0};

PORT_SECTION(".data") ProcWord EducateScript[150] = {
  0x00002003, (ProcWord)"BasesEducateProc",
  0x00002004, (ProcWord)&EducateEnd,
  0x0000100A,
  0x00012103, 0x00000000,
  0x00002005, (ProcWord)&WindowsDraw,
  0x00001001,
  0x0000200F, (ProcWord)&EducateMakeHelpLine,
  0x001F1201,
#ifdef __MWERKS__
  // rule: bytes the script word is a packed command that dtk relocated against a function, mwcc needs the symbol form
  (ProcWord)((char *)&FontsLoad + 0x20),
#else
  0x80011200,
#endif
  0x810D1200,
  0x54911001,
  // EXP_AT_START
  0x00011001,
  0x00022103, 0x000000C8,
  // EXP_AT_MAKE_WINDOWS
  0x00021001,
  0x0000200F, (ProcWord)&EducateExpMakeWindows,
  // EXP_AT_SHOW_UNITS
  0x00031001,
  0x0000200F, (ProcWord)&EducateExpShow,
  // EXP_AT_CHOOSE_UNIT
  0x00041001,
  0x0000201A, (ProcWord)&EducateExpInput,
  // EXP_AT_MAKE_AMOUNT
  0x00051001,
  0x0000200F, (ProcWord)&EducateAmountOpen,
  // EXP_AT_SHOW_AMOUNT
  0x00061001,
  0x0000200F, (ProcWord)&EducateAmountShow,
  // EXP_AT_CHOOSE_AMOUNT
  0x00071001,
  0x0000201A, (ProcWord)&EducateAmountInput,
  // EXP_AT_ASK
  0x00081001,
  0x0000200F, (ProcWord)&EducateExpAsk,
  0x0000201A, (ProcWord)&EducateExpAnswer,
  // EXP_AT_GIVE
  0x00091001,
  0x0000200F, (ProcWord)&EducateExpGive,
  0x0000200F, (ProcWord)&EducateExpPromote,
  // EXP_AT_GIVEN
  0x000A1001,
  0x0000200F, (ProcWord)&EducateExpGiven,
  0x0006100C,
  // EXP_AT_LEAVE
  0x000C1001,
  0x00001104,
  0x00032102, 0x000000C8,
  0x00001104,
  0x0000200F, (ProcWord)&EducateExpLeave,
  0x001F100C,
  // EXP_AT_REOPEN
  0x000B1001,
  0x00002005, (ProcWord)&WindowsDraw,
  0x00022103, 0x000000C8,
  0x0000200F, (ProcWord)&EducateMakeHelpLine,
  0x0000200F, (ProcWord)&EducateExpReopen,
  0x000A100C,
  // SKL_AT_START
  0x000D1001,
  0x00022103, 0x000000C8,
  // SKL_AT_MAKE_WINDOWS
  0x000E1001,
  0x0000200F, (ProcWord)&EducateSkillsMakeWindows,
  // SKL_AT_SHOW_UNITS
  0x000F1001,
  0x0000200F, (ProcWord)&EducateSkillsShow,
  // SKL_AT_CHOOSE_UNIT
  0x00101001,
  0x0000201A, (ProcWord)&EducateSkillsInput,
  // SKL_AT_MENU
  0x00111001,
  0x0000200F, (ProcWord)&EducateSkillMenuOpen,
  0x00001104,
  0x000F1201,
  0x82121200,
  0x83171200,
  0x54911001,
  // SKL_AT_MAKE_LEARNABLE
  0x00121001,
  0x0000200F, (ProcWord)&EducateLearnOpen,
  // SKL_AT_SHOW_LEARNABLE
  0x00131001,
  0x0000200F, (ProcWord)&EducateLearnShow,
  // SKL_AT_CHOOSE_LEARNABLE
  0x00141001,
  0x0000201A, (ProcWord)&EducateLearnInput,
  // SKL_AT_ASK_LEARN
  0x00151001,
  0x0000200F, (ProcWord)&EducateLearnAsk,
  0x0000201A, (ProcWord)&EducateLearnAnswer,
  // SKL_AT_LEARN
  0x00161001,
  0x0000200F, (ProcWord)&EducateLearn,
  0x0000200F, (ProcWord)&EducateLearnDone,
  0x0013100C,
  // SKL_AT_START_REMOVE
  0x00171001,
  0x0000200F, (ProcWord)&EducateRemoveOpen,
  // SKL_AT_SHOW_REMOVE
  0x00181001,
  0x0000200F, (ProcWord)&EducateRemoveShow,
  // SKL_AT_CHOOSE_REMOVE
  0x00191001,
  0x0000201A, (ProcWord)&EducateRemoveInput,
  // SKL_AT_ASK_REMOVE
  0x001A1001,
  0x0000200F, (ProcWord)&EducateRemoveAsk,
  0x0000201A, (ProcWord)&EducateRemoveAnswer,
  // SKL_AT_REMOVE
  0x001B1001,
  0x0000200F, (ProcWord)&EducateRemove,
  0x0000200F, (ProcWord)&EducateRemoveDone,
  0x0018100C,
  // SKL_AT_LEAVE
  0x001C1001,
  0x00001104,
  0x00032102, 0x000000C8,
  0x00001104,
  0x0000200F, (ProcWord)&EducateSkillsLeave,
  0x001F100C,
  // EDU_AT_STATUS_CLOSED
  0x001D1001,
  0x0000200F, (ProcWord)&EducateStatusClosed,
  0x00001104,
  0x0000200F, (ProcWord)&EducateResume,
  0x001D100C,
  // EDU_AT_UNIT_LIST_CLOSED
  0x001E1001,
  0x0000200F, (ProcWord)&EducateUnitListClosed,
  0x001E100C,
  // EDU_AT_END
  0x001F1001,
  0x00000000,
};
}
