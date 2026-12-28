#include "m2c/m2c_prelude.h"
#include "game/menu/menu_model_cxx.h"
#include "game/proto/text_color_get.h"
#include "game/proto/text_draw.h"
#include "game/menu/framed_menu_vtbl.h"
#include "game/bases/bases_window_vtbl.h"
#include "game/native_vtbl.h"
#include "game/menu/menu_item_at.h"
#include "game/menu/framed_menu_record.h"
#include "game/proto/icon_sheet.h"
#ifndef __MWERKS__
#include "game/menu/menu_prompts.h"
#endif
#include "game/proto/prompt_new_small.h"
#include "game/proto/menu_and_prompt_slots.h"
#include "game/visitor_and_preview_vtbl.h"
#include "game/window_and_item_vtbl.h"
#include "game/menu/menu_vtables.h"
#include "game/menu/prompt_answers.h"
#include "game/game_new.h"
#include "game/menu/menu_work.h"
#include "game/menu/menu_item_work.h"
#include "game/proto/proc.h"
#include "game/proto/system_functions.h"
#include "game/proto/text_functions.h"
#include "game/proto/sound_manager.h"
#include "game/item/item_record.h"
#include "game/map/mind_ids.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/map/mind_record.h"
#include "game/system/pad_record.h"
#include "game/system/game_flags.h"
#include "game/menu/help_window_record.h"
#include "game/proto/help_window.h"
#include "game/menu/menu_item_vtbl.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
static void tu_pool_lbl_8027FFE8(const char **P) {
  P[0] = "\202\310\202\265";
  P[1] = "\203v\203\214\203C\203\204\201[";
  P[2] = "\202b\202o";
  P[3] = "-";
  P[4] = "C";
  P[5] = "B";
  P[6] = "A";
  P[7] = "N/A";
  P[8] = "DefaultMenuItem";
  P[9] = "\203w\203\213\203v\203f\203t\203H\203\213\203g\217\356\225\361";
  P[10] = "M_ASK_Y";
  P[11] = "M_ASK_N";
  P[12] = "SFX_SYS_CURSOR_WINDOW_MOVE2";
  P[13] = "";
  P[14] = "SFX_SYS_SELECT1";
  P[15] = "SFX_SYS_SELECT3";
  P[16] = "SFX_SYS_CURSOR_WINDOW_MOVE1";
  P[17] = "SFX_SYS_ATT_WINDOW_OPEN1";
  P[18] = "SFX_SYS_ATT_WINDOW_CLOSE1";
  P[19] = "DefaultMenu";
  P[20] = "SFX_SYS_CANCEL1";
  P[21] = "SFX_SYS_MISS1";
}

/* tu file PromptNewSmall */
/* tu file PromptNewItem */
/* tu file PromptNew */
/* tu file PromptAnswerDraw */
/* tu file PromptAnswerLabel */
/* tu file PromptHelpNop */
/* tu file PromptMoveCursor */
/* tu file PromptDrawCursor */
/* tu file PromptDraw */
/* tu file PromptDrawWindow */
/* tu file PromptTransform */
/* tu file PromptPlaceAnswers */
/* tu file PromptOpened */
/* tu file PromptGetQuestion */
/* tu file PromptPickNo */
/* tu file PromptAnswerConstructNo */
/* tu file PromptPickYes */
/* tu file PromptAnswerConstructYes */
/* tu file __ct__9V8029BDD0Fl */
/* tu file PlateMenuItemDraw */
/* tu file PlateMenuItemBegin */
/* tu file PlateMenuDrawCursorNop */
/* tu file PlateMenuDraw */
/* tu file PlateMenuTransform */
/* tu file ColumnMenuMoveCursor */
/* tu file ColumnMenuPlaceItems */
/* tu file FrameMenuItemDrawCentred */
/* tu file FrameMenuItemDraw */
/* tu file FrameMenuItemBegin */
/* tu file FrameMenuDrawCursor */
/* tu file FrameMenuDraw */
/* tu file FrameMenuTransform */
/* tu file FrameMenuShiftItems */
/* tu file FrameMenuClosed */
/* tu file FrameMenuOpened */
/* tu file PromptItemDestroy */
/* tu file PromptItemQuestionEnd */
/* tu file PromptItemAnswersEnd */
/* tu file PromptItemLineHeight */
/* tu file PromptItemDrawWindow */
/* tu file PromptSmallDestroy */
/* tu file PromptSmallSelectSound */
/* tu file PromptSmallOpenSound */
/* tu file PromptSmallCloseSound */
/* tu file PromptSmallQuestionEnd */
/* tu file PromptSmallAnswersEnd */
/* tu file PromptSmallLineHeight */
/* tu file PromptSmallDraw */
#pragma push
/* tu file PromptNewSmall */
#pragma push
#include "game/menu/prompt_menu.h"

#ifdef __MWERKS__
void *__nw__FUl(s32 SIZE);
extern u8 lbl_8029BBF4[];
#endif
PORT_C_BEGIN
#ifdef __MWERKS__
extern u8 lbl_8029BD14[];
extern u8 lbl_8029BE8C[];
extern u8 lbl_8029BEF0[];
#endif
// set once the two answers are built
extern s8 lbl_80375D84;
extern s8 lbl_80375D85;
PORT_C_END

#pragma force_active on
// a small yes or no prompt without a question. NULL keeps the usual words
PORT_C_ENTRY void *PromptNewSmall(const char *YES_TEXT, const char *NO_TEXT) {
  PromptMenu8013CABC *PROMPT;

  if (lbl_80375D84 == 0) {
    lbl_80339EF0.DISPATCH = lbl_8028E4B4;
    lbl_80339EF0.DISPATCH = VTABLE_ADDRESS_8028E1BC(lbl_8029C0EC);
    lbl_80339EF0.DISPATCH = VTABLE_ADDRESS_8028E1BC(lbl_8029BBF4);
    lbl_80339EF0.TEXT = "M_ASK_Y";
    lbl_80339EF0.COLOR = 2;
    lbl_80339EF0.FLAGS = 0;
    lbl_80339EF0.DISPATCH = VTABLE_ADDRESS_8028E1BC(lbl_8029BEF0);
    lbl_80375D84 = 1;
  }
  if (lbl_80375D85 == 0) {
    lbl_80339EFC.DISPATCH = lbl_8028E4B4;
    lbl_80339EFC.DISPATCH = VTABLE_ADDRESS_8028E1BC(lbl_8029C0EC);
    lbl_80339EFC.DISPATCH = VTABLE_ADDRESS_8028E1BC(lbl_8029BBF4);
    lbl_80339EFC.TEXT = "M_ASK_N";
    lbl_80339EFC.COLOR = 2;
    lbl_80339EFC.FLAGS = 0;
    lbl_80339EFC.DISPATCH = VTABLE_ADDRESS_8028E1BC(lbl_8029BE8C);
    lbl_80375D85 = 1;
  }
  lbl_80339EF0.TEXT = YES_TEXT ? (char *)YES_TEXT : "M_ASK_Y";
  lbl_80339EFC.TEXT = NO_TEXT ? (char *)NO_TEXT : "M_ASK_N";
  lbl_80339EF0.COLOR = 1;
  lbl_80339EFC.COLOR = 1;
  lbl_80339EF0.FLAGS |= PROMPT_TEXT_SHADOW;
  lbl_80339EFC.FLAGS |= PROMPT_TEXT_SHADOW;
  PROMPT = (PromptMenu8013CABC *)__nw__FUl(sizeof(PromptMenu8013CABC));
  if (PROMPT != NULL) {
    PROMPT->DISPATCH = MENU_VTABLE8028E500(__vt__9V8028E500);
    PROMPT->ITEMS = lbl_8029BBE8;
    PROMPT->DISPATCH = VTABLE_ADDRESS_8028EBE0(__vt__9V8029C13C);
    PROMPT->X = 0x80;
    PROMPT->Y = 0x9C;
    PROMPT->WIDTH = 0x160;
    PROMPT->HEIGHT = 0x88;
    PROMPT->MARGIN_X = 0;
    PROMPT->MARGIN_Y = 0;
    PROMPT->SHIFT_X = 0;
    PROMPT->SHIFT_Y = 0;
    PROMPT->DEPTH = (10.0f);
    PROMPT->ROW_HEIGHT = 0x20;
    PROMPT->FADE = 4;
    PROMPT->DISPATCH = VTABLE_ADDRESS_8028E1BC(__vt__9V8029BDD0);
    PROMPT->TEXT = 0;
    PROMPT->SHOW_PANEL = 0;
    PROMPT->DISPATCH = VTABLE_ADDRESS_8028E1BC(lbl_8029BD14);
    PROMPT->HEIGHT = 0x1C;
  }
  PROMPT->WIDTH = 0xC8;
  PROMPT->DEPTH = (50.0f);
  PROMPT->MARGIN_X = 0;
  PROMPT->MARGIN_Y = 0;
  return PROMPT;
}
#pragma pop

/* tu file PromptNewItem */
#pragma push
PORT_C_BEGIN
#ifdef __MWERKS__
extern u8 lbl_8029BC58[];
#endif
extern s8 lbl_80375D82;
extern s8 lbl_80375D83;
PORT_C_END

#pragma force_active on
// a prompt in a smaller window
PORT_C_ENTRY void *PromptNewItem(const char *QUESTION) {
  PromptMenu8013CABC *PROMPT;

  if (lbl_80375D82 == 0) {
    lbl_80339ED8.DISPATCH = lbl_8028E4B4;
    lbl_80339ED8.DISPATCH = VTABLE_ADDRESS_8028E1BC(lbl_8029C0EC);
    lbl_80339ED8.DISPATCH = VTABLE_ADDRESS_8028E1BC(lbl_8029BBF4);
    lbl_80339ED8.TEXT = "M_ASK_Y";
    lbl_80339ED8.COLOR = 2;
    lbl_80339ED8.FLAGS = 0;
    lbl_80339ED8.DISPATCH = VTABLE_ADDRESS_8028E1BC(lbl_8029BEF0);
    lbl_80375D82 = 1;
  }
  if (lbl_80375D83 == 0) {
    lbl_80339EE4.DISPATCH = lbl_8028E4B4;
    lbl_80339EE4.DISPATCH = VTABLE_ADDRESS_8028E1BC(lbl_8029C0EC);
    lbl_80339EE4.DISPATCH = VTABLE_ADDRESS_8028E1BC(lbl_8029BBF4);
    lbl_80339EE4.TEXT = "M_ASK_N";
    lbl_80339EE4.COLOR = 2;
    lbl_80339EE4.FLAGS = 0;
    lbl_80339EE4.DISPATCH = VTABLE_ADDRESS_8028E1BC(lbl_8029BE8C);
    lbl_80375D83 = 1;
  }
  PROMPT = (PromptMenu8013CABC *)__nw__FUl(sizeof(PromptMenu8013CABC));
  if (PROMPT != NULL) {
    PROMPT->DISPATCH = MENU_VTABLE8028E500(__vt__9V8028E500);
    PROMPT->ITEMS = lbl_8029BBDC;
    PROMPT->DISPATCH = VTABLE_ADDRESS_8028EBE0(__vt__9V8029C13C);
    PROMPT->X = 0x80;
    PROMPT->Y = 0x9C;
    PROMPT->WIDTH = 0x160;
    PROMPT->HEIGHT = 0x88;
    PROMPT->MARGIN_X = 0;
    PROMPT->MARGIN_Y = 0;
    PROMPT->SHIFT_X = 0;
    PROMPT->SHIFT_Y = 0;
    PROMPT->DEPTH = (10.0f);
    PROMPT->ROW_HEIGHT = 0x20;
    PROMPT->FADE = 4;
    PROMPT->DISPATCH = VTABLE_ADDRESS_8028E1BC(__vt__9V8029BDD0);
    PROMPT->TEXT = 0;
    PROMPT->SHOW_PANEL = 0;
    PROMPT->DISPATCH = VTABLE_ADDRESS_8028E1BC(lbl_8029BC58);
    PROMPT->WIDTH = 0x110;
    PROMPT->HEIGHT = 0x80;
    PROMPT->X = 0xA8;
    PROMPT->Y = 0xA0;
  }
  PROMPT->TEXT = (sptr)QUESTION;
  return PROMPT;
}
#pragma pop

/* tu file PromptNew */
#pragma push
PORT_C_BEGIN
extern s8 lbl_80375D80;
extern s8 lbl_80375D81;
PORT_C_END

#pragma force_active on
// a prompt with a question and yes and no below it
PORT_C_ENTRY void *PromptNew(void *QUESTION) {
  PromptMenu8013CABC *PROMPT;

  if (lbl_80375D80 == 0) {
    lbl_80339EC0.DISPATCH = lbl_8028E4B4;
    lbl_80339EC0.DISPATCH = VTABLE_ADDRESS_8028E1BC(lbl_8029C0EC);
    lbl_80339EC0.DISPATCH = VTABLE_ADDRESS_8028E1BC(lbl_8029BBF4);
    lbl_80339EC0.TEXT = "M_ASK_Y";
    lbl_80339EC0.COLOR = 2;
    lbl_80339EC0.FLAGS = 0;
    lbl_80339EC0.DISPATCH = VTABLE_ADDRESS_8028E1BC(lbl_8029BEF0);
    lbl_80375D80 = 1;
  }
  if (lbl_80375D81 == 0) {
    lbl_80339ECC.DISPATCH = lbl_8028E4B4;
    lbl_80339ECC.DISPATCH = VTABLE_ADDRESS_8028E1BC(lbl_8029C0EC);
    lbl_80339ECC.DISPATCH = VTABLE_ADDRESS_8028E1BC(lbl_8029BBF4);
    lbl_80339ECC.TEXT = "M_ASK_N";
    lbl_80339ECC.COLOR = 2;
    lbl_80339ECC.FLAGS = 0;
    lbl_80339ECC.DISPATCH = VTABLE_ADDRESS_8028E1BC(lbl_8029BE8C);
    lbl_80375D81 = 1;
  }
  PROMPT = (PromptMenu8013CABC *)__nw__FUl(sizeof(PromptMenu8013CABC));
  if (PROMPT != NULL) {
    PROMPT->DISPATCH = MENU_VTABLE8028E500(__vt__9V8028E500);
    PROMPT->ITEMS = lbl_8029BBD0;
    PROMPT->DISPATCH = VTABLE_ADDRESS_8028EBE0(__vt__9V8029C13C);
    PROMPT->X = 0x80;
    PROMPT->Y = 0x9C;
    PROMPT->WIDTH = 0x160;
    PROMPT->HEIGHT = 0x88;
    PROMPT->MARGIN_X = 0;
    PROMPT->MARGIN_Y = 0;
    PROMPT->SHIFT_X = 0;
    PROMPT->SHIFT_Y = 0;
    PROMPT->DEPTH = (10.0f);
    PROMPT->ROW_HEIGHT = 0x20;
    PROMPT->FADE = 4;
    PROMPT->DISPATCH = VTABLE_ADDRESS_8028E1BC(__vt__9V8029BDD0);
    PROMPT->TEXT = 0;
    PROMPT->SHOW_PANEL = 0;
  }
  PROMPT->TEXT = (sptr)QUESTION;
  return PROMPT;
}
#pragma pop

/* tu file PromptAnswerDraw */
#pragma push
#pragma cplusplus on
#include "game/menu/menu_font_classes.h"
#include "game/menu/menu_item_at.h"
#include "game/proto/Prim2D.h"
#include "game/proto/menu.h"
#include "game/proto/system_functions.h"
#include "game/proto/text_functions.h"

#pragma force_active on
// draws an answer of a prompt, in the middle around its position
extern "C" void PromptAnswerDraw(Item8029BBF4 *ITEM, MenuProc *MENU, MenuItemProc *ENTRY) {
  f32 X;
  f32 Y;
  s32 LINE_HEIGHT;
  Menu8029BDD0 *MODEL;

  X = ENTRY->W.X;
  MODEL = static_cast<Menu8029BDD0 *>(MENU->W.MODEL);
  Y = ENTRY->W.Y;
  X -= (f32)(TextWidth(ITEM->v1(), -1, (1.0f)) / 2);
  LINE_HEIGHT = MODEL->v43();
  Y += (f32)((LINE_HEIGHT - TextHeight(ITEM->v1(), -1, (1.0f))) / 2);
  Gfx2DStateBegin();
  Gfx2DStateTexture((Gfx2DWords8 *)NULL, 0x13);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(6);
  Gfx2DSetTextPosition(X, Y);
  Gfx2DSetGXColor(*TextColorGet(ITEM->COLOR));
#ifdef __MWERKS__
  if (ITEM->test_flags(PROMPT_TEXT_SHADOW)) {
    Gfx2DSetShadow(1, (2.0f));
  } else if (ITEM->test_flags(PROMPT_TEXT_OUTLINE)) {
    Gfx2DSetOutline(1, (1.0f));
  }
#else
  if (ITEM->FLAGS & PROMPT_TEXT_SHADOW) {
    Gfx2DSetShadow(1, (2.0f));
  } else if (ITEM->FLAGS & PROMPT_TEXT_OUTLINE) {
    Gfx2DSetOutline(1, (1.0f));
  }
#endif
  Gfx2DSetText(ITEM->v1());
  Gfx2DEndDraw();
}
#pragma pop

/* tu file PromptAnswerLabel */
#pragma push
#pragma force_active on
// the words of an answer
PORT_C_ENTRY char *PromptAnswerLabel(Prompt80339EF0 *ANSWER) {
  return MessageGet(ANSWER->TEXT);
}
#pragma pop

/* tu file PromptHelpNop */
#pragma push
#pragma force_active on
// y does nothing in a prompt
PORT_C_ENTRY s32 PromptHelpNop(void) {
    return 0;
}
#pragma pop

/* tu file PromptMoveCursor */
#pragma push
#pragma cplusplus on

extern "C" {
// while an event plays the pad belongs to its script
static inline u8 event_has_input(void) {
  u8 HAS = 0;
  if ((lbl_803753B0 & 0x10) && !(lbl_803753B0 & 0x20)) {
    HAS = 1;
  }
  return HAS;
}
}

#pragma force_active on
extern "C" {
// moves the cursor of a prompt with left and right, without going around at the ends
void PromptMoveCursor(Menu8029BDD0 *MODEL, MenuProc *MENU) {
  f32 X;
  f32 Y;
  u32 PRESSED;
  char *HELP;
  MenuItemProc *ITEM;

  if (event_has_input() == 0) {
    PRESSED = PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held);
    MENU->W.PREVIOUS_CURSOR = MENU->W.CURSOR;
    if (MENU->W.CURSOR != 0 && (PRESSED & PAD_ANY_LEFT)) {
      MENU->W.CURSOR--;
    }
    if (MENU->W.CURSOR != MENU->W.ITEM_COUNT - 1 && (PRESSED & PAD_ANY_RIGHT)) {
      MENU->W.CURSOR++;
    }
    // an open help window goes on to the new item
    if (MENU->W.CURSOR != MENU->W.PREVIOUS_CURSOR && (u8)HelpIsOpen(&lbl_8033AD68)) {
      ITEM = MENU_ITEM_AT(MENU, MENU->W.CURSOR);
      X = MENU->W.X + ITEM->W.X;
      ITEM = MENU_ITEM_AT(MENU, MENU->W.CURSOR);
      Y = MENU->W.Y + ITEM->W.Y;
      HELP = MENU_ITEM_AT(MENU, MENU->W.CURSOR)->W.MODEL->v2();
      if (HELP != NULL) {
        HelpGoToText(&lbl_8033AD68, (u8 *)HELP, X, Y);
      }
    }
    if (MENU->W.CURSOR != MENU->W.PREVIOUS_CURSOR) {
      ITEM = MENU_ITEM_AT(MENU, MENU->W.PREVIOUS_CURSOR);
      ITEM->W.MODEL->v15(MENU, ITEM);
      ITEM = MENU_ITEM_AT(MENU, MENU->W.CURSOR);
      ITEM->W.MODEL->v14(MENU, ITEM);
      if (MODEL->v31() != 0) {
        SFXPlay(MODEL->v31(), 0x64);
      }
    }
  }
}
#pragma force_active off
}
#pragma pop

/* tu file PromptDrawCursor */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on

extern "C" {
void DrawMovingHand(s32 X, s32 Y, s32 MOVES);
void DrawMenuGlow(s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 LOW_ALPHA, s32 HIGH_ALPHA, s32 PULSES);
}

#pragma force_active on
extern "C" {
// draws the cursor of a prompt to the left of the answer, which it follows by half the way each tick
void PromptDrawCursor(Menu8029BDD0 *MODEL, MenuProc *MENU) {
  s16 Y;
  s16 LINE_HEIGHT;
  s16 PANEL_WIDTH;
  MenuItemProc *ITEM;
  s16 TEXT_WIDTH;
  s16 X;
  s16 ROW_HEIGHT;
  f32 CENTRED;
  s32 PULSES;

  ITEM = MENU_ITEM_AT(MENU, MENU->W.CURSOR);
  X = ITEM->W.X;
  Y = ITEM->W.Y;
  LINE_HEIGHT = TextLineHeight(-1, (1.0f));
  TEXT_WIDTH = TextWidth(ITEM->W.MODEL->v1(), -1, (1.0f));
  X -= TEXT_WIDTH / 2;
  if (MENU->W.CURSOR_X < 0 || MENU->W.CURSOR_Y < 0) {
    MENU->W.CURSOR_X = X;
    MENU->W.CURSOR_Y = Y;
  } else {
    MENU->W.CURSOR_X = (MENU->W.CURSOR_X + X) / 2;
    MENU->W.CURSOR_Y = (MENU->W.CURSOR_Y + Y) / 2;
  }
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth((-1.0f));
  Gfx2DStateEnd();
  CENTRED = (0.5f) * (f32)(MODEL->v43() - LINE_HEIGHT);
  DrawMovingHand(MENU->W.CURSOR_X, MENU->W.CURSOR_Y + CENTRED, 1);
  if (MODEL->SHOW_PANEL != 0) {
    PANEL_WIDTH = MODEL->v38();
    ROW_HEIGHT = MENU_SIZES(MODEL)->v20();
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(1.5f);
    Gfx2DStateEnd();
    PULSES = 0;
    if (PROC_OF(MENU)->HOLD == 0 && PROC_OF(MENU)->FREEZE == 0) {
      PULSES = 1;
    }
    DrawMenuGlow(MENU->W.CURSOR_X + (TEXT_WIDTH >> 1), MENU->W.CURSOR_Y + (ROW_HEIGHT >> 1), PANEL_WIDTH, 0x18, 0x19, 0x4C, PULSES);
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth((-1.5f));
    Gfx2DStateEnd();
  }
}
#pragma force_active off
}
#pragma pop

/* tu file PromptDraw */
#pragma push
#pragma cplusplus on

extern "C" {
static inline char *question_of(const Menu8029BDD0 *MODEL) {
  if (MODEL->TEXT != NULL) {
    return MessageGet(MODEL->TEXT);
  }
  return "";
}
}

#pragma force_active on
extern "C" {
// draws the window of a prompt and the question in it
void PromptDraw(Menu8029BDD0 *MODEL, MenuProc *MENU) {
  f32 X;
  f32 Y;

  MODEL->v44(MENU);
  if (question_of(MODEL) != NULL) {
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth((-1.0f));
    Gfx2DStateTexture((Gfx2DWords8 *)NULL, 0x13);
    Gfx2DStateEnd();
    X = MODEL->v18() / 2 - TextWidth(question_of(MODEL), -1, (1.0f)) / 2;
    Y = MODEL->v41() - MODEL->v43() + (MODEL->v43() - TextLineHeight(-1, (1.0f))) / 2;
    Gfx2DBeginDraw(6);
    Gfx2DSetTextPosition(X, Y);
    Gfx2DSetColor(0, 0, 0, 0xFF);
    Gfx2DSetText(question_of(MODEL));
    Gfx2DEndDraw();
  }
  Gfx2DStateBegin();
  Gfx2DStateBrightness(0x80);
  Gfx2DStateEnd();
}
#pragma force_active off
}
#pragma pop

/* tu file PromptDrawWindow */
#pragma push
#pragma cplusplus on

extern "C" {
void LargePromptDraw(s32 X, s32 Y, s32 FLAGS);
}

#pragma force_active on
extern "C" {
// the window of a prompt
void PromptDrawWindow(Menu8029BDD0 *MODEL, MenuProc *MENU) {
  MODEL->v33(MENU);
  LargePromptDraw(0, 0, 0x10);
}
#pragma force_active off
}
#pragma pop

/* tu file PromptTransform */
#pragma push
#pragma cplusplus on

extern "C" {
static inline bool takes_input(MenuProc *MENU) {
  return PROC_OF(MENU)->HOLD == 0 && PROC_OF(MENU)->FREEZE == 0;
}
}

#pragma force_active on
extern "C" {
// a prompt grows out of its middle, and it is dark while something else has the pad
void PromptTransform(Menu8029BDD0 *MODEL, MenuProc *MENU) {
  f32 OPEN;
  f32 SCALE;

  OPEN = MenuGetOpenShare(MENU);
  SCALE = Ease(5, (0.0f), (1.0f), OPEN, (1.0f));
  Gfx2DStateBegin();
  Gfx2DStateTransformAround(MODEL->v21(), MODEL->v22(), MODEL->v25(), MODEL->v18() / 2, MODEL->v19() / 2, SCALE, SCALE, (0.0f));
  Gfx2DStateAlpha((255.990005f) * OPEN);
  Gfx2DStateBrightness(takes_input(MENU) ? 0x80 : 0x40);
  Gfx2DStateEnd();
}
#pragma force_active off
}
#pragma pop

/* tu file PromptPlaceAnswers */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on

#pragma force_active on
extern "C" {
// spreads the answers of a prompt over its width
void PromptPlaceAnswers(Menu8029BDD0 *MODEL, MenuProc *MENU) {
  s32 i;
  MenuItemProc *ITEM;
  s16 STEP;

  for (i = 0; i < MENU->W.ITEM_COUNT; i++) {
    ITEM = MENU_ITEM_AT(MENU, i);
    STEP = MENU->W.MODEL->v18() / (MENU->W.ITEM_COUNT + 1);
    ITEM->W.X = (i + 1) * STEP + MENU->W.MODEL->v16();
    ITEM->W.Y = MODEL->v42() - MODEL->v43();
  }
}
#pragma force_active off
}
#pragma pop

/* tu file PromptOpened */
#pragma push
#pragma force_active on
// a prompt opens, b leaves it with no
PORT_C_ENTRY void PromptOpened(void) { lbl_802F99A8.MODE = PROMPT_NO; }
#pragma pop

/* tu file PromptGetQuestion */
#pragma push
#pragma force_active on
// the question of a prompt
char *PromptGetQuestion(const PromptMenu8013CABC *PROMPT) {
  if ((const char *)PROMPT->TEXT != NULL) {
    return MessageGet((const char *)PROMPT->TEXT);
  }
  return "";
}
#pragma pop

/* tu file PromptPickNo */
#pragma push
#pragma cplusplus on
#pragma force_active on
extern "C" {
// a pressed on no. it plays the sound of no itself
s32 PromptPickNo(void *ITEM, MenuProc *MENU) {
  lbl_802F99A8.MODE = PROMPT_NO;
  if (((Menu8029BDD0 *)MENU->W.MODEL)->v40()) {
    SFXPlay(((Menu8029BDD0 *)MENU->W.MODEL)->v40(), 100);
  }
  return MENU_CLOSE;
}
#pragma force_active off
}
#pragma pop

/* tu file PromptAnswerConstructNo */
#pragma push
#pragma force_active on
// builds the answer no
void PromptAnswerConstructNo(Prompt80339EF0 *ANSWER) {
  ANSWER->DISPATCH = lbl_8028E4B4;
  ANSWER->DISPATCH = VTABLE_ADDRESS_8028E1BC(lbl_8029C0EC);
  ANSWER->DISPATCH = VTABLE_ADDRESS_8028E1BC(lbl_8029BBF4);
  ANSWER->TEXT = "M_ASK_N";
  ANSWER->COLOR = 2;
  ANSWER->FLAGS = 0;
  ANSWER->DISPATCH = VTABLE_ADDRESS_8028E1BC(lbl_8029BE8C);
}
#pragma pop

/* tu file PromptPickYes */
#pragma push
#pragma cplusplus on
#pragma force_active on
extern "C" {
// a pressed on yes
s32 PromptPickYes(void *ITEM, MenuProc *MENU) {
  lbl_802F99A8.MODE = PROMPT_YES;
  if (((Menu8029BDD0 *)MENU->W.MODEL)->v39()) {
    SFXPlay(((Menu8029BDD0 *)MENU->W.MODEL)->v39(), 100);
  }
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma force_active off
}
#pragma pop

/* tu file PromptAnswerConstructYes */
#pragma push
#pragma force_active on
// builds the answer yes
void PromptAnswerConstructYes(Prompt80339EF0 *ANSWER) {
  ANSWER->DISPATCH = lbl_8028E4B4;
  ANSWER->DISPATCH = VTABLE_ADDRESS_8028E1BC(lbl_8029C0EC);
  ANSWER->DISPATCH = VTABLE_ADDRESS_8028E1BC(lbl_8029BBF4);
  ANSWER->TEXT = "M_ASK_Y";
  ANSWER->COLOR = 2;
  ANSWER->FLAGS = 0;
  ANSWER->DISPATCH = VTABLE_ADDRESS_8028E1BC(lbl_8029BEF0);
}
#pragma pop

/* tu file __ct__9V8029BDD0Fl */
#pragma push
#pragma cplusplus on
// the constructor of a prompt, the classes only stand for the tables it stores
#include "game/menu/prompt_menu_base.h"
struct V8029C13C : V8028E500 {
  virtual ~V8029C13C();
  s16 X, Y, WIDTH, HEIGHT, MARGIN_X, MARGIN_Y, SHIFT_X, SHIFT_Y;
  f32 DEPTH;
  s16 ROW_HEIGHT, FADE;
  V8029C13C(s32 ITEMS) : V8028E500(ITEMS) {
    X = 0x80; Y = 0x9C; WIDTH = 0x160; HEIGHT = 0x88;
    MARGIN_X = 0; MARGIN_Y = 0; SHIFT_X = 0; SHIFT_Y = 0;
    DEPTH = (10.0f);
    ROW_HEIGHT = 0x20; FADE = 4;
  }
};
struct V8029BDD0 : V8029C13C {
  virtual ~V8029BDD0();
  s32 TEXT;
  u8 SHOW_PANEL;
  V8029BDD0(s32 ITEMS);
};
V8029BDD0::V8029BDD0(s32 ITEMS) : V8029C13C(ITEMS) { TEXT = 0; SHOW_PANEL = 0; }
#pragma pop

/* tu file PlateMenuItemDraw */
#pragma push
#pragma cplusplus on
#include "game/bases/menu_items_bases.h"

extern "C" {
void MenuPlateDraw(s16 X, s16 Y, u8 SELECTED, u16 FLAGS);
}

#pragma force_active on
extern "C" {
// draws an item that is a plate of its own, 154 wide and 36 high, with the text in the middle
void PlateMenuItemDraw(Item8029C0EC *ITEM, MenuProc *MENU, MenuItemProc *ENTRY) {
  f32 X;
  f32 Y;
  s32 TEXT_X;
  s32 TEXT_Y;

  ITEM->v17(MENU);
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth((-0.200000003f));
  Gfx2DStateEnd();
  TEXT_X = (0x9A - TextWidth(ENTRY->W.MODEL->v4(ENTRY), -1, (1.0f))) >> 1;
  TEXT_Y = (0x24 - TextLineHeight(-1, (1.0f))) >> 1;
  X = ENTRY->W.X;
  Y = ENTRY->W.Y;
  Gfx2DBeginDraw(6);
  Gfx2DSetTextPosition(X + TEXT_X, Y + TEXT_Y);
  if (ENTRY->W.STATE == MENU_ITEM_GREY) {
    Gfx2DSetGXColor(*TextColorGet(0));
  } else {
    Gfx2DSetShadow(1, (2.0f));
  }
  Gfx2DSetText(ENTRY->W.MODEL->v4(ENTRY));
  Gfx2DEndDraw();
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(0.100000001f);
  Gfx2DStateEnd();
  MenuPlateDraw(X, Y, ENTRY->W.SELECTED, 0x10);
}
#pragma force_active off
}
#pragma pop

/* tu file PlateMenuItemBegin */
#pragma push
#pragma force_active on
// before the text of a plate
PORT_C_ENTRY void PlateMenuItemBegin(void) {
    Gfx2DStateBegin();
    Gfx2DStateTexture(0, 0x13);
    Gfx2DStateEnd();
}
#pragma pop

/* tu file PlateMenuDrawCursorNop */
#pragma push
#pragma force_active on
// a menu of plates has no cursor, the plate itself lights up
PORT_C_ENTRY void PlateMenuDrawCursorNop(void) {

}
#pragma pop

/* tu file PlateMenuDraw */
#pragma push
#pragma cplusplus on

extern "C" {
void PillarDraw(s16 X, s16 Y, u16 FLAGS);
}

#pragma force_active on
extern "C" {
// the window behind a menu of plates
void PlateMenuDraw(Menu8029C13C *MODEL, MenuProc *MENU) {
  MODEL->v33(MENU);
  PillarDraw(0, 0, 0x10);
  Gfx2DStateBegin();
  Gfx2DStateBrightness(0x80);
  Gfx2DStateEnd();
}
#pragma force_active off
}
#pragma pop

/* tu file PlateMenuTransform */
#pragma push
#pragma cplusplus on

#include "game/vslots.h"

#pragma opt_common_subs off
#pragma force_active on
extern "C" {
// a menu of plates grows out of its corner and never gets dark
void PlateMenuTransform(VSlots26 *MODEL, void *MENU) {
  f32 OPEN;
  f32 SCALE;
  OPEN = MenuGetOpenShare(static_cast<MenuProc *>(MENU));
  SCALE = Ease(5, (0.0f), (1.0f), OPEN, (1.0f));
  Gfx2DStateBegin();
  Gfx2DStateTransformAround(MODEL->v21(), MODEL->v22(), MODEL->v25(), (0.0f), (0.0f), SCALE, SCALE, (0.0f));
  Gfx2DStateAlpha((255.990005f) * OPEN);
  Gfx2DStateEnd();
}
#pragma force_active off
}
#pragma pop

/* tu file ColumnMenuMoveCursor */
#pragma push
#pragma cplusplus on

// the && as the result, the key words from their own inlines and count - 1 in a local of its own keep the registers of
// the original in ColumnMenuMoveCursor
extern "C" {
static inline u32 repeated_keys(Pad802F9918 *PAD) { return PAD->trig; }
static inline u32 pressed_keys(Pad802F9918 *PAD) { return PAD->held & (PAD->prev ^ PAD->held); }

static inline u8 input_is_taken(void) {
  return (lbl_803753B0 & 0x10) && !(lbl_803753B0 & 0x20);
}
}

#pragma force_active on
extern "C" {
// moves the cursor of a menu in columns. it goes around at an edge only for a new press, a held direction stops there
void ColumnMenuMoveCursor(Menu8029C048 *MODEL, MenuProc *MENU) {
  u32 PRESSED;
  u32 REPEATED;
  s16 COLUMNS;
  f32 X;
  s16 IN_ROW;
  s16 COLUMN;
  s16 ROWS;
  MenuItemProc *ITEM;
  s16 ROW;
  f32 Y;
  char *HELP;
  s32 COUNT;
  s32 LAST;

  COUNT = MENU->W.ITEM_COUNT;
  ROWS = MODEL->v36(MENU);
  COLUMNS = MODEL->v37();
  ROW = MENU->W.CURSOR / COLUMNS;
  COLUMN = MENU->W.CURSOR % COLUMNS;
  if (input_is_taken() == 0) {
    REPEATED = repeated_keys(PLAYER_PAD);
    PRESSED = pressed_keys(PLAYER_PAD);
    *(u8 *)&MENU->W.PREVIOUS_CURSOR = *(u8 *)&MENU->W.CURSOR;
    if (COLUMNS > 1) {
      // the last row can be shorter
      IN_ROW = COUNT - ROW * COLUMNS;
      if (IN_ROW > COLUMNS) {
        IN_ROW = COLUMNS;
      }
      if (REPEATED & PAD_ANY_LEFT) {
        if (COLUMN > 0) {
          MENU->W.CURSOR--;
        } else if (REPEATED == PRESSED) {
          MENU->W.CURSOR += IN_ROW - 1;
        }
      } else if (REPEATED & PAD_ANY_RIGHT) {
        if (COLUMN < IN_ROW - 1) {
          MENU->W.CURSOR++;
        } else if (REPEATED == PRESSED) {
          MENU->W.CURSOR -= IN_ROW - 1;
        }
      }
    }
    if (REPEATED & PAD_ANY_UP) {
      if (ROW == 0) {
        if (REPEATED == PRESSED) {
          MENU->W.CURSOR += (ROWS - 1) * COLUMNS;
          LAST = COUNT - 1;
          if (MENU->W.CURSOR > LAST) {
            MENU->W.CURSOR = LAST;
          }
        }
      } else {
        MENU->W.CURSOR -= COLUMNS;
      }
    } else if (REPEATED & PAD_ANY_DOWN) {
      if (ROW == ROWS - 1) {
        if (REPEATED == PRESSED) {
          MENU->W.CURSOR -= (ROWS - 1) * COLUMNS;
        }
      } else {
        MENU->W.CURSOR += COLUMNS;
        LAST = COUNT - 1;
        if (MENU->W.CURSOR > LAST) {
          MENU->W.CURSOR = LAST;
        }
      }
    }
    if (MENU->W.CURSOR != MENU->W.PREVIOUS_CURSOR) {
      ITEM = MENU_ITEM_AT(MENU, MENU->W.PREVIOUS_CURSOR);
      ITEM->W.MODEL->v15(MENU, ITEM);
      ITEM = MENU_ITEM_AT(MENU, MENU->W.CURSOR);
      ITEM->W.MODEL->v14(MENU, ITEM);
      // an open help window goes on to the new item, with its text or with what it holds
      if ((u8)HelpIsOpen(&lbl_8033AD68)) {
        ITEM = MENU_ITEM_AT(MENU, MENU->W.CURSOR);
        X = MENU->W.X + ITEM->W.X;
        ITEM = MENU_ITEM_AT(MENU, MENU->W.CURSOR);
        Y = MENU->W.Y + ITEM->W.Y;
        HELP = MENU_ITEM_AT(MENU, MENU->W.CURSOR)->W.MODEL->v2();
        if (HELP != NULL) {
          HelpGoToText(&lbl_8033AD68, (u8 *)HELP, X, Y);
        } else {
          ITEM = MENU_ITEM_AT(MENU, MENU->W.CURSOR);
          HelpGoToItem(&lbl_8033AD68, ITEM->W.MODEL->v16(ITEM), X, Y);
        }
      }
      if (MODEL->v31() != 0) {
        SFXPlay(MODEL->v31(), 0x64);
      }
    }
  }
}
#pragma force_active off
}
#pragma pop

/* tu file ColumnMenuPlaceItems */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on

#pragma force_active on
extern "C" {
// gives the items their places in rows and columns
void ColumnMenuPlaceItems(Menu8029C048 *MODEL, MenuProc *MENU) {
  s32 r;
  s16 LEFT;
  MenuItemProc *ITEM;
  s32 i;
  s16 WIDTH;
  s16 COLUMNS;
  s16 ROWS;
  s16 HEIGHT;
  s16 TOP;
  s32 c;

  WIDTH = MODEL->v38();
  HEIGHT = MENU_SIZES(MODEL)->v20();
  LEFT = MENU_SIZES(MODEL)->v16() + MODEL->v34();
  TOP = MODEL->v17() + MODEL->v35();
  ROWS = MODEL->v36(MENU);
  COLUMNS = MODEL->v37();
  for (r = 0, i = 0; r < ROWS && i < MENU->W.ITEM_COUNT; r++) {
    for (c = 0; c < COLUMNS && i < MENU->W.ITEM_COUNT; c++, i++) {
      ITEM = MENU_ITEM_AT(MENU, i);
      ITEM->W.X = LEFT + c * WIDTH;
      ITEM->W.Y = TOP + r * HEIGHT;
    }
  }
}
#pragma force_active off
}
#pragma pop

/* tu file FrameMenuItemDrawCentred */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on

extern "C" {
#ifdef __MWERKS__
#include "game/gfx/icon_sheet_class.h"
#endif
}

#pragma force_active on
extern "C" {
// draws an item with its icon before the text, both together in the middle of the row
void FrameMenuItemDrawCentred(Item8029C0EC *ITEM, MenuProc *MENU, MenuItemProc *ENTRY) {
  f32 X;
  f32 Y;
  s32 ICON_WIDTH;
  s32 TEXT_Y;
  s32 ICON_Y;
  s16 TEXT_WIDTH;

  ITEM->v17(MENU);
  ICON_WIDTH = ENTRY->W.MODEL->v5() ? 0x18 : 0;
  {
    Menu8029C13C *MODEL = static_cast<Menu8029C13C *>(MENU->W.MODEL);
    TEXT_Y = (MENU_SIZES(MODEL)->v20() - TextLineHeight(-1, (1.0f))) >> 1;
  }
  ICON_Y = (MENU_SIZES(MENU->W.MODEL)->v20() - 0x18) >> 1;
  TEXT_WIDTH = TextWidth(ENTRY->W.MODEL->v4(ENTRY), -1, (1.0f));
  X = ENTRY->W.X + ((static_cast<Menu8029C13C *>(MENU->W.MODEL)->v38() - (TEXT_WIDTH + ICON_WIDTH)) >> 1);
  Y = ENTRY->W.Y;
  Gfx2DBeginDraw(6);
  Gfx2DSetTextPosition(X + ICON_WIDTH, Y + TEXT_Y);
  if (ENTRY->W.STATE == MENU_ITEM_GREY) {
    Gfx2DSetGXColor(*TextColorGet(0));
  } else {
    Gfx2DSetShadow(1, (2.0f));
  }
  Gfx2DSetText(ENTRY->W.MODEL->v4(ENTRY));
  Gfx2DEndDraw();
  if (ENTRY->W.MODEL->v5() != 0) {
    IconSheetDraw(lbl_802FA7E8, X, Y + ICON_Y, ENTRY->W.MODEL->v5());
  }
  Gfx2DStateBegin();
  Gfx2DStateBrightness(0x80);
  Gfx2DStateEnd();
}
#pragma force_active off
}
#pragma pop

/* tu file FrameMenuItemDraw */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on

#pragma force_active on
extern "C" {
// the same at the left of the row
void FrameMenuItemDraw(Item8029C0EC *ITEM, MenuProc *MENU, MenuItemProc *ENTRY) {
  f32 X;
  f32 Y;
  s32 ICON_WIDTH;
  s32 TEXT_Y;
  s32 ICON_Y;

  ITEM->v17(MENU);
  ICON_WIDTH = ENTRY->W.MODEL->v5() ? 0x18 : 0;
  {
    Menu8029C13C *MODEL = static_cast<Menu8029C13C *>(MENU->W.MODEL);
    TEXT_Y = (MENU_SIZES(MODEL)->v20() - TextLineHeight(-1, (1.0f))) >> 1;
  }
  ICON_Y = (MENU_SIZES(MENU->W.MODEL)->v20() - 0x18) >> 1;
  X = ENTRY->W.X;
  Y = ENTRY->W.Y;
  Gfx2DBeginDraw(6);
  Gfx2DSetTextPosition(X + ICON_WIDTH, Y + TEXT_Y);
  if (ENTRY->W.STATE == MENU_ITEM_GREY) {
    Gfx2DSetGXColor(*TextColorGet(0));
  } else {
    Gfx2DSetShadow(1, (2.0f));
  }
  Gfx2DSetText(ENTRY->W.MODEL->v4(ENTRY));
  Gfx2DEndDraw();
  if (ENTRY->W.MODEL->v5() != 0) {
    IconSheetDraw(lbl_802FA7E8, X, Y + ICON_Y, ENTRY->W.MODEL->v5());
  }
  Gfx2DStateBegin();
  Gfx2DStateBrightness(0x80);
  Gfx2DStateEnd();
}
#pragma force_active off
}
#pragma pop

/* tu file FrameMenuItemBegin */
#pragma push
#pragma force_active on
// before the text of an item, dark while the menu doesn't have the pad
PORT_C_ENTRY void FrameMenuItemBegin(void *ITEM, MenuProc *MENU) {
  u8 TAKES_INPUT;
  Gfx2DStateBegin();
  Gfx2DStateTexture(0, 0x13);
  TAKES_INPUT = 0;
  if (PROC_OF(MENU)->HOLD == 0 && PROC_OF(MENU)->FREEZE == 0) {
    TAKES_INPUT = 1;
  }
  Gfx2DStateBrightness(TAKES_INPUT ? 0x80 : 0x40);
  Gfx2DStateEnd();
}
#pragma pop

/* tu file FrameMenuDrawCursor */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on

extern "C" {
static inline s32 is_taking_input(MenuProc *MENU) {
  s32 TAKES = 0;
  if (PROC_OF(MENU)->HOLD == 0 && PROC_OF(MENU)->FREEZE == 0) {
    TAKES = 1;
  }
  return TAKES;
}
}

#pragma force_active on
extern "C" {
// draws the cursor, which follows the item by half the way each tick, and the light panel behind the item
void FrameMenuDrawCursor(Menu8029C13C *MODEL, MenuProc *MENU) {
  s16 X;
  s16 Y;
  s16 WIDTH;
  s16 HEIGHT;

  MODEL->v33(MENU);
  X = MENU_ITEM_AT(MENU, MENU->W.CURSOR)->W.X;
  Y = MENU_ITEM_AT(MENU, MENU->W.CURSOR)->W.Y;
  WIDTH = MODEL->v38();
  HEIGHT = MENU_SIZES(MODEL)->v20();
  if (MENU->W.CURSOR_Y < 0) {
    MENU->W.CURSOR_X = X;
    MENU->W.CURSOR_Y = Y;
  } else {
    MENU->W.CURSOR_X = (MENU->W.CURSOR_X + X + 1) / 2;
    MENU->W.CURSOR_Y = (MENU->W.CURSOR_Y + Y + 1) / 2;
  }
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth((-1.0f));
  Gfx2DStateBrightness(takes_input(MENU) ? 0x80 : 0x40);
  Gfx2DStateEnd();
  DrawMovingHand(MENU->W.CURSOR_X, MENU->W.CURSOR_Y, is_taking_input(MENU));
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(2.0f);
  Gfx2DStateEnd();
  {
    s32 PULSES = is_taking_input(MENU);
    s32 PANEL_WIDTH = WIDTH;
    DrawMenuGlow((PANEL_WIDTH >> 1) + (X - MODEL->v34()), Y + (HEIGHT >> 1), PANEL_WIDTH, 0x17, 0x19, 0x4C, PULSES);
  }
  Gfx2DStateBegin();
  Gfx2DStateBrightness(0x80);
  Gfx2DStateEnd();
}
#pragma force_active off
}
#pragma pop

/* tu file FrameMenuDraw */
#pragma push
#pragma cplusplus on

extern "C" {
void MenuFrameDraw(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, u8 ALPHA, u16 FLAGS);
}

#pragma force_active on
// draws the window, as high as its rows when it has no height of its own
extern "C" void FrameMenuDraw(Menu8029C13C *MODEL, MenuProc *MENU) {
  s16 HEIGHT;

  MODEL->v33(MENU);
  HEIGHT = MODEL->v19();
  if (HEIGHT == 0) {
    HEIGHT = MENU_SIZES(MODEL)->v20() * MODEL->v36(MENU) + MODEL->v17() * 2;
  }
  MenuFrameDraw(0, 0, MODEL->v18(), HEIGHT, 0xE6, 0x10);
  Gfx2DStateBegin();
  Gfx2DStateBrightness(0x80);
  Gfx2DStateEnd();
}
#pragma pop

/* tu file FrameMenuTransform */
#pragma push
#pragma cplusplus on

#pragma force_active on
extern "C" {
// a menu grows out of its corner, and it is dark while something else has the pad
void FrameMenuTransform(Menu8029C13C *MODEL, MenuProc *MENU) {
  f32 OPEN;
  f32 SCALE;

  OPEN = MenuGetOpenShare(MENU);
  SCALE = Ease(5, (0.0f), (1.0f), OPEN, (1.0f));
  Gfx2DStateBegin();
  Gfx2DStateTransformAround(MODEL->v21(), MODEL->v22(), MODEL->v25(), 0.0f, 0.0f, SCALE, SCALE, 0.0f);
  Gfx2DStateAlpha((255.990005f) * OPEN);
  Gfx2DStateBrightness(takes_input(MENU) ? 0x80 : 0x40);
  Gfx2DStateEnd();
}
#pragma force_active off
}
#pragma pop

/* tu file FrameMenuShiftItems */
#pragma push
#pragma cplusplus on

#pragma force_active on
extern "C" {
// moves every item by the same amount, their rows are set when they are made
void FrameMenuShiftItems(Menu8029C13C *MODEL, MenuProc *MENU) {
  s32 i;
  MenuItemProc *ITEM;
  for (i = 0; i < MENU->W.ITEM_COUNT; i++) {
    ITEM = MENU_ITEM_AT(MENU, i);
    ITEM->W.X += MODEL->v34();
    ITEM->W.Y += MODEL->v35();
  }
}
#pragma force_active off
}
#pragma pop

/* tu file FrameMenuClosed */
#pragma push
#pragma cplusplus on
#pragma force_active on
extern "C" {
// the menu is closed and goes with its process
void FrameMenuClosed(Menu8029C13C *MODEL, MenuProc *MENU) {
  delete MODEL;
}
#pragma force_active off
}
#pragma pop

/* tu file FrameMenuOpened */
#pragma push
#pragma force_active on
// a framed menu opens, nothing is chosen yet
PORT_C_ENTRY void FrameMenuOpened(void) { lbl_802F99A8.MODE = MIND_NONE; }
#pragma pop

/* tu file PromptItemDestroy */
#pragma push
#ifdef __MWERKS__
void __dl__FPv(void *OBJECT);
#endif

// the destructors of the base classes, each with its own null check
inline void destroy_menu(MenuFontNative *MENU) {
  if (MENU != NULL) {
    MENU->DISPATCH = VTABLE_ADDRESS_8028EBE0(__vt__9V8029C13C);
  }
}

inline void destroy_prompt(MenuFontNative *PROMPT) {
  if (PROMPT != NULL) {
    PROMPT->DISPATCH = VTABLE_ADDRESS_8028E1BC(__vt__9V8029BDD0);
    destroy_menu(PROMPT);
  }
}

#pragma force_active on
MenuFontNative *PromptItemDestroy(MenuFontNative *PROMPT, s16 FLAGS) {
  if (PROMPT != NULL) {
    PROMPT->DISPATCH = VTABLE_ADDRESS_8028E1BC(lbl_8029BC58);
    destroy_prompt(PROMPT);
    if (FLAGS > 0) {
      __dl__FPv(PROMPT);
    }
  }
  return PROMPT;
}
#pragma pop

/* tu file PromptItemQuestionEnd */
#pragma push
#pragma force_active on
// the rows of the smaller prompt: the ends of the question and of the answers, and the height of a line
PORT_C_ENTRY s32 PromptItemQuestionEnd(void) {
    return 0x38;
}
#pragma pop

/* tu file PromptItemAnswersEnd */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 PromptItemAnswersEnd(void) {
    return 0x62;
}
#pragma pop

/* tu file PromptItemLineHeight */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 PromptItemLineHeight(void) {
    return 0x1C;
}
#pragma pop

/* tu file PromptItemDrawWindow */
#pragma push
#pragma cplusplus on

extern "C" {
void SmallPromptDraw(s32 X, s32 Y, s32 FLAGS);
}

#pragma force_active on
extern "C" {
// the window of the smaller prompt
void PromptItemDrawWindow(Menu8029BDD0 *MODEL, MenuProc *MENU) {
  MODEL->v33(MENU);
  SmallPromptDraw(0, 0, 0x10);
}
#pragma force_active off
}
#pragma pop

/* tu file PromptSmallDestroy */
#pragma push
#pragma force_active on
PORT_C_ENTRY void *PromptSmallDestroy(void *PROMPT, s16 FLAGS) {
  if (PROMPT != NULL) {
    ((MenuFontNative *)PROMPT)->DISPATCH = VTABLE_ADDRESS_8028E1BC(lbl_8029BD14);
    if (PROMPT != NULL) {
      ((MenuFontNative *)PROMPT)->DISPATCH = VTABLE_ADDRESS_8028E1BC(__vt__9V8029BDD0);
      if (PROMPT != NULL) {
        ((MenuFontNative *)PROMPT)->DISPATCH = VTABLE_ADDRESS_8028EBE0(__vt__9V8029C13C);
      }
    }
    if (FLAGS > 0) {
      __dl__FPv(PROMPT);
    }
  }
  return PROMPT;
}
#pragma pop

/* tu file PromptSmallSelectSound */
#pragma push
#pragma force_active on
// the select sound of a prompt without a question
PORT_C_ENTRY u8 *PromptSmallSelectSound(void) {
  return ((u8 *)"SFX_SYS_SELECT3");
}
#pragma pop

/* tu file PromptSmallOpenSound */
#pragma push
#pragma force_active on
// it opens and closes without a sound
PORT_C_ENTRY s32 PromptSmallOpenSound(void) {
    return 0;
}
#pragma pop

/* tu file PromptSmallCloseSound */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 PromptSmallCloseSound(void) {
    return 0;
}
#pragma pop

/* tu file PromptSmallQuestionEnd */
#pragma push
#pragma force_active on
// its rows, one line for the answers
PORT_C_ENTRY s32 PromptSmallQuestionEnd(void) {
    return 0x1C;
}
#pragma pop

/* tu file PromptSmallAnswersEnd */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 PromptSmallAnswersEnd(void) {
    return 0x1C;
}
#pragma pop

/* tu file PromptSmallLineHeight */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 PromptSmallLineHeight(void) {
    return 0x1C;
}
#pragma pop

/* tu file PromptSmallDraw */
#pragma push
#pragma cplusplus on
#pragma force_active on
// a prompt without a question has no window either
extern "C" void PromptSmallDraw(Menu8029BDD0 *MODEL, MenuProc *MENU) {
  MODEL->v33(MENU);
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth((-1.0f));
  Gfx2DStateBrightness(0x80);
  Gfx2DStateEnd();
}
#pragma pop
#pragma pop

/* tu file PromptAnswerAddFlags */
#pragma push
#pragma force_active on
// sets PROMPT_TEXT flags of an answer
PORT_C_ENTRY void PromptAnswerAddFlags(Prompt80339EF0 *ANSWER, s32 FLAGS) {
  ANSWER->FLAGS = (u8)(ANSWER->FLAGS | FLAGS);
}
#pragma pop

/* tu file PromptAnswerTestFlags */
#pragma push
#pragma force_active on
PORT_C_ENTRY u8 PromptAnswerTestFlags(Prompt80339EF0 *ANSWER, s32 FLAGS) {
  return (u8)(ANSWER->FLAGS & FLAGS);
}
#pragma pop

/* tu file PromptAnswerSetText */
#pragma push
#pragma force_active on
PORT_C_ENTRY void PromptAnswerSetText(Prompt80339EF0 *ANSWER, char *TEXT) {
  ANSWER->TEXT = TEXT;
}
#pragma pop

/* tu file PromptDestroy */
#pragma push
#pragma force_active on
PORT_C_ENTRY void *PromptDestroy(void *PROMPT, s16 FLAGS) {
  if (PROMPT != NULL) {
    ((MenuFontNative *)PROMPT)->DISPATCH = VTABLE_ADDRESS_8028E1BC(__vt__9V8029BDD0);
    if (PROMPT != NULL) {
      ((MenuFontNative *)PROMPT)->DISPATCH = VTABLE_ADDRESS_8028EBE0(__vt__9V8029C13C);
    }
    if (FLAGS > 0) {
      __dl__FPv(PROMPT);
    }
  }
  return PROMPT;
}
#pragma pop

/* tu file FrameMenuDestroy */
#pragma push
#pragma force_active on
PORT_C_ENTRY void *FrameMenuDestroy(void *MENU, s16 FLAGS) {
  if (MENU != NULL) {
    ((MenuFontNative *)MENU)->DISPATCH = VTABLE_ADDRESS_8028EBE0(__vt__9V8029C13C);
    if (FLAGS > 0) {
      __dl__FPv(MENU);
    }
  }
  return MENU;
}
#pragma pop

/* tu file PromptLineHeight */
#pragma push
#pragma force_active on
// the height of a line in a prompt
PORT_C_ENTRY s32 PromptLineHeight(void) {
    return 0x1C;
}
#pragma pop

/* tu file PromptCursorSound */
#pragma push
#pragma force_active on
// the cursor sound of a prompt
PORT_C_ENTRY u8 *PromptCursorSound(void) {
  return ((u8 *)"SFX_SYS_CURSOR_WINDOW_MOVE2");
}
#pragma pop

/* tu file PromptRowHeight */
#pragma push
#pragma cplusplus on

extern "C" {
#pragma push
#pragma force_active on
// the row of a prompt is one line
s16 PromptRowHeight(Menu8029BDD0 *MODEL) {
  return MODEL->v43();
}
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file PromptAnswerWidth */
#pragma push
#pragma cplusplus on

extern "C" {
#pragma push
#pragma force_active on
// the width of an answer, a third of the prompt
s16 PromptAnswerWidth(VSlots19S *MODEL) {
  s32 WIDTH = MODEL->v18();
  s16 INSIDE = WIDTH - MODEL->v16() * 2;
  return INSIDE / 3;
}
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file FrameMenuMarginX */
#pragma push
#pragma force_active on
// the slots of the framed menus that give out their numbers
PORT_C_ENTRY s16 FrameMenuMarginX(MenuFontNative *MENU) {
  return MENU->MARGIN_X;
}
#pragma pop

/* tu file FrameMenuWidth */
#pragma push
#pragma force_active on
PORT_C_ENTRY s16 FrameMenuWidth(MenuFontNative *MENU) {
  return MENU->WIDTH;
}
#pragma pop

/* tu file PromptQuestionEnd */
#pragma push
#pragma force_active on
// where the question of a prompt ends
PORT_C_ENTRY s32 PromptQuestionEnd(void) {
    return 0x3B;
}
#pragma pop

/* tu file FrameMenuHeight */
#pragma push
#pragma force_active on
PORT_C_ENTRY s16 FrameMenuHeight(MenuFontNative *MENU) {
  return MENU->HEIGHT;
}
#pragma pop

/* tu file FrameMenuDepth */
#pragma push
#pragma force_active on
PORT_C_ENTRY f32 FrameMenuDepth(MenuFontNative *MENU) {
  return MENU->DEPTH;
}
#pragma pop

/* tu file FrameMenuY */
#pragma push
#pragma force_active on
PORT_C_ENTRY s16 FrameMenuY(MenuFontNative *MENU) {
  return MENU->Y;
}
#pragma pop

/* tu file FrameMenuX */
#pragma push
#pragma force_active on
PORT_C_ENTRY s16 FrameMenuX(MenuFontNative *MENU) {
  return MENU->X;
}
#pragma pop

/* tu file PromptAnswersEnd */
#pragma push
#pragma force_active on
// where the answers of a prompt end
PORT_C_ENTRY s32 PromptAnswersEnd(void) {
    return 0x68;
}
#pragma pop

/* tu file PromptNoSound */
#pragma push
#pragma force_active on
// the sound of no
PORT_C_ENTRY u8 *PromptNoSound(void) {
  return ((u8 *)"SFX_SYS_SELECT1");
}
#pragma pop

/* tu file PromptYesSound */
#pragma push
#pragma force_active on
// the sound of yes
PORT_C_ENTRY u8 *PromptYesSound(void) {
  return ((u8 *)"SFX_SYS_SELECT3");
}
#pragma pop

/* tu file FrameMenuCursorSound */
#pragma push
#pragma force_active on
// the cursor sound of a framed menu
PORT_C_ENTRY u8 *FrameMenuCursorSound(void) {
  return ((u8 *)"SFX_SYS_CURSOR_WINDOW_MOVE1");
}
#pragma pop

/* tu file ColumnMenuColumnCount */
#pragma push
#pragma force_active on
PORT_C_ENTRY s16 ColumnMenuColumnCount(OutfitMenuFontNative *MENU) {
  return MENU->COLUMNS;
}
#pragma pop

/* tu file ColumnMenuRowCount */
#pragma push
#pragma cplusplus on

extern "C" {
#pragma push
#pragma force_active on
// the rows the items need
PORT_C_ENTRY s16 ColumnMenuRowCount(Menu8029C048 *MODEL, MenuProc *MENU) {
  s16 COLUMNS = MODEL->v37();
  return (COLUMNS - 1 + MENU->W.ITEM_COUNT) / COLUMNS;
}
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file FrameMenuShiftY */
#pragma push
#pragma force_active on
PORT_C_ENTRY s16 FrameMenuShiftY(MenuFontNative *MENU) {
  return MENU->SHIFT_Y;
}
#pragma pop

/* tu file FrameMenuMarginY */
#pragma push
#pragma force_active on
PORT_C_ENTRY s16 FrameMenuMarginY(MenuFontNative *MENU) {
  return MENU->MARGIN_Y;
}
#pragma pop

/* tu file FrameMenuShiftX */
#pragma push
#pragma force_active on
PORT_C_ENTRY s16 FrameMenuShiftX(MenuFontNative *MENU) {
  return MENU->SHIFT_X;
}
#pragma pop

/* tu file FrameMenuRowHeight */
#pragma push
#pragma force_active on
PORT_C_ENTRY s16 FrameMenuRowHeight(MenuFontNative *MENU) {
  return MENU->ROW_HEIGHT;
}
#pragma pop

/* tu file ColumnMenuItemWidth */
#pragma push
#pragma cplusplus on

extern "C" {
#pragma push
#pragma force_active on
// the width of an item with several columns
s16 ColumnMenuItemWidth(Menu8029C048 *MODEL) {
  s16 WIDTH = MODEL->v18();
  s16 INSIDE = WIDTH - MENU_SIZES(MODEL)->v16() * 2;
  return INSIDE / MODEL->v37();
}
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file FrameMenuItemWidth */
#pragma push
#pragma cplusplus on

#pragma force_active on
// the width of an item with one column
extern "C" s16 FrameMenuItemWidth(VSlots19S *MODEL) {
  s32 WIDTH = MODEL->v18();
  return WIDTH - MODEL->v16() * 2;
}
#pragma pop

/* tu file FrameMenuRowCount */
#pragma push
#pragma force_active on
// one row for each item
PORT_C_ENTRY s32 FrameMenuRowCount(void *MODEL, MenuProc *MENU) {
  return MENU->W.ITEM_COUNT;
}
#pragma pop

/* tu file PromptSelectSound */
#pragma push
#pragma force_active on
// a prompt has no select sound of its own, the answers play theirs
PORT_C_ENTRY s32 PromptSelectSound(void) {
    return 0;
}
#pragma pop

/* tu file PromptOpenSound */
#pragma push
#pragma force_active on
// the sounds of a prompt that opens and closes
PORT_C_ENTRY u8 *PromptOpenSound(void) {
  return ((u8 *)"SFX_SYS_ATT_WINDOW_OPEN1");
}
#pragma pop

/* tu file PromptCloseSound */
#pragma push
#pragma force_active on
PORT_C_ENTRY u8 *PromptCloseSound(void) {
  return ((u8 *)"SFX_SYS_ATT_WINDOW_CLOSE1");
}
#pragma pop

/* tu file FrameMenuColumnCount */
#pragma push
#pragma force_active on
// one column
PORT_C_ENTRY s32 FrameMenuColumnCount(void) {
    return 1;
}
#pragma pop

/* tu file FrameMenuOpenTicks */
#pragma push
#pragma force_active on
// the ticks to open, then those to close
PORT_C_ENTRY s16 FrameMenuOpenTicks(MenuFontNative *MENU) {
  return MENU->FADE;
}
#pragma pop

/* tu file FrameMenuCloseTicks */
#pragma push
#pragma force_active on
PORT_C_ENTRY s16 FrameMenuCloseTicks(MenuFontNative *MENU) {
  return MENU->FADE;
}
#pragma pop

/* tu file PlateMenuDestroy */
#pragma push
#pragma force_active on
PORT_C_ENTRY void *PlateMenuDestroy(void *MENU, s16 FLAGS) {
  if (MENU != NULL) {
    ((MenuFontNative *)MENU)->DISPATCH = VTABLE_ADDRESS_8028E1BC(lbl_8029BFA4);
    if (MENU != NULL) {
      ((MenuFontNative *)MENU)->DISPATCH = VTABLE_ADDRESS_8028EBE0(__vt__9V8029C13C);
    }
    if (FLAGS > 0) {
      __dl__FPv(MENU);
    }
  }
  return MENU;
}
#pragma pop

/* tu file FrameMenuSelectSound */
#pragma push
#pragma force_active on
// the select sound of a framed menu
PORT_C_ENTRY u8 *FrameMenuSelectSound(void) {
  return ((u8 *)"SFX_SYS_SELECT1");
}
#pragma pop

#include "game/proto/list_box_and_window_slots.h"

#ifndef __MWERKS__
Menu8029C13C::Menu8029C13C(Item8028E4B4 *const *ITEMS)
    : X(0x80), Y(0x9c), WIDTH(0x160), HEIGHT(0x88), MARGIN_X(0), MARGIN_Y(0), SHIFT_X(0), SHIFT_Y(0),
      DEPTH(10.0f), ROW_HEIGHT(0x20), FADE(4) {
  LIST = ITEMS;
}
void *Menu8029C13C::operator new(PORT_SIZE_T SIZE) throw() { return __nw__FUl(SIZE); }
void Menu8029C13C::operator delete(void *OBJECT) throw() { __dl__FPv(OBJECT); }
void Menu8029C13C::v2(MenuProc *MENU) { FrameMenuDraw(this, MENU); }
void Menu8029C13C::v3(MenuProc *) { FrameMenuOpened(); }
void Menu8029C13C::v4(MenuProc *MENU) { FrameMenuClosed(this, MENU); }
void Menu8029C13C::v5(MenuProc *MENU) { FrameMenuShiftItems(this, MENU); }
void Menu8029C13C::v10(MenuProc *MENU) { FrameMenuDrawCursor(this, MENU); }
char *Menu8029C13C::v30() { return reinterpret_cast<char *>(FrameMenuSelectSound()); }
char *Menu8029C13C::v31() { return reinterpret_cast<char *>(FrameMenuCursorSound()); }
void Menu8029C13C::v33(MenuProc *MENU) { FrameMenuTransform(this, MENU); }
void Menu8029C048::v5(MenuProc *MENU) { ColumnMenuPlaceItems(this, MENU); }
void Menu8029C048::v11(MenuProc *MENU) { ColumnMenuMoveCursor(this, MENU); }
#endif
