#include "m2c/m2c_prelude.h"
#include "game/game_new.h"
// the list in it is a class, so the header comes first
#pragma push
#pragma cplusplus on
#include "game/screen/tutorial_menu_work.h"
#pragma pop
#include "game/save/system_record.h"
#include "game/map/game_state.h"
#include "game/screen/sound_room_bar_vtbl.h"
#include "game/system/proc_record.h"
#include "game/system/pad_record.h"
#include "game/menu/help_window_record.h"
#include "game/screen/tutorial_entries.h"
#include "game/system/game_flags.h"
#include "game/rect16.h"
#include "game/gfx/gfx2d_actions.h"
#include "game/gxcolor.h"
#include "game/map/map_grids.h"
#include "game/port_wide.h"
#include "game/gfx/caption_band.h"
#include "game/text/text_colors.h"
#include "game/proto/system_functions.h"
#include "game/proto/text_functions.h"
#include "game/proto/script_functions.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/map_functions.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/menu_functions.h"
#include "game/proto/Prim2D.h"
#include "game/proto/proc.h"
#include "game/proto/ident_base.h"
#include "game/proto/map_route.h"
#include "game/proto/gfx_tools.h"
#include "game/proto/file_cache.h"
#include "game/proto/texture_image.h"
#include "game/proto/fade.h"
#include "game/proto/menu_frames.h"
#include "game/proto/menu_backdrop.h"
#include "game/proto/event_runner.h"
#include "game/proto/lesson.h"
#include "game/proto/sound_manager.h"
#include "game/proto/bm_state.h"
#include "game/proto/help_window.h"
#include "game/proto/tutorial_menu.h"
#ifndef __MWERKS__
#include "game/gfx/auto_call_work.h"
#endif
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
#pragma auto_inline off
// the strings of this file in the original's order. the function itself is stripped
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
  P[23] = "tut_data.bin";
  P[24] = "tut_data_en.bin";
  P[25] = "tut_data_de.bin";
  P[26] = "tut_data_fr.bin";
  P[27] = "tut_data_es.bin";
  P[28] = "tut_data_it.bin";
  P[29] = "window/tutmenu.tpl";
  P[30] = "window/tutmenu_en.tpl";
  P[31] = "window/tutmenu_de.tpl";
  P[32] = "window/tutmenu_fr.tpl";
  P[33] = "window/tutmenu_es.tpl";
  P[34] = "window/tutmenu_it.tpl";
  P[35] = "TutorialMenuProc";
  P[36] = "SFX_SYS_CURSOR_WINDOW_MOVE2";
  P[37] = "MH_TUT_TAG";
  P[38] = "MH_TUT_ITEM";
  P[39] = "SFX_SYS_CANCEL1";
  P[40] = "MT_TAG_CAP";
  P[41] = "MT_ITEM_CAP";
  P[42] = "SFX_SYS_TUT_MOVE1";
  P[43] = "SFX_SYS_CURSOR_WINDOW_MOVE1";
  P[44] = "TutEntryCommon";
  P[45] = "ComebackFunc";
  P[46] = "SFX_SYS_MISS1";
  P[47] = "SFX_SYS_SELECT3";
  P[48] = "TUT_CHAPTER";
  P[49] = "TUT_CATEGORY";
  P[50] = "TUT_INITIAL";
  P[51] = "TUT_DATA";
  P[52] = "window/scrollbar.tpl";
  P[53] = "AllPush";
  P[54] = "AllPop";
  P[55] = "MapReload";
  P[56] = "UnitDispReload";
  P[57] = "Startup";
  P[58] = "Memory allocation failure";
}

// the guide, "TutorialMenuProc" in its script: the lessons as rows in groups, by chapter, by kind or by the alphabet. L and R change
// between the three, the hand is on the names of the groups at the left or on the lessons, and a on a lesson plays it

#pragma cplusplus on
#undef NULL
#define NULL 0
#include "game/pt_word.h"
#include "game/proto/gfx_functions.h"

PORT_MW_C_BEGIN
Pt TutorialGetHandPlace(TutorialMenuProc *MENU);
PORT_MW_C_END

extern "C" {
extern char *TUTORIAL_TEXT_PATHS[];
extern char *TUTORIAL_PICTURE_PATHS[];
extern Gfx2DWords8 lbl_8033C000;
extern s8 lbl_803765A8;
// where the menu was when it was closed for a lesson
extern u8 TUTORIAL_LAST_MODE;
extern u8 TUTORIAL_LAST_SECTION;
extern u8 TUTORIAL_LAST_GROUP;
extern u8 TUTORIAL_LAST_ROW;
extern u8 TUTORIAL_LAST_HIGHLIGHT;
extern s16 TUTORIAL_LAST_SCROLL;
extern s16 TUTORIAL_LAST_TARGET;
extern s16 TUTORIAL_LAST_CURSOR[2];

s8 TutorialGetFirstRow(const TutorialMenuProc *MENU, s32 GROUP);
void TutorialSetMode(TutorialMenuProc *MENU, s8 MODE);
void TutorialSort(TutorialMenuProc *MENU);
void TutorialSortByInitial(TutorialMenuProc *MENU);
void TutorialSortByCategory(TutorialMenuProc *MENU);
void TutorialSortByChapter(TutorialMenuProc *MENU);
void TutorialDrawBackground(TutorialMenuProc *MENU);
void TutorialClipRows(void);
void TutorialDrawRowsByInitial(void *PROC);
void TutorialDrawPlate(TutorialMenuProc *MENU, s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, s32 PICKED, char *NAME);
void TutorialDrawRowsByCategory(void *PROC);
void TutorialDrawRowsByChapter(void *PROC);
void TutorialDrawFrame(TutorialMenuProc *MENU);
void TutorialDrawHand(TutorialMenuProc *MENU);
void TutorialDrawGroupHand(TutorialMenuProc *MENU);
void TutorialMoveLessons(TutorialMenuProc *MENU);
s32 TutorialScrollToGroup(TutorialMenuProc *MENU, s32 GROUP);
s32 TutorialScrollUpToGroup(TutorialMenuProc *MENU, s32 GROUP);
s32 TutorialScrollDownToGroup(TutorialMenuProc *MENU, s32 GROUP);
s8 TutorialGetLastRow(const TutorialMenuProc *MENU, s32 GROUP);
s32 TutorialFollowHand(TutorialMenuProc *MENU, s8 *ROW, s8 PREVIOUS);
void TutorialMoveGroups(TutorialMenuProc *MENU);
s32 TutorialEnterLessons(TutorialMenuProc *MENU, s8 *ROW);
s32 TutorialCountGroups(const TutorialMenuProc *MENU);
void TutorialStartLesson(TutorialMenuProc *MENU);
void TutorialPick(TutorialMenuProc *MENU);
void TutorialScroll(TutorialMenuProc *MENU);
void TutorialClose(TutorialMenuProc *MENU);
void TutorialReopen(TutorialMenuProc *MENU);
void TutorialMakeRows(TutorialMenuProc *MENU);
void TutorialLoad(Proc802B0BB8 *PROC);
void TutorialPreload(void);
void TutorialPushMap(void);
void TutorialFreeMap(void *PROC);
void TutorialPopMap(void);
void ModuleRelease(void *MODULE);
void *ModuleLoad(const char *KEY);
s32 TextWidth(char *TEXT, s32 LENGTH, f32 SCALE);
s32 TextLineHeight(s32 FONT, f32 SCALE);
#ifdef PORT_GAME_SDK
void GXSetScissor(s32 X, s32 Y, s32 WIDTH, s32 HEIGHT);
s32 abs(s32 VALUE);
#endif
f32 Ease(s32 TYPE, f32 FROM, f32 TO, f32 TIME, f32 LENGTH);
#ifdef __MWERKS__
void *__nw__FUl(u32 SIZE);
void TextQueue(s16 X, s16 Y, u8 COLOR, const char *FORMAT, ...);
void TextQueueStyled(s16 X, s16 Y, u8 COLOR, u8 SHADOW, u8 OUTLINE, void *FORMAT, f32 SCALE, f32 SLANT, ...);
void ListBarDraw(TutorialScrollBar *BAR);
void ListBarSetArrows(TutorialScrollBar *BAR, s32 ENABLED);
void *TextBandConstruct(void *CAPTION);
#else
void TextQueue(s16 X, s16 Y, s32 COLOR, const char *FORMAT, ...);
void TextQueueStyled(s16 X, s16 Y, s32 COLOR, u8 SHADOW, u8 OUTLINE, const char *FORMAT, f32 SCALE, f32 SLANT, ...);
#endif

#pragma use_lmw_stmw on

// the pictures of window/tutmenu.tpl, whose sizes TutorialInit writes down. the three tabs and the three words over the rows are in the
// order of TutorialMode
enum TutorialPicture {
  TUTORIAL_PICTURE_TITLE = 0,
  TUTORIAL_PICTURE_COLUMNS = 1,
  TUTORIAL_PICTURE_TABS = 4,
  TUTORIAL_PICTURE_BACK = 8,
  TUTORIAL_PICTURE_LINE_TOP = 9,
  TUTORIAL_PICTURE_LINE = 10,
  TUTORIAL_PICTURE_LINE_BOTTOM = 11,
  TUTORIAL_PICTURE_ORNAMENT = 12,
  TUTORIAL_PICTURE_BOTTOM_LEFT = 13,
  TUTORIAL_PICTURE_BOTTOM = 14,
  TUTORIAL_PICTURE_BOTTOM_RIGHT = 15
};

// the words over the columns, one picture for each tab
struct ColumnPictures {
  u8 PICTURE[TUTORIAL_MODES];
};
static const ColumnPictures COLUMN_PICTURES = {{TUTORIAL_PICTURE_COLUMNS, TUTORIAL_PICTURE_COLUMNS + 1, TUTORIAL_PICTURE_COLUMNS + 2}};

#define PRESSED() (PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held))
#define LANGUAGE ((u8)SYSTEM_RECORD.langS)

static inline void init_menu(TutorialMenuProc *MENU) {
  MENU->W.MODE = 0;
  MENU->W.SECTION = 0;
  MENU->W.GROUP = 0;
  MENU->W.ROW = 0;
  MENU->W.HIGHLIGHT = 0;
  MENU->W.SCROLL = 0;
  MENU->W.TARGET = 0;
  MENU->W.SCROLL_STEP = 8;
  MENU->W.CURSOR_X = -1;
  MENU->W.CURSOR_Y = -1;
  MENU->W.TEXT_MODULE = 0;
  MENU->W.CHAPTERS = 0;
  MENU->W.CATEGORIES = 0;
  MENU->W.INITIALS = 0;
  WindowListMakeEmpty(&MENU->W.ENTRIES);
  MENU->W.SCROLLBAR = 0;
  MENU->W.CAPTION = 0;
  MENU->W.TEXTURE = 0;
}

#pragma force_active on

// script call TutorialResume. the lesson is over, the menu comes back where it was
void vm_TutorialResume(void) {
  TutorialMenuProc *MENU;

  EventStop(1);
  FadeStart(1, 0);
  MENU = (TutorialMenuProc *)ProcStartBlocking(TUTORIAL_SCRIPT, ProcFindTop());
  if (MENU != NULL) {
    init_menu(MENU);
  }
  ProcGoto((Proc802B0BB8 *)MENU, 3);
}

// the file with the lessons in the player's language
char *TutorialGetTextPath(void) {
  return TUTORIAL_TEXT_PATHS[LANGUAGE];
}

static inline u8 pad_is_locked(void) {
  u8 LOCKED = 0;
  if ((lbl_803753B0 & EVENT_SUSPENDED) && !(lbl_803753B0 & EVENT_PLAYER_PAD)) {
    LOCKED = 1;
  }
  return LOCKED;
}

static inline char *help_key(TutorialMenuProc *MENU) {
  char *KEY = 0;
  switch (MENU->W.SECTION) {
  case TUTORIAL_GROUPS:
    KEY = "MH_TUT_TAG";
    break;
  case TUTORIAL_LESSONS:
    KEY = "MH_TUT_ITEM";
    break;
  }
  return KEY;
}

// the menu waits for a button. a on a lesson goes to label 2, b to label 5
void TutorialInput(TutorialMenuProc *MENU) {
  u32 TRIG;
  u32 HELD;
  Pt PLACE;
  char *KEY;
  s32 MODE;

  if (pad_is_locked()) {
    return;
  }
  HELD = PLAYER_PAD->held;
  TRIG = HELD & (PLAYER_PAD->prev ^ HELD);
  if ((TRIG & PAD_KEY_A) && MENU->W.SECTION == TUTORIAL_LESSONS && !(u8)HelpIsOpen(&lbl_8033AD68)) {
    ProcGoto(PROC_OF(MENU), 2);
    return;
  }
  if ((TRIG & PAD_KEY_L) && !(u8)HelpIsOpen(&lbl_8033AD68)) {
    MODE = (s8)MENU->W.MODE;
    if (MODE > 0) {
      TutorialSetMode(MENU, MODE - 1);
    } else {
      TutorialSetMode(MENU, TUTORIAL_MODES - 1);
    }
    SFXPlay("SFX_SYS_CURSOR_WINDOW_MOVE2", 100);
    return;
  }
  if ((TRIG & PAD_KEY_R) && !(u8)HelpIsOpen(&lbl_8033AD68)) {
    MODE = (s8)MENU->W.MODE;
    if (MODE < TUTORIAL_MODES - 1) {
      TutorialSetMode(MENU, MODE + 1);
    } else {
      TutorialSetMode(MENU, 0);
    }
    SFXPlay("SFX_SYS_CURSOR_WINDOW_MOVE2", 100);
    return;
  }
  if ((TRIG & PAD_KEY_Y) && !(u8)HelpIsOpen(&lbl_8033AD68)) {
    PLACE = TutorialGetHandPlace(MENU);
    KEY = help_key(MENU);
    HelpOpenText(&lbl_8033AD68, PROC_OF(MENU), (u8 *)KEY, PLACE.v[0], PLACE.v[1]);
    lbl_8033AD68.FLAGS |= lbl_803770D4;
    return;
  }
  if ((TRIG & (PAD_KEY_Y | PAD_KEY_B)) && (u8)HelpIsOpen(&lbl_8033AD68)) {
    HelpClose(&lbl_8033AD68);
    return;
  }
  if ((TRIG & PAD_KEY_B) && !(u8)HelpIsOpen(&lbl_8033AD68)) {
    ProcGoto(PROC_OF(MENU), 5);
    SFXPlay("SFX_SYS_CANCEL1", 100);
    return;
  }
  MENU->W.SCROLL_STEP = (HELD & PAD_KEY_X) ? 16 : 8;
  switch (MENU->W.SECTION) {
  case TUTORIAL_GROUPS:
    TutorialMoveGroups(MENU);
    break;
  case TUTORIAL_LESSONS:
    TutorialMoveLessons(MENU);
    break;
  }
}

}

// a row is 32 pixels high, and the hand is on the middle of its text
#define ROW_HEIGHT 32
#define ROWS_SHOWN 8
#define LIST_X 32
#define LIST_Y 90
#define GROUP_HAND_X 40
#define LESSON_HAND_X 160

// the place of each tab, which nobody reads
#include "game/screen/tutorial_menu_place.h"

// where the hand is, for the help window
PORT_MW_C_BEGIN
Pt TutorialGetHandPlace(TutorialMenuProc *MENU) {
  s16 X;
  s16 Y;
  s8 ROW;
  s16 TOP;

  if (!lbl_803765A8) {
    ((Pt *)lbl_8033C260)[0] = Pt(256, 27);
    ((Pt *)lbl_8033C260)[1] = Pt(362, 27);
    ((Pt *)lbl_8033C260)[2] = Pt(468, 27);
    lbl_803765A8 = 1;
  }
  switch (MENU->W.SECTION) {
  case TUTORIAL_GROUPS:
    ROW = (s8)TutorialGetFirstRow(MENU, (s8)MENU->W.GROUP) - MENU->W.TARGET / ROW_HEIGHT;
    TOP = (ROW_HEIGHT - TextLineHeight(-1, 1.0f)) >> 1;
    TOP += LIST_Y + 8;
    Y = TOP + (ROW << 5);
    X = GROUP_HAND_X;
    break;
  case TUTORIAL_LESSONS:
    ROW = (s8)MENU->W.ROW - MENU->W.TARGET / ROW_HEIGHT;
    TOP = (ROW_HEIGHT - TextLineHeight(-1, 1.0f)) >> 1;
    TOP += LIST_Y + 8;
    Y = TOP + (ROW << 5);
    X = LESSON_HAND_X;
    break;
  }
  return Pt(X, Y);
}
PORT_MW_C_END

// the searches through the rows are written as the c++ library has them, with iterators and a class for each question. they are plain
// functions, because a template instance is compiled at the end of the file, where these settings no longer hold
struct NodeHolder { TutorialNode *NODE; };
struct NodeIt : NodeHolder {
  NodeIt() {}
  NodeIt(TutorialNode *AT) { NODE = AT; }
};
struct RowIt {
  NodeIt AT;
  RowIt() {}
  RowIt(NodeIt FROM) : AT(FROM) {}
  TutorialEntry *operator*() const { return AT.NODE->val; }
  RowIt &operator++() { AT.NODE = AT.NODE->next; return *this; }
  RowIt &operator--() { AT.NODE = AT.NODE->prev; return *this; }
  bool operator!=(const RowIt &OTHER) const { return AT.NODE != OTHER.AT.NODE; }
};
// the same iterator from the last row to the first. like the library's, it stands one link behind the row it means
struct BackIt {
  RowIt AT;
  BackIt() {}
  BackIt(RowIt FROM) : AT(FROM) {}
  TutorialEntry *operator*() const { return AT.AT.NODE->prev->val; }
  BackIt &operator++() { --AT; return *this; }
  bool operator!=(const BackIt &OTHER) const { return ((const volatile BackIt *)this)->AT.AT.NODE != OTHER.AT.AT.NODE; }
};

// the same end as the list has it: the link with the first and the last row
struct RowList {
  TutorialNode *LAST;
  TutorialNode *FIRST;
  RowIt begin() const { return RowIt(NodeIt(FIRST)); }
  RowIt end() const { return RowIt(NodeIt((TutorialNode *)this)); }
  BackIt back_begin() const { return BackIt(RowIt(NodeIt((TutorialNode *)this))); }
  BackIt back_end() const { return BackIt(RowIt(NodeIt(FIRST))); }
};
#define ROWS_OF(MENU) ((const RowList *)&(MENU)->W.ENTRIES.END)

struct InChapter {
  s8 GROUP;
  InChapter(s8 WANTED) { GROUP = WANTED; }
  bool operator()(TutorialEntry *ENTRY) const { u8 FOUND = 0; if (ENTRY->LESSON >= 0 && GROUP == ENTRY->CHAPTER) FOUND = 1; return FOUND; }
};
struct InCategory {
  s8 GROUP;
  InCategory(s8 WANTED) { GROUP = WANTED; }
  bool operator()(TutorialEntry *ENTRY) const { u8 FOUND = 0; if (ENTRY->LESSON >= 0 && GROUP == ENTRY->CATEGORY) FOUND = 1; return FOUND; }
};
struct WithInitial {
  s8 GROUP;
  WithInitial(s8 WANTED) { GROUP = WANTED; }
  bool operator()(TutorialEntry *ENTRY) const { u8 FOUND = 0; if (ENTRY->LESSON >= 0 && GROUP == ENTRY->INITIAL) FOUND = 1; return FOUND; }
};

inline RowIt find_row(RowIt FIRST, RowIt LAST, InChapter WANTED) {
  while (FIRST != LAST && !WANTED(*FIRST)) {
    ++FIRST;
  }
  return FIRST;
}
inline RowIt find_row(RowIt FIRST, RowIt LAST, InCategory WANTED) {
  while (FIRST != LAST && !WANTED(*FIRST)) {
    ++FIRST;
  }
  return FIRST;
}
inline RowIt find_row(RowIt FIRST, RowIt LAST, WithInitial WANTED) {
  while (FIRST != LAST && !WANTED(*FIRST)) {
    ++FIRST;
  }
  return FIRST;
}

inline s32 count_rows(const RowIt &BEGIN, const RowIt &END) {
  RowIt FIRST = BEGIN;
  RowIt LAST = END;
  s32 COUNT = 0;
  while (FIRST != LAST) {
    ++FIRST;
    COUNT++;
  }
  return COUNT;
}

// the row of the first lesson in a group
s8 TutorialGetFirstRow(const TutorialMenuProc *MENU, s32 GROUP) {
  RowIt FOUND;
  const RowList *ROWS = ROWS_OF(MENU);
  RowIt BEGIN = ROWS->begin();
  RowIt END = ROWS->end();

  switch (MENU->W.MODE) {
  case TUTORIAL_BY_CHAPTER:
    FOUND = find_row(BEGIN, END, InChapter((u8)GROUP));
    break;
  case TUTORIAL_BY_CATEGORY:
    FOUND = find_row(BEGIN, END, InCategory((u8)GROUP));
    break;
  case TUTORIAL_BY_INITIAL:
    FOUND = find_row(BEGIN, END, WithInitial((u8)GROUP));
    break;
  }
  return count_rows(BEGIN, FOUND);
}

static inline void set_section(TutorialMenuProc *MENU, s8 SECTION) {
  switch (MENU->W.SECTION = SECTION) {
  case TUTORIAL_GROUPS:
    TextBandSetText(MENU->W.CAPTION, MessageGet("MT_TAG_CAP"));
    break;
  case TUTORIAL_LESSONS:
    TextBandSetText(MENU->W.CAPTION, MessageGet("MT_ITEM_CAP"));
    break;
  }
}

// changes to another tab
void TutorialSetMode(TutorialMenuProc *MENU, s8 MODE) {
  MENU->W.MODE = MODE;
  TutorialSort(MENU);
  set_section(MENU, TUTORIAL_GROUPS);
  MENU->W.GROUP = 0;
  MENU->W.ROW = 0;
  MENU->W.HIGHLIGHT = 0;
  MENU->W.SCROLL = 0;
  MENU->W.TARGET = 0;
  ListBarSetPosition(MENU->W.SCROLLBAR, MENU->W.cur());
}

// puts the rows in the order of the tab
void TutorialSort(TutorialMenuProc *MENU) {
  switch ((s8)MENU->W.MODE) {
  case TUTORIAL_BY_CHAPTER:
    TutorialSortByChapter(MENU);
    return;
  case TUTORIAL_BY_CATEGORY:
    TutorialSortByCategory(MENU);
    return;
  case TUTORIAL_BY_INITIAL:
    TutorialSortByInitial(MENU);
    return;
  }
}

struct StartsInitial {
  s8 GROUP;
  StartsInitial(s8 WANTED) { GROUP = WANTED; }
  bool operator()(TutorialEntry *ENTRY) const { return ENTRY->LESSON >= 0 && GROUP == ENTRY->INITIAL; }
};
struct StartsCategory {
  s8 GROUP;
  StartsCategory(s8 WANTED) { GROUP = WANTED; }
  bool operator()(TutorialEntry *ENTRY) const { return ENTRY->LESSON >= 0 && GROUP == ENTRY->CATEGORY; }
};
struct StartsChapter {
  s8 GROUP;
  StartsChapter(s8 WANTED) { GROUP = WANTED; }
  bool operator()(TutorialEntry *ENTRY) const { return ENTRY->LESSON >= 0 && GROUP == ENTRY->CHAPTER; }
};

static inline TutorialIt find_start(const TutorialIt &FROM, const TutorialIt &LAST, StartsInitial WANTED) {
  TutorialNode *NODE = FROM.n;
  while (NODE != LAST.n && !WANTED(NODE->val)) {
    NODE = NODE->next;
  }
  return TutorialIt(NODE);
}
static inline TutorialIt find_start(const TutorialIt &FROM, const TutorialIt &LAST, StartsCategory WANTED) {
  TutorialNode *NODE = FROM.n;
  while (NODE != LAST.n && !WANTED(NODE->val)) {
    NODE = NODE->next;
  }
  return TutorialIt(NODE);
}
static inline TutorialIt find_start(const TutorialIt &FROM, const TutorialIt &LAST, StartsChapter WANTED) {
  TutorialNode *NODE = FROM.n;
  while (NODE != LAST.n && !WANTED(NODE->val)) {
    NODE = NODE->next;
  }
  return TutorialIt(NODE);
}

// a heading goes in front of every group but the first
void TutorialSortByInitial(TutorialMenuProc *MENU) {
  TutorialIt PLACE;
  RemoveHeadings REMOVE;
  ByOrder ORDER;

  MENU->W.ENTRIES.sort(REMOVE);
  MENU->W.ENTRIES.sort(ORDER);
  TutorialNode *END = MENU->W.ENTRIES.end().n;
  PLACE = TutorialIt(END->next);
  for (s32 i = 0; ; i++) {
    TutorialEntry *HEADING;
    TutorialIt START;
    TutorialIt *OUT = &START;
    *OUT = find_start(PLACE, TutorialIt(END), StartsInitial(i + 1));
    PLACE = START;
    if (PLACE.n == END) break;
    HEADING = &TUTORIAL_HEADINGS[i];
    TUTORIAL_HEADINGS[i].INITIAL = i;
    TUTORIAL_HEADINGS[i].ORDER = (*PLACE)->ORDER;
    MENU->W.ENTRIES.insert(PLACE, HEADING);
  }
  ListBarSetTotal(MENU->W.SCROLLBAR, MENU->W.ENTRIES.COUNT * ROW_HEIGHT);
}

void TutorialSortByCategory(TutorialMenuProc *MENU) {
  TutorialIt PLACE;
  RemoveHeadings REMOVE;
  ByCategory ORDER;

  MENU->W.ENTRIES.sort(REMOVE);
  MENU->W.ENTRIES.sort(ORDER);
  TutorialNode *END = MENU->W.ENTRIES.end().n;
  PLACE = TutorialIt(END->next);
  for (s32 i = 0; ; i++) {
    TutorialEntry *HEADING;
    TutorialIt START;
    TutorialIt *OUT = &START;
    *OUT = find_start(PLACE, TutorialIt(END), StartsCategory(i + 1));
    PLACE = START;
    if (PLACE.n == END) break;
    HEADING = &TUTORIAL_HEADINGS[i];
    TUTORIAL_HEADINGS[i].CATEGORY = i;
    MENU->W.ENTRIES.insert(PLACE, HEADING);
  }
  ListBarSetTotal(MENU->W.SCROLLBAR, MENU->W.ENTRIES.COUNT * ROW_HEIGHT);
}

void TutorialSortByChapter(TutorialMenuProc *MENU) {
  TutorialIt PLACE;
  RemoveHeadings REMOVE;
  ByLesson ORDER;

  MENU->W.ENTRIES.sort(REMOVE);
  MENU->W.ENTRIES.sort(ORDER);
  TutorialNode *END = MENU->W.ENTRIES.end().n;
  PLACE = TutorialIt(END->next);
  for (s32 i = 0; ; i++) {
    TutorialEntry *HEADING;
    TutorialIt START;
    TutorialIt *OUT = &START;
    *OUT = find_start(PLACE, TutorialIt(END), StartsChapter(i + 1));
    PLACE = START;
    if (PLACE.n == END) break;
    HEADING = &TUTORIAL_HEADINGS[i];
    TUTORIAL_HEADINGS[i].CHAPTER = i;
    MENU->W.ENTRIES.insert(PLACE, HEADING);
  }
  ListBarSetTotal(MENU->W.SCROLLBAR, MENU->W.ENTRIES.COUNT * ROW_HEIGHT);
}

#define TUTORIAL_TEXTURE (&lbl_8033C000)

// what comes next is drawn with the picture that was picked last
static inline void use_picture(void) {
  Gfx2DStateBegin();
  Gfx2DStateTexture(TUTORIAL_TEXTURE, 0x11);
  Gfx2DStateEnd();
}

// what comes next has a plain colour
static inline void use_plain(void) {
  Gfx2DStateBegin();
  Gfx2DStateTexture(0, 0x12);
  Gfx2DStateEnd();
}

// what comes next is text
static inline void use_text(void) {
  Gfx2DStateBegin();
  Gfx2DStateTexture(0, 0x13);
  Gfx2DStateEnd();
}

static inline void move_depth(f32 STEP) {
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(STEP);
  Gfx2DStateEnd();
}

static inline void draw_picture(f32 X, f32 Y, Rect16 *PART) {
  Gfx2DSetPiece(X, Y, PART->x0, PART->y0, (s16)(PART->x1 - PART->x0), (s16)(PART->y1 - PART->y0));
}

// a tab, bright when it is the one that is open
static inline void draw_tab(TutorialMenuProc *MENU, s32 MODE, f32 X) {
  s32 SHADE;

  Gfx2DStateBegin();
  SHADE = 0x40;
  if (MENU->W.MODE == MODE) {
    SHADE = 0x80;
  }
  Gfx2DStateBrightness(SHADE);
  Gfx2DStateEnd();
  TexturesInitTexObj(MENU->W.TEXTURE, TUTORIAL_TEXTURE, TUTORIAL_PICTURE_TABS + MODE);
  use_picture();
  Gfx2DBeginDraw(1);
  draw_picture(X, 27.0f, &lbl_803765BC);
}

// everything but the hand
void TutorialDrawBackground(TutorialMenuProc *MENU) {
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, 500.0f, 1.0f);
  Gfx2DStateAlpha(0xFF);
  Gfx2DStateEnd();
  TexturesInitTexObj(MENU->W.TEXTURE, TUTORIAL_TEXTURE, TUTORIAL_PICTURE_TITLE);
  use_picture();
  Gfx2DBeginDraw(1);
  draw_picture(25.0f, 23.0f, &lbl_803765AC);
  draw_tab(MENU, TUTORIAL_BY_CHAPTER, 256.0f);
  draw_tab(MENU, TUTORIAL_BY_CATEGORY, 362.0f);
  draw_tab(MENU, TUTORIAL_BY_INITIAL, 468.0f);
  Gfx2DStateBegin();
  Gfx2DStateBrightness(0x80);
  Gfx2DStateEnd();
  TextBandDraw(MENU->W.CAPTION);
  TutorialDrawFrame(MENU);
  Gfx2DStateBegin();
#ifdef __MWERKS__
  Gfx2DStateSetCall((Gfx2DStateCall)TutorialClipRows, 0);
#else
  port_gfx2d_state_action(port_gfx2d_801E8AC8, NULL);
#endif
  Gfx2DStateEnd();
  switch (MENU->W.MODE) {
  case TUTORIAL_BY_CHAPTER:
    TutorialDrawRowsByChapter(MENU);
    break;
  case TUTORIAL_BY_CATEGORY:
    TutorialDrawRowsByCategory(MENU);
    break;
  case TUTORIAL_BY_INITIAL:
    TutorialDrawRowsByInitial(MENU);
    break;
  }
  Gfx2DStateBegin();
  Gfx2DStateClearCall();
  Gfx2DStateEnd();
}

// the rows are only drawn inside their frame
void TutorialClipRows(void) {
  PORT_SCISSOR_2D(32, 90, 544, 310);
}

#ifndef __MWERKS__
void port_gfx2d_801E8AC8(void *ARGUMENT) {
  (void)ARGUMENT;
  TutorialClipRows();
}
#endif

static inline char *key_text(PORT_BP32(char) *KEYS, s32 INDEX) {
  return MessageGet(PORT_BPTR(char, KEYS[INDEX]));
}

static inline u8 is_between(s8 ROW, s8 FIRST, s8 LAST) {
  u8 BETWEEN = 0;
  if (FIRST <= ROW && ROW <= LAST) {
    BETWEEN = 1;
  }
  return BETWEEN;
}

// is a row on the screen. while it scrolls, one more is
static inline u8 row_is_shown(TutorialMenuProc *MENU, s8 ROW, int *FIRST, s32 *OFFSET) {
  s16 SCROLL;
  s8 TOP;
  s8 LAST;

  SCROLL = MENU->W.SCROLL;
  *FIRST = SCROLL / ROW_HEIGHT;
  TOP = *FIRST;
  *OFFSET = SCROLL % ROW_HEIGHT;
  LAST = *OFFSET ? TOP + ROWS_SHOWN + 1 : TOP + ROWS_SHOWN;
  return is_between(ROW, TOP, LAST);
}

static inline void draw_ornament(f32 X, s16 Y) {
  Gfx2DSetPiece(X, Y, lbl_803765EC.x0, lbl_803765EC.y0, (s16)(lbl_803765EC.x1 - lbl_803765EC.x0), (s16)(lbl_803765EC.y1 - lbl_803765EC.y0));
}

static inline void draw_ornament_of(f32 X, s16 Y, Rect16 *PART) {
  Gfx2DSetPiece(X, Y, lbl_803765EC.x0, PART->y0, (s16)(PART->x1 - lbl_803765EC.x0), (s16)(PART->y1 - PART->y0));
}

static inline s16 right_edge(s16 WIDTH) {
  return 520 - WIDTH;
}

static inline struct ResFixHdr *pictures(TutorialMenuProc *MENU) {
  return MENU->W.TEXTURE;
}

static inline char *title_of(TutorialEntry *ENTRY) {
  return MessageGet(PORT_BPTR(char, ENTRY->TITLE));
}

static inline s16 line_y(s16 TOP) {
  return TOP + 12;
}

static inline s16 centered(char *TEXT, s32 WIDTH) {
  return (WIDTH - TextWidth(TEXT, -1, 1.0f)) >> 1;
}

#pragma push
#pragma opt_dead_assignments off
// the rows of the three tabs: the names of the groups at the left, then the title, and at the right the two things the tab isn't
// sorted by
void TutorialDrawRowsByInitial(void *PROC) {
  TutorialMenuProc *MENU = (TutorialMenuProc *)PROC;
  s32 TEXT_Y;
  TutorialNode *NODE;
  s8 ROW;
  s16 Y;
  TutorialNode *END;
  s8 i;
  s32 OFFSET;
  int FIRST;
  s8 CURRENT;
  u8 COLOR;
  s16 SCROLL;

  Gfx2DStateBegin();
  Gfx2DStateTransform(LIST_X, LIST_Y, 300.0f, 1.0f);
  Gfx2DStateEnd();
  SCROLL = MENU->W.SCROLL;
  // the first row on the screen
  ROW = SCROLL / ROW_HEIGHT;
  END = (TutorialNode *)&MENU->W.ENTRIES.END;
  NODE = END->next;
  i = ROW;
  if (i >= 0) {
    while (i > 0) {
      NODE = NODE->next;
      i--;
    }
  } else {
    while (i < 0) {
      NODE = NODE->prev;
      i++;
    }
  }
  Y = 8 - SCROLL % ROW_HEIGHT;
  TEXT_Y = Y + (s16)((ROW_HEIGHT - TextLineHeight(-1, 1.0f)) >> 1);
  for (; row_is_shown(MENU, ROW, &FIRST, &OFFSET) && NODE != END; NODE = NODE->next, TEXT_Y += ROW_HEIGHT, Y += ROW_HEIGHT, ROW++) {
    if (NODE->val->LESSON < 0) {
      // a heading, a line between two ornaments
      GXColor WHITE;
      int PLACE_Y;
      int TOP;
      s32 X;
      s16 LINE_Y;

      X = (s16)((ROW_HEIGHT - (s16)(lbl_803765EC.y1 - lbl_803765EC.y0)) >> 1);
      LINE_Y = line_y(X);
      TexturesInitTexObj(pictures(MENU), TUTORIAL_TEXTURE, TUTORIAL_PICTURE_ORNAMENT);
      use_picture();
      Gfx2DBeginDraw(1);
      TOP = (s16)(((s8)(ROW - FIRST) * ROW_HEIGHT) + 8 - OFFSET);
      PLACE_Y = TOP + X;
      draw_ornament(8.0f, PLACE_Y);
      Gfx2DFlipPictureX();
      X = right_edge(lbl_803765EC.x1 - lbl_803765EC.x0);
      use_picture();
      Gfx2DBeginDraw(1);
      draw_ornament(X, PLACE_Y);
      WHITE.r = 0xFF;
      WHITE.g = 0xFF;
      WHITE.b = 0xFF;
      WHITE.a = 0x4C;
      PLACE_Y = (s16)(lbl_803765EC.x1 - lbl_803765EC.x0);
      X = right_edge(PLACE_Y);
      use_plain();
      Gfx2DBeginDraw(4);
      {
        f32 HEIGHT = 0.5f + (s16)(TOP + LINE_Y);
        Gfx2DSetCorners(0.5f + (s16)(PLACE_Y + 8), HEIGHT, 0.5f + X, HEIGHT);
      }
      Gfx2DSetGXColor(WHITE);
      Gfx2DEndDraw();
    } else {
      CURRENT = TutorialGetFirstRow(MENU, (u8)NODE->val->INITIAL);
      // the first row of a group has the name of the group at its left
      if (CURRENT == ROW) {
        char *NAME = key_text(MENU->W.INITIALS, NODE->val->INITIAL);
        s32 PICKED = 0;
        s32 KEY;
        TutorialNode *HAND = (TutorialNode *)MENU->W.ENTRIES.END.NEXT;
        i = (u8)MENU->W.ROW;
        KEY = NODE->val->INITIAL;
        if (i >= 0) {
          while (i > 0) {
            HAND = HAND->next;
            i--;
          }
        } else {
          while (i < 0) {
            HAND = HAND->prev;
            i++;
          }
        }
        switch (MENU->W.SECTION) {
        case TUTORIAL_GROUPS:
          PICKED = KEY == MENU->W.GROUP ? 1 : 0;
          break;
        case TUTORIAL_LESSONS:
          switch (MENU->W.MODE) {
          case TUTORIAL_BY_CHAPTER:
            PICKED = KEY == HAND->val->CHAPTER ? 1 : 0;
            break;
          case TUTORIAL_BY_CATEGORY:
            PICKED = KEY == HAND->val->CATEGORY ? 1 : 0;
            break;
          case TUTORIAL_BY_INITIAL:
            PICKED = KEY == HAND->val->INITIAL ? 1 : 0;
            break;
          }
          break;
        }
        TutorialDrawPlate(MENU, 19, Y + 3, 90, 26, PICKED, NAME);
      }
      // grey while the lesson is not in the list yet, green until it has been read
      COLOR = TEXT_GREY;
      if (UnitTstSkill(lbl_8033A708.LESSONS_LISTED, NODE->val->LESSON)) {
        COLOR = UnitTstSkill(lbl_8033A708.LESSONS_READ, NODE->val->LESSON) ? TEXT_WHITE : TEXT_DEEP_GREEN_PULSING;
      }
      use_text();
      TextQueueStyled(136, TEXT_Y, COLOR, 1, 0, MessageGet(PORT_BPTR(char, NODE->val->TITLE)), 1.0f, 0.0f);
      use_text();
      {
        char *CHAPTER = key_text(MENU->W.CHAPTERS, NODE->val->CHAPTER);
        TextQueueStyled((s16)(centered(CHAPTER, 88) + 320), TEXT_Y, COLOR, 1, 0, CHAPTER, 1.0f, 0.0f);
      }
      use_text();
      TextQueueStyled(416, TEXT_Y, COLOR, 1, 0, key_text(MENU->W.CATEGORIES, NODE->val->CATEGORY), 1.0f, 0.0f);
    }
  }
}
#pragma pop

static inline void finish_line(GXColor *COLOR) {
  Gfx2DSetGXColor(*COLOR);
  Gfx2DEndDraw();
}

static inline void draw_line(f32 X0, f32 Y0, f32 X1, f32 Y1, GXColor *COLOR) {
  Gfx2DSetCorners(X0, Y0, X1, Y1);
  finish_line(COLOR);
}

#define PLATE_COLOR(PICKED) ((PICKED) ? 0x318D7FFF : 0x0B4A39FF)

// the name of a group on a dark plate with a frame, both brighter when it is the one the hand is on
void TutorialDrawPlate(TutorialMenuProc *MENU, s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, s32 PICKED, char *NAME) {
  f32 TOP;
  f32 RIGHT;
  f32 BOTTOM;
  f32 LEFT;
  s16 TEXT_WIDTH;
  s16 TEXT_HEIGHT;
  s16 X0;
  s16 Y0;
  s16 X1;
  s16 Y1;
  s16 TEXT_X;
  s16 TEXT_Y;
  s32 COLOR;
  GXColor FRAME;
  GXColor BACK;

  TEXT_WIDTH = TextWidth(NAME, -1, 1.0f);
  TEXT_HEIGHT = TextLineHeight(-1, 1.0f);
  X0 = X - 1;
  Y0 = Y - 1;
  X1 = X + WIDTH;
  Y1 = Y + HEIGHT;
  TEXT_X = (WIDTH - TEXT_WIDTH) >> 1;
  TEXT_Y = (HEIGHT - TEXT_HEIGHT) >> 1;
  FRAME.r = (u32)PLATE_COLOR((u8)PICKED) >> 24;
  FRAME.g = (u32)PLATE_COLOR((u8)PICKED) >> 16;
  FRAME.b = (u32)PLATE_COLOR((u8)PICKED) >> 8;
  FRAME.a = PLATE_COLOR((u8)PICKED);
  BACK.r = 0x1E;
  BACK.g = 0x1E;
  BACK.b = 0x1E;
  BACK.a = 0xFF;
  use_plain();
  Gfx2DBeginDraw(4);
  TOP = 0.5f + Y0;
  LEFT = 0.5f + X0;
  RIGHT = 0.5f + X1;
  draw_line(LEFT, TOP, RIGHT, TOP, &FRAME);
  use_plain();
  Gfx2DBeginDraw(4);
  BOTTOM = 0.5f + Y1;
  draw_line(RIGHT, TOP, RIGHT, BOTTOM, &FRAME);
  use_plain();
  Gfx2DBeginDraw(4);
  draw_line(RIGHT, BOTTOM, LEFT, BOTTOM, &FRAME);
  use_plain();
  Gfx2DBeginDraw(4);
  draw_line(LEFT, BOTTOM, LEFT, TOP, &FRAME);
  use_text();
  TEXT_X = (s32)(u64)(s32)(X + TEXT_X);
  TEXT_Y = (s32)(u64)(s32)(Y + TEXT_Y);
  COLOR = TEXT_DARK_TEAL;
  if ((u8)PICKED) {
    COLOR = TEXT_TEAL;
  }
  TextQueue(TEXT_X, TEXT_Y, COLOR, NAME);
  move_depth(0.1f);
  use_plain();
  Gfx2DBeginDraw(1);
  Gfx2DSetRect(X, Y, WIDTH, HEIGHT);
  Gfx2DSetGXColor(BACK);
  move_depth(-0.1f);
}

#pragma push
#pragma opt_dead_assignments off
void TutorialDrawRowsByCategory(void *PROC) {
  s16 Y;
  TutorialMenuProc *MENU;
  s8 CURRENT;
  s32 SCROLL;
  TutorialNode *NODE;
  s32 TEXT_Y;
  s32 OFFSET;
  Rect16 *ORNAMENT;
  int FIRST;
  s8 i;
  s8 j;
  s8 ROW;
  u8 COLOR;
  TutorialNode *END;
  MENU = (TutorialMenuProc *)PROC;

  Gfx2DStateBegin();
  Gfx2DStateTransform(LIST_X, LIST_Y, 300.0f, 1.0f);
  Gfx2DStateEnd();
  SCROLL = MENU->W.SCROLL;
  // the first row on the screen
  ROW = SCROLL / ROW_HEIGHT;
  END = (TutorialNode *)&MENU->W.ENTRIES.END;
  NODE = END->next;
  i = ROW;
  if (i >= 0) {
    while (i > 0) {
      i--;
      NODE = NODE->next;
    }
  } else {
    while (i < 0) {
      i++;
      NODE = NODE->prev;
    }
  }
  Y = 8 - SCROLL % ROW_HEIGHT;
  TEXT_Y = Y + (s16)((ROW_HEIGHT - TextLineHeight(-1, 1.0f)) >> 1);
  ORNAMENT = &lbl_803765EC;
  for (; row_is_shown(MENU, ROW, &FIRST, &OFFSET) && NODE != END; NODE = NODE->next, TEXT_Y += ROW_HEIGHT, Y += ROW_HEIGHT, ROW++) {
    if (NODE->val->LESSON < 0) {
      // a heading, a line between two ornaments
      GXColor WHITE;
      int PLACE_Y;
      int TOP;
      s32 X;
      s16 LINE_Y;

      X = (s16)((ROW_HEIGHT - (s16)(ORNAMENT->y1 - ORNAMENT->y0)) >> 1);
      LINE_Y = line_y(X);
      TexturesInitTexObj(MENU->W.TEXTURE, TUTORIAL_TEXTURE, TUTORIAL_PICTURE_ORNAMENT);
      use_picture();
      Gfx2DBeginDraw(1);
      TOP = (s16)(((s8)(ROW - FIRST) * ROW_HEIGHT) + 8 - OFFSET);
      PLACE_Y = TOP + X;
      draw_ornament_of(8.0f, PLACE_Y, ORNAMENT);
      Gfx2DFlipPictureX();
      X = right_edge(ORNAMENT->x1 - lbl_803765EC.x0);
      use_picture();
      Gfx2DBeginDraw(1);
      draw_ornament_of(X, PLACE_Y, ORNAMENT);
      WHITE.r = 0xFF;
      WHITE.g = 0xFF;
      WHITE.b = 0xFF;
      WHITE.a = 0x4C;
      PLACE_Y = (s16)(ORNAMENT->x1 - lbl_803765EC.x0);
      X = right_edge(PLACE_Y);
      use_plain();
      Gfx2DBeginDraw(4);
      {
        f32 HEIGHT = 0.5f + (s16)(TOP + LINE_Y);
        Gfx2DSetCorners(0.5f + (s16)(PLACE_Y + 8), HEIGHT, 0.5f + X, HEIGHT);
      }
      Gfx2DSetGXColor(WHITE);
      Gfx2DEndDraw();
    } else {
      CURRENT = TutorialGetFirstRow(MENU, (u8)NODE->val->CATEGORY);
      // the first row of a group has the name of the group at its left
      if (CURRENT == ROW) {
        char *NAME = key_text(MENU->W.CATEGORIES, NODE->val->CATEGORY);
        s32 KEY;
        s32 PICKED = 0;
        TutorialNode *HAND = (TutorialNode *)MENU->W.ENTRIES.END.NEXT;
        j = (u8)MENU->W.ROW;
        KEY = NODE->val->CATEGORY;
        if (j >= 0) {
          while (j > 0) {
            HAND = HAND->next;
            j--;
          }
        } else {
          while (j < 0) {
            HAND = HAND->prev;
            j++;
          }
        }
        switch (MENU->W.SECTION) {
        case TUTORIAL_GROUPS:
          PICKED = KEY == MENU->W.GROUP ? 1 : 0;
          break;
        case TUTORIAL_LESSONS:
          switch (MENU->W.MODE) {
          case TUTORIAL_BY_CHAPTER:
            PICKED = KEY == HAND->val->CHAPTER ? 1 : 0;
            break;
          case TUTORIAL_BY_CATEGORY:
            PICKED = KEY == HAND->val->CATEGORY ? 1 : 0;
            break;
          case TUTORIAL_BY_INITIAL:
            PICKED = KEY == HAND->val->INITIAL ? 1 : 0;
            break;
          }
          break;
        }
        TutorialDrawPlate(MENU, 19, Y + 3, 90, 26, PICKED, NAME);
      }
      // grey while the lesson is not in the list yet, green until it has been read
      COLOR = TEXT_GREY;
      if (UnitTstSkill(lbl_8033A708.LESSONS_LISTED, NODE->val->LESSON)) {
        COLOR = UnitTstSkill(lbl_8033A708.LESSONS_READ, NODE->val->LESSON) ? TEXT_WHITE : TEXT_DEEP_GREEN_PULSING;
      }
      use_text();
      TextQueueStyled(136, TEXT_Y, COLOR, 1, 0, MessageGet(PORT_BPTR(char, NODE->val->TITLE)), 1.0f, 0.0f);
      use_text();
      {
        char *CHAPTER = key_text(MENU->W.CHAPTERS, NODE->val->CHAPTER);
        TextQueueStyled((s16)(centered(CHAPTER, 88) + 320), TEXT_Y, COLOR, 1, 0, CHAPTER, 1.0f, 0.0f);
      }
    }
  }
}

void TutorialDrawRowsByChapter(void *PROC) {
  TutorialMenuProc *MENU = (TutorialMenuProc *)PROC;
  TutorialNode *NODE;
  s8 ROW;
  s32 TEXT_Y;
  s16 Y;
  TutorialNode *END;
  s8 i;
  s8 j;
  s32 OFFSET;
  int FIRST;
  s8 CURRENT;
  u8 COLOR;
  s16 SCROLL;

  Gfx2DStateBegin();
  Gfx2DStateTransform(LIST_X, LIST_Y, 300.0f, 1.0f);
  Gfx2DStateEnd();
  SCROLL = MENU->W.SCROLL;
  // the first row on the screen
  ROW = SCROLL / ROW_HEIGHT;
  END = (TutorialNode *)&MENU->W.ENTRIES.END;
  NODE = END->next;
  i = ROW;
  if (i >= 0) {
    while (i > 0) {
      NODE = NODE->next;
      i--;
    }
  } else {
    while (i < 0) {
      NODE = NODE->prev;
      i++;
    }
  }
  Y = 8 - SCROLL % ROW_HEIGHT;
  TEXT_Y = Y + (s16)((ROW_HEIGHT - TextLineHeight(-1, 1.0f)) >> 1);
  for (; row_is_shown(MENU, ROW, &FIRST, &OFFSET) && NODE != END; NODE = NODE->next, TEXT_Y += ROW_HEIGHT, Y += ROW_HEIGHT, ROW++) {
    if (NODE->val->LESSON < 0) {
      // a heading, a line between two ornaments
      GXColor WHITE;
      int PLACE_Y;
      int TOP;
      s32 X;
      s16 LINE_Y;

      X = (s16)((ROW_HEIGHT - (s16)(lbl_803765EC.y1 - lbl_803765EC.y0)) >> 1);
      LINE_Y = line_y(X);
      TexturesInitTexObj(pictures(MENU), TUTORIAL_TEXTURE, TUTORIAL_PICTURE_ORNAMENT);
      use_picture();
      Gfx2DBeginDraw(1);
      TOP = (s16)(((s8)(ROW - FIRST) * ROW_HEIGHT) + 8 - OFFSET);
      PLACE_Y = TOP + X;
      draw_ornament(8.0f, PLACE_Y);
      Gfx2DFlipPictureX();
      X = right_edge(lbl_803765EC.x1 - lbl_803765EC.x0);
      use_picture();
      Gfx2DBeginDraw(1);
      draw_ornament(X, PLACE_Y);
      WHITE.r = 0xFF;
      WHITE.g = 0xFF;
      WHITE.b = 0xFF;
      WHITE.a = 0x4C;
      PLACE_Y = (s16)(lbl_803765EC.x1 - lbl_803765EC.x0);
      X = right_edge(PLACE_Y);
      use_plain();
      Gfx2DBeginDraw(4);
      {
        f32 HEIGHT = 0.5f + (s16)(TOP + LINE_Y);
        Gfx2DSetCorners(0.5f + (s16)(PLACE_Y + 8), HEIGHT, 0.5f + X, HEIGHT);
      }
      Gfx2DSetGXColor(WHITE);
      Gfx2DEndDraw();
    } else {
      CURRENT = TutorialGetFirstRow(MENU, (u8)NODE->val->CHAPTER);
      // the first row of a group has the name of the group at its left
      if (CURRENT == ROW) {
        char *NAME = key_text(MENU->W.CHAPTERS, NODE->val->CHAPTER);
        s32 PICKED = 0;
        s32 KEY;
        TutorialNode *HAND = (TutorialNode *)MENU->W.ENTRIES.END.NEXT;
        j = (u8)MENU->W.ROW;
        KEY = NODE->val->CHAPTER;
        if (j >= 0) {
          while (j > 0) {
            HAND = HAND->next;
            j--;
          }
        } else {
          while (j < 0) {
            HAND = HAND->prev;
            j++;
          }
        }
        switch (MENU->W.SECTION) {
        case TUTORIAL_GROUPS:
          PICKED = KEY == MENU->W.GROUP ? 1 : 0;
          break;
        case TUTORIAL_LESSONS:
          switch (MENU->W.MODE) {
          case TUTORIAL_BY_CHAPTER:
            PICKED = KEY == HAND->val->CHAPTER ? 1 : 0;
            break;
          case TUTORIAL_BY_CATEGORY:
            PICKED = KEY == HAND->val->CATEGORY ? 1 : 0;
            break;
          case TUTORIAL_BY_INITIAL:
            PICKED = KEY == HAND->val->INITIAL ? 1 : 0;
            break;
          }
          break;
        }
        TutorialDrawPlate(MENU, 19, Y + 3, 90, 26, PICKED, NAME);
      }
      // grey while the lesson is not in the list yet, green until it has been read
      COLOR = TEXT_GREY;
      if (UnitTstSkill(lbl_8033A708.LESSONS_LISTED, NODE->val->LESSON)) {
        COLOR = UnitTstSkill(lbl_8033A708.LESSONS_READ, NODE->val->LESSON) ? TEXT_WHITE : TEXT_DEEP_GREEN_PULSING;
      }
      use_text();
      TextQueueStyled(136, TEXT_Y, COLOR, 1, 0, title_of(NODE->val), 1.0f, 0.0f);
      use_text();
      TextQueueStyled(328, TEXT_Y, COLOR, 1, 0, key_text(MENU->W.CATEGORIES, NODE->val->CATEGORY), 1.0f, 0.0f);
    }
  }
}
#pragma pop

static inline s16 rect_width(Rect16 *RECT) {
  return RECT->x1 - RECT->x0;
}

static inline s16 rect_height(Rect16 *RECT) {
  return RECT->y1 - RECT->y0;
}

static inline void pick_picture(TutorialMenuProc *MENU, s32 PICTURE) {
  TexturesInitTexObj(MENU->W.TEXTURE, TUTORIAL_TEXTURE, PICTURE);
}

static inline void draw_part(f32 X, f32 Y, Rect16 *PART) {
  s16 WIDTH;
  s16 HEIGHT;
  HEIGHT = PART->y1 - PART->y0;
  WIDTH = PART->x1 - PART->x0;
  Gfx2DSetPiece(X, Y, PART->x0, PART->y0, WIDTH, HEIGHT);
}

static inline void draw_whole_part(s16 X, s16 Y, Rect16 *PART) {
  use_picture();
  Gfx2DBeginDraw(1);
  draw_part(X, Y, PART);
}

// draws a picture over a rectangle, larger than it is
static inline void stretch_part(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, Rect16 *PART) {
  use_picture();
  Gfx2DBeginDraw(9);
  Gfx2DSetRect(X, Y, WIDTH, HEIGHT);
  Gfx2DSetPicturePart(PART->x0, PART->y0, rect_width(PART), rect_height(PART));
  Gfx2DSetTileStart(0.0f, 0.0f);
  Gfx2DEndDraw();
}

static inline s16 bottom_part_y(Rect16 *PART) {
  return 306 - rect_height(PART);
}

// a line down the rows between two columns has a top, a bottom and a stretched middle, whose length this is
static inline s16 line_height(s16 TOP, Rect16 *BOTTOM) {
  return 302 - TOP - rect_height(BOTTOM);
}

static inline s16 middle_width(s16 LEFT, Rect16 *RIGHT) {
  return 544 - LEFT - rect_width(RIGHT);
}

// the middle part of a line between two columns, below its top part
static inline void stretch_line(f32 X, s16 *WIDTH, s16 TOP, s16 LENGTH, Rect16 *PART) {
  use_picture();
  Gfx2DBeginDraw(9);
  Gfx2DSetRect(X, (s16)(TOP + 4), *WIDTH, LENGTH);
  Gfx2DSetPicturePart(PART->x0, PART->y0, rect_width(PART), rect_height(PART));
  Gfx2DSetTileStart(0.0f, 0.0f);
  Gfx2DEndDraw();
}

static inline void stretch_bottom(s32 Y, s16 X, s16 WIDTH, s16 HEIGHT, Rect16 *PART) {
  use_picture();
  Gfx2DBeginDraw(9);
  Gfx2DSetRect(X, (s16)Y, WIDTH, HEIGHT);
  Gfx2DSetPicturePart(PART->x0, PART->y0, rect_width(PART), rect_height(PART));
  Gfx2DSetTileStart(0.0f, 0.0f);
  Gfx2DEndDraw();
}

static inline void draw_side_line(f32 X, f32 TOP, f32 BOTTOM, GXColor COLOR) {
  Gfx2DSetCorners(X, TOP, X, BOTTOM);
  Gfx2DSetGXColor(COLOR);
  Gfx2DEndDraw();
}

static inline s32 frame_bottom(s16 TOP_HEIGHT) {
  return TOP_HEIGHT + 310;
}

// the frame around the rows, the words over the columns and the lines between them
void TutorialDrawFrame(TutorialMenuProc *MENU) {
  s16 MIDDLE_HEIGHT;
  s16 HEIGHT;
  s16 WIDTH_1;
  s16 WIDTH_2;
  s16 WIDTH_3;
  Rect16 *PART;
  s16 *STRETCH_HEIGHT;
  s16 *STRETCH_WIDTH;
  s16 LENGTH;
  Rect16 *MIDDLE;
  Rect16 *RIGHT;
  s32 BOTTOM_Y;
  s16 WIDTH;
  int LEFT;
  f32 BOTTOM;
  f32 TOP;

  Gfx2DStateBegin();
  Gfx2DStateTransform(LIST_X, 64.0f, 500.0f, 1.0f);
  Gfx2DStateAlpha(0xFF);
  Gfx2DStateEnd();
  ColumnPictures COLUMNS = COLUMN_PICTURES;
  GXColor LIGHT;
  GXColor DARK;
  pick_picture(MENU, COLUMNS.PICTURE[MENU->W.MODE]);
  use_picture();
  Gfx2DBeginDraw(1);
  PART = (Rect16 *)&lbl_803765B4;
  draw_part(0.0f, 0.0f, PART);
  HEIGHT = PART->y1 - PART->y0;
  LIGHT.r = 0xC5;
  LIGHT.g = 0xA6;
  LIGHT.b = 0x4B;
  LIGHT.a = 0xFF;
  DARK.r = 0x66;
  DARK.g = 0x45;
  DARK.b = 0x18;
  DARK.a = 0xFF;
  use_plain();
  Gfx2DBeginDraw(4);
  BOTTOM_Y = frame_bottom(HEIGHT);
  Gfx2DSetCorners(0.5f, TOP = 0.5f + HEIGHT, 0.5f, BOTTOM = 0.5f + (s16)BOTTOM_Y);
  Gfx2DSetGXColor(LIGHT);
  Gfx2DEndDraw();
  use_plain();
  Gfx2DBeginDraw(4);
  draw_side_line(1.5f, TOP, BOTTOM, DARK);
  use_plain();
  Gfx2DBeginDraw(4);
  draw_side_line(542.5f, TOP, BOTTOM, LIGHT);
  use_plain();
  Gfx2DBeginDraw(4);
  draw_side_line(543.5f, TOP, BOTTOM, DARK);
  pick_picture(MENU, TUTORIAL_PICTURE_BOTTOM_LEFT);
  use_picture();
  Gfx2DBeginDraw(1);
  PART = &lbl_803765F4;
  draw_part(0.0f, (s16)BOTTOM_Y, PART);
  pick_picture(MENU, TUTORIAL_PICTURE_BOTTOM);
  WIDTH = rect_width(PART);
  RIGHT = &lbl_80376604;
  MIDDLE = &lbl_803765FC;
  MIDDLE_HEIGHT = rect_height(MIDDLE);
  STRETCH_HEIGHT = &MIDDLE_HEIGHT;
  stretch_bottom(BOTTOM_Y, LEFT = WIDTH, middle_width(WIDTH, RIGHT), *STRETCH_HEIGHT, MIDDLE);
  pick_picture(MENU, TUTORIAL_PICTURE_BOTTOM_RIGHT);
  draw_whole_part(544 - rect_width(RIGHT), BOTTOM_Y, RIGHT);
  Gfx2DStateBegin();
  Gfx2DStateTransform(LIST_X, LIST_Y, 500.0f, 1.0f);
  Gfx2DStateEnd();
  move_depth(10.0f);
  pick_picture(MENU, TUTORIAL_PICTURE_BACK);
  stretch_part(0, 0, 544, 314, &lbl_803765CC);
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, 500.0f, 1.0f);
  Gfx2DStateEnd();
  Gfx2DStateBegin();
  Gfx2DStateTransform(LIST_X, LIST_Y, 290.0f, 1.0f);
  Gfx2DStateEnd();
  pick_picture(MENU, TUTORIAL_PICTURE_LINE_TOP);
  use_picture();
  Gfx2DBeginDraw(1);
  PART = &lbl_803765D4;
  draw_part(120.0f, 4.0f, PART);
  pick_picture(MENU, TUTORIAL_PICTURE_LINE);
  MIDDLE = &lbl_803765E4;
  RIGHT = &lbl_803765DC;
  HEIGHT = rect_height(PART);
  LENGTH = line_height(HEIGHT, MIDDLE);
  WIDTH_1 = rect_width(RIGHT);
  STRETCH_WIDTH = &WIDTH_1;
  stretch_line(120.0f, STRETCH_WIDTH, HEIGHT, LENGTH, RIGHT);
  pick_picture(MENU, TUTORIAL_PICTURE_LINE_BOTTOM);
  draw_whole_part(120.0f, bottom_part_y(MIDDLE), MIDDLE);
  pick_picture(MENU, TUTORIAL_PICTURE_LINE_TOP);
  use_picture();
  Gfx2DBeginDraw(1);
  PART = &lbl_803765D4;
  draw_part(320.0f, 4.0f, PART);
  pick_picture(MENU, TUTORIAL_PICTURE_LINE);
  MIDDLE = &lbl_803765E4;
  RIGHT = &lbl_803765DC;
  HEIGHT = rect_height(PART);
  LENGTH = line_height(HEIGHT, MIDDLE);
  WIDTH_2 = rect_width(RIGHT);
  STRETCH_WIDTH = &WIDTH_2;
  stretch_line(320.0f, STRETCH_WIDTH, HEIGHT, LENGTH, RIGHT);
  pick_picture(MENU, TUTORIAL_PICTURE_LINE_BOTTOM);
  draw_whole_part(320.0f, bottom_part_y(MIDDLE), MIDDLE);
  if (MENU->W.MODE == TUTORIAL_BY_INITIAL) {
    pick_picture(MENU, TUTORIAL_PICTURE_LINE_TOP);
    use_picture();
    Gfx2DBeginDraw(1);
    PART = &lbl_803765D4;
    draw_part(408.0f, 4.0f, PART);
    pick_picture(MENU, TUTORIAL_PICTURE_LINE);
    MIDDLE = &lbl_803765E4;
    RIGHT = &lbl_803765DC;
    HEIGHT = rect_height(PART);
    LENGTH = line_height(HEIGHT, MIDDLE);
    WIDTH_3 = rect_width(RIGHT);
    STRETCH_WIDTH = &WIDTH_3;
    stretch_line(408.0f, STRETCH_WIDTH, HEIGHT, LENGTH, RIGHT);
    pick_picture(MENU, TUTORIAL_PICTURE_LINE_BOTTOM);
    draw_whole_part(408.0f, bottom_part_y(MIDDLE), MIDDLE);
  }
  ListBarDraw(MENU->W.SCROLLBAR);
}

static inline s8 row_on_screen(s32 ROW, s16 SCROLL) {
  return ROW - SCROLL / ROW_HEIGHT;
}

// the hand goes half of the way to its place on every tick
static inline void move_hand(TutorialMenuProc *MENU, s16 X, s16 Y) {
  if (MENU->W.CURSOR_X < 0 || MENU->W.CURSOR_Y < 0) {
    MENU->W.CURSOR_X = X;
    MENU->W.CURSOR_Y = Y;
  } else {
    MENU->W.CURSOR_X = (MENU->W.CURSOR_X + X + 1) >> 1;
    MENU->W.CURSOR_Y = (MENU->W.CURSOR_Y + Y + 1) >> 1;
  }
}

// not while something stands in front of the menu
static inline u8 hand_moves(TutorialMenuProc *MENU) {
  u8 MOVES = 0;
  if (PROC_OF(MENU)->HOLD == 0 && PROC_OF(MENU)->FREEZE == 0) {
    MOVES = 1;
  }
  return MOVES;
}

#define GLOW_TICKS 8

// the hand, and the glow on the row it is on, which grows when the hand comes over from the groups
void TutorialDrawHand(TutorialMenuProc *MENU) {
  f32 STRENGTH;
  f32 SCALE;
  s16 WIDTH;
  s8 ROW;
  s8 GLOW_ROW;
  s16 Y;
  s32 TEXT_TOP;

  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, 100.0f, 1.0f);
  Gfx2DStateAlpha(0xFF);
  Gfx2DStateEnd();
  switch (MENU->W.SECTION) {
  case TUTORIAL_GROUPS:
    TutorialDrawGroupHand(MENU);
    break;
  case TUTORIAL_LESSONS:
    ROW = row_on_screen((s8)MENU->W.ROW, MENU->W.TARGET);
    TEXT_TOP = (ROW_HEIGHT - TextLineHeight(-1, 1.0f)) >> 1;
    Y = (s16)((s16)TEXT_TOP + LIST_Y + 8) + ROW * ROW_HEIGHT;
    move_hand(MENU, LESSON_HAND_X, Y);
    DrawMovingHand(MENU->W.CURSOR_X, MENU->W.CURSOR_Y, hand_moves(MENU));
    break;
  }
  if (MENU->W.SECTION == TUTORIAL_LESSONS) {
    if (MENU->W.HIGHLIGHT < GLOW_TICKS) {
      MENU->W.HIGHLIGHT++;
    }
  } else if (MENU->W.HIGHLIGHT != 0) {
    MENU->W.HIGHLIGHT--;
  }
  STRENGTH = Ease(5, 0.0f, 1.0f, MENU->W.HIGHLIGHT, 8.0f);
  WIDTH = 352;
  GLOW_ROW = row_on_screen((s8)MENU->W.ROW, MENU->W.TARGET);
  SCALE = MENU->W.HIGHLIGHT / 8.0f;
  Gfx2DStateBegin();
  Gfx2DStateTransformAround(160.0f, (s16)(GLOW_ROW * ROW_HEIGHT + LIST_Y + 8), 310.0f, 176.0f, 16.0f, SCALE, SCALE, 0.0f);
  (*(void (*)(s32 ALPHA))&Gfx2DStateAlpha)((s32)(255.0f * STRENGTH));
  Gfx2DStateEnd();
  switch (SYSTEM_RECORD.lang) {
  case LANGUAGE_ENGLISH:
    WIDTH = 392;
    break;
  }
  DrawMenuGlow(WIDTH >> 1, 16, WIDTH, 0x18, 0x19, 0x4B, 1);
  Gfx2DStateBegin();
  Gfx2DStateAlpha(0xFF);
  Gfx2DStateEnd();
}

static inline s32 half_way(s32 FROM, s32 TO) {
  return (FROM + TO + 1) >> 1;
}

// the hand on the groups
void TutorialDrawGroupHand(TutorialMenuProc *MENU) {
  s8 ROW;
  s16 X;
  s16 Y;
  s16 TEXT_TOP;

  ROW = (s8)TutorialGetFirstRow(MENU, (s8)MENU->W.GROUP) - MENU->W.TARGET / ROW_HEIGHT;
  TEXT_TOP = (ROW_HEIGHT - TextLineHeight(-1, 1.0f)) >> 1;
  X = MENU->W.CURSOR_X;
  Y = (s16)(TEXT_TOP + LIST_Y + 8) + (ROW << 5);
  if (X < 0 || MENU->W.CURSOR_Y < 0) {
    MENU->W.CURSOR_X = GROUP_HAND_X;
    MENU->W.CURSOR_Y = Y;
  } else {
    MENU->W.CURSOR_X = half_way(X, GROUP_HAND_X);
    MENU->W.CURSOR_Y = half_way(MENU->W.CURSOR_Y, Y);
  }
  DrawMovingHand(MENU->W.CURSOR_X, MENU->W.CURSOR_Y, hand_moves(MENU));
}

// brings the rows a step nearer to where they have to be, and wakes the script when they are there
static inline void scroll_rows(TutorialMenuProc *MENU) {
  if (MENU->W.cur() == MENU->W.end()) {
    ProcWake(PROC_OF(MENU));
    return;
  }
  if (MENU->W.cur() < MENU->W.end()) {
    MENU->W.SCROLL = MENU->W.SCROLL_STEP + MENU->W.cur();
  } else {
    MENU->W.SCROLL = MENU->W.cur() - MENU->W.SCROLL_STEP;
  }
  ListBarSetPosition(MENU->W.SCROLLBAR, MENU->W.cur());
  if (MENU->W.cur() == MENU->W.end()) {
    ProcWake(PROC_OF(MENU));
  }
}

static inline void move_help(TutorialMenuProc *MENU, Pt &PLACE) {
  if ((u8)HelpIsOpen(&lbl_8033AD68)) {
    char *KEY;
    PLACE = TutorialGetHandPlace(MENU);
    KEY = help_key(MENU);
    HelpGoToText(&lbl_8033AD68, (u8 *)KEY, PLACE.v[0], PLACE.v[1]);
  }
}

static inline TutorialNode *walk_rows(TutorialNode *NODE, s8 STEPS) {
  if (STEPS >= 0) {
    for (; STEPS > 0; --STEPS) {
      NODE = NODE->next;
    }
    return NODE;
  }
  for (; STEPS < 0; ++STEPS) {
    NODE = NODE->prev;
  }
  return NODE;
}

struct ListPlace {
  TutorialNode *NODE;
};

static inline ListPlace place_of(TutorialNode *NODE) {
  ListPlace PLACE;
  PLACE.NODE = NODE;
  return PLACE;
}

static inline TutorialNode *walk_from(ListPlace FROM, s8 STEPS) {
  ListPlace AT = FROM;
  return walk_rows(AT.NODE, STEPS);
}

static inline TutorialNode *lesson_at(TutorialMenuProc *MENU, s8 ROW) {
  return walk_from(place_of((TutorialNode *)MENU->W.ENTRIES.END.NEXT), ROW);
}

// up and down. held down the hand stops at an end, a new press takes it to the other one
static inline void move_through(s8 *AT, u32 COUNT, u32 TRIG, u32 REPEAT) {
  if (REPEAT & PAD_ANY_UP) {
    if (*AT == 0) {
      if (TRIG == REPEAT) {
        *AT = COUNT - 1;
      }
    } else {
      *AT = *AT - 1;
    }
  } else if (REPEAT & PAD_ANY_DOWN) {
    if (COUNT - 1 == (s32)*AT) {
      if (TRIG == REPEAT) {
        *AT = 0;
      }
    } else {
      *AT = *AT + 1;
    }
  }
}

// the same with a register of its own for the last row
static inline void move_through_lessons(s8 *ROW, register u32 COUNT, u32 TRIG, u32 REPEAT, s8 *OLD) {
  if (REPEAT & PAD_ANY_UP) {
    if (*ROW == 0) {
      if (TRIG == REPEAT) {
        *ROW = COUNT - 1;
      }
    } else {
      *ROW = *ROW - 1;
    }
  } else if (REPEAT & PAD_ANY_DOWN) {
    *OLD = *ROW;
    --COUNT;
#ifdef __MWERKS__
    asm { mr COUNT, COUNT }
#endif
    if (COUNT == (s32)*OLD) {
      if (TRIG == REPEAT) {
        *ROW = 0;
      }
    } else {
      *ROW = *OLD + 1;
    }
  }
}

// the hand is on the lessons: up, down, and left back to the group of the lesson
void TutorialMoveLessons(TutorialMenuProc *MENU) {
  Pt PLACE;
  Pt GROUP_PLACE;
  s8 OLD;
  u32 HELD;
  u32 REPEAT;
  u32 TRIG;
  s8 BEFORE;
  s8 *ROW;
  Pad802F9918 *PLAYER;
  TutorialNode *NODE;
  u8 GROUP;

  OLD = *(volatile s8 *)&MENU->W.ROW;
  REPEAT = (PLAYER = PLAYER_PAD)->rep;
  HELD = PLAYER->held;
  TRIG = HELD & (PLAYER->prev ^ HELD);
  ROW = &MENU->W.ROW;
  move_through_lessons(ROW, MENU->W.ENTRIES.COUNT, TRIG, REPEAT, &BEFORE);
  if (OLD != *ROW) {
    if ((u8)TutorialFollowHand(MENU, ROW, OLD)) {
      if (abs(OLD - *ROW) <= 2) {
        scroll_rows(MENU);
        ProcGoto(PROC_OF(MENU), 4);
      } else if (*ROW < OLD) {
        MENU->W.SCROLL = 0;
        MENU->W.TARGET = 0;
        ListBarSetPosition(MENU->W.SCROLLBAR, MENU->W.cur());
      } else {
        MENU->W.SCROLL = MENU->W.TARGET;
        ListBarSetPosition(MENU->W.SCROLLBAR, MENU->W.cur());
      }
    }
    move_help(MENU, PLACE);
    SFXPlay("SFX_SYS_TUT_MOVE1", 100);
    return;
  }
  if (TRIG & PAD_ANY_LEFT) {
    NODE = lesson_at(MENU, *ROW);
    switch (MENU->W.MODE) {
    case TUTORIAL_BY_CHAPTER:
      GROUP = NODE->val->CHAPTER;
      break;
    case TUTORIAL_BY_CATEGORY:
      GROUP = NODE->val->CATEGORY;
      break;
    case TUTORIAL_BY_INITIAL:
      GROUP = NODE->val->INITIAL;
      break;
    }
    MENU->W.GROUP = GROUP;
    set_section(MENU, TUTORIAL_GROUPS);
    if ((u8)TutorialScrollToGroup(MENU, (s8)MENU->W.GROUP)) {
      MENU->W.SCROLL_STEP = 16;
      scroll_rows(MENU);
      ProcGoto(PROC_OF(MENU), 4);
    }
    move_help(MENU, GROUP_PLACE);
    SFXPlay("SFX_SYS_CURSOR_WINDOW_MOVE2", 100);
  }
}

// is a row in the frame
static inline u8 row_is_in_frame(TutorialMenuProc *MENU, s8 ROW) {
  struct { s8 FIRST; s32 LAST; } SHOWN;
  SHOWN.FIRST = MENU->W.SCROLL / ROW_HEIGHT;
  SHOWN.LAST = SHOWN.FIRST + ROWS_SHOWN;
  if (MENU->W.SCROLL % ROW_HEIGHT != 0) {
    SHOWN.LAST = SHOWN.FIRST + ROWS_SHOWN + 1;
  }
  return is_between(ROW, SHOWN.FIRST, SHOWN.LAST);
}

static inline u8 last_row_is_in_frame(TutorialMenuProc *MENU, s8 ROW, s8 *FIRST) {
  s32 LAST;
  *FIRST = MENU->W.SCROLL / ROW_HEIGHT;
  LAST = *FIRST + ROWS_SHOWN;
  if (MENU->W.SCROLL % ROW_HEIGHT != 0) {
    LAST = *FIRST + ROWS_SHOWN + 1;
  }
  return is_between(ROW, *FIRST, LAST);
}

// says where the rows have to scroll to so that a whole group is in the frame, with a row above and below it. 0 when it is there
// already
s32 TutorialScrollToGroup(TutorialMenuProc *MENU, s32 GROUP) {
  s8 TOP;
  s32 SCROLLS;
  s8 FIRST;
  s8 LAST;
  s8 COUNT;

  SCROLLS = 0;
  FIRST = TutorialGetFirstRow(MENU, GROUP);
  LAST = TutorialGetLastRow(MENU, GROUP);
  COUNT = MENU->W.ENTRIES.COUNT;
  if (FIRST > 0) {
    FIRST--;
  }
  if (LAST < COUNT - 1) {
    LAST++;
  }
  if (!row_is_in_frame(MENU, FIRST)) {
    if ((s8)(MENU->W.SCROLL / ROW_HEIGHT) < FIRST) {
      SCROLLS = TutorialScrollDownToGroup(MENU, GROUP);
    } else {
      SCROLLS = TutorialScrollUpToGroup(MENU, GROUP);
    }
  } else if (!last_row_is_in_frame(MENU, LAST, &TOP)) {
    if ((s8)(MENU->W.SCROLL / ROW_HEIGHT) < LAST) {
      SCROLLS = TutorialScrollDownToGroup(MENU, GROUP);
    } else {
      SCROLLS = TutorialScrollUpToGroup(MENU, GROUP);
    }
  }
  return SCROLLS;
}

static inline bool lies_between(s8 FIRST, s8 ROW, s8 LAST) {
  return FIRST <= ROW && ROW <= LAST;
}

// up, until the first row of the group is at the top
s32 TutorialScrollUpToGroup(TutorialMenuProc *MENU, s32 GROUP) {
  s16 SCROLL;
  s32 LAST;
  s8 LAST_ROW;
  s8 FIRST;
  s32 TOP;
  s8 ROW;

  ROW = TutorialGetFirstRow(MENU, GROUP);
  if (ROW > 0) {
    ROW--;
  }
  SCROLL = MENU->W.SCROLL;
  TOP = SCROLL / ROW_HEIGHT;
  FIRST = TOP;
  LAST = FIRST + ROWS_SHOWN;
  if (SCROLL % ROW_HEIGHT != 0) {
    LAST = FIRST + ROWS_SHOWN + 1;
  }
  LAST_ROW = LAST;
  if (!lies_between(FIRST, ROW, LAST_ROW)) {
    MENU->W.TARGET = SCROLL - (s8)((s8)TOP - ROW) * ROW_HEIGHT;
    return 1;
  }
  return 0;
}

static inline u8 row_shows(const TutorialMenuProc *MENU, s8 ROW, s16 *SCROLL) {
  s8 FIRST;
  s8 LAST;
  *SCROLL = MENU->W.SCROLL;
  FIRST = *SCROLL / ROW_HEIGHT;
  LAST = *SCROLL % ROW_HEIGHT != 0 ? FIRST + ROWS_SHOWN + 1 : FIRST + ROWS_SHOWN;
  return is_between(ROW, FIRST, LAST);
}

// down, until the last row of the group is at the bottom, or the first one at the top when the group is too long for that
s32 TutorialScrollDownToGroup(TutorialMenuProc *MENU, s32 GROUP) {
  s8 FIRST;
  s8 LAST;
  s16 SCROLL;
  s8 COUNT;

  FIRST = TutorialGetFirstRow(MENU, GROUP);
  LAST = TutorialGetLastRow(MENU, GROUP);
  if (FIRST > 0) {
    FIRST--;
  }
  if (LAST < MENU->W.ENTRIES.COUNT - 1) {
    LAST++;
  }
  COUNT = LAST - FIRST + 1;
  if (!row_shows(MENU, LAST, &SCROLL)) {
    if (COUNT <= ROWS_SHOWN + 1) {
      s32 DISTANCE = (s8)(LAST - ((s8)(SCROLL / ROW_HEIGHT) + ROWS_SHOWN)) * ROW_HEIGHT;
      MENU->W.TARGET = DISTANCE + SCROLL;
    } else {
      MENU->W.TARGET = SCROLL - (s8)((s8)(SCROLL / ROW_HEIGHT) - FIRST) * ROW_HEIGHT;
    }
    return 1;
  }
  return 0;
}

static inline BackIt find_back(BackIt FIRST, BackIt LAST, StartsChapter WANTED) {
  while (FIRST != LAST && !WANTED(*FIRST)) {
    ++FIRST;
  }
  return FIRST;
}
static inline BackIt find_back(BackIt FIRST, BackIt LAST, StartsCategory WANTED) {
  while (FIRST != LAST && !WANTED(*FIRST)) {
    ++FIRST;
  }
  return FIRST;
}
static inline BackIt find_back(BackIt FIRST, BackIt LAST, StartsInitial WANTED) {
  while (FIRST != LAST && !WANTED(*FIRST)) {
    ++FIRST;
  }
  return FIRST;
}

static inline s32 count_back(const BackIt &BEGIN, const BackIt &END) {
  BackIt FIRST = BEGIN;
  BackIt LAST = END;
  s32 COUNT = 0;
  while (FIRST != LAST) {
    ++FIRST;
    COUNT++;
  }
  return COUNT;
}

// the row of the last lesson in a group
s8 TutorialGetLastRow(const TutorialMenuProc *MENU, s32 GROUP) {
  BackIt FOUND;
  BackIt BEGIN = ROWS_OF(MENU)->back_begin();
  BackIt END = ROWS_OF(MENU)->back_end();

  switch (MENU->W.MODE) {
  case TUTORIAL_BY_CHAPTER:
    FOUND = find_back(BEGIN, END, StartsChapter((u8)GROUP));
    break;
  case TUTORIAL_BY_CATEGORY:
    FOUND = find_back(BEGIN, END, StartsCategory((u8)GROUP));
    break;
  case TUTORIAL_BY_INITIAL:
    FOUND = find_back(BEGIN, END, StartsInitial((u8)GROUP));
    break;
  }
  while ((*FOUND)->LESSON < 0) {
    ++FOUND;
  }
  return count_back(FOUND, END) - 1;
}

// the hand stands at the top of the frame or over it: takes it up to the next lesson, past a heading, and the rows with it. there is
// always one row more to see, except at the ends
static inline s32 follow_up(TutorialMenuProc *MENU, s8 *ROW, u32 *AT) {
  s32 SCROLLS;
  TutorialNode *NODE;

  SCROLLS = 0;
  NODE = walk_rows((TutorialNode *)MENU->W.ENTRIES.END.NEXT, *ROW);
  for (;;) {
    *AT = *(const u8 *)ROW;
    if (((s8)*AT >= 0 && (s8)(*AT - MENU->W.TARGET / ROW_HEIGHT) < 0) || ((s8)*AT > 0 && (s8)(*AT - MENU->W.TARGET / ROW_HEIGHT) == 0)) {
      SCROLLS = 1;
      MENU->W.TARGET = MENU->W.SCROLL - ((s8)((s8)(MENU->W.SCROLL / ROW_HEIGHT) - *AT + 1) * ROW_HEIGHT);
    }
    if (NODE->val->LESSON >= 0) break;
    NODE = NODE->prev;
    (*ROW)--;
  }
  return SCROLLS;
}

static inline s32 follow_down(TutorialMenuProc *MENU, s8 *ROW, s32 *DISTANCE, s32 *AT, s32 *SCROLL, u32 *LAST, s32 *SCROLLS) {
  TutorialNode *NODE;
  s8 STEPS;

  *SCROLLS = 0;
  NODE = walk_rows((TutorialNode *)MENU->W.ENTRIES.END.NEXT, *ROW);
  for (;;) {
    *AT = *ROW;
    *LAST = MENU->W.ENTRIES.COUNT - 1;
    if ((*AT <= *LAST && (s8)(*AT - MENU->W.TARGET / ROW_HEIGHT) > ROWS_SHOWN) || (*AT < *LAST && (s8)(*AT - MENU->W.TARGET / ROW_HEIGHT) == ROWS_SHOWN)) {
      *SCROLL = MENU->W.SCROLL;
      STEPS = *AT - ((s8)(*SCROLL / ROW_HEIGHT) + ROWS_SHOWN);
      if (*AT < *LAST) STEPS++;
      *SCROLLS = 1;
      *DISTANCE = STEPS * ROW_HEIGHT;
      MENU->W.TARGET = *DISTANCE + *SCROLL;
    }
    if (NODE->val->LESSON >= 0) break;
    NODE = NODE->next;
    (*ROW)++;
  }
  return *SCROLLS;
}

// the hand has moved from PREVIOUS to ROW. it skips the headings, and the rows follow it. 1 when they have to scroll
s32 TutorialFollowHand(TutorialMenuProc *MENU, s8 *ROW, s8 PREVIOUS) {
  s32 DOWN_SCROLLS;
  u32 LAST;
  s32 SCROLLS;
  u32 UP_AT;
  s32 SCROLL;
  s32 AT;
  s32 DISTANCE;

  SCROLLS = 0;
  if (*ROW < PREVIOUS) {
    SCROLLS = follow_up(MENU, ROW, &UP_AT);
  } else if (PREVIOUS < *ROW) {
    SCROLLS = follow_down(MENU, ROW, &DISTANCE, &AT, &SCROLL, &LAST, &DOWN_SCROLLS);
  }
  return SCROLLS;
}

// the hand is on the groups: up, down, and right to the lessons of the group
void TutorialMoveGroups(TutorialMenuProc *MENU) {
  Pt PLACE;
  Pt LESSON_PLACE;
  u32 COUNT;
  s8 OLD;
  u32 REPEAT;
  Pad802F9918 *PLAYER;
  u32 TRIG;
  u32 HELD;
  s8 LAST;
  s8 FIRST;

  COUNT = TutorialCountGroups(MENU);
  OLD = *(volatile s8 *)&MENU->W.GROUP;
  REPEAT = (PLAYER = PLAYER_PAD)->trig;
  HELD = PLAYER->held;
  TRIG = HELD & (PLAYER->prev ^ HELD);
  move_through(&MENU->W.GROUP, COUNT, TRIG, REPEAT);
  if (OLD != MENU->W.GROUP) {
    if ((*(u8 (*)(TutorialMenuProc *MENU, s8 GROUP))&TutorialScrollToGroup)(MENU, MENU->W.GROUP)) {
      if (abs(OLD - MENU->W.GROUP) == 1) {
        MENU->W.SCROLL_STEP = 16;
        scroll_rows(MENU);
        ProcGoto(PROC_OF(MENU), 4);
      } else if (MENU->W.GROUP < OLD) {
        MENU->W.ROW = 0;
        MENU->W.SCROLL = 0;
        MENU->W.TARGET = 0;
        ListBarSetPosition(MENU->W.SCROLLBAR, MENU->W.cur());
      } else {
        MENU->W.ROW = TutorialGetFirstRow(MENU, (u8)MENU->W.GROUP);
        MENU->W.SCROLL = MENU->W.TARGET;
        ListBarSetPosition(MENU->W.SCROLLBAR, MENU->W.cur());
      }
    }
    move_help(MENU, PLACE);
    SFXPlay("SFX_SYS_CURSOR_WINDOW_MOVE1", 100);
    return;
  }
  if (TRIG & PAD_ANY_RIGHT) {
    FIRST = TutorialGetFirstRow(MENU, (u8)MENU->W.GROUP);
    LAST = TutorialGetLastRow(MENU, (u8)MENU->W.GROUP);
    set_section(MENU, TUTORIAL_LESSONS);
    if (MENU->W.ROW > LAST) {
      MENU->W.ROW = LAST;
    }
    if (MENU->W.ROW < FIRST) {
      MENU->W.ROW = FIRST;
    }
    if ((u8)TutorialEnterLessons(MENU, &MENU->W.ROW)) {
      MENU->W.SCROLL_STEP = 16;
      scroll_rows(MENU);
      ProcGoto(PROC_OF(MENU), 4);
    }
    move_help(MENU, LESSON_PLACE);
    SFXPlay("SFX_SYS_CURSOR_WINDOW_MOVE2", 100);
  }
}

// the same as TutorialFollowHand for a hand that has just come over from the groups
s32 TutorialEnterLessons(TutorialMenuProc *MENU, s8 *ROW) {
  s32 DOWN_SCROLLS;
  u32 LAST;
  s32 SCROLLS;
  u32 UP_AT;
  s32 SCROLL;
  s32 AT;
  s32 DISTANCE;
  s8 TOP;
  s8 BOTTOM;
  s8 CURRENT;

  SCROLLS = 0;
  TOP = MENU->W.SCROLL / ROW_HEIGHT;
  BOTTOM = (MENU->W.SCROLL % ROW_HEIGHT) ? TOP + ROWS_SHOWN + 1 : TOP + ROWS_SHOWN;
  CURRENT = *ROW;
  if (CURRENT <= TOP) {
    SCROLLS = follow_up(MENU, ROW, &UP_AT);
  } else if (BOTTOM <= CURRENT) {
    SCROLLS = follow_down(MENU, ROW, &DISTANCE, &AT, &SCROLL, &LAST, &DOWN_SCROLLS);
  }
  return SCROLLS;
}

// true for the first row of each group, when it is asked about one row after the other
struct NewChapter {
  s8 LAST;
  NewChapter() : LAST(-1) {}
  bool operator()(TutorialEntry *ENTRY) {
    if (LAST != ENTRY->CHAPTER) { LAST = ENTRY->CHAPTER; return true; }
    return false;
  }
};
struct NewCategory {
  s8 LAST;
  NewCategory() : LAST(-1) {}
  bool operator()(TutorialEntry *ENTRY) {
    if (LAST != ENTRY->CATEGORY) { LAST = ENTRY->CATEGORY; return true; }
    return false;
  }
};
struct NewInitial {
  s8 LAST;
  NewInitial() : LAST(-1) {}
  bool operator()(TutorialEntry *ENTRY) {
    if (LAST != ENTRY->INITIAL) { LAST = ENTRY->INITIAL; return true; }
    return false;
  }
};

inline s32 count_groups(RowIt FIRST, RowIt LAST, NewChapter IS_NEW) {
  s32 COUNT = 0;
  for (; FIRST != LAST; ++FIRST) {
    if (IS_NEW(*FIRST)) ++COUNT;
  }
  return COUNT;
}
inline s32 count_groups(RowIt FIRST, RowIt LAST, NewCategory IS_NEW) {
  s32 COUNT = 0;
  for (; FIRST != LAST; ++FIRST) {
    if (IS_NEW(*FIRST)) ++COUNT;
  }
  return COUNT;
}
inline s32 count_groups(RowIt FIRST, RowIt LAST, NewInitial IS_NEW) {
  s32 COUNT = 0;
  for (; FIRST != LAST; ++FIRST) {
    if (IS_NEW(*FIRST)) ++COUNT;
  }
  return COUNT;
}

inline s32 count_chapters(const RowList *ROWS) {
  return count_groups(ROWS->begin(), ROWS->end(), NewChapter());
}
inline s32 count_categories(const RowList *ROWS) {
  return count_groups(ROWS->begin(), ROWS->end(), NewCategory());
}
inline s32 count_initials(const RowList *ROWS) {
  return count_groups(ROWS->begin(), ROWS->end(), NewInitial());
}

// how many groups the tab has
s32 TutorialCountGroups(const TutorialMenuProc *MENU) {
  s32 COUNT;
  switch (MENU->W.MODE) {
  case TUTORIAL_BY_CHAPTER:
    { const RowList *ROWS = ROWS_OF(MENU); COUNT = count_chapters(ROWS); }
    break;
  case TUTORIAL_BY_CATEGORY:
    { const RowList *ROWS = ROWS_OF(MENU); COUNT = count_categories(ROWS); }
    break;
  case TUTORIAL_BY_INITIAL:
    { const RowList *ROWS = ROWS_OF(MENU); COUNT = count_initials(ROWS); }
    break;
  }
  return COUNT;
}

// plays the lesson the hand is on. it counts as read, and its event script brings the menu back at the end (TutorialResume)
void TutorialStartLesson(TutorialMenuProc *MENU) {
  TutorialNode *NODE;

  NODE = walk_rows((TutorialNode *)MENU->W.ENTRIES.END.NEXT, (u8)MENU->W.ROW);
  SkillSetAdd((u32 *)lbl_8033A708.LESSONS_READ, (u8)NODE->val->LESSON);
  VmFindFunction("TutEntryCommon");
  VmPushArgument((uptr)PORT_BWORD(NODE->val->SCRIPT));
  VmPushArgument((uptr)PORT_BWORD(NODE->val->FUNCTION));
  VmCallFound();
  EventRunFunction("ComebackFunc", PROC_OF(MENU));
}

// a on a lesson. one that isn't there yet, or has no script, leaves the menu as it is
void TutorialPick(TutorialMenuProc *MENU) {
  TutorialNode *NODE = walk_rows((TutorialNode *)MENU->W.ENTRIES.END.NEXT, (s8)MENU->W.ROW);

  if (!UnitTstSkill(lbl_8033A708.LESSONS_LISTED, (u8)NODE->val->LESSON)) {
    ProcGoto(PROC_OF(MENU), 1);
    SFXPlay("SFX_SYS_MISS1", 100);
    return;
  }
  if (PORT_BPTR(void, NODE->val->SCRIPT) == NULL || PORT_BPTR(void, NODE->val->FUNCTION) == NULL) {
    ProcGoto(PROC_OF(MENU), 1);
    SFXPlay("SFX_SYS_MISS1", 100);
    return;
  }
  SFXPlay("SFX_SYS_SELECT3", 100);
}

void TutorialScroll(TutorialMenuProc *MENU) {
  scroll_rows(MENU);
}

#ifdef __MWERKS__
// a scroll bar with its destructor in the seventh place of the table
struct DrawnBar {
  u8 PAD[0x2C];
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6(s32 FREE);
};
#endif

// the destructor of the list and those of its two bases, each asks once more
inline void destroy_base(TutorialList *LIST) {
  if (LIST != NULL) {
    LIST->clear();
  }
}
inline void destroy_middle(TutorialList *LIST) {
  if (LIST != NULL) {
    destroy_base(LIST);
  }
}
inline void destroy_list(TutorialList *LIST) {
  if (LIST != NULL) {
    destroy_middle(LIST);
  }
}

// the menu closes. it remembers where it was
void TutorialClose(TutorialMenuProc *MENU) {
  TUTORIAL_LAST_MODE = MENU->W.MODE;
  TUTORIAL_LAST_SECTION = MENU->W.SECTION;
  TUTORIAL_LAST_GROUP = MENU->W.GROUP;
  TUTORIAL_LAST_ROW = MENU->W.ROW;
  TUTORIAL_LAST_HIGHLIGHT = MENU->W.HIGHLIGHT;
  TUTORIAL_LAST_SCROLL = MENU->W.SCROLL;
  TUTORIAL_LAST_TARGET = MENU->W.TARGET;
  TUTORIAL_LAST_CURSOR[0] = MENU->W.CURSOR_X;
  TUTORIAL_LAST_CURSOR[1] = MENU->W.CURSOR_Y;
  ModuleRelease(MENU->W.TEXT_MODULE);
  TexturesRelease(MENU->W.TEXTURE);
#ifdef __MWERKS__
  if (((DrawnBar *)MENU->W.SCROLLBAR) != NULL) {
    ((DrawnBar *)MENU->W.SCROLLBAR)->v6(1);
  }
#else
  port_scrollbar_delete(MENU->W.SCROLLBAR);
#endif
  TextBandDestroy(MENU->W.CAPTION, 1);
  if (MENU != NULL) {
    destroy_list(&MENU->W.ENTRIES);
  }
}

void TutorialReopen(TutorialMenuProc *MENU) {
  TutorialMakeRows(MENU);
}

#ifndef __MWERKS__
static void draw_tutorial_background(Proc802B0BB8 *PARENT) {
  TutorialDrawBackground(PROC_VIEW_OF(TutorialMenuProc, PARENT));
}

static void draw_tutorial_menu(Proc802B0BB8 *PARENT) {
  TutorialDrawHand((TutorialMenuProc *)PARENT);
}
#endif

// opens the menu when its files are there: a row for each lesson of TUT_DATA, and all as it was the last time
void TutorialMakeRows(TutorialMenuProc *MENU) {
  TutorialEntry *LESSONS;
  u32 COUNT;
  u32 i;
  PORT_BE32(u32) *TABLE;
  TutorialScrollBar *BAR;
  void *CAPTION;

  MENU->W.CHAPTERS = (PORT_BP32(char) *)IdentFind2("TUT_CHAPTER");
  MENU->W.CATEGORIES = (PORT_BP32(char) *)IdentFind2("TUT_CATEGORY");
  MENU->W.INITIALS = (PORT_BP32(char) *)IdentFind2("TUT_INITIAL");
  TABLE = (PORT_BE32(u32) *)IdentFind2("TUT_DATA");
  COUNT = PORT_RD32(u32, *TABLE);
  LESSONS = (TutorialEntry *)(TABLE + 1);
  for (i = 0; i < COUNT; i++) {
    TutorialEntry *ROW = &LESSONS[i];
    MENU->W.ENTRIES.push_back(ROW);
  }
  MENU->W.MODE = (s8)TUTORIAL_LAST_MODE;
  MENU->W.SECTION = (s8)TUTORIAL_LAST_SECTION;
  MENU->W.GROUP = (s8)TUTORIAL_LAST_GROUP;
  MENU->W.ROW = (s8)TUTORIAL_LAST_ROW;
  MENU->W.HIGHLIGHT = (s8)TUTORIAL_LAST_HIGHLIGHT;
  MENU->W.SCROLL = TUTORIAL_LAST_SCROLL;
  MENU->W.TARGET = TUTORIAL_LAST_TARGET;
  MENU->W.CURSOR_X = TUTORIAL_LAST_CURSOR[0];
  MENU->W.CURSOR_Y = TUTORIAL_LAST_CURSOR[1];
  BAR = (TutorialScrollBar *)__nw__FUl(sizeof(TutorialScrollBar));
  if (BAR != NULL) {
    ListBarConstruct(BAR);
    BAR->VT = &SOUND_ROOM_BAR_TABLE;
  }
  MENU->W.SCROLLBAR = BAR;
  ListBarSetPlace(MENU->W.SCROLLBAR, 554, 106, 272);
  ListBarSetArrows(MENU->W.SCROLLBAR, 1);
  CAPTION = __nw__FUl(sizeof(Caption80056BE0));
  if (CAPTION != NULL) {
    CAPTION = TextBandConstruct((Caption80056BE0 *)CAPTION);
  }
  MENU->W.CAPTION = CAPTION;
  switch (MENU->W.SECTION) {
  case TUTORIAL_GROUPS:
    TextBandSetText(MENU->W.CAPTION, MessageGet("MT_TAG_CAP"));
    break;
  case TUTORIAL_LESSONS:
    TextBandSetText(MENU->W.CAPTION, MessageGet("MT_ITEM_CAP"));
    break;
  }
  TutorialSort(MENU);
  ListBarSetVisible(MENU->W.SCROLLBAR, 288);
  ListBarSetPosition(MENU->W.SCROLLBAR, (s16)MENU->W.SCROLL);
  ListBarSetDepth(MENU->W.SCROLLBAR, 300.0f);
#ifdef __MWERKS__
  AutoCall((void *)TutorialDrawBackground, (sptr)MENU);
  AutoCall((void *)TutorialDrawHand, (sptr)MENU);
#else
  port_start_auto_call(PROC_OF(MENU), draw_tutorial_background);
  port_start_auto_call(PROC_OF(MENU), draw_tutorial_menu);
#endif
}

// waits for the files
void TutorialLoad(Proc802B0BB8 *PROC) {
  if (!CacheIsReady(TUTORIAL_TEXT_PATHS[LANGUAGE]) || !CacheIsReady(TUTORIAL_PICTURE_PATHS[LANGUAGE]) || !CacheIsReady("window/scrollbar.tpl")) {
    return;
  }
  PROC_VIEW_OF(TutorialMenuProc, PROC)->W.TEXT_MODULE = ModuleLoad(TUTORIAL_TEXT_PATHS[LANGUAGE]);
  PROC_VIEW_OF(TutorialMenuProc, PROC)->W.TEXTURE = TexturesLoad(TUTORIAL_PICTURE_PATHS[LANGUAGE]);
  ProcWake(PROC);
}

void TutorialPreload(void) {
  CachePreload(TUTORIAL_TEXT_PATHS[LANGUAGE]);
  CachePreload(TUTORIAL_PICTURE_PATHS[LANGUAGE]);
  CachePreload("window/scrollbar.tpl");
}

// opens the guide
void *TutorialOpen(sptr PARENT) {
  TutorialMenuProc *MENU;

  MENU = (TutorialMenuProc *)ProcStartBlocking(TUTORIAL_SCRIPT, (Proc802B0BB8 *)PARENT);
  if (MENU != NULL) {
    init_menu(MENU);
  }
  return MENU;
}

// puts the chapter aside for a lesson (AllPush)
void TutorialPushMap(void) {
  VmFindFunction("AllPush");
  VmCallFound();
}

void TutorialFreeMap(void *PROC) {
  BMFreeMap(&lbl_8033A708, PROC);
}

// the chapter comes back after a lesson. the lessons that were read stay read
void TutorialPopMap(void) {
  Glb8033A708 *GAME;
  u32 READ_0;
  u32 READ_3;
  u32 READ_2;
  u32 READ_1;

  GAME = &lbl_8033A708;
  READ_0 = GAME->LESSONS_READ_WORDS[0];
  READ_1 = GAME->LESSONS_READ_WORDS[1];
  READ_2 = GAME->LESSONS_READ_WORDS[2];
  READ_3 = GAME->LESSONS_READ_WORDS[3];
  VmFindFunction("AllPop");
  VmCallFound();
  VmFindFunction("MapReload");
  VmCallFound();
  VmFindFunction("UnitDispReload");
  VmCallFound();
  VmFindFunction("Startup");
  VmCallFound();
  MapUpdateUnits(&lbl_802D49F8);
  GAME->LESSONS_READ_WORDS[0] |= READ_0;
  GAME->LESSONS_READ_WORDS[1] |= READ_1;
  GAME->LESSONS_READ_WORDS[2] |= READ_2;
  GAME->LESSONS_READ_WORDS[3] |= READ_3;
}

extern "C" {
void CtrlInfoHide(void);

// for each language, as LANGUAGE_ENGLISH and the others
PORT_SECTION(".data") char *TUTORIAL_TEXT_PATHS[7] = {
  "tut_data.bin",
  "tut_data_en.bin",
  "tut_data_de.bin",
  "tut_data_fr.bin",
  "tut_data_es.bin",
  "tut_data_it.bin",
  "tut_data_en.bin"
};

PORT_SECTION(".data") char *TUTORIAL_PICTURE_PATHS[7] = {
  "window/tutmenu.tpl",
  "window/tutmenu_en.tpl",
  "window/tutmenu_de.tpl",
  "window/tutmenu_fr.tpl",
  "window/tutmenu_es.tpl",
  "window/tutmenu_it.tpl",
  "window/tutmenu_en.tpl"
};

PORT_SECTION(".data") ProcWord TUTORIAL_SCRIPT[82] = {
  0x00002003, (ProcWord)"TutorialMenuProc",
  0x54911001,
  0x0000100A,
  0x00032102, 0x00000085,
  0x00001104,
  0x0000200F, (ProcWord)&CtrlInfoHide,
  0x0000200F, (ProcWord)&MapViewHold,
  0x0000200F, (ProcWord)&MenuBackdropOpen,
  0x0000200F, (ProcWord)&TutorialPreload,
  0x0000201A, (ProcWord)&TutorialLoad,
  0x00002004, (ProcWord)&TutorialClose,
  // the rows are made
  0x00001001,
  0x0000200F, (ProcWord)&TutorialMakeRows,
  0x00022102, 0x00000085,
  // waits for a button
  0x00011001,
  0x0000201A, (ProcWord)&TutorialInput,
  // scrolls
  0x00041001,
  0x0000201A, (ProcWord)&TutorialScroll,
  0x0001100C,
  // the lesson that was picked: the map goes, and its event script runs
  0x00021001,
  0x0000200F, (ProcWord)&TutorialPick,
  0x00032102, 0x00000085,
  0x00001104,
  0x0000200F, (ProcWord)&MapViewRelease,
  0x0000200F, (ProcWord)&TutorialPushMap,
  0x0000200F, (ProcWord)&TutorialFreeMap,
  0x0000200F, (ProcWord)&TutorialStartLesson,
  0x0000100A,
  0x00022102, 0x00000085,
  0x0001100C,
  // after the lesson: the map comes back, and the menu opens again where it was
  0x00031001,
  0x00012102, 0x00000000,
  0x0000200F, (ProcWord)&TutorialFreeMap,
  0x0000200F, (ProcWord)&TutorialPopMap,
  0x0000200F, (ProcWord)&MapViewHold,
  0x0000200F, (ProcWord)&CtrlInfoHide,
  0x0000200F, (ProcWord)&MenuBackdropOpen,
  0x0000200F, (ProcWord)&TutorialPreload,
  0x0000201A, (ProcWord)&TutorialLoad,
  0x00002004, (ProcWord)&TutorialClose,
  0x0000200F, (ProcWord)&TutorialReopen,
  0x00022102, 0x00000085,
  0x0001100C,
  // the menu closes
  0x00051001,
  0x00032102, 0x00000085,
  0x00001104,
  0x0000200F, (ProcWord)&MapViewRelease,
  0x00022102, 0x00000085,
  0x00000000
};
}
