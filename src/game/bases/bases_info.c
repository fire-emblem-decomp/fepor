#include "m2c/m2c_prelude.h"
#include "game/event/event_pad.h"
#include "game/bases/bases_work.h"
#include "game/window_and_item_vtbl.h"
#include "game/visitor_and_preview_vtbl.h"
#include "game/native_vtbl.h"
#include "game/menu/ref_window_vtbl.h"
#include "game/system/proc_record.h"
#include "game/system/pad_record.h"
#include "game/map/mind_record.h"
#include "game/menu/help_window_record.h"
#include "game/game_new.h"
#include "game/menu/prompt_menu.h"
#include "game/sound/sound_slots.h"
#include "game/text/text_colors.h"
#include "game/proto/text_functions.h"
#include "game/proto/menu_functions.h"
#include "game/proto/menu_functions_apart.h"
#include "game/proto/window_list_destroy.h"
#include "game/proto/proc.h"
#include "game/proto/menu.h"
#include "game/proto/event_runner.h"
#include "game/proto/tex_db.h"
#include "game/proto/sound_manager.h"
#include "game/proto/help_window.h"
#include "game/proto/bases_main.h"
#include "game/proto/outfit.h"
#include "game/proto/bases_info.h"
#include "game/proto/window_find.h"
#include "game/system/game_settings.h"
#pragma cplusplus on
#include "game/bases/add_help_line.h"
#include "game/bases/bases_help_window.h"
#include "game/bases/info_list_window.h"
#include "game/menu/menu_prompts.h"
#include "game/proto/bases_info_list.h"
#include "game/menu/ui_constructors.h"
#include "game/vslots.h"
#include "game/proto/menu_functions.h"
#include "game/proto/menu_functions_apart.h"
#include "game/proto/window_list_destroy.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off

// "info" in the base (BasesInfomationProc): the list of the base conversations, bases_info_list.c has the list itself

// the strings of the file and those before it, in the original's order. the function itself is stripped
static void tu_pool_strings(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "\202\310\202\265";
  P[5] = "\203v\203\214\203C\203\204\201[";
  P[6] = "\202b\202o";
  P[7] = "BasesInfomationProc";
  P[8] = "MESS_INFO_CONFIRM";
  P[9] = "MESS_INFO_HELP02";
  P[10] = "MH_INFO_TALKED_NG";
  P[11] = "SFX_SYS_SELECT1";
  P[12] = "SFX_SYS_CANCEL1";
  P[13] = "MESS_INFO_ASK_WHOM";
  P[14] = "MESS_INFO_HELP01";
  P[15] = "";
  P[16] = "basic_string::length error.  Resizing out of range\012";
  P[17] = "Memory allocation failure";
}

typedef enum InformationWindowId {
  INFO_TITLE_ID = 0x80,
  INFO_LIST_ID
} InformationWindowId;

// the labels of the script InfoScript
typedef enum InformationLabel {
  INFO_AT_MAKE_LIST = 1,
  INFO_AT_CHOOSE,
  INFO_AT_ASK,
  INFO_AT_TALK,
  INFO_AT_LEAVE,
  INFO_AT_END
} InformationLabel;

typedef struct BasesInformationWork {
  BasesListWork CHILDREN;
  void **DISPATCH;
} BasesInformationWork;

PROC_VIEW(BasesInformationProc, BasesInformationWork)
PORT_LAYOUT(BasesInformationLayout, PORT_OFFSET(BasesInformationProc, W.DISPATCH) == 0x40)

extern "C" {
// 1.0f and 0.0f
extern const f32 lbl_80379718;
extern const f32 lbl_8037971C;
extern ProcWord InfoScript[];
extern void *lbl_802A2114[];
void WindowsDraw(BasesListProc *PROC);
#ifdef PORT_GAME_SDK
u32 strlen(const char *TEXT);
#endif
#ifdef __MWERKS__
void *__nw__FUl(u32 SIZE);
void __dl__FPv(void *BLOCK);
#endif
}

#define FIND_LIST(PROC) static_cast<Ctor801C41B4 *>(WindowFind(PROC, INFO_LIST_ID, 0))
#define FIND_TITLE(PROC) static_cast<V8029DD20 *>(WindowFind(PROC, INFO_TITLE_ID, 0))

static inline void set_help_line(BasesListProc *PROC, const char *KEY) {
  V8029C298 *HELP = WindowFind(PROC, HELP_LINE_ID, 0);
  if (HELP != NULL) {
    set_window_message(HELP, KEY);
  }
}

#pragma force_active on
extern "C" {
// back from a conversation. the script ends when none is left
void InfoTalkEnded(BasesListProc *PROC) {
  Ctor801C41B4 *LIST = FIND_LIST(PROC);
  // the parent process is a bases rect process
  BasesPictureGo(PROC_VIEW_OF(BasesRectProc, PROC_OF(PROC)->PARENT));
  AllWindowsShow();
  if (LIST->ENTRIES.COUNT == 0) {
    ProcGoto(PROC_OF(PROC), INFO_AT_END);
  }
  SoundFadeTo((u8 *)BGM_SLOTS, 100, 750);
}

// runs the conversation, over a black screen and with the music lower
void InfoTalk(BasesListProc *PROC) {
  Ctor801C41B4 *LIST = FIND_LIST(PROC);
  // the parent process is a bases rect process
  BasesPictureStop(PROC_VIEW_OF(BasesRectProc, PROC_OF(PROC)->PARENT));
  AllWindowsHide();
  SoundFadeTo((u8 *)BGM_SLOTS, 70, 750);
  EventRunBaseTalk(InfoListSelected(LIST), (sptr)PROC);
}

// the answer to "speak to them"
void InfoAnswer(Proc802B0BB8 *PROC) {
  switch (lbl_802F99A8.MODE) {
  case PROMPT_NO:
    break;
  case PROMPT_YES:
    ProcGoto(PROC, INFO_AT_TALK);
    break;
  }
}

void InfoAsk(BasesListProc *PROC) {
  V8029DD20 *TITLE;
  Ctor801C41B4 *LIST;
#ifdef __MWERKS__
  Menu8028E500 *MENU;
  s32 i;
  Item8029BBF4 *ITEM;
#endif

  LIST = FIND_LIST(PROC);
  TITLE = FIND_TITLE(PROC);
  MessageSetVariable(0, InfoListSelectedName(LIST));
  set_window_message(TITLE, "MESS_INFO_CONFIRM");
  TITLE->ALIGN = LABEL_LEFT;
#ifdef __MWERKS__
  port_open_base_prompt(PROC_OF(PROC), 0x198, MENU, i, ITEM);
#else
  port_open_base_prompt(PROC_OF(PROC), 0x198);
#endif
  // the id of the message goes through MessageGet twice, the text has no message of its own and comes back as it is
  set_help_line(PROC, MessageGet("MESS_INFO_HELP02"));
}
}

static inline void get_help_place(const Ctor801C41B4 *LIST, InformationSelectionPoint &PLACE) {
#ifdef __MWERKS__
  PLACE = LIST->V9();
#else
  const CtorSize POSITION = LIST->V9();
  PLACE.v[0] = POSITION.x;
  PLACE.v[1] = POSITION.y;
#endif
}

extern "C" {
// the choice of a conversation. one that was heard can't be picked again. y opens and closes the help, b leaves
void InfoInput(BasesListProc *PROC) {
  Ctor801C41B4 *LIST;
  s32 INDEX;
  u32 HELD;
  u32 PRESSED;

  LIST = FIND_LIST(PROC);
  INDEX = InfoListSelected(LIST);
  WindowsInput(PROC);
  // an open help follows the hand
  if (INDEX != InfoListSelected(LIST)) {
    InfoListSelected(LIST);
    if ((u8)HelpIsOpen(&lbl_8033AD68)) {
      InformationSelectionPoint HAND;
      get_help_place(LIST, HAND);
      HelpGoToText(&lbl_8033AD68, (u8 *)InfoListGetHelp(LIST), HAND.v[0], HAND.v[1]);
    }
  }
  if (event_has_input()) {
    return;
  }
  HELD = PLAYER_PAD->held;
  PRESSED = HELD & (PLAYER_PAD->prev ^ HELD);
  if ((PRESSED & PAD_KEY_A) && !(u8)HelpIsOpen(&lbl_8033AD68)) {
    if ((u8)InfoListSelectedSeen(LIST)) {
      InformationSelectionPoint HAND;
      get_help_place(LIST, HAND);
      PopupHelpOpen("MH_INFO_TALKED_NG", PROC, HAND.v[0], HAND.v[1]);
    } else {
      ProcWake(PROC_OF(PROC));
      SFXPlay("SFX_SYS_SELECT1", 100);
    }
    return;
  }
  if ((PRESSED & PAD_KEY_Y) && !(u8)HelpIsOpen(&lbl_8033AD68)) {
    InformationSelectionPoint HAND;
    get_help_place(LIST, HAND);
    HelpOpenText(&lbl_8033AD68, PROC_OF(PROC), (u8 *)InfoListGetHelp(LIST), HAND.v[0], HAND.v[1]);
    lbl_8033AD68.FLAGS |= lbl_803770D4;
    return;
  }
  if ((PRESSED & (PAD_KEY_Y | PAD_KEY_B)) && (u8)HelpIsOpen(&lbl_8033AD68)) {
    HelpClose(&lbl_8033AD68);
    return;
  }
  if ((PRESSED & PAD_KEY_B) && !(u8)HelpIsOpen(&lbl_8033AD68)) {
    ProcGoto(PROC_OF(PROC), INFO_AT_LEAVE);
    SFXPlay("SFX_SYS_CANCEL1", 100);
  }
}

// "select someone with whom to speak"
void InfoAskWhom(BasesListProc *PROC) {
  V8029DD20 *TITLE = FIND_TITLE(PROC);
  TITLE->ALIGN = LABEL_CENTER;
  set_window_message(TITLE, "MESS_INFO_ASK_WHOM");
  set_help_line(PROC, MessageGet("MESS_INFO_HELP01"));
}

void InfoMakeList(BasesListProc *PROC) {
  Ctor801C41B4 *LIST = new Ctor801C41B4(0x80, 0x70, 0x1F4);
#ifndef __MWERKS__
  if (LIST == NULL) return;
#endif
  LIST->ID = INFO_LIST_ID;
  LIST->DRAW_FLAGS |= 0x10;
  WindowAdd(PROC, LIST);
}

void *InfoDestroy(BasesInformationProc *PROC, s16 FLAGS);

// the end of the process
void InfoEnd(BasesInformationProc *PROC) {
#ifdef __MWERKS__
  ((VSlots1Pad *)PROC)->v0(-1);
#else
  InfoDestroy(PROC, -1);
#endif
}

// the destructor of the work area. FLAGS above 0 frees the block too, which no process does
void *InfoDestroy(BasesInformationProc *PROC, s16 FLAGS) {
  if (PROC != NULL) {
    PROC->W.DISPATCH = lbl_802A2114;
    WindowListDestroy((struct ElemListObj *)PROC, 0);
    if (FLAGS > 0) {
      __dl__FPv(PROC);
    }
  }
  return PROC;
}

#pragma push
#pragma opt_common_subs off
// makes the title and the line at the bottom
void InfoMakeTitle(BasesListProc *PROC) {
  V8029DD20 *TITLE = new V8029DD20(0, 0x28, 0x260, 0x3A, 0x1FE, lbl_80379718, 0xC);
  TITLE->ID = INFO_TITLE_ID;
  TITLE->DRAW_FLAGS |= 0x10;
  TITLE->PLATE = 1;
  TITLE->MARGIN_LEFT = 0x60;
  TITLE->MARGIN_RIGHT = 0x60;
  TITLE->COLOR = TEXT_BLACK;
  TITLE->ALIGN = LABEL_CENTER;
  set_window_message(TITLE, "MESS_INFO_ASK_WHOM");
  WindowAdd(PROC, TITLE);
  add_help_line(PROC, 0x5A);
  set_help_line(PROC, MessageGet("MESS_INFO_HELP01"));
}
#pragma pop

// whether there is a conversation the player hasn't heard, else "info" is grey in the menu of the base
s32 InfoHasNew(void) {
  s32 COUNT = EventCountBaseTalks();
  s32 i;
  for (i = 0; i < COUNT; i++) {
    if (EventBaseTalkIsThere(i) && !(u8)EventBaseTalkSeen(i)) {
      return 1;
    }
  }
  return 0;
}

// opens the screen
void *InfoOpen(void *PARENT) {
  BasesInformationProc *PROC = PROC_VIEW_OF(BasesInformationProc, ProcStartBlocking(InfoScript, (Proc802B0BB8 *)PARENT));
  if (PROC != NULL) {
    WindowListInit(BASES_LIST_OF(PROC));
    PROC->W.DISPATCH = lbl_802A2114;
  }
  return PROC;
}
}

Ctor801C41B4::Ctor801C41B4(s32 X, s32 Y, s32 LAYER)
  : V8029C270(X, Y, 0x160, 0xF0, LAYER, lbl_80379718), SCROLLBAR(0), SHOW_CURSOR(1), SELECTED(0), CURSOR_X(-1), CURSOR_Y(-1), TOP_ROW(0),
    ROW_HEIGHT(0x20), SHOWN_ROWS(6), SLIDE(0.0f), MARGIN_X(0x40), MARGIN_Y(8), UP_ARROW(2, lbl_80379718, lbl_8037971C),
    DOWN_ARROW(3, lbl_80379718, lbl_8037971C) {
  V8();
  InfoListFill(this);
}

extern "C" {
PORT_SECTION(".data") ProcWord InfoScript[49] = {
  0x00002003, (ProcWord)"BasesInfomationProc",
  0x00012103, 0x00000000,
  0x00002004, (ProcWord)&InfoEnd,
  0x0000100A,
  0x00002005, (ProcWord)&WindowsDraw,
  0x00001001,
  0x0000200F, (ProcWord)&InfoMakeTitle,
  // INFO_AT_MAKE_LIST
  0x00011001,
  0x00022103, 0x000000C8,
  0x0000200F, (ProcWord)&InfoMakeList,
  // INFO_AT_CHOOSE
  0x00021001,
  0x0000200F, (ProcWord)&InfoAskWhom,
  0x0000201A, (ProcWord)&InfoInput,
  // INFO_AT_ASK
  0x00031001,
  0x0000200F, (ProcWord)&InfoAsk,
  0x0000200F, (ProcWord)&InfoAnswer,
  0x0002100C,
  // INFO_AT_TALK
  0x00041001,
  0x00032103, 0x000000C8,
  0x00001104,
  0x0000200F, (ProcWord)&InfoTalk,
  0x00012103, 0x00000000,
  0x00001104,
  0x0000200F, (ProcWord)&InfoTalkEnded,
  0x00022103, 0x000000C8,
  0x0002100C,
  // INFO_AT_LEAVE
  0x00051001,
  0x00001104,
  0x00032102, 0x000000C8,
  0x00001104,
  // INFO_AT_END
  0x00061001,
  0x00000000
};

PORT_SECTION(".data") void *lbl_802A2114[3] = {0, 0, (void *)&InfoDestroy};
}
