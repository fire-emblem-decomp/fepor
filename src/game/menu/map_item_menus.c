#include "m2c/m2c_prelude.h"
#include "game/menu/item_menu_classes_cxx.h"
#include "game/menu/menu_window_vtbl.h"
#include "game/proto/map_functions.h"
#include "game/script/dialog_result.h"
#include "game/native_vtbl.h"
#include "game/proto/icon_sheet.h"
#include "game/menu/unit_commands_script.h"
#include "game/proto/battle_functions.h"
#ifndef __MWERKS__
#include "game/menu/menu_item_work.h"
#include "game/menu/item_menu_class_functions.h"
#include "game/proto/item_draw.h"
#endif
#include "game/menu/question_menu_vtbl.h"
#include "game/menu/menu_vtables.h"

#ifdef __MWERKS__
#define NATIVE_STRINGS_80274944 lbl_80274944
#define STRING_AT_80274944(NATIVE, HOST) (NATIVE)
#else
#include "game/menu/item_menu_strings.h"
#define STRING_AT_80274944(NATIVE, HOST) (HOST)
#endif
#include "game/visitor_and_preview_vtbl.h"
#pragma push
#pragma cplusplus on
#include "game/menu/menu_model.h"
#pragma pop
#ifdef FEPOR_RUNTIME
#include "game/port_runtime.h"
#endif
#include "game/port_wide.h"
#ifndef __MWERKS__
PORT_C_BEGIN
s32 TextNextLetterWidth(const char **arg0, s32 arg1, f32 farg0);
PORT_C_END
#endif
#include "game/menu/menu_work.h"
#include "game/menu/menu_item_work.h"
#include "game/gfx/texture_palette.h"
#include "game/proto/proc.h"
#include "game/proto/map_item_menus.h"
#include "game/proto/menu_base_slots.h"
#include "game/proto/menu.h"
#include "game/proto/system_functions.h"
#include "game/proto/text_functions.h"
#include "game/proto/unit_stats.h"
#include "game/proto/unit_status.h"
#include "game/proto/event_runner.h"
#include "game/proto/arena.h"
#include "game/proto/talk_log.h"
#include "game/proto/sound_manager.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/map/game_state.h"
#include "game/map/mind_record.h"
#include "game/system/pad_record.h"
#include "game/menu/menu_item_vtbl.h"
#include "game/battle/battle_record.h"
#include "game/proto/item.h"
#pragma force_active off

/* tu file DialogOpen4Items */
/* tu file DialogOpen3Items */
/* tu file DialogOpen2Items */
#pragma push
/* tu file DialogOpen4Items */
#pragma push
// the 8-byte menu items DialogStaticInit constructs (Item__103 below), val is the item's text
#ifdef __MWERKS__
typedef struct Pair { void *vt; char *TEXT; } Pair;
typedef Pair ListItem;
#define LIST_ITEM(L, I) ((L)[I])
#else
typedef Item8028FF14 Pair;
typedef Item8028E4B4 ListItem;
#define LIST_ITEM(L, I) (static_cast<Pair *>((L)[I]))
#endif
#ifdef __MWERKS__
// the dialogs with yes and no: one line, several lines, one nothing opens, and the one of the tutorial
u8 lbl_8031C368[0x10];
u8 lbl_8031C378[0x14];
static u8 s24[0x14];
u8 lbl_8031C3A0[0x14];
#else
Menu80290688 lbl_8031C368;
Menu8031C378 lbl_8031C378;
static Menu80290128 s24;
Menu8031C3A0 lbl_8031C3A0;
Item80290768 lbl_80375618;
Item80290714 lbl_80375620;
#endif
// the choices of an event script and their two menus, up to three choices and four
static Pair pairs[4];
static ListItem *list[5];
#ifdef __MWERKS__
static u8 obj[0x14];
static u8 obj2[0x14];
#else
static Menu80290010 obj;
static Menu8028FF84 obj2;
#endif

// fixes the order of the objects above in .bss, never called
static ListItem **dummy_order(s32 i) {
#ifdef __MWERKS__
  lbl_8031C368[i] = 0;
  lbl_8031C378[i] = 0;
  s24[i] = 0;
  lbl_8031C3A0[i] = 0;
  pairs[i].vt = 0;
#endif
  list[i] = 0;
#ifdef __MWERKS__
  obj[i] = 0;
  obj2[i] = 0;
#endif
  return list;
}
#pragma opt_propagation off
#pragma force_active on
// four choices for an event script (vm_Dialog4Items). the answer goes to lbl_80375088
void DialogOpen4Items(char *TEXT1, char *TEXT2, char *TEXT3, char *TEXT4) {
  Pair *ITEMS = pairs;
  ListItem **LIST = list;
  *LIST = ITEMS;
  LIST_ITEM(LIST, 0)->TEXT = TEXT1;
  LIST[1] = &ITEMS[1];
  LIST_ITEM(LIST, 1)->TEXT = TEXT2;
  LIST[2] = &ITEMS[2];
  LIST_ITEM(LIST, 2)->TEXT = TEXT3;
  LIST[3] = &ITEMS[3];
  LIST_ITEM(LIST, 3)->TEXT = TEXT4;
  LIST[4] = NULL;
#ifdef __MWERKS__
  MenuOpen(&obj2, EventGetParent(), 0);
#else
  port_menu_open(&obj2, EventGetParent(), 0);
#endif
#ifdef FEPOR_RUNTIME
  fepor_input_anchor_next_poll("fepor: script choices opened");
#endif
}
#pragma pop

/* tu file DialogOpen3Items */
#pragma push
#pragma opt_propagation off
#pragma force_active on
// the same with three
void DialogOpen3Items(void *TEXT1, void *TEXT2, void *TEXT3) {
  Pair *ITEMS = pairs;
  ListItem **LIST = list;
  *LIST = ITEMS;
  LIST_ITEM(LIST, 0)->TEXT = (char *)TEXT1;
  LIST[1] = &ITEMS[1];
  LIST_ITEM(LIST, 1)->TEXT = (char *)TEXT2;
  LIST[2] = &ITEMS[2];
  LIST_ITEM(LIST, 2)->TEXT = (char *)TEXT3;
  LIST[3] = NULL;
#ifdef __MWERKS__
  MenuOpen(&obj, EventGetParent(), 0);
#else
  port_menu_open(&obj, EventGetParent(), 0);
#endif
#ifdef FEPOR_RUNTIME
  fepor_input_anchor_next_poll("fepor: script choices opened");
#endif
}
#pragma pop

/* tu file DialogOpen2Items */
#pragma push
#pragma opt_propagation off
#pragma force_active on
// and with two
void DialogOpen2Items(void *TEXT1, void *TEXT2) {
  Pair *ITEMS = pairs;
  ListItem **LIST = list;
  *LIST = ITEMS;
  LIST_ITEM(LIST, 0)->TEXT = (char *)TEXT1;
  LIST[1] = &ITEMS[1];
  LIST_ITEM(LIST, 1)->TEXT = (char *)TEXT2;
  LIST[2] = NULL;
#ifdef __MWERKS__
  MenuOpen(&obj, EventGetParent(), 0);
#else
  port_menu_open(&obj, EventGetParent(), 0);
#endif
#ifdef FEPOR_RUNTIME
  fepor_input_anchor_next_poll("fepor: script choices opened");
#endif
}
#pragma pop
#pragma pop

/* tu file ChoiceDraw */
#pragma push
#pragma cplusplus on
#include "game/proto/system_functions.h"
#include "game/proto/text_functions.h"

#include "game/vslots.h"
#include "game/menu/ui_event.h"
extern "C" {
s32 TextLineHeight(s32, f32);
void Gfx2DSetTextPosition(f32, f32);
void Gfx2DSetColor(u8, u8, u8, u8);
#ifdef __MWERKS__
void Gfx2DSetText(char *);
#else
void Gfx2DSetText(const char *);
#endif
void Gfx2DEndDraw(void);
void Gfx2DStateBegin(void);
void Gfx2DStateMoveDepth(f32);
void Gfx2DStateEnd(void);
void Gfx2DBeginDraw(u8 type);
}

#pragma opt_propagation off
#pragma force_active on
// a choice draws its text
extern "C" void ChoiceDraw(Item802905A8 *MODEL, MenuProc *MENU, MenuItemProc *ITEM) {
  f32 X = ITEM->W.X;
  Menu8028E500 *MENU_MODEL = (Menu8028E500 *)MENU->W.MENU;
  s16 ROW_HEIGHT = MENU_MODEL->v20();
  f32 Y = ITEM->W.Y + ((ROW_HEIGHT - TextLineHeight(-1, (1.0f))) >> 1);
  MODEL->v17(MENU);
  Gfx2DBeginDraw(6);
  Gfx2DSetTextPosition(X, Y);
  Gfx2DSetColor(0, 0, 0, 0xff);
  Gfx2DSetText(MODEL->v1());
  Gfx2DEndDraw();
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(1.0f);
  Gfx2DStateEnd();
}
#pragma pop

/* tu file ChoiceOpenTalkLog */
#pragma push
#pragma force_active on
// z on a choice: opens the conversation so far to read again
PORT_C_ENTRY s32 ChoiceOpenTalkLog(struct Item8028FF14 *MODEL, void *MENU) {
  TalkLogOpen(MENU);
  return 0;
}
#pragma pop

/* tu file ChoicePick */
#pragma push
#pragma force_active on
#pragma cplusplus on
// a on a choice: its number is the answer
extern "C" s32 ChoicePick(Item802905A8 *MODEL, MenuProc *MENU, MenuItemProc *ITEM) {
  lbl_80375088 = ITEM->W.SOURCE_INDEX;
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file FourChoicesDraw */
#pragma push
#pragma cplusplus on

extern "C" {
u16 DrawParchmentSized(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

#pragma push
#pragma force_active on
// the window of four choices, its picture stretched to the height it needs
void FourChoicesDraw(Menu8028FF84 *MODEL, MenuProc *MENU) {
  MODEL->v32(MENU);
  DrawParchmentSized(0, 0, MODEL->v18(), MODEL->v19());
}
#pragma pop
}
#pragma pop

/* tu file ChoiceMenuCancel */
#pragma push
#pragma force_active on
// b does nothing, one of the choices has to be taken
PORT_C_ENTRY s32 ChoiceMenuCancel(void) {
    return 0;
}
#pragma pop

/* tu file ChoiceMenuMoveCursor */
#pragma push
#pragma force_active on
// up and down as in any menu
PORT_C_ENTRY void ChoiceMenuMoveCursor(Menu8028E500 *MODEL, MenuProc *MENU) {
  MenuMoveCursor(MODEL, MENU);
}
#pragma pop

/* tu file ChoiceMenuDrawCursor */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on

extern "C" {
#ifdef __MWERKS__
void DrawMovingHand(s32 arg0, s32 arg1, s32 arg2);
#else
PORT_C_ENTRY void DrawMovingHand(s32 arg0, s32 arg1, u8 arg2);
#endif
void DrawMenuGlow(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
}

// the cursor of a menu stands still while it waits for one opened from it
static inline s32 is_active(MenuProc *MENU) {
  s32 RESULT = 0;
  if ((PROC_OF(MENU))->HOLD == 0 && (PROC_OF(MENU))->FREEZE == 0) {
    RESULT = 1;
  }
  return RESULT;
}

static inline MenuItemWork *entry_at_cursor(MenuProc *MENU) {
  return &PROC_VIEW_OF(MenuItemProc, ProcByNumber(MENU->W.ITEM_INDICES[MENU->W.CURSOR]))->W;
}

// the cursor goes half the way to its item each tick
static inline void move_cursor(Menu80290010 *MODEL, MenuProc *MENU) {
  s16 Y;
  s16 X;
  s16 ROW_HEIGHT;
  X = entry_at_cursor(MENU)->X - 0x10;
  Y = entry_at_cursor(MENU)->Y;
  ROW_HEIGHT = MODEL->v20();
  Y += (ROW_HEIGHT - TextLineHeight(-1, (1.0f))) >> 1;
  if (MENU->W.CURSOR_Y < 0) {
    MENU->W.CURSOR_X = X;
    MENU->W.CURSOR_Y = Y;
  } else {
    MENU->W.CURSOR_X = (MENU->W.CURSOR_X + X) / 2;
    MENU->W.CURSOR_Y = (MENU->W.CURSOR_Y + Y) / 2;
  }
}

#pragma force_active on
// the cursor of the choices: a hand and a light bar behind the text
extern "C" void ChoiceMenuDrawCursor(Menu80290010 *MODEL, MenuProc *MENU) {
  s16 WIDTH;
  s16 LINE_HEIGHT;
  move_cursor(MODEL, MENU);
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth((-2.0f));
  Gfx2DStateEnd();
  DrawMovingHand(MENU->W.CURSOR_X, MENU->W.CURSOR_Y, is_active(MENU));
  WIDTH = MODEL->CHOICE_WIDTH + 0x40;
  LINE_HEIGHT = TextLineHeight(-1, (1.0f));
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(2.9000001f);
  Gfx2DStateEnd();
  DrawMenuGlow(MENU->W.CURSOR_X + (WIDTH >> 1) - 0x10, MENU->W.CURSOR_Y + (LINE_HEIGHT >> 1), WIDTH, 0x18, 0x19, 0x4B, 1);
}
#pragma pop

/* tu file ChoiceMenuDraw */
#pragma push
#pragma cplusplus on

extern "C" {
s32 DrawParchment(s32 X, s32 Y);

#pragma push
#pragma force_active on
// the window of two or three choices
void ChoiceMenuDraw(Menu80290010 *MODEL, MenuProc *MENU) {
  MODEL->v32(MENU);
  DrawParchment(0, 0);
}
#pragma pop
}
#pragma pop

/* tu file ChoiceMenuPlaceItems */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on

struct Win__9 {
  u8 pad[4];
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
  virtual s16 v18();
  virtual s16 v19(s32 w);
  virtual s32 v20();
};
#ifdef __MWERKS__
static inline s16 rows_height(s8 COUNT, Win__9 *MODEL) { return COUNT * MODEL->v20(); }
#else
static inline s16 rows_height(s8 COUNT, Menu80290010 *MODEL) { return COUNT * MODEL->v20(); }
#endif
extern "C" {
s32 TextWidth(void *, s32, f32);

#pragma push
#pragma force_active on
#ifdef __MWERKS__
// puts the choices into the middle of the window, as wide as the widest one
void ChoiceMenuPlaceItems(Win__9 *MODEL, MenuProc *MENU) {
  Menu80290010 *SELF = (Menu80290010 *)MODEL;
#else
void ChoiceMenuPlaceItems(Menu80290010 *MODEL, MenuProc *MENU) {
  Menu80290010 *SELF = MODEL;
#endif
  s32 i;
  s16 HEIGHT;
  s16 X;
  s16 Y;
  s16 SIZE;

  SELF->CHOICE_WIDTH = 0;
  HEIGHT = rows_height(MENU->W.ITEM_COUNT, MODEL);
  for (i = 0; i < MENU->W.ITEM_COUNT; i++) {
    SIZE = TextWidth(((Item8028E4B4 *)(PROC_VIEW_OF(MenuItemProc, ProcByNumber(MENU->W.ITEM_INDICES[i])))->W.HANDLER)->v1(), -1, (1.0f));
    if (SIZE >= SELF->CHOICE_WIDTH) {
      SELF->CHOICE_WIDTH = SIZE;
    }
  }
  SIZE = MODEL->v18();
  SELF->CHOICES_X = (SIZE - SELF->CHOICE_WIDTH) >> 1;
#ifdef __MWERKS__
  SELF->CHOICES_Y = (MODEL->v19(SIZE) - HEIGHT) >> 1;
#else
  SELF->CHOICES_Y = (MODEL->v19() - HEIGHT) >> 1;
#endif
  X = SELF->CHOICES_X;
  Y = SELF->CHOICES_Y;
  i = 0;
  while (i < MENU->W.ITEM_COUNT) {
    PROC_VIEW_OF(MenuItemProc, ProcByNumber(MENU->W.ITEM_INDICES[i]))->W.X = X;
    PROC_VIEW_OF(MenuItemProc, ProcByNumber(MENU->W.ITEM_INDICES[i]))->W.Y = Y;
    i++;
    Y += (s16)MODEL->v20();
  }
}
#pragma pop
}
#pragma pop

/* tu file DialogTutorialOpen */
#pragma push
#pragma cplusplus on
#include "game/menu/dialog_answers.h"
#ifdef FEPOR_RUNTIME
#include "game/port_runtime.h"
#endif

#pragma force_active on
extern "C" {
// the dialog of the tutorial. a text of 0 stays what it was
void DialogTutorialOpen(Proc802B0BB8 *PARENT, uptr MESSAGE, uptr YES_TEXT, uptr NO_TEXT) {
  lbl_80375088 = -1;
  if (MESSAGE != 0) {
#ifdef __MWERKS__
    reinterpret_cast<Menu8031C3A0 *>(&lbl_8031C3A0)->TEXT = (char *)MESSAGE;
#else
    lbl_8031C3A0.TEXT = (char *)MESSAGE;
#endif
  }
  if (YES_TEXT != 0) {
    ITEM_TEXT_SET(lbl_80375618, YES_TEXT);
  }
  if (NO_TEXT != 0) {
    ITEM_TEXT_SET(lbl_80375620, NO_TEXT);
  }
#ifdef __MWERKS__
  MenuOpen(&lbl_8031C3A0, PARENT, 0);
#else
  port_menu_open(&lbl_8031C3A0, PARENT, 0);
#endif
#ifdef FEPOR_RUNTIME
  fepor_input_anchor_next_poll("fepor: tutorial dialog opened");
#endif
}
}
#pragma pop

/* tu file DialogTutorialTransform */
#pragma push
#pragma cplusplus on
#include "game/proto/menu.h"

extern "C" {
void Gfx2DStateTransform(f32 farg0, f32 farg1, f32 farg2, f32 farg3);
void Gfx2DStateAlpha(u8 arg0);
void Gfx2DStateBrightness(u8 arg0);

static inline u8 is_active_u8(MenuProc *MENU) {
  u8 RESULT = 0;
  if ((PROC_OF(MENU))->HOLD == 0 && (PROC_OF(MENU))->FREEZE == 0) {
    RESULT = 1;
  }
  return RESULT;
}

#pragma push
#pragma force_active on
// the tutorial dialog fades in where it is, and is darker while it has to wait
void DialogTutorialTransform(Menu8031C3A0 *MODEL, MenuProc *MENU) {
  Gfx2DStateBegin();
  Gfx2DStateTransform(MENU->W.X, MENU->W.Y, ((Menu8028E500 *)MENU->W.MENU)->v25(), (1.0f));
  Gfx2DStateAlpha((255.990005f) * MenuGetOpenShare(MENU));
  Gfx2DStateBrightness(is_active_u8(MENU) ? 0x80 : 0x58);
  Gfx2DStateEnd();
}
#pragma pop
}
#pragma pop

/* tu file DialogCentredLinesDraw */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on

extern "C" {
u16 DrawWideParchment(s32 arg0, s32 arg1);
void Gfx2DStateTexture(Gfx2DWords8 *arg0, u16 arg1);
#ifdef PORT_GAME_SDK
char *strcpy(char *, const char *);
unsigned long strlen(const char *);
#endif
}

#pragma force_active on
// a dialog of several lines, each one centred
extern "C" void DialogCentredLinesDraw(Menu80290128 *MODEL, MenuProc *MENU) {
  f32 X;
  f32 Y;
  char *LINE_START;
  char *TEXT;
  s16 i;
  char *POSITION;

  MODEL->v32(MENU);
  DrawWideParchment(0, 0);
  TEXT = (char *)ArenaAllocPlain(strlen(MODEL->v0()) + 1);
  LINE_START = TEXT;
  strcpy(TEXT, MODEL->v0());
  i = 0;
  Y = (20.0f);
  X = MODEL->LINE_X[0];
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth((-1.0f));
  Gfx2DStateTexture((Gfx2DWords8 *)NULL, 0x13);
  Gfx2DStateEnd();
  for (POSITION = TEXT; *POSITION != 0; POSITION++) {
    if (*POSITION == '\n') {
      *POSITION = 0;
      Gfx2DBeginDraw(6);
      Gfx2DSetTextPosition(X, Y);
      Gfx2DSetColor(0, 0, 0, 0xFF);
      Gfx2DSetText(LINE_START);
      Gfx2DEndDraw();
      X = MODEL->LINE_X[++i];
      Y += TextLineHeight(-1, (1.0f)) + 2;
      LINE_START = POSITION + 1;
    }
  }
  Gfx2DBeginDraw(6);
  Gfx2DSetTextPosition(X, Y);
  Gfx2DSetColor(0, 0, 0, 0xFF);
  Gfx2DSetText(LINE_START);
  Gfx2DEndDraw();
  ArenaFreeTagged(TEXT);
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(1.0f);
  Gfx2DStateEnd();
}
#pragma pop

/* tu file DialogCentredLinesLayOut */
#pragma push
// locals of an inline are numbered in reverse declaration order, which fixes the saved registers here
#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma opt_propagation off

extern "C" {
#ifdef __MWERKS__
s32 TextNextLetterWidth(char **arg0, s32 arg1, f32 farg0);
#endif
static inline char *text_of(MenuItemProc *ITEM, MenuItemProc *SELF) { return ((Item8028E4B4 *)ITEM->W.HANDLER)->v4(SELF); }

// spreads the answers evenly over the width
static inline void place_answers(Menu80290324 *MODEL, MenuProc *MENU, s8 COUNT_ARG) {
  s16 STEP;
  s16 POSITION;
  s32 i;
  s32 COUNT;
  s16 Y;
  s16 WIDTH;

  WIDTH = MODEL->v18();
  COUNT = COUNT_ARG;
  STEP = WIDTH / (COUNT + 1);
  POSITION = STEP;
  Y = MODEL->v17();
  for (i = 0; i < COUNT; i++) {
    PROC_VIEW_OF(MenuItemProc, ProcByNumber(MENU->W.ITEM_INDICES[i]))->W.X = POSITION;
    PROC_VIEW_OF(MenuItemProc, ProcByNumber(MENU->W.ITEM_INDICES[i]))->W.Y = Y;
    POSITION += STEP;
  }
}

static inline s8 widest_answer(Menu80290324 *MODEL, MenuProc *MENU) {
  s8 COUNT;
  s32 i;
  s16 WIDTH;

  i = 0;
  MODEL->ANSWER_WIDTH = i;
  for (; i < (s8)(COUNT = MENU->W.ITEM_COUNT); i++) {
    WIDTH = TextWidth(text_of(PROC_VIEW_OF(MenuItemProc, ProcByNumber(MENU->W.ITEM_INDICES[i])), PROC_VIEW_OF(MenuItemProc, ProcByNumber(MENU->W.ITEM_INDICES[i]))), -1, (1.0f));
    if (WIDTH >= MODEL->ANSWER_WIDTH) {
      MODEL->ANSWER_WIDTH = WIDTH;
    }
  }
  return COUNT;
}

#pragma push
#pragma force_active on
// measures the answers and where each line of the message starts
void DialogCentredLinesLayOut(Menu80290128 *MODEL, MenuProc *MENU) {
  s16 WIDTH;
  s16 LINE;
  char *TEXT;

  place_answers(MODEL, MENU, widest_answer(MODEL, MENU));
  WIDTH = 0;
  LINE = 0;
  TEXT = MODEL->v0();
  while (*TEXT != 0) {
    switch (*TEXT) {
    case '\n':
      MODEL->LINE_X[LINE++] = (MODEL->v18() - WIDTH) >> 1;
      WIDTH = 0;
      TEXT++;
      break;
    default:
#ifdef __MWERKS__
      WIDTH += TextNextLetterWidth(&TEXT, -1, (1.0f));
#else
      const char *CURSOR = TEXT;
      WIDTH += TextNextLetterWidth(&CURSOR, -1, (1.0f));
      TEXT += CURSOR - TEXT;
#endif
      break;
    }
  }
  MODEL->LINE_X[LINE] = (MODEL->v18() - WIDTH) >> 1;
}
#pragma pop
}
#pragma pop

/* tu file DialogOpenLines */
#pragma push
#pragma cplusplus on

#pragma force_active on
extern "C" {
// a dialog of several lines (vm_td)
void DialogOpenLines(Proc802B0BB8 *PARENT, void *MESSAGE, uptr YES_TEXT, uptr NO_TEXT) {
  lbl_80375088 = -1;
  if (MESSAGE != 0) {
    reinterpret_cast<Menu8031C378 *>(&lbl_8031C378)->TEXT = (char *)MESSAGE;
  }
  if (YES_TEXT != 0) {
    ITEM_TEXT_SET(lbl_80375618, YES_TEXT);
  }
  if (NO_TEXT != 0) {
    ITEM_TEXT_SET(lbl_80375620, NO_TEXT);
  }
  MenuOpen(&lbl_8031C378, PARENT, 0);
}
}
#pragma pop

/* tu file DialogLinesDraw */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on

#pragma force_active on
// a dialog of several lines that all start at the same place
extern "C" void DialogLinesDraw(Menu8031C378 *MODEL, MenuProc *MENU) {
  f32 X;
  f32 Y;
  char *TEXT;
  char *LINE_START;
  char *POSITION;

  MODEL->v32(MENU);
  DrawParchment(0, 0);
  TEXT = (char *)ArenaAllocPlain(strlen(MODEL->v0()) + 1);
  LINE_START = TEXT;
  strcpy(TEXT, MODEL->v0());
  X = (s16)MODEL->v16();
  Y = (20.0f);
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth((-1.0f));
  Gfx2DStateTexture((Gfx2DWords8 *)NULL, 0x13);
  Gfx2DStateEnd();
  for (POSITION = TEXT; *POSITION != 0; POSITION++) {
    if (*POSITION == '\n') {
      *POSITION = 0;
      Gfx2DBeginDraw(6);
      Gfx2DSetTextPosition(X, Y);
      Gfx2DSetColor(0, 0, 0, 0xFF);
      Gfx2DSetText(LINE_START);
      Gfx2DEndDraw();
      Y += TextLineHeight(-1, (1.0f)) + 2;
      LINE_START = POSITION + 1;
    }
  }
  Gfx2DBeginDraw(6);
  Gfx2DSetTextPosition(X, Y);
  Gfx2DSetColor(0, 0, 0, 0xFF);
  Gfx2DSetText(LINE_START);
  Gfx2DEndDraw();
  ArenaFreeTagged(TEXT);
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(1.0f);
  Gfx2DStateEnd();
}
#pragma pop

/* tu file DialogLinesLayOut */
#pragma push
// the same inlines as in DialogCentredLinesLayOut
#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma opt_propagation off

extern "C" {
#pragma push
#pragma force_active on
// measures the answers and where the longest line of the message starts
void DialogLinesLayOut(Menu8031C378 *MODEL, MenuProc *MENU) {
  s16 WIDTH;
  s16 WIDEST;
  char *TEXT;

  place_answers(MODEL, MENU, widest_answer(MODEL, MENU));
  WIDTH = 0;
  WIDEST = -1;
  TEXT = MODEL->v0();
  while (*TEXT != 0) {
    switch (*TEXT) {
    case '\n':
      if (WIDTH > WIDEST) {
        WIDEST = WIDTH;
      }
      WIDTH = 0;
      TEXT++;
      break;
    default:
#ifdef __MWERKS__
      WIDTH += TextNextLetterWidth(&TEXT, -1, (1.0f));
#else
      const char *CURSOR = TEXT;
      WIDTH += TextNextLetterWidth(&CURSOR, -1, (1.0f));
      TEXT += CURSOR - TEXT;
#endif
      break;
    }
  }
  if (WIDTH > WIDEST) {
    WIDEST = WIDTH;
  }
  MODEL->LINE_X[0] = (MODEL->v18() - WIDEST) >> 1;
}
#pragma pop
}
#pragma pop

/* tu file DialogOpen */
#pragma push
#pragma cplusplus on

#pragma force_active on
extern "C" {
// a dialog of one line (vm_Dialog)
void DialogOpen(Proc802B0BB8 *PARENT, void *MESSAGE, uptr YES_TEXT, uptr NO_TEXT) {
  lbl_80375088 = -1;
  if (MESSAGE != 0) {
    reinterpret_cast<Menu80290688 *>(&lbl_8031C368)->TEXT = (char *)MESSAGE;
  }
  if (YES_TEXT != 0) {
    ITEM_TEXT_SET(lbl_80375618, YES_TEXT);
  }
  if (NO_TEXT != 0) {
    ITEM_TEXT_SET(lbl_80375620, NO_TEXT);
  }
  MenuOpen(&lbl_8031C368, PARENT, 0);
}
}
#pragma pop

/* tu file DialogAnswerDraw */
#pragma push
#pragma cplusplus on

#pragma opt_propagation off
extern "C" {
#pragma push
#pragma force_active on
// an answer draws its text, centred on its place
void DialogAnswerDraw(Item802905A8 *MODEL, MenuProc *MENU, MenuItemProc *ITEM) {
  s32 X;
  s16 Y;
  s32 HALF_WIDTH;
  f32 TEXT_X;
  s16 ROW_HEIGHT;

  HALF_WIDTH = TextWidth(MODEL->v1(), -1, (1.0f)) >> 1;
  X = ITEM->W.X - HALF_WIDTH;
  TEXT_X = X;
  { Menu8028E500 *MENU_MODEL = (Menu8028E500 *)MENU->W.MENU; ROW_HEIGHT = MENU_MODEL->v20(); }
  HALF_WIDTH = (ROW_HEIGHT - TextLineHeight(-1, (1.0f))) >> 1;
  Y = ITEM->W.Y + HALF_WIDTH;
  MODEL->v17(MENU);
  Gfx2DBeginDraw(6);
  Gfx2DSetTextPosition(TEXT_X, Y);
  Gfx2DSetColor(0, 0, 0, 0xFF);
  Gfx2DSetText(MODEL->v4(ITEM));
  Gfx2DEndDraw();
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(1.0f);
  Gfx2DStateEnd();
}
#pragma pop
}
#pragma pop

/* tu file DialogDefaultState */
#pragma push
#include "game/script/dialog_default.h"

#pragma force_active on
// the cursor starts on the answer vm_DialogSetDefault asked for (MENU_ITEM_FIRST)
PORT_C_ENTRY u8 DialogDefaultState(struct Item80290240 *MODEL, void *SELF, u8 INDEX) {
  return (u8) (INDEX == lbl_80375089);
}
#pragma pop

/* tu file DialogTwoLinesDraw */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on

#pragma force_active on
// a question of two lines
extern "C" void DialogTwoLinesDraw(Menu80290294 *MODEL, MenuProc *MENU) {
  s32 WIDTH;
  f32 X;
  MODEL->v32(MENU);
  DrawParchment(0, 0);
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth((-1.0f));
  Gfx2DStateTexture((Gfx2DWords8 *)NULL, 0x13);
  Gfx2DStateEnd();
  WIDTH = MODEL->v18();
  X = (WIDTH - TextWidth((void *)MODEL->v0(), -1, (1.0f))) / 2;
  Gfx2DBeginDraw(6);
  Gfx2DSetTextPosition(X, (24.0f));
  Gfx2DSetColor(0, 0, 0, 0xFF);
  Gfx2DSetText((char *)MODEL->v0());
  Gfx2DEndDraw();
  WIDTH = MODEL->v18();
  X = (WIDTH - TextWidth((void *)MODEL->v33(), -1, (1.0f))) / 2;
  Gfx2DBeginDraw(6);
  Gfx2DSetTextPosition(X, (48.0f));
  Gfx2DSetColor(0, 0, 0, 0xFF);
  Gfx2DSetText((char *)MODEL->v33());
  Gfx2DEndDraw();
}
#pragma pop

/* tu file DialogCancel */
#pragma push
#pragma force_active on
// b: the answer is no
PORT_C_ENTRY s32 DialogCancel(void) {
    lbl_80375088 = 0;
    return MENU_CLOSE | MENU_SOUND_CANCEL;
}
#pragma pop

/* tu file DialogHelpNop */
#pragma push
#pragma force_active on
// y does nothing
PORT_C_ENTRY s32 DialogHelpNop(void) {
    return 0;
}
#pragma pop

/* tu file DialogMoveCursor */
#pragma push
#pragma cplusplus on

extern "C" char lbl_80274944[];

#pragma force_active on
// the answers stand beside each other, so left and right move the cursor. it stops at the ends
extern "C" void DialogMoveCursor(struct Menu80290324 *MODEL, MenuProc *MENU) {
  u32 PRESSED;
  MenuItemProc *ITEM;

  PRESSED = PLAYER_PAD->trig;
  MENU->W.PREVIOUS_CURSOR = MENU->W.CURSOR;
  if (MENU->W.CURSOR != 0 && (PRESSED & 0x01000001)) {
    MENU->W.CURSOR--;
  }
  if (MENU->W.CURSOR != MENU->W.ITEM_COUNT - 1 && (PRESSED & 0x02000002)) {
    MENU->W.CURSOR++;
  }
  if (MENU->W.CURSOR != MENU->W.PREVIOUS_CURSOR) {
    ITEM = PROC_VIEW_OF(MenuItemProc, ProcByNumber(MENU->W.ITEM_INDICES[MENU->W.PREVIOUS_CURSOR]));
    ITEM->W.MODEL->v15(MENU, ITEM);
    ITEM = PROC_VIEW_OF(MenuItemProc, ProcByNumber(MENU->W.ITEM_INDICES[MENU->W.CURSOR]));
    ITEM->W.MODEL->v14(MENU, ITEM);
    SFXPlay(STRING_AT_80274944(NATIVE_STRINGS_80274944 + 0x53, lbl_8027495C + 0x3B), 0x64);
  }
}
#pragma pop

/* tu file DialogDrawCursor */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on

static inline void move_cursor_to_answer(Menu80290324 *MODEL, MenuProc *MENU) {
  s16 Y;
  s16 X;
  s16 ROW_HEIGHT;
  X = entry_at_cursor(MENU)->X - (MODEL->ANSWER_WIDTH >> 1) - 0x10;
  Y = entry_at_cursor(MENU)->Y;
  ROW_HEIGHT = MODEL->v20();
  Y += (ROW_HEIGHT - TextLineHeight(-1, (1.0f))) >> 1;
  if (MENU->W.CURSOR_Y < 0) {
    MENU->W.CURSOR_X = X;
    MENU->W.CURSOR_Y = Y;
  } else {
    MENU->W.CURSOR_X = (MENU->W.CURSOR_X + X) / 2;
    MENU->W.CURSOR_Y = (MENU->W.CURSOR_Y + Y) / 2;
  }
}

#pragma force_active on
// the cursor of the answers
extern "C" void DialogDrawCursor(Menu80290324 *MODEL, MenuProc *MENU) {
  s16 WIDTH;
  s16 LINE_HEIGHT;
  move_cursor_to_answer(MODEL, MENU);
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth((-2.0f));
  Gfx2DStateEnd();
  DrawMovingHand(MENU->W.CURSOR_X, MENU->W.CURSOR_Y, is_active(MENU));
  WIDTH = MODEL->ANSWER_WIDTH + 0x40;
  LINE_HEIGHT = TextLineHeight(-1, (1.0f));
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(2.9000001f);
  Gfx2DStateEnd();
  DrawMenuGlow(MENU->W.CURSOR_X + (WIDTH >> 1) - 0x10, MENU->W.CURSOR_Y + (LINE_HEIGHT >> 1), WIDTH, 0x18, 0x19, 0x4B, 1);
}
#pragma pop

/* tu file DialogDraw */
#pragma push
#pragma cplusplus on

extern "C" {
#pragma push
#pragma force_active on
// a question of one line
void DialogDraw(Menu80290324 *MODEL, MenuProc *MENU) {
    s32 WIDTH;
    f32 X;

    MODEL->v32(MENU);
    DrawParchment(0, 0);
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth((-1.0f));
    Gfx2DStateTexture((Gfx2DWords8 *)NULL, 0x13);
    Gfx2DStateEnd();
    WIDTH = MODEL->v18();
    X = (WIDTH - TextWidth(MODEL->v0(), -1, (1.0f))) / 2;
    Gfx2DBeginDraw(6);
    Gfx2DSetTextPosition(X, (32.0f));
    Gfx2DSetColor(0, 0, 0, 0xFF);
    Gfx2DSetText(MODEL->v0());
    Gfx2DEndDraw();
}
#pragma pop
}
#pragma pop

/* tu file DialogPlaceAnswers */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on

extern "C" {
#pragma push
#pragma force_active on
// measures the answers and spreads them evenly over the width
void DialogPlaceAnswers(Menu80290324 *MODEL, MenuProc *MENU) {
  s16 Y;
  s32 i;
  u8 COUNT;
  s16 STEP;
  s16 X;
  s32 j;
  s32 WIDTH;

  MODEL->ANSWER_WIDTH = 0;
  for (i = 0; i < (s8)(COUNT = MENU->W.ITEM_COUNT); i++) {
    WIDTH = (s16)TextWidth(((Item8028E4B4 *)(PROC_VIEW_OF(MenuItemProc, ProcByNumber(MENU->W.ITEM_INDICES[i])))->W.HANDLER)->v4(PROC_VIEW_OF(MenuItemProc, ProcByNumber(MENU->W.ITEM_INDICES[i]))), -1, (1.0f));
    if (WIDTH >= MODEL->ANSWER_WIDTH) {
      MODEL->ANSWER_WIDTH = WIDTH;
    }
  }
  STEP = MODEL->v18() / ((s8)COUNT + 1);
  X = STEP;
  Y = MODEL->v17();
  for (j = 0; j < (s8)COUNT; j++) {
    PROC_VIEW_OF(MenuItemProc, ProcByNumber(MENU->W.ITEM_INDICES[j]))->W.X = X;
    PROC_VIEW_OF(MenuItemProc, ProcByNumber(MENU->W.ITEM_INDICES[j]))->W.Y = Y;
    X += STEP;
  }
}
#pragma pop
}
#pragma pop

/* tu file DialogClosed */
#pragma push
#pragma force_active on
// a dialog closed: the button hints come back when a command had opened it
PORT_C_ENTRY void DialogClosed(struct Menu80290324 *MODEL, MenuProc *MENU) {
  void *PARENT = (PROC_OF(MENU))->PARENT;
  if (PARENT == ProcFind(UnitCommandsScript)) {
    CtrlInfoSlideIn();
  }
  lbl_80375089 = -1;
}
#pragma pop

/* tu file BagMenuDraw */
#pragma push
#pragma cplusplus on
#include "game/menu/item_menu_functions.h"
#pragma use_lmw_stmw on

extern "C" {
void DrawUnitPanel(void *arg0, s32 arg1, s32 arg2);

static inline void set_depth(f32 DEPTH) {
  Gfx2DStateTransform(0.0f, (0.0f), DEPTH, (1.0f));
}

#pragma push
#pragma force_active on
// draws the whole bag of a unit: on the left the portrait and the slots, on the right the values with the weapon under the
// cursor and where its kind stands in the triangle
void BagMenuDraw(Menu80290490 *MODEL, MenuProc *MENU) {
  f32 X;
  void *UNIT;
  Battle8033AEAC *BATTLE;

  X = MenuGetOpenShare(MENU);
  MENU->W.X = 0;
  MENU->W.Y = 0;
  Gfx2DStateBegin();
  Gfx2DStateAlpha((255.0f) * X);
  Gfx2DStateEnd();
  UNIT = MODEL->UNIT;
  Gfx2DStateBegin();
  set_depth(MODEL->v25());
  Gfx2DStateEnd();
  X = (16.0f) * X + (16.0f);
  DrawUnitPanel(UNIT, PORT_HUD_LEFT(X), 0x23);
  BagMenuDrawPanel(MODEL, MENU, X, (136.0f),
    MODEL->UNIT,
    BAG_ALL);
  if (MENU->W.CURSOR_Y >= 5) {
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth((-0.100000001f));
    Gfx2DStateEnd();
    DrawMenuGlow(PORT_HUD_LEFT_INT(MODEL->v18() / 2 + 0x28), MENU->W.CURSOR_Y + TextLineHeight(-1, (1.0f)) / 2, (0.899999976f) * MODEL->v18(), 0x18, 0x19, 0x4B, is_active(MENU));
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(0.100000001f);
    Gfx2DStateEnd();
  }
  BATTLE = &lbl_8033AEAC;
  if (BATTLE != NULL) {
    void *WEAPON = &BATTLE->sides[0].HELD.ITEM;
    if (WEAPON != NULL && (*ItemGetFlags((ItemSlot *)WEAPON) & ITEM_WEAPON)) {
      WindowDrawBattleValues(BATTLE, 0, PORT_HUD_RIGHT((312.0f)), (282.0f));
    }
  }
  BagMenuDrawTriangle(MODEL, BATTLE, PORT_HUD_RIGHT((500.0f)), (212.0f));
}
#pragma pop
}
#pragma pop

/* tu file BagMenuPlaceItems */
#pragma push
#pragma cplusplus on

extern "C" {
static inline s32 source_index(MenuItemProc *ITEM) { return ITEM->W.SOURCE_INDEX; }

#pragma push
#pragma force_active on
// the items stand below the weapons, with a gap between
void BagMenuPlaceItems(Menu802903B0 *MODEL, MenuProc *MENU) {
  s32 i;
  for (i = 0; i < MENU->W.ITEM_COUNT; i++) {
    MenuItemProc *ITEM = PROC_VIEW_OF(MenuItemProc, ProcByNumber(MENU->W.ITEM_INDICES[i]));
    if (ITEM->W.SOURCE_INDEX >= 4) {
      ITEM->W.Y = MENU->W.MODEL->v17() + 0x90;
      ITEM->W.Y += MENU->W.MODEL->v20() * (source_index(ITEM) - 4);
    }
  }
}
#pragma pop
}
#pragma pop

/* tu file BagMenuItemSlot */
#pragma push
#pragma cplusplus on
#pragma force_active on
// the slot an entry stands for
extern "C" ItemSlot *BagMenuItemSlot(Item80291FC0Base *MODEL, MenuItemProc *ITEM) {
  return UnitGetItemChecked(lbl_802F99A8.UNIT, ITEM->W.SOURCE_INDEX);
}
#pragma pop

/* tu file BagMenuItemDraw */
#pragma push
#pragma cplusplus on

#ifdef __MWERKS__
extern "C" void DrawItem(void *, bool, s32, s32);
#endif

extern "C" {
#pragma push
#pragma force_active on
// an entry draws its slot, grey when it can't be picked
PORT_C_ENTRY void BagMenuItemDraw(Item80291FC0Base *MODEL, MenuProc *MENU, MenuItemProc *ITEM) {
  MODEL->v17(MENU);
  DrawItem(MODEL->v16(ITEM), ITEM->W.STATE == MENU_ITEM_NORMAL, ITEM->W.X, ITEM->W.Y);
}
#pragma pop
}
#pragma pop

/* tu file WeaponListDraw */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on

extern "C" {
#pragma push
#pragma force_active on
// the same for a list of the weapons alone
void WeaponListDraw(Menu80290490 *MODEL, MenuProc *MENU) {
  f32 X;
  void *UNIT;
  Battle8033AEAC *BATTLE;

  X = MenuGetOpenShare(MENU);
  MENU->W.X = 0;
  MENU->W.Y = 0;
  Gfx2DStateBegin();
  Gfx2DStateAlpha((255.0f) * X);
  Gfx2DStateEnd();
  UNIT = MODEL->UNIT;
  Gfx2DStateBegin();
  set_depth(MODEL->v25());
  Gfx2DStateEnd();
  X = (16.0f) * X + (16.0f);
  DrawUnitPanel(UNIT, PORT_HUD_LEFT(X), 0x23);
  BagMenuDrawPanel(MODEL, MENU, X, (136.0f),
    MODEL->UNIT,
    BAG_WEAPONS);
  if (MENU->W.CURSOR_Y >= 5) {
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth((-0.100000001f));
    Gfx2DStateEnd();
    DrawMenuGlow(PORT_HUD_LEFT_INT(MODEL->v18() / 2 + 0x28), MENU->W.CURSOR_Y + TextLineHeight(-1, (1.0f)) / 2, (0.899999976f) * MODEL->v18(), 0x18, 0x19, 0x4B, is_active(MENU));
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(0.100000001f);
    Gfx2DStateEnd();
  }
  BATTLE = &lbl_8033AEAC;
  if (BATTLE != NULL) {
    void *WEAPON = &BATTLE->sides[0].HELD.ITEM;
    if (WEAPON != NULL && (*ItemGetFlags((ItemSlot *)WEAPON) & ITEM_WEAPON)) {
      WindowDrawBattleValues(BATTLE, 0, PORT_HUD_RIGHT((312.0f)), (282.0f));
    }
  }
  BagMenuDrawTriangle(MODEL, BATTLE, PORT_HUD_RIGHT((500.0f)), (212.0f));
}
#pragma pop
}
#pragma pop

/* tu file BagMenuClosed */
#pragma push
#pragma force_active on
// nothing to do when the list closes
PORT_C_ENTRY void BagMenuClosed(void) {

}
#pragma pop

/* tu file BagMenuItemEnter */
#pragma push
#pragma cplusplus on
#include "game/proto/menu_base_slots.h"

extern "C" {
#pragma push
#pragma force_active on
// the cursor came to an entry: works out the values the unit would have with it
s32 BagMenuItemEnter(Item80291FC0Base *MODEL, MenuProc *MENU, MenuItemProc *ITEM) {
  Unit802BB9C4 *UNIT = lbl_802F99A8.UNIT;
  BattleSetUpUnitWithItem(&lbl_8033AEAC, UNIT, MODEL->v16(ITEM));
  return 0;
}
#pragma pop
}
#pragma pop

/* tu file BagMenuOpened */
#pragma push
#include "game/menu/xinfo_texture.h"
#pragma force_active on
// the list opens
PORT_C_ENTRY void BagMenuOpened(Menu80290490 *MODEL) {
  MODEL->UNIT = lbl_802F99A8.UNIT;
  MODEL->TEXTURES = lbl_803757BC;
}
#pragma pop

/* tu file BagMenuDrawTriangle */
#pragma push
// the tu's first two .data objects. mwcc emits .data in definition order and this
// function's switch table follows them, so they are defined here in c mode
#pragma push
#pragma cplusplus on
#pragma pop
#ifdef __MWERKS__
void *lbl_8028FF08[0x3] = {
  (void *)((u8 *)&lbl_80375618),
  (void *)((u8 *)&lbl_80375620),
  (void *)0x00000000
};
#else
Item8028E4B4 *lbl_8028FF08[0x3] = {&lbl_80375618, &lbl_80375620, NULL};
#endif

void *lbl_8028FF14[0x15] = {
  (void *)0x00000000,
  (void *)0x00000000,
  (void *)(MenuItemMessageDefault),
  (void *)(ChoiceText),
  (void *)(MenuItemHelpDefault),
  (void *)(MenuItemHelpMessage),
  (void *)(MenuItemTextDefault),
  (void *)(MenuItemIconDefault),
  (void *)(MenuItemStateDefault),
  (void *)(DialogDefaultState),
  (void *)(ChoiceDraw),
  (void *)(ChoicePick),
  (void *)(MenuItemPressXNop),
  (void *)(ChoiceOpenTalkLog),
  (void *)(MenuItemLeftRightNop),
  (void *)(MenuItemIdleNop),
  (void *)(MenuItemEnterNop),
  (void *)(MenuItemLeaveNop),
  (void *)(MenuItemSlotDefault),
  (void *)(LabelMenuItemBegin),
  (void *)(LabelMenuItemColour)
};

#pragma cplusplus on
extern "C" {
#include "game/menu/item_menu_tables.h"
#ifdef __MWERKS__
#include "game/gfx/icon_sheet_class.h"
#endif
extern s32 lbl_80375610;
extern s8 lbl_80375614;

static inline s32 item_kind(ItemSlot *SLOT) {
  if (SLOT->ITEM) return SLOT->ITEM->KIND;
  return ITEM_KIND_NONE;
}
}

#pragma use_lmw_stmw on
extern "C" {
#pragma push
#pragma force_active on
#ifdef __MWERKS__
#define EQUIPMENT_TEXTURES ((TexOwnerFD88 *)MODEL)
#else
#define EQUIPMENT_TEXTURES (&TEXTURE_SOURCE)
#endif
// the weapon triangle of the item in hand: its own kind on top, the other two under it, and three arrows that move around.
// swords, axes and lances are one triangle, fire, wind and thunder the other. anything else shows nothing
void BagMenuDrawTriangle(Menu80290490 *MODEL, Battle8033AEAC *BATTLE, f32 X, f32 Y) {
  const MenuLabels802748C8 *LAYOUT = &lbl_802748C8;
  MenuGrid2802748C8 ICONS = LAYOUT->t;
  s8 TRIANGLE = -1;
  s32 PLACE = 0;
  s32 STEP;
  s32 LOWER_Y;
#ifdef __MWERKS__
  ItemSlot *SLOT;
#else
  TexOwnerFD88 TEXTURE_SOURCE = {};
  TEXTURE_SOURCE.texres = MODEL->TEXTURES;
#endif

  if (BATTLE == NULL) return;
#ifdef __MWERKS__
  SLOT = (ItemSlot *)&BATTLE->sides[0].HELD;
  if (SLOT == NULL) return;
  switch ((s8)(u8)item_kind(SLOT)) {
#else
  const ItemRec *WEAPON = BATTLE->sides[0].HELD.ITEM;
  switch (WEAPON ? static_cast<s8>(WEAPON->KIND) : ITEM_KIND_NONE) {
#endif
  case ITEM_KIND_SWORD:
    TRIANGLE = 0;
    PLACE = 0;
    break;
  case ITEM_KIND_AXE:
    TRIANGLE = 0;
    PLACE = 1;
    break;
  case ITEM_KIND_LANCE:
    TRIANGLE = 0;
    PLACE = 2;
    break;
  case ITEM_KIND_FLAME:
    TRIANGLE = 1;
    PLACE = 0;
    break;
  case ITEM_KIND_WIND:
    TRIANGLE = 1;
    PLACE = 1;
    break;
  case ITEM_KIND_THUNDER:
    TRIANGLE = 1;
    PLACE = 2;
    break;
  }
  if (TRIANGLE == -1) return;
  BagMenuDrawPicture(EQUIPMENT_TEXTURES, 1, 0xFF, 0x39, 0, X, Y, MODEL->v25());
  {
    MenuGrid3802748C8 ARROW_X = LAYOUT->ax;
    MenuGrid3802748C8 ARROW_Y = LAYOUT->ay;
    // three steps of 8 ticks
    if (!lbl_80375614) {
      lbl_80375610 = 0;
      lbl_80375614 = 1;
    }
    lbl_80375610++;
    lbl_80375610 %= 24;
    STEP = lbl_80375610 / 8;
    BagMenuDrawPicture(EQUIPMENT_TEXTURES, 1, 0xFF, 0x3A, 0, X + ARROW_X.v[0][STEP], Y + ARROW_Y.v[0][STEP], MODEL->v25() - (1.0f));
    BagMenuDrawPicture(EQUIPMENT_TEXTURES, 1, 0xFF, 0x3B, 0, X + ARROW_X.v[1][STEP], Y + ARROW_Y.v[1][STEP], MODEL->v25() - (1.0f));
    BagMenuDrawPicture(EQUIPMENT_TEXTURES, 1, 0xFF, 0x3C, 0, X + ARROW_X.v[2][STEP], Y + ARROW_Y.v[2][STEP], MODEL->v25() - (1.0f));
  }
  IconSheetDraw(lbl_802FA7E8, (15.0f) + X, Y - (9.0f), ICONS.v[TRIANGLE][PLACE]);
  IconSheetDraw(lbl_802FA7E8, (38.0f) + X, LOWER_Y = (30.0f) + Y, ICONS.v[TRIANGLE][(PLACE + 1) % 3]);
  IconSheetDraw(lbl_802FA7E8, X - (7.0f), LOWER_Y, ICONS.v[TRIANGLE][(PLACE + 2) % 3]);
}
#undef EQUIPMENT_TEXTURES
#pragma pop
}
#pragma pop

/* tu file BagMenuDrawValues */
#pragma push
#pragma force_active on
// the values with the item in hand, when it is a weapon
void BagMenuDrawValues(Menu80290490 *MODEL, Battle8033AEAC *BATTLE, f32 X, f32 Y) {
  if (BATTLE != NULL) {
    ItemSlot *SLOT = &BATTLE->sides[0].HELD;
    if (SLOT != NULL) {
      if (*ItemGetFlags(SLOT) & ITEM_WEAPON) {
        WindowDrawBattleValues(BATTLE, 0, X, Y);
      }
    }
  }
}
#pragma pop

/* tu file BagMenuDrawPanel */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on

extern "C" {
#ifdef __MWERKS__
void DrawArmyItemsPanel(s32, s32, s32, u16, u8, u8);
#else
void DrawArmyItemsPanel(s32, s32, s32, s32, u8, u8);
#endif
}

#pragma force_active on
// puts the entries of a list on their places and draws the window behind them in the colour of the army. MODE is a BAG
// value
extern "C" void BagMenuDrawPanel(Menu80290490 *MODEL, MenuProc *MENU, f32 X, f32 Y, Unit802BB9C4 *UNIT, u8 MODE) {
  f32 LEFT;
  f32 WEAPONS_Y;
  f32 ITEMS_Y;
  f32 ENTRY_X;
  f32 ENTRY_Y;
  s32 i;
  s32 SLOT;
  MenuItemProc *ENTRY;
  s32 HEIGHT;

  LEFT = (30.0f) + PORT_HUD_LEFT(X);
  WEAPONS_Y = (12.0f) + Y;
  ITEMS_Y = (148.0f) + Y;
  for (i = 0; i < MENU->W.ITEM_COUNT; i++) {
    ENTRY = PROC_VIEW_OF(MenuItemProc, ProcByNumber(MENU->W.ITEM_INDICES[i]));
    SLOT = ENTRY->W.SOURCE_INDEX;
    if (MODE == BAG_ITEMS) {
      SLOT += 4;
    }
    if (MODE == BAG_ALL) {
      ENTRY_X = LEFT;
      if (SLOT < 4) {
        ENTRY_Y = WEAPONS_Y + SLOT * 0x1C;
      } else {
        ENTRY_Y = ITEMS_Y + (SLOT - 4) * 0x1C;
      }
    }
    if (MODE == BAG_WEAPONS) {
      ENTRY_X = LEFT;
      ENTRY_Y = WEAPONS_Y + SLOT * 0x1C;
    }
    if (MODE == BAG_ITEMS) {
      ENTRY_X = LEFT;
      ENTRY_Y = WEAPONS_Y + (SLOT - 4) * 0x1C;
    }
    if (MODE == BAG_PLACES) {
      ENTRY_X = LEFT;
      ENTRY_Y = WEAPONS_Y + SLOT * 0x1C;
    }
    ENTRY->W.X = ENTRY_X;
    ENTRY->W.Y = ENTRY_Y;
  }
  switch (MODE) {
  case BAG_ALL:
    HEIGHT = 0x110;
    break;
  case BAG_WEAPONS:
  case BAG_ITEMS:
    HEIGHT = 0x88;
    break;
  default:
    return;
  }
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, MODEL->v25(), (1.0f));
  Gfx2DStateEnd();
  DrawArmyItemsPanel(PORT_HUD_LEFT(X), Y, 0x108, HEIGHT, UNIT->GROUP->FACTION, 0x9A);
}
#pragma pop

/* tu file BagMenuDrawUnit */
#pragma push
#pragma cplusplus on

extern "C" {
#pragma push
#pragma force_active on
// the portrait of a unit
void BagMenuDrawUnit(Menu80290490 *MODEL, f32 X, f32 Y, Unit802BB9C4 *UNIT) {
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, MODEL->v25(), 1.0f);
  Gfx2DStateEnd();
  DrawUnitPanel(UNIT, PORT_HUD_LEFT(X), Y);
}
#pragma pop
}
#pragma pop

/* tu file BagMenuDrawPicture */
#pragma push
#include "game/menu/item_menu_functions.h"
#pragma use_lmw_stmw on

#include "game/gxcolor.h"

#ifdef __MWERKS__
GXColor *TextColorGet(s32 arg0);
#else
#include "game/proto/text_color_get.h"
#endif
#include "game/proto/gfx_functions.h"
#ifdef __MWERKS__
void Gfx2DStatePalettePicture(void *arg0, u16 arg1, s32 arg2, s32 arg3);
#else
#include "game/proto/Prim2D.h"
#endif
#ifdef __MWERKS__
void Gfx2DStatePicture(void *arg0, u16 arg1, s32 arg2);
#else
#endif
PORT_C_BEGIN
void Gfx2DSetDrawDepth(f32 farg0);
void Gfx2DSetCorner1(f32 farg0, f32 farg1, f32 farg2, f32 farg3);
void Gfx2DSetCorner2(f32 farg0, f32 farg1, f32 farg2, f32 farg3);
void Gfx2DSetOtherCorners(void);
PORT_C_END

#pragma force_active on
// draws a picture in its own size. FLIP is 1 to mirror it and 2 to put it upside down, or both
void BagMenuDrawPicture(TexOwnerFD88 *OWNER, s32 COLOR, u8 ALPHA, s32 PICTURE, u32 FLIP, f32 X, f32 Y, f32 Z) {
  GXColor RGB;
  ResFixPair *TEXTURE;
  u16 WIDTH;
  u16 HEIGHT;
  f32 LEFT;
  f32 RIGHT;
  f32 TOP;
  f32 BOTTOM;

  RGB = *TextColorGet(COLOR);
  TEXTURE = TexturesGet(OWNER->texres, (u16)PICTURE);
  WIDTH = PORT_PTR(ResFixA, TEXTURE->a)->width;
  HEIGHT = PORT_PTR(ResFixA, TEXTURE->a)->height;
  LEFT = 0.0f;
  TOP = 0.0f;
  RIGHT = WIDTH;
  BOTTOM = HEIGHT;
  if (FLIP & 1) {
    f32 OLD = LEFT;
    LEFT = RIGHT;
    RIGHT = OLD;
  }
  if (FLIP & 2) {
    f32 OLD = TOP;
    TOP = BOTTOM;
    BOTTOM = OLD;
  }
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, Z, (1.0f));
  if (PORT_PTR(ResFixB, TEXTURE->b)) {
    Gfx2DStatePalettePicture(OWNER->texres, PICTURE, 0, 0x11);
  } else {
    Gfx2DStatePicture(OWNER->texres, PICTURE, 0x11);
  }
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetDrawDepth(0.0f);
  Gfx2DSetCorner1(X, Y, LEFT, TOP);
  Gfx2DSetCorner2(X + WIDTH, Y + HEIGHT, RIGHT, BOTTOM);
  Gfx2DSetColor(RGB.r, RGB.g, RGB.b, ALPHA);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
}
#pragma pop

/* tu file MapMenuDraw */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on

extern "C" {
void DrawMenuFrame(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
}

#pragma force_active on
// draws a menu in the frame of the map menu, with a light bar under the cursor
extern "C" void MapMenuDraw(Menu802905FC *MODEL, MenuProc *MENU) {
  s32 WIDTH;
  s32 ACTIVE;
  s32 COUNT;

  COUNT = MENU->W.ITEM_COUNT;
  MODEL->v32(MENU);
  DrawMenuFrame(0, 0, 0, (COUNT << 5) + 0x20, 0);
  if (MENU->W.CURSOR_Y >= 5) {
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth((-0.100000001f));
    Gfx2DStateEnd();
    ACTIVE = 0;
    if (!(PROC_OF(MENU))->HOLD && !(PROC_OF(MENU))->FREEZE) {
      ACTIVE = 1;
    }
    WIDTH = (0.899999976f) * MODEL->v18();
    DrawMenuGlow(MODEL->v18() / 2, MENU->W.CURSOR_Y + TextLineHeight(-1, (1.0f)) / 2, WIDTH, 0x17, 0x19, 0x4B, ACTIVE);
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(0.100000001f);
    Gfx2DStateEnd();
  }
}
#pragma pop

/* tu file MapMenuClosed */
#pragma push
#pragma force_active on
// such a menu closed
PORT_C_ENTRY void MapMenuClosed(void) {
    CtrlInfoLetGo();
}
#pragma pop

/* tu file MapMenuOpened */
#pragma push
#pragma force_active on
// such a menu opens: the button hints slide out
PORT_C_ENTRY void MapMenuOpened(void) {
    lbl_8033A708.F51D = HINT_15;
    CtrlInfoSlideOut(&lbl_8033A708);
    CtrlInfoKeep();
}
#pragma pop

/* tu file LabelMenuItemBegin */
#pragma push
#pragma force_active on
// before a label is drawn: the font one step nearer
PORT_C_ENTRY void LabelMenuItemBegin(void) {
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth((-1.0f));
    Gfx2DStateTexture(0, 0x13);
    Gfx2DStateEnd();
}
#pragma pop

/* tu file LabelMenuItemDraw */
#pragma push
#pragma cplusplus on
#pragma opt_propagation off

extern "C" {
#pragma push
#pragma force_active on
// an entry draws its label in the middle of the menu
void LabelMenuItemDraw(Item802905A8 *MODEL, MenuProc *MENU, MenuItemProc *ITEM) {
    s32 X;
    s32 SPACE;

    X = TextWidth(((Item8028E4B4 *)ITEM->W.HANDLER)->v4(ITEM), -1, (1.0f));
    SPACE = ((Menu8028E500 *)MENU->W.MENU)->v18() - X;
    X = SPACE / 2;
    MODEL->v17(MENU);
    Gfx2DBeginDraw(6);
    Gfx2DSetTextPosition(X, ITEM->W.Y);
    MODEL->v18(ITEM);
    Gfx2DSetText(((Item8028E4B4 *)ITEM->W.HANDLER)->v4(ITEM));
    Gfx2DEndDraw();
}
#pragma pop
}
#pragma pop

/* tu file LabelMenuItemColour */
#pragma push
#ifdef __MWERKS__
void Gfx2DSetGXColor(s32 *);
#else
PORT_C_ENTRY void Gfx2DSetGXColor(GXColor COLOR);
#endif

#pragma force_active on
// the colour of a label
PORT_C_ENTRY void LabelMenuItemColour(void *MODEL, void *ITEM) {
#ifdef __MWERKS__
  s32 GREY;
#endif

  if (((const MenuItemProc *)ITEM)->W.STATE == MENU_ITEM_GREY) {
#ifdef __MWERKS__
    GREY = *(*(s32 *(*)(s32))&(*(s32 *(*)(s32))&TextColorGet))(0);
    Gfx2DSetGXColor(&GREY);
#else
    Gfx2DSetGXColor(*TextColorGet(0));
#endif
  }
}
#pragma pop

/* tu file LabelMenuDrawCursor */
#pragma push
#pragma force_active on
// the cursor of most menus: a hand beside the entry
PORT_C_ENTRY void LabelMenuDrawCursor(void *MODEL, MenuProc *MENU) {
  s16 X;
  s16 Y;
  s32 ACTIVE;
#ifndef __MWERKS__
  if (MENU->W.CURSOR < 0 || MENU->W.CURSOR >= MENU->W.ITEM_COUNT || ProcByNumber(MENU->W.ITEM_INDICES[MENU->W.CURSOR]) == NULL) {
    return;
  }
#endif
  X = PROC_VIEW_OF(MenuItemProc, ProcByNumber(MENU->W.ITEM_INDICES[MENU->W.CURSOR]))->W.X;
  Y = PROC_VIEW_OF(MenuItemProc, ProcByNumber(MENU->W.ITEM_INDICES[MENU->W.CURSOR]))->W.Y;
  if (MENU->W.CURSOR_Y < 0) {
    MENU->W.CURSOR_X = X;
    MENU->W.CURSOR_Y = Y;
  } else {
    MENU->W.CURSOR_X = (MENU->W.CURSOR_X + X) / 2;
    MENU->W.CURSOR_Y = (MENU->W.CURSOR_Y + Y) / 2;
  }
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth((-2.0f));
  Gfx2DStateEnd();
  ACTIVE = 0;
  if (PROC_OF(MENU)->HOLD == 0 && PROC_OF(MENU)->FREEZE == 0) {
    ACTIVE = 1;
  }
  DrawMovingHand(MENU->W.CURSOR_X, MENU->W.CURSOR_Y, ACTIVE);
}
#pragma pop

/* tu file CommandMenuDraw */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on

#pragma force_active on
// draws the window of the command menu, with a light bar under the cursor
extern "C" void CommandMenuDraw(Menu802905FC *MODEL, MenuProc *MENU) {
  s32 WIDTH;
  s32 ACTIVE;
  s32 COUNT;

  COUNT = MENU->W.ITEM_COUNT;
  MODEL->v32(MENU);
  DrawMenuFrame(0, 0, 0x90, (COUNT << 5) + 0x20, 1);
  if (MENU->W.CURSOR_Y >= 5) {
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth((-0.100000001f));
    Gfx2DStateEnd();
    ACTIVE = 0;
    if (!(PROC_OF(MENU))->HOLD && !(PROC_OF(MENU))->FREEZE) {
      ACTIVE = 1;
    }
    WIDTH = (0.899999976f) * MODEL->v18();
    DrawMenuGlow(MODEL->v18() / 2, MENU->W.CURSOR_Y + TextLineHeight(-1, (1.0f)) / 2, WIDTH, 0x18, 0x19, 0x4B, ACTIVE);
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(0.100000001f);
    Gfx2DStateEnd();
  }
}
#pragma pop

/* tu file LabelMenuTransform */
#pragma push
#pragma cplusplus on

extern "C" {
void Gfx2DStateTransformAround(f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g, f32 h);

#pragma push
#pragma force_active on
// a menu grows from its middle and fades in while it opens, and the other way round while it closes
void LabelMenuTransform(Menu802905FC *MODEL, MenuProc *MENU) {
    f32 SCALE;

    SCALE = Ease(5, (0.0f), (1.0f), MenuGetOpenShare(MENU), (1.0f));
    Gfx2DStateBegin();
    Gfx2DStateTransformAround(MENU->W.X, MENU->W.Y, MENU->W.MODEL->v25(), MENU->W.WIDTH / 2, MENU->W.HEIGHT / 2, SCALE, SCALE, (0.0f));
    Gfx2DStateAlpha((255.990005f) * MenuGetOpenShare(MENU));
    Gfx2DStateEnd();
}
#pragma pop
}
#pragma pop

/* tu file CommandMenuClosed */
#pragma push
#pragma force_active on
#pragma cplusplus on
// the menu closed: the button hints come back when a command had opened it
extern "C" void CommandMenuClosed(Menu802905FC *MODEL, MenuProc *MENU) {
  void *PARENT = (PROC_OF(MENU))->PARENT;
  if (PARENT == ProcFind(UnitCommandsScript)) {
    CtrlInfoSlideIn();
  }
}
#pragma pop

/* tu file LabelMenuPlaceWindow */
#pragma push
#pragma force_active on
#pragma cplusplus on
// a menu that would reach too far down goes to the middle of the screen
extern "C" void LabelMenuPlaceWindow(Menu802905FC *MODEL, MenuProc *MENU) {
  if ((MENU->W.Y + MENU->W.HEIGHT) / 2 > 0xe0) {
    MENU->W.Y = (0x1c0 - MENU->W.HEIGHT) / 2;
  }
}
#pragma pop

/* tu file CommandMenuOpened */
#pragma push
#pragma force_active on
// a menu opens: the button hints slide out when a command opens it
PORT_C_ENTRY void CommandMenuOpened(struct Menu802905FC *MODEL, MenuProc *MENU) {
  Proc802B0BB8 *PARENT;

  lbl_8033A708.F51D = HINT_15;
  PARENT = (PROC_OF(MENU))->PARENT;
  if (PARENT == ProcFind(UnitCommandsScript)) {
    (*(void (*)(void))&(*(void (*)(void))&CtrlInfoSlideOut))();
  }
}
#pragma pop

/* tu file DialogNoPick */
#pragma push
#pragma force_active on
// a on no
PORT_C_ENTRY s32 DialogNoPick(void) {
    lbl_80375088 = 0;
    return MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file DialogYesPick */
#pragma push
#pragma force_active on
// a on yes
PORT_C_ENTRY s32 DialogYesPick(void) {
    lbl_80375088 = 1;
    return MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file ChoiceText */
#pragma push
#pragma force_active on
#pragma cplusplus on
// the text of a choice
extern "C" char *ChoiceText(Item8028FF14 *MODEL) {
    return MessageGet(MODEL->TEXT);
}
#pragma pop

/* tu file ChoiceMenuTallHeight */
#pragma push
#pragma force_active on
// height of the window of four choices
PORT_C_ENTRY s32 ChoiceMenuTallHeight(void) {
    return 0xA0;
}
#pragma pop

/* tu file DialogWidth */
#pragma push
#pragma force_active on
// width of the dialogs and choices
PORT_C_ENTRY s32 DialogWidth(void) {
    return 0x100;
}
#pragma pop

/* tu file LabelMenuRowHeight */
#pragma push
#pragma force_active on
// height of a row
PORT_C_ENTRY s32 LabelMenuRowHeight(void) {
    return 0x20;
}
#pragma pop

/* tu file DialogHeight */
#pragma push
#pragma force_active on
// height of the dialogs and choices
PORT_C_ENTRY s32 DialogHeight(void) {
    return 0x88;
}
#pragma pop

/* tu file DialogText */
#pragma push
#pragma force_active on
#pragma cplusplus on
// the message of a dialog
extern "C" char *DialogText(Menu80290688 *MODEL) {
    return MessageGet(MODEL->TEXT);
}
#pragma pop

/* tu file DialogCentredLinesWidth */
#pragma push
#pragma force_active on
// width of a dialog of several lines
PORT_C_ENTRY s32 DialogCentredLinesWidth(void) {
    return 0x160;
}
#pragma pop

/* tu file DialogAnswersY */
#pragma push
#pragma force_active on
// y of the answers under one line
PORT_C_ENTRY s32 DialogAnswersY(void) {
    return 0x48;
}
#pragma pop

/* tu file DialogLinesX */
#pragma push
#pragma force_active on
#pragma cplusplus on
// where all lines start
extern "C" s16 DialogLinesX(Menu8031C378 *MODEL) {
    return MODEL->LINE_X[0];
}
#pragma pop

/* tu file DialogSecondLineDefault */
#pragma push
#pragma force_active on
// the second line of a question that gives none itself
PORT_C_ENTRY char *DialogSecondLineDefault(void) {
  return STRING_AT_80274944((*(char (*)[])&NATIVE_STRINGS_80274944) + 0x46, lbl_8027495C + 0x2E);
}
#pragma pop

/* tu file BagMenuWidth */
#pragma push
#pragma force_active on
// width of the lists of weapons and items
PORT_C_ENTRY s32 BagMenuWidth(void) {
    return 0x108;
}
#pragma pop

/* tu file MapMenuWidth */
#pragma push
#pragma force_active on
// width of the map menu
PORT_C_ENTRY s32 MapMenuWidth(void) {
    return 0x78;
}
#pragma pop

/* tu file CommandMenuWidth */
#pragma push
#pragma force_active on
// width of the command menu
PORT_C_ENTRY s32 CommandMenuWidth(void) {
    return 0x78;
}
#pragma pop

/* tu file ChoiceMenuTallY */
#pragma push
#pragma force_active on
// y of the window of four choices
PORT_C_ENTRY s32 ChoiceMenuTallY(void) {
    return 0x98;
}
#pragma pop

/* tu file ChoiceMenuItemsX */
#pragma push
#pragma force_active on
#pragma cplusplus on
// x of the choices
extern "C" s16 ChoiceMenuItemsX(Menu80290010 *MODEL) {
    return MODEL->CHOICES_X;
}
#pragma pop

/* tu file ChoiceMenuItemsY */
#pragma push
#pragma force_active on
#pragma cplusplus on
// y of the first choice
extern "C" s16 ChoiceMenuItemsY(Menu80290010 *MODEL) {
    return MODEL->CHOICES_Y;
}
#pragma pop

/* tu file DialogX */
#pragma push
#pragma force_active on
// x of the dialogs and choices
PORT_C_ENTRY s32 DialogX(void) {
    return 0xB0;
}
#pragma pop

/* tu file DialogDepth */
#pragma push
#pragma force_active on
// the dialogs lie in front of the other menus
PORT_C_ENTRY f32 DialogDepth(void) {
    return (25.0f);
}
#pragma pop

/* tu file DialogOpenSound */
#pragma push
#pragma force_active on
// the sound of a dialog that opens
PORT_C_ENTRY char *DialogOpenSound(void) {
  return STRING_AT_80274944((*(char (*)[])&NATIVE_STRINGS_80274944) + 0x6f, lbl_8027495C + 0x57);
}
#pragma pop

/* tu file DialogCloseSound */
#pragma push
#pragma force_active on
// the sound of a dialog that closes
PORT_C_ENTRY char *DialogCloseSound(void) {
  return STRING_AT_80274944((*(char (*)[])&NATIVE_STRINGS_80274944) + 0x88, lbl_8027495C + 0x70);
}
#pragma pop

/* tu file DialogSelectSound */
#pragma push
#pragma force_active on
// the sound of an answer
PORT_C_ENTRY char *DialogSelectSound(void) {
  return STRING_AT_80274944((*(char (*)[])&NATIVE_STRINGS_80274944) + 0xa2, lbl_8027495C + 0x8A);
}
#pragma pop

/* tu file LabelMenuOpenTicks */
#pragma push
#pragma force_active on
// ticks a menu takes to open
PORT_C_ENTRY s32 LabelMenuOpenTicks(void) {
    return 4;
}
#pragma pop

/* tu file LabelMenuCloseTicks */
#pragma push
#pragma force_active on
// ticks it takes to close
PORT_C_ENTRY s32 LabelMenuCloseTicks(void) {
    return 4;
}
#pragma pop

/* tu file DialogY */
#pragma push
#pragma force_active on
// y of the dialogs and choices
PORT_C_ENTRY s32 DialogY(void) {
    return 0xB0;
}
#pragma pop

/* tu file DialogTutorialOpenTicks */
#pragma push
#pragma force_active on
// ticks the tutorial dialog takes to open
PORT_C_ENTRY s32 DialogTutorialOpenTicks(void) {
    return 8;
}
#pragma pop

/* tu file DialogTutorialCloseTicks */
#pragma push
#pragma force_active on
// ticks it takes to close
PORT_C_ENTRY s32 DialogTutorialCloseTicks(void) {
    return 8;
}
#pragma pop

/* tu file DialogCentredLinesX */
#pragma push
#pragma cplusplus on

extern "C" {
#pragma push
#pragma force_active on
// x of a dialog of several lines: the middle of the screen
s16 DialogCentredLinesX(Menu8028E500 *MODEL) {
  return 0x130 - MODEL->v18() / 2;
}
#pragma pop
}
#pragma pop

/* tu file DialogCentredLinesY */
#pragma push
#pragma cplusplus on

extern "C" {
#pragma push
#pragma force_active on
// y of it, the middle as well
s16 DialogCentredLinesY(Menu8028E500 *MODEL) {
  return 0xE0 - MODEL->v19() / 2;
}
#pragma pop
}
#pragma pop

/* tu file DialogCentredLinesAnswersY */
#pragma push
#pragma force_active on
// y of the answers under several lines
PORT_C_ENTRY s32 DialogCentredLinesAnswersY(void) {
    return 0x54;
}
#pragma pop

/* tu file DialogCentredLinesAnswersX */
#pragma push
#pragma cplusplus on

#pragma force_active on
// x of the answers under several lines: where the longer one of the first two lines starts
extern "C" s16 DialogCentredLinesAnswersX(Menu80290128 *MODEL) {
  return *((MODEL->LINE_X[1] < MODEL->LINE_X[0]) ? &MODEL->LINE_X[1] : &MODEL->LINE_X[0]);
}
#pragma pop

/* tu file DialogLinesAnswersY */
#pragma push
#pragma force_active on
// the same when the lines all start at the same place
PORT_C_ENTRY s32 DialogLinesAnswersY(void) {
    return 0x54;
}
#pragma pop

/* tu file DialogTwoLinesAnswersY */
#pragma push
#pragma force_active on
// y of the answers under two lines
PORT_C_ENTRY s32 DialogTwoLinesAnswersY(void) {
    return 0x50;
}
#pragma pop

/* tu file DialogAnswersX */
#pragma push
#pragma force_active on
// x of the answers. DialogPlaceAnswers places them, so nothing shows of it
PORT_C_ENTRY s32 DialogAnswersX(void) {
    return 0x42;
}
#pragma pop

/* tu file BagMenuHeight */
#pragma push
#pragma force_active on
// height of the list of the whole bag
PORT_C_ENTRY s32 BagMenuHeight(void) {
    return 0x12C;
}
#pragma pop

/* tu file BagMenuItemsX */
#pragma push
#pragma force_active on
// x of the entries in the lists of weapons and items
PORT_C_ENTRY s32 BagMenuItemsX(void) {
    return 0x1C;
}
#pragma pop

/* tu file BagMenuItemsY */
#pragma push
#pragma force_active on
// y of the first one
PORT_C_ENTRY s32 BagMenuItemsY(void) {
    return 0x14;
}
#pragma pop

/* tu file BagMenuRowHeight */
#pragma push
#pragma force_active on
// height of their rows
PORT_C_ENTRY s32 BagMenuRowHeight(void) {
    return 0x1E;
}
#pragma pop

/* tu file BagMenuX */
#pragma push
#pragma force_active on
// x of the lists
PORT_C_ENTRY s32 BagMenuX(void) {
    return 0x28;
}
#pragma pop

/* tu file BagMenuY */
#pragma push
#pragma force_active on
// y of the lists
PORT_C_ENTRY s32 BagMenuY(void) {
    return 0xB4;
}
#pragma pop

/* tu file BagMenuItemHelp */
#pragma push
#pragma force_active on
// no help text of its own, the item in the slot has one
PORT_C_ENTRY s32 BagMenuItemHelp(void) {
    return 0;
}
#pragma pop

/* tu file WeaponListHeight */
#pragma push
#pragma force_active on
// height of the list of the weapons alone
PORT_C_ENTRY s32 WeaponListHeight(void) {
    return 0x90;
}
#pragma pop

/* tu file MapMenuOpenSound */
#pragma push
#pragma force_active on
// the sound of the map menu that opens
PORT_C_ENTRY char *MapMenuOpenSound(void) {
  return STRING_AT_80274944((*(char (*)[])&NATIVE_STRINGS_80274944) + 0xfc, lbl_8027495C + 0xE4);
}
#pragma pop

/* tu file MapMenuCloseSound */
#pragma push
#pragma force_active on
// the sound of it closing
PORT_C_ENTRY char *MapMenuCloseSound(void) {
  return STRING_AT_80274944((*(char (*)[])&NATIVE_STRINGS_80274944) + 0x111, lbl_8027495C + 0xF9);
}
#pragma pop

/* tu file CommandMenuItemsX */
#pragma push
#pragma force_active on
// x of the entries of the command menu
PORT_C_ENTRY s32 CommandMenuItemsX(void) {
    return 0;
}
#pragma pop

/* tu file CommandMenuItemsY */
#pragma push
#pragma force_active on
// y of the first one
PORT_C_ENTRY s32 CommandMenuItemsY(void) {
    return 0x14;
}
#pragma pop

/* tu file CommandMenuX */
#pragma push
#pragma force_active on
// x of the command menu
PORT_C_ENTRY s32 CommandMenuX(void) {
    return 0x190;
}
#pragma pop

/* tu file CommandMenuY */
#pragma push
#pragma force_active on
// y of it
PORT_C_ENTRY s32 CommandMenuY(void) {
    return 0x80;
}
#pragma pop

/* tu file DialogAnswerText */
#pragma push
#pragma force_active on
#pragma cplusplus on
// the text of yes and no
extern "C" char *DialogAnswerText(Item80290240 *MODEL) {
    return MessageGet(MODEL->TEXT);
}
#pragma pop

/* tu file DialogStaticInit */
#pragma push
#ifdef __MWERKS__
typedef struct { void *owner; void *vt; u8 pad8[8]; } NodeA;
typedef struct { void *owner; void *vt; u8 pad8[0xC]; } NodeB;
typedef struct { void *owner; void *vt; u8 pad8[6]; s16 CHOICES_X; s16 CHOICES_Y; u8 pad12[2]; } Node2;
typedef struct { void *vt; char *name; } Item__103;
typedef struct { void *owner; void *vt; } Node;

void __construct_array(void *, void *, void *, u32, u32);
#endif
PORT_C_BEGIN
#ifdef __MWERKS__
extern u8 lbl_80290714[];
extern u8 lbl_80290768[];
extern u8 lbl_802907BC[];
#endif
PORT_C_END

#ifdef __MWERKS__
static void *TABLE_194[0x23];
#else
extern void *TABLE_194[0x23];
#endif
#ifdef __MWERKS__
static void *TABLE_2AC[0x23];
#else
extern void *TABLE_2AC[0x23];
#endif

void *lbl_8028FF84[0x23] = {
  (void *)0x00000000,
  (void *)0x00000000,
  (void *)(MenuTitleDefault),
  (void *)(MenuOpensWithoutCursor),
  (void *)(FourChoicesDraw),
  (void *)(CommandMenuOpened),
  (void *)(DialogClosed),
  (void *)(ChoiceMenuPlaceItems),
  (void *)(ChoiceMenuCancel),
  (void *)(DialogHelpNop),
  (void *)(MenuPressZNop),
  (void *)(MenuPressStartNop),
  (void *)(ChoiceMenuDrawCursor),
  (void *)(ChoiceMenuMoveCursor),
  (void *)(MenuPassLeftRight),
  (void *)(MenuShowCursorOnInput),
  (void *)(MenuHandleButtons),
  (void *)(MenuGetItem),
  (void *)(ChoiceMenuItemsX),
  (void *)(ChoiceMenuItemsY),
  (void *)(DialogWidth),
  (void *)(ChoiceMenuTallHeight),
  (void *)(LabelMenuRowHeight),
  (void *)(DialogX),
  (void *)(ChoiceMenuTallY),
  (void *)(LabelMenuOpenTicks),
  (void *)(LabelMenuCloseTicks),
  (void *)(DialogDepth),
  (void *)(DialogOpenSound),
  (void *)(DialogCloseSound),
  (void *)(MenuCancelSoundDefault),
  (void *)(MenuErrorSoundDefault),
  (void *)(DialogSelectSound),
  (void *)(MenuCursorSoundDefault),
  (void *)(LabelMenuTransform)
};

void *lbl_80290010[0x23] = {
  (void *)0x00000000,
  (void *)0x00000000,
  (void *)(MenuTitleDefault),
  (void *)(MenuOpensWithoutCursor),
  (void *)(ChoiceMenuDraw),
  (void *)(CommandMenuOpened),
  (void *)(DialogClosed),
  (void *)(ChoiceMenuPlaceItems),
  (void *)(ChoiceMenuCancel),
  (void *)(DialogHelpNop),
  (void *)(MenuPressZNop),
  (void *)(MenuPressStartNop),
  (void *)(ChoiceMenuDrawCursor),
  (void *)(ChoiceMenuMoveCursor),
  (void *)(MenuPassLeftRight),
  (void *)(MenuShowCursorOnInput),
  (void *)(MenuHandleButtons),
  (void *)(MenuGetItem),
  (void *)(ChoiceMenuItemsX),
  (void *)(ChoiceMenuItemsY),
  (void *)(DialogWidth),
  (void *)(DialogHeight),
  (void *)(LabelMenuRowHeight),
  (void *)(DialogX),
  (void *)(DialogY),
  (void *)(LabelMenuOpenTicks),
  (void *)(LabelMenuCloseTicks),
  (void *)(DialogDepth),
  (void *)(DialogOpenSound),
  (void *)(DialogCloseSound),
  (void *)(MenuCancelSoundDefault),
  (void *)(MenuErrorSoundDefault),
  (void *)(DialogSelectSound),
  (void *)(MenuCursorSoundDefault),
  (void *)(LabelMenuTransform)
};

PORT_STATIC void *TABLE_194[0x23] = {
  (void *)0x00000000,
  (void *)0x00000000,
  (void *)(DialogText),
  (void *)(MenuOpensWithoutCursor),
  (void *)(DialogCentredLinesDraw),
  (void *)(CommandMenuOpened),
  (void *)(DialogClosed),
  (void *)(DialogCentredLinesLayOut),
  (void *)(DialogCancel),
  (void *)(DialogHelpNop),
  (void *)(MenuPressZNop),
  (void *)(MenuPressStartNop),
  (void *)(DialogDrawCursor),
  (void *)(DialogMoveCursor),
  (void *)(MenuPassLeftRight),
  (void *)(MenuShowCursorOnInput),
  (void *)(MenuHandleButtons),
  (void *)(MenuGetItem),
  (void *)(DialogCentredLinesAnswersX),
  (void *)(DialogCentredLinesAnswersY),
  (void *)(DialogCentredLinesWidth),
  (void *)(DialogHeight),
  (void *)(LabelMenuRowHeight),
  (void *)(DialogCentredLinesX),
  (void *)(DialogCentredLinesY),
  (void *)(DialogTutorialOpenTicks),
  (void *)(DialogTutorialCloseTicks),
  (void *)(DialogDepth),
  (void *)(DialogOpenSound),
  (void *)(DialogCloseSound),
  (void *)(MenuCancelSoundDefault),
  (void *)(MenuErrorSoundDefault),
  (void *)(DialogSelectSound),
  (void *)(MenuCursorSoundDefault),
  (void *)(DialogTutorialTransform)
};

void *lbl_80290128[0x23] = {
  (void *)0x00000000,
  (void *)0x00000000,
  (void *)(DialogText),
  (void *)(MenuOpensWithoutCursor),
  (void *)(DialogCentredLinesDraw),
  (void *)(CommandMenuOpened),
  (void *)(DialogClosed),
  (void *)(DialogCentredLinesLayOut),
  (void *)(DialogCancel),
  (void *)(DialogHelpNop),
  (void *)(MenuPressZNop),
  (void *)(MenuPressStartNop),
  (void *)(DialogDrawCursor),
  (void *)(DialogMoveCursor),
  (void *)(MenuPassLeftRight),
  (void *)(MenuShowCursorOnInput),
  (void *)(MenuHandleButtons),
  (void *)(MenuGetItem),
  (void *)(DialogCentredLinesAnswersX),
  (void *)(DialogCentredLinesAnswersY),
  (void *)(DialogCentredLinesWidth),
  (void *)(DialogHeight),
  (void *)(LabelMenuRowHeight),
  (void *)(DialogCentredLinesX),
  (void *)(DialogCentredLinesY),
  (void *)(LabelMenuOpenTicks),
  (void *)(LabelMenuCloseTicks),
  (void *)(DialogDepth),
  (void *)(DialogOpenSound),
  (void *)(DialogCloseSound),
  (void *)(MenuCancelSoundDefault),
  (void *)(MenuErrorSoundDefault),
  (void *)(DialogSelectSound),
  (void *)(MenuCursorSoundDefault),
  (void *)(LabelMenuTransform)
};

PORT_STATIC void *TABLE_2AC[0x23] = {
  (void *)0x00000000,
  (void *)0x00000000,
  (void *)(DialogText),
  (void *)(MenuOpensWithoutCursor),
  (void *)(DialogLinesDraw),
  (void *)(CommandMenuOpened),
  (void *)(DialogClosed),
  (void *)(DialogLinesLayOut),
  (void *)(DialogCancel),
  (void *)(DialogHelpNop),
  (void *)(MenuPressZNop),
  (void *)(MenuPressStartNop),
  (void *)(DialogDrawCursor),
  (void *)(DialogMoveCursor),
  (void *)(MenuPassLeftRight),
  (void *)(MenuShowCursorOnInput),
  (void *)(MenuHandleButtons),
  (void *)(MenuGetItem),
  (void *)(DialogLinesX),
  (void *)(DialogLinesAnswersY),
  (void *)(DialogWidth),
  (void *)(DialogHeight),
  (void *)(LabelMenuRowHeight),
  (void *)(DialogX),
  (void *)(DialogY),
  (void *)(LabelMenuOpenTicks),
  (void *)(LabelMenuCloseTicks),
  (void *)(DialogDepth),
  (void *)(DialogOpenSound),
  (void *)(DialogCloseSound),
  (void *)(MenuCancelSoundDefault),
  (void *)(MenuErrorSoundDefault),
  (void *)(DialogSelectSound),
  (void *)(MenuCursorSoundDefault),
  (void *)(LabelMenuTransform)
};

void *lbl_80290240[0x15] = {
  (void *)0x00000000,
  (void *)0x00000000,
  (void *)(MenuItemMessageDefault),
  (void *)(MenuItemLabelDefault),
  (void *)(MenuItemHelpDefault),
  (void *)(MenuItemHelpMessage),
  (void *)(MenuItemTextDefault),
  (void *)(MenuItemIconDefault),
  (void *)(MenuItemStateDefault),
  (void *)(DialogDefaultState),
  (void *)(DialogAnswerDraw),
  (void *)(MenuItemPickDefault),
  (void *)(MenuItemPressXNop),
  (void *)(MenuItemPressZNop),
  (void *)(MenuItemLeftRightNop),
  (void *)(MenuItemIdleNop),
  (void *)(MenuItemEnterNop),
  (void *)(MenuItemLeaveNop),
  (void *)(MenuItemSlotDefault),
  (void *)(LabelMenuItemBegin),
  (void *)(LabelMenuItemColour)
};

void *lbl_80290294[0x24] = {
  (void *)0x00000000,
  (void *)0x00000000,
  (void *)(MenuTitleDefault),
  (void *)(MenuOpensWithoutCursor),
  (void *)(DialogTwoLinesDraw),
  (void *)(CommandMenuOpened),
  (void *)(DialogClosed),
  (void *)(DialogPlaceAnswers),
  (void *)(DialogCancel),
  (void *)(DialogHelpNop),
  (void *)(MenuPressZNop),
  (void *)(MenuPressStartNop),
  (void *)(DialogDrawCursor),
  (void *)(DialogMoveCursor),
  (void *)(MenuPassLeftRight),
  (void *)(MenuShowCursorOnInput),
  (void *)(MenuHandleButtons),
  (void *)(MenuGetItem),
  (void *)(DialogAnswersX),
  (void *)(DialogTwoLinesAnswersY),
  (void *)(DialogWidth),
  (void *)(DialogHeight),
  (void *)(LabelMenuRowHeight),
  (void *)(DialogX),
  (void *)(DialogY),
  (void *)(LabelMenuOpenTicks),
  (void *)(LabelMenuCloseTicks),
  (void *)(DialogDepth),
  (void *)(DialogOpenSound),
  (void *)(DialogCloseSound),
  (void *)(MenuCancelSoundDefault),
  (void *)(MenuErrorSoundDefault),
  (void *)(DialogSelectSound),
  (void *)(MenuCursorSoundDefault),
  (void *)(LabelMenuTransform),
  (void *)(DialogSecondLineDefault)
};

void *lbl_80290324[0x23] = {
  (void *)0x00000000,
  (void *)0x00000000,
  (void *)(MenuTitleDefault),
  (void *)(MenuOpensWithoutCursor),
  (void *)(DialogDraw),
  (void *)(CommandMenuOpened),
  (void *)(DialogClosed),
  (void *)(DialogPlaceAnswers),
  (void *)(DialogCancel),
  (void *)(DialogHelpNop),
  (void *)(MenuPressZNop),
  (void *)(MenuPressStartNop),
  (void *)(DialogDrawCursor),
  (void *)(DialogMoveCursor),
  (void *)(MenuPassLeftRight),
  (void *)(MenuShowCursorOnInput),
  (void *)(MenuHandleButtons),
  (void *)(MenuGetItem),
  (void *)(DialogAnswersX),
  (void *)(DialogAnswersY),
  (void *)(DialogWidth),
  (void *)(DialogHeight),
  (void *)(LabelMenuRowHeight),
  (void *)(DialogX),
  (void *)(DialogY),
  (void *)(LabelMenuOpenTicks),
  (void *)(LabelMenuCloseTicks),
  (void *)(DialogDepth),
  (void *)(DialogOpenSound),
  (void *)(DialogCloseSound),
  (void *)(MenuCancelSoundDefault),
  (void *)(MenuErrorSoundDefault),
  (void *)(DialogSelectSound),
  (void *)(MenuCursorSoundDefault),
  (void *)(LabelMenuTransform)
};

#ifdef __MWERKS__
void *lbl_802903B0[0x38] = {
  (void *)0x00000000,
  (void *)0x00000000,
  (void *)(MenuTitleDefault),
  (void *)(MenuOpensWithoutCursor),
  (void *)(BagMenuDraw),
  (void *)(BagMenuOpened),
  (void *)(BagMenuClosed),
  (void *)(BagMenuPlaceItems),
  (void *)(MenuCancel),
  (void *)(MenuToggleHelp),
  (void *)(MenuPressZNop),
  (void *)(MenuPressStartNop),
  (void *)(LabelMenuDrawCursor),
  (void *)(MenuMoveCursor),
  (void *)(MenuPassLeftRight),
  (void *)(MenuShowCursorOnInput),
  (void *)(MenuHandleButtons),
  (void *)(MenuGetItem),
  (void *)(BagMenuItemsX),
  (void *)(BagMenuItemsY),
  (void *)(BagMenuWidth),
  (void *)(BagMenuHeight),
  (void *)(BagMenuRowHeight),
  (void *)(BagMenuX),
  (void *)(BagMenuY),
  (void *)(LabelMenuOpenTicks),
  (void *)(LabelMenuCloseTicks),
  (void *)(MenuDepthDefault),
  (void *)(MenuOpenSoundDefault),
  (void *)(MenuCloseSoundDefault),
  (void *)(MenuCancelSoundDefault),
  (void *)(MenuErrorSoundDefault),
  (void *)(MenuSelectSoundDefault),
  (void *)(MenuCursorSoundDefault),
  (void *)(LabelMenuTransform),
  (void *)0x00000000,
  (void *)0x00000000,
  (void *)(MenuItemMessageDefault),
  (void *)(MenuItemLabelDefault),
  (void *)(BagMenuItemHelp),
  (void *)(MenuItemHelpMessage),
  (void *)(MenuItemTextDefault),
  (void *)(MenuItemIconDefault),
  (void *)(MenuItemStateDefault),
  (void *)(MenuItemStateAt),
  (void *)(BagMenuItemDraw),
  (void *)(MenuItemPickDefault),
  (void *)(MenuItemPressXNop),
  (void *)(MenuItemPressZNop),
  (void *)(MenuItemLeftRightNop),
  (void *)(MenuItemIdleNop),
  (void *)(BagMenuItemEnter),
  (void *)(MenuItemLeaveNop),
  (void *)(BagMenuItemSlot),
  (void *)(LabelMenuItemBegin),
  (void *)(LabelMenuItemColour)
};

void *lbl_80290490[0x23] = {
  (void *)0x00000000,
  (void *)0x00000000,
  (void *)(MenuTitleDefault),
  (void *)(MenuOpensWithoutCursor),
  (void *)(WeaponListDraw),
  (void *)(BagMenuOpened),
  (void *)(BagMenuClosed),
  (void *)(LabelMenuPlaceWindow),
  (void *)(MenuCancel),
  (void *)(MenuToggleHelp),
  (void *)(MenuPressZNop),
  (void *)(MenuPressStartNop),
  (void *)(LabelMenuDrawCursor),
  (void *)(MenuMoveCursor),
  (void *)(MenuPassLeftRight),
  (void *)(MenuShowCursorOnInput),
  (void *)(MenuHandleButtons),
  (void *)(MenuGetItem),
  (void *)(BagMenuItemsX),
  (void *)(BagMenuItemsY),
  (void *)(BagMenuWidth),
  (void *)(WeaponListHeight),
  (void *)(BagMenuRowHeight),
  (void *)(BagMenuX),
  (void *)(BagMenuY),
  (void *)(LabelMenuOpenTicks),
  (void *)(LabelMenuCloseTicks),
  (void *)(MenuDepthDefault),
  (void *)(MenuOpenSoundDefault),
  (void *)(MenuCloseSoundDefault),
  (void *)(MenuCancelSoundDefault),
  (void *)(MenuErrorSoundDefault),
  (void *)(MenuSelectSoundDefault),
  (void *)(MenuCursorSoundDefault),
  (void *)(LabelMenuTransform)
};
#endif

PORT_C_BEGIN
void *lbl_8029051C[0x23] = {
  (void *)0x00000000,
  (void *)0x00000000,
  (void *)(MenuTitleDefault),
  (void *)(MenuOpensWithoutCursor),
  (void *)(MapMenuDraw),
  (void *)(MapMenuOpened),
  (void *)(MapMenuClosed),
  (void *)(LabelMenuPlaceWindow),
  (void *)(MenuCancel),
  (void *)(MenuToggleHelp),
  (void *)(MenuPressZNop),
  (void *)(MenuPressStartNop),
  (void *)(LabelMenuDrawCursor),
  (void *)(MenuMoveCursor),
  (void *)(MenuPassLeftRight),
  (void *)(MenuShowCursorOnInput),
  (void *)(MenuHandleButtons),
  (void *)(MenuGetItem),
  (void *)(CommandMenuItemsX),
  (void *)(CommandMenuItemsY),
  (void *)(MapMenuWidth),
  (void *)(MenuHeightDefault),
  (void *)(LabelMenuRowHeight),
  (void *)(CommandMenuX),
  (void *)(CommandMenuY),
  (void *)(LabelMenuOpenTicks),
  (void *)(LabelMenuCloseTicks),
  (void *)(MenuDepthDefault),
  (void *)(MapMenuOpenSound),
  (void *)(MapMenuCloseSound),
  (void *)(MenuCancelSoundDefault),
  (void *)(MenuErrorSoundDefault),
  (void *)(MenuSelectSoundDefault),
  (void *)(MenuCursorSoundDefault),
  (void *)(LabelMenuTransform)
};
PORT_C_END

void *lbl_802905A8[0x15] = {
  (void *)0x00000000,
  (void *)0x00000000,
  (void *)(MenuItemMessageDefault),
  (void *)(MenuItemLabelDefault),
  (void *)(MenuItemHelpDefault),
  (void *)(MenuItemHelpMessage),
  (void *)(MenuItemTextDefault),
  (void *)(MenuItemIconDefault),
  (void *)(MenuItemStateDefault),
  (void *)(MenuItemStateAt),
  (void *)(LabelMenuItemDraw),
  (void *)(MenuItemPickDefault),
  (void *)(MenuItemPressXNop),
  (void *)(MenuItemPressZNop),
  (void *)(MenuItemLeftRightNop),
  (void *)(MenuItemIdleNop),
  (void *)(MenuItemEnterNop),
  (void *)(MenuItemLeaveNop),
  (void *)(MenuItemSlotDefault),
  (void *)(LabelMenuItemBegin),
  (void *)(LabelMenuItemColour)
};

PORT_C_BEGIN
void *lbl_802905FC[0x23] = {
  (void *)0x00000000,
  (void *)0x00000000,
  (void *)(MenuTitleDefault),
  (void *)(MenuOpensWithoutCursor),
  (void *)(CommandMenuDraw),
  (void *)(CommandMenuOpened),
  (void *)(CommandMenuClosed),
  (void *)(LabelMenuPlaceWindow),
  (void *)(MenuCancel),
  (void *)(MenuToggleHelp),
  (void *)(MenuPressZNop),
  (void *)(MenuPressStartNop),
  (void *)(LabelMenuDrawCursor),
  (void *)(MenuMoveCursor),
  (void *)(MenuPassLeftRight),
  (void *)(MenuShowCursorOnInput),
  (void *)(MenuHandleButtons),
  (void *)(MenuGetItem),
  (void *)(CommandMenuItemsX),
  (void *)(CommandMenuItemsY),
  (void *)(CommandMenuWidth),
  (void *)(MenuHeightDefault),
  (void *)(LabelMenuRowHeight),
  (void *)(CommandMenuX),
  (void *)(CommandMenuY),
  (void *)(LabelMenuOpenTicks),
  (void *)(LabelMenuCloseTicks),
  (void *)(MenuDepthDefault),
  (void *)(MenuOpenSoundDefault),
  (void *)(MenuCloseSoundDefault),
  (void *)(MenuCancelSoundDefault),
  (void *)(MenuErrorSoundDefault),
  (void *)(MenuSelectSoundDefault),
  (void *)(MenuCursorSoundDefault),
  (void *)(LabelMenuTransform)
};
PORT_C_END
// the .bss of map_item_menus.c (the same text, so a merged tu keeps one copy)

#ifdef __MWERKS__
#define VT(p) ((p)->vt)

static inline void nodeA(Node *p) { VT(p) = MENU_VTABLE8028E500(__vt__9V8028E500); }
static inline void nodeB(Node *p) { nodeA(p); VT(p) = lbl_802905FC; }
static inline void nodeC(Node *p) { nodeB(p); VT(p) = lbl_80290324; }
static inline void nodeD(Node *p) { p->owner = lbl_8028FF08; nodeC(p); VT(p) = VTABLE_ADDRESS_8028EBE0(lbl_80290688); }

static inline void itemA(Item__103 *p) { VT(p) = lbl_8028E4B4; }
static inline void itemB(Item__103 *p) { itemA(p); VT(p) = lbl_802905A8; }
static inline void itemC(Item__103 *p) { itemB(p); VT(p) = lbl_80290240; }
#ifdef __MWERKS__
static inline void itemD(Item__103 *p) { itemC(p); VT(p) = VTABLE_ADDRESS_8028EBE0(lbl_802907BC); }

static inline void itemInit(Item__103 *I, char *name, void *vt) {
  itemD(I);
  I->name = name;
  VT(I) = vt;
}
#endif

static inline void node2(Node2 *p, void *o) {
  p->owner = o;
  nodeC((Node *)p);
  VT(p) = lbl_80290010;
  p->CHOICES_X = 0;
  p->CHOICES_Y = 0x46;
}
#endif

#pragma use_lmw_stmw on
// static initializer (.ctors)
#pragma push
#pragma force_active on
// builds the menus and answers of this file
PORT_C_ENTRY void DialogStaticInit(void) {
#ifdef __MWERKS__
  extern void ChoiceConstruct(Item__103 *p);
  itemInit(&(*(Item__103 (*))&lbl_80375618), STRING_AT_80274944((*(char (*)[])&NATIVE_STRINGS_80274944) + 0x127, lbl_8027495C + 0x10F), VTABLE_ADDRESS_8028EBE0(lbl_80290768));
  itemInit(&(*(Item__103 (*))&lbl_80375620), STRING_AT_80274944((*(char (*)[])&NATIVE_STRINGS_80274944) + 0x12F, lbl_8027495C + 0x117), VTABLE_ADDRESS_8028EBE0(lbl_80290714));
  nodeD((Node *)lbl_8031C368);
  nodeD((Node *)lbl_8031C378);
  VT((NodeB *)lbl_8031C378) = TABLE_2AC;
  nodeD((Node *)s24);
  VT((NodeB *)s24) = lbl_80290128;
  nodeD((Node *)lbl_8031C3A0);
  VT((NodeB *)lbl_8031C3A0) = lbl_80290128;
  VT((NodeB *)lbl_8031C3A0) = TABLE_194;
  __construct_array(pairs, ChoiceConstruct, 0, sizeof(Pair), 4);
  node2((Node2 *)obj, list);
  node2((Node2 *)obj2, list);
  VT((Node2 *)obj2) = lbl_8028FF84;
#else
  // the objects are instances of the classes of their native tables
  ITEM_TEXT_SET(lbl_80375618, lbl_8027495C + 0x10F);
  ITEM_TEXT_SET(lbl_80375620, lbl_8027495C + 0x117);
  lbl_8031C368.LIST = lbl_8028FF08;
  lbl_8031C378.LIST = lbl_8028FF08;
  s24.LIST = lbl_8028FF08;
  lbl_8031C3A0.LIST = lbl_8028FF08;
  obj.LIST = list;
  obj.CHOICES_X = 0;
  obj.CHOICES_Y = 0x46;
  obj2.LIST = list;
  obj2.CHOICES_X = 0;
  obj2.CHOICES_Y = 0x46;
#endif
}
#pragma pop

#pragma force_active on
PORT_CTOR_ENTRY static void *const DialogStaticInit__ctor = (void *)DialogStaticInit;
#pragma pop

/* tu file ChoiceConstruct */
#pragma push
/* tu file ChoiceConstruct */
#pragma push
#define VT(p) ((p)->vt)

#pragma force_active on
#ifdef __MWERKS__
// builds a choice
void ChoiceConstruct(Item__103 *MODEL) {
  itemC(MODEL);
  VT(MODEL) = lbl_8028FF14;
}
#endif
#pragma pop
#pragma pop
