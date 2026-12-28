#include "m2c/m2c_prelude.h"
#include "game/menu/menu_model_cxx.h"
#include "game/menu/prompt_slots.h"
#include "game/screen/video_prompt_answers.h"
#include "game/menu/prompt_answers.h"
#include "game/menu/help_window_record.h"
#include "game/gfx/display_flags.h"
#include "game/window_and_item_vtbl.h"
#include "game/menu/menu_work.h"
#include "game/menu/menu_item_work.h"
#include "game/visitor_and_preview_vtbl.h"
#include "game/native_vtbl.h"
#include "game/screen/progressive_prompt_work.h"
#include "game/screen/progressive_message_work.h"
#include "game/system/proc_record.h"
#include "game/map/mind_record.h"
#include "game/game_new.h"
#include "game/system/proc_commands.h"
#include "game/menu/prompt_menu.h"
#include "game/text/text_colors.h"
#include "game/proto/system_functions.h"
#include "game/proto/text_functions.h"
#include "game/proto/module_release.h"
#include "game/proto/system_functions_apart.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/menu_base_slots.h"
#include "game/proto/proc.h"
#include "game/proto/text_draw.h"
#include "game/proto/menu.h"
#include "game/proto/file_cache.h"
#include "game/proto/texture_image.h"
#include "game/proto/arena.h"
#include "game/proto/prompt.h"
#include "game/proto/help_window.h"
#include "game/proto/memory_card.h"
#include "game/proto/progressive_prompt.h"

PORT_C_BEGIN
// the pictures in window/progressive.tpl
extern ResFixHdr *PROGRESSIVE_PICTURES;
PORT_C_END
#define VIDEO_PICTURES PROGRESSIVE_PICTURES
#include "game/screen/video_prompt.h"

PORT_C_BEGIN
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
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
  P[20] = "Mess/videomode.m";
  P[21] = "Mess/d_videomode.m";
  P[22] = "Mess/f_videomode.m";
  P[23] = "Mess/s_videomode.m";
  P[24] = "Mess/i_videomode.m";
  P[25] = "ProgressiveProc";
  P[26] = "ProgressiveMessageProc";
  P[27] = "MESS_PROG_PROG";
  P[28] = "MESS_PROG_INTR";
  P[29] = "window/progressive.tpl";
  P[30] = "LOGO";
  P[31] = "MESS_PROG_YES";
  P[32] = "MESS_PROG_NO";
  P[33] = "MESS_PROG_ASK";
  P[34] = "DefaultMenuItem";
  P[35] = "DefaultMenu";
}

// the progressive mode of the picture, for a television and a cable that can do it. "ProgressiveProc" asks for it when b is held at
// the start, and "ProgressiveMessageProc" tells which mode it is

#ifdef PORT_GAME_SDK
void OSSetProgressiveMode(u32 ON);
#endif

void ProgressiveMessageClose(ProgressiveMessageProc *PROC);
s32 ProgressiveMessageIsWanted(void);
void ProgressiveMessagePreload(void);
void ProgressiveMessageLoad(ProgressiveMessageProc *PROC);
void ProgressiveMessagePlace(ProgressiveMessageProc *PROC);
void ProgressiveMessageDraw(ProgressiveMessageProc *PROC);
void ProgressiveDrawWindow(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, const GXColor *COLOR);
void ProgressiveMessageCome(ProgressiveMessageProc *PROC);
void ProgressiveMessageStay(ProgressiveMessageProc *PROC);
void ProgressiveMessageGo(ProgressiveMessageProc *PROC);
void ProgressivePromptClose(ProgressivePromptProc *PROC);
s32 ProgressivePromptIsWanted(void);
void ProgressivePromptPreload(ProgressivePromptProc *PROC);
void ProgressivePromptLoad(ProgressivePromptProc *PROC);
void ProgressivePromptOpen(ProgressivePromptProc *PROC);
void ProgressivePromptApply(void);
void ProgressivePromptNothing(void);

// whether yes and no were made
extern s8 PROGRESSIVE_YES_READY;
extern s8 PROGRESSIVE_NO_READY;

#pragma force_active on

// the messages by the language
PORT_SECTION(".data") char *PROGRESSIVE_MESSAGE_FILES[7] = {
  "Mess/videomode.m", "Mess/videomode.m", "Mess/d_videomode.m", "Mess/f_videomode.m",
  "Mess/s_videomode.m", "Mess/i_videomode.m", "Mess/videomode.m"
};

#ifdef __MWERKS__
PORT_SECTION(".data") void *PROGRESSIVE_ANSWERS[3] = {&PROGRESSIVE_YES, &PROGRESSIVE_NO, 0};
#endif

PORT_SECTION(".data") ProcWord PROGRESSIVE_PROMPT_SCRIPT[20] = {
  0x00002003, (ProcWord)"ProgressiveProc",
  0x0000100A,
  0x00002004, (ProcWord)&ProgressivePromptClose,
  0x00012011, (ProcWord)&ProgressivePromptIsWanted,
  0x0000200F, (ProcWord)&ProgressivePromptPreload,
  0x0000201A, (ProcWord)&ProgressivePromptLoad,
  0x00001001,
  0x0000200F, (ProcWord)&ProgressivePromptOpen,
  0x0000200F, (ProcWord)&ProgressivePromptApply,
  0x0000200F, (ProcWord)&ProgressivePromptNothing,
  0x00011001,
  0x00000000
};

PORT_SECTION(".data") ProcWord PROGRESSIVE_MESSAGE_SCRIPT[26] = {
  0x00002003, (ProcWord)"ProgressiveMessageProc",
  0x0000100A,
  0x00002004, (ProcWord)&ProgressiveMessageClose,
  0x00012011, (ProcWord)&ProgressiveMessageIsWanted,
  0x0000200F, (ProcWord)&ProgressiveMessagePreload,
  0x0000201A, (ProcWord)&ProgressiveMessageLoad,
  0x0000200F, (ProcWord)&ProgressiveMessagePlace,
  0x00002005, (ProcWord)&ProgressiveMessageDraw,
  0x0000200F, (ProcWord)&ProgressiveMessageCome,
  0x0000100B,
  0x0000200F, (ProcWord)&ProgressiveMessageStay,
  0x0000100B,
  0x0000200F, (ProcWord)&ProgressiveMessageGo,
  0x0000100B,
  0x00011001,
  0x00000000
};

// the background of the menu and of the message
PORT_SECTION(".sdata2") const GXColor PROGRESSIVE_MENU_COLOR = {0x1A, 0x1E, 0x28, 0xCC};
PORT_SECTION(".sdata2") const GXColor PROGRESSIVE_MESSAGE_COLOR = {0x1A, 0x1E, 0x28, 0xCC};

s32 ProgressiveMessageIsOpen(void) {
  return ProcFind(PROGRESSIVE_MESSAGE_SCRIPT) != 0;
}

static inline ProgressiveMessageProc *start_message(void) {
  ProgressiveMessageProc *PROC = PROC_VIEW_OF(ProgressiveMessageProc, ProcStart(PROGRESSIVE_MESSAGE_SCRIPT, (Proc802B0BB8 *)PROC_PRIORITY_DEFAULT));

  if (PROC != NULL) {
    PROC->W.MODULE = NULL;
  }
  return PROC;
}

// tells which mode it is, but not after a reset
void *ProgressiveMessageStart(void) {
  ProgressiveMessageProc *PROC;

  if (lbl_80376554 & DISPLAY_DONT_ASK) {
    return NULL;
  }
  if (lbl_80376554 & DISPLAY_PROGRESSIVE) {
    PROC = start_message();
    PROC->W.MESSAGE = "MESS_PROG_PROG";
    return PROC;
  }
  PROC = start_message();
  PROC->W.MESSAGE = "MESS_PROG_INTR";
  return PROC;
}

void ProgressiveMessageClose(ProgressiveMessageProc *PROC) {
  if (PROGRESSIVE_PICTURES != NULL) {
    TexturesReleaseSlot(&PROGRESSIVE_PICTURES);
  }
  if (PROC->W.MODULE != NULL) {
    ModuleRelease(PROC->W.MODULE);
    PROC->W.MODULE = NULL;
  }
}

s32 ProgressiveMessageIsWanted(void) {
  return !(lbl_80376554 & DISPLAY_DONT_ASK);
}

void ProgressiveMessagePreload(void) {
  CachePreloadWithFlags("window/progressive.tpl", 0);
  CachePreloadWithFlags(PROGRESSIVE_MESSAGE_FILES[(u8)ConsoleGetLanguage()], 0);
}

#pragma push
#pragma opt_common_subs off
// waits for the files
void ProgressiveMessageLoad(ProgressiveMessageProc *PROC) {
  if (!CacheIsReady("window/progressive.tpl") || !CacheIsReady(PROGRESSIVE_MESSAGE_FILES[(u8)ConsoleGetLanguage()])) {
    return;
  }
  if (PROGRESSIVE_PICTURES == NULL) {
    TexturesLoadSlot(&PROGRESSIVE_PICTURES, "window/progressive.tpl");
  }
  PROC->W.MODULE = (Hdr80375060 *)ModuleLoad(PROGRESSIVE_MESSAGE_FILES[(u8)ConsoleGetLanguage()]);
  ProcWake(PROC_OF(PROC));
}
#pragma pop

// a window around the text in the middle of the screen
void ProgressiveMessagePlace(ProgressiveMessageProc *PROC) {
  s16 WIDTH;
  s16 HEIGHT;

  WIDTH = TextWidth(MessageGet(PROC->W.MESSAGE), -1, 1.0f);
  HEIGHT = TextLineHeight(-1, 1.0f);
  PROC->W.WIDTH = WIDTH + 32;
  PROC->W.HEIGHT = HEIGHT + 64;
  PROC->W.X = (608 - PROC->W.WIDTH) >> 1;
  PROC->W.Y = (448 - PROC->W.HEIGHT) >> 1;
  PROC->W.DEPTH = 10;
}

// how far it is there, from 0 to 1
static inline f32 opening(ProgressiveMessageProc *PROC) {
  f32 PART = 1.0f;
  s32 TICKS = PROC_OF(PROC)->TIMER + 1;

  switch (PROC->W.PHASE) {
  case VIDEO_MESSAGE_STAYS:
    break;
  case VIDEO_MESSAGE_COMES:
    PART = (f32)(VIDEO_FADE - TICKS) / 5.0f;
    break;
  case VIDEO_MESSAGE_GOES:
    PART = (f32)TICKS / 5.0f;
    break;
  }
  return PART;
}

void ProgressiveMessageDraw(ProgressiveMessageProc *PROC) {
  GXColor COLOR;
  f32 SCALE;

  SCALE = Ease(EASE_OUT_3, 0.0f, 1.0f, opening(PROC), 1.0f);
  Gfx2DStateBegin();
  Gfx2DStateTransformAround(PROC->W.X, PROC->W.Y, PROC->W.DEPTH, PROC->W.WIDTH >> 1, PROC->W.HEIGHT >> 1, SCALE, SCALE, 0.0f);
  Gfx2DStateAlpha(255.99f * opening(PROC));
  Gfx2DStateBrightness(0x80);
  Gfx2DStateEnd();
  COLOR = PROGRESSIVE_MESSAGE_COLOR;
  ProgressiveDrawWindow(0, 0, PROC->W.WIDTH, PROC->W.HEIGHT, &COLOR);
  move_depth(-0.1f);
  use_text();
  TextQueueStyled(16, 32, TEXT_WHITE, 1, 0, MessageGet(PROC->W.MESSAGE), 1.0f, 0.0f);
  move_depth(0.1f);
}

#pragma push
#pragma use_lmw_stmw on
#pragma always_inline on
void ProgressiveDrawWindow(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, const GXColor *COLOR) {
  draw_video_window(X, Y, WIDTH, HEIGHT, COLOR);
}
#pragma pop

void ProgressiveMessageCome(ProgressiveMessageProc *PROC) {
  PROC->W.PHASE = VIDEO_MESSAGE_COMES;
  PROC_OF(PROC)->TIMER = VIDEO_FADE - 1;
}

void ProgressiveMessageStay(ProgressiveMessageProc *PROC) {
  PROC->W.PHASE = VIDEO_MESSAGE_STAYS;
  PROC_OF(PROC)->TIMER = VIDEO_STAYS;
}

void ProgressiveMessageGo(ProgressiveMessageProc *PROC) {
  PROC->W.PHASE = VIDEO_MESSAGE_GOES;
  PROC_OF(PROC)->TIMER = VIDEO_FADE - 1;
}

s32 ProgressivePromptIsOpen(void) {
  return ProcFind(PROGRESSIVE_PROMPT_SCRIPT) != 0;
}

void *ProgressivePromptStart(void) {
  ProgressivePromptProc *PROC = PROC_VIEW_OF(ProgressivePromptProc, ProcStart(PROGRESSIVE_PROMPT_SCRIPT, (Proc802B0BB8 *)PROC_PRIORITY_DEFAULT));

  if (PROC != NULL) {
    PROC->W.MODULE = 0;
    PROC->W.PREVIOUS_HEAP = 0;
    PROC->W.LOGO_HEAP = 0;
  }
  PROC->W.PREVIOUS_HEAP = (s32)ArenaGetHeap();
  PROC->W.LOGO_HEAP = (s32)(sptr)ArenaFindHeap("LOGO");
  return PROC;
}

void ProgressivePromptClose(ProgressivePromptProc *PROC) {
  if (PROGRESSIVE_PICTURES != NULL) {
    TexturesReleaseSlot(&PROGRESSIVE_PICTURES);
  }
  if (PROC->W.MODULE != NULL) {
    ModuleRelease(PROC->W.MODULE);
    PROC->W.MODULE = NULL;
  }
}

s32 ProgressivePromptIsWanted(void) {
  return !(lbl_80376554 & DISPLAY_DONT_ASK);
}

void ProgressivePromptPreload(ProgressivePromptProc *PROC) {
  stop_threads();
  CacheSetHeap(PROC->W.LOGO_HEAP);
  CachePreloadWithFlags("window/progressive.tpl", 0);
  CachePreloadWithFlags(PROGRESSIVE_MESSAGE_FILES[(u8)ConsoleGetLanguage()], 0);
  CacheSetHeap(PROC->W.PREVIOUS_HEAP);
  let_threads_go();
}

#pragma push
#pragma opt_common_subs off
void ProgressivePromptLoad(ProgressivePromptProc *PROC) {
  if (!CacheIsReady("window/progressive.tpl") || !CacheIsReady(PROGRESSIVE_MESSAGE_FILES[(u8)ConsoleGetLanguage()])) {
    return;
  }
  if (PROGRESSIVE_PICTURES == NULL) {
    TexturesLoadSlot(&PROGRESSIVE_PICTURES, "window/progressive.tpl");
  }
  PROC->W.MODULE = (Hdr80375060 *)ModuleLoad(PROGRESSIVE_MESSAGE_FILES[(u8)ConsoleGetLanguage()]);
  ProcWake(PROC_OF(PROC));
}
#pragma pop
PORT_C_END

#pragma push
#pragma cplusplus on
#include "game/screen/startup_prompt.h"

extern "C" {
void ProgressiveMenuDrawWindow(Menu8029BDD0 *MODEL, MenuProc *MENU);
void ProgressiveMenuDraw(Menu8029BDD0 *MODEL, MenuProc *MENU);
void ProgressiveMenuDrawCursor(Menu8029BDD0 *MODEL, MenuProc *MENU);
}

#ifdef __MWERKS__
#include "game/menu/framed_menu_classes.h"

extern "C" {
void PromptAnswerConstructNo(Prompt80339EF0 *ANSWER);
void PromptAnswerConstructYes(Prompt80339EF0 *ANSWER);
void *MenuOpen(void *MODEL, Proc802B0BB8 *PARENT, u8 LAYER);
}

// the menu, a TimedStartupPrompt
struct V802A59A8 : V8029BDD0 {
  virtual ~V802A59A8();
  virtual void V1();
  virtual void V2();
  virtual void V3();
  virtual void V4();
  virtual void V5();
  virtual void V6();
  virtual void V7();
  virtual void V8();
  virtual void V9();
  virtual void V10();
  virtual void V11();
  virtual void V12();
  virtual void V13();
  virtual void V14();
  virtual void V15();
  virtual void V16();
  virtual void V17();
  virtual s16 V18();
  virtual s16 V19();
  u32 ELAPSED;
  u32 TIMEOUT;

  V802A59A8() : V8029BDD0((sptr)&PROGRESSIVE_ANSWERS) {
    fC = 384;
    f8 = (608 - V18()) >> 1;
    fA = (448 - V19()) >> 1;
    f24 = 1;
  }
};

#pragma force_active on
// opens the menu with the question
extern "C" void ProgressivePromptOpen(ProgressivePromptProc *PROC) {
  V802A59A8 *MODEL;

  if (PROGRESSIVE_YES_READY == 0) {
    PromptAnswerConstructYes(&PROGRESSIVE_YES);
    PROGRESSIVE_YES_READY = 1;
  }
  if (PROGRESSIVE_NO_READY == 0) {
    PromptAnswerConstructNo(&PROGRESSIVE_NO);
    PROGRESSIVE_NO_READY = 1;
  }
  PROGRESSIVE_YES.TEXT = "MESS_PROG_YES";
  PROGRESSIVE_YES.COLOR = TEXT_WHITE;
  PROGRESSIVE_YES.FLAGS |= (u8)PROMPT_TEXT_SHADOW;
  PROGRESSIVE_NO.TEXT = "MESS_PROG_NO";
  PROGRESSIVE_NO.COLOR = TEXT_WHITE;
  PROGRESSIVE_NO.FLAGS |= (u8)PROMPT_TEXT_SHADOW;
  stop_threads();
  ArenaUseHeap((sptr)PROC->W.LOGO_HEAP);
  MODEL = new V802A59A8;
  ArenaUseHeap((sptr)PROC->W.PREVIOUS_HEAP);
  let_threads_go();
  MODEL->f20 = (sptr)"MESS_PROG_ASK";
  MenuOpen(MODEL, PROC_OF(PROC), 0);
}
#else
class Menu802A59A8 : public TimedStartupPrompt {
public:
  Menu802A59A8(Item8028E4B4 *const *ITEMS) : TimedStartupPrompt(ITEMS, "MESS_PROG_ASK", 384, 136) {}
  void v2(MenuProc *MENU) MENU_OVERRIDE { ProgressiveMenuDraw(this, MENU); }
  void v10(MenuProc *MENU) MENU_OVERRIDE { ProgressiveMenuDrawCursor(this, MENU); }
  void v44(MenuProc *MENU) MENU_OVERRIDE { ProgressiveMenuDrawWindow(this, MENU); }
};

extern "C" void ProgressivePromptOpen(ProgressivePromptProc *PROC) {
  static Item8029BEF0 YES("MESS_PROG_YES", TEXT_WHITE, PROMPT_TEXT_SHADOW);
  static Item8029BE8C NO("MESS_PROG_NO", TEXT_WHITE, PROMPT_TEXT_SHADOW);
  static Item8028E4B4 *const ITEMS[] = {&YES, &NO, NULL};

  stop_threads();
  ArenaUseHeap((sptr)PROC->W.LOGO_HEAP);
  Menu802A59A8 *MODEL = new Menu802A59A8(ITEMS);
  ArenaUseHeap((sptr)PROC->W.PREVIOUS_HEAP);
  let_threads_go();
  port_menu_open(MODEL, process_of(PROC), 0);
}
#endif
#pragma pop

PORT_C_BEGIN
void *ProgressiveMenuDestroy(void *MODEL, s16 FREE);

void ProgressivePromptApply(void) {
  switch (lbl_802F99A8.MODE) {
  case PROMPT_YES:
    lbl_80376554 |= DISPLAY_PROGRESSIVE;
    OSSetProgressiveMode(1);
    break;
  case PROMPT_NO:
    lbl_80376554 &= ~DISPLAY_PROGRESSIVE;
    OSSetProgressiveMode(0);
    break;
  }
}

void ProgressivePromptNothing(void) {
}

// the slots of the menu. most are those of the other prompts

#ifdef __MWERKS__
void __dl__FPv(void *OBJECT);

// the destructor: one class after the other, and the memory with FREE above 0
void *ProgressiveMenuDestroy(void *MODEL, s16 FREE) {
  if (MODEL != NULL) {
    ((MenuFontNative *)MODEL)->DISPATCH = &__vt__9V802A59A8;
    if (MODEL != NULL) {
      ((MenuFontNative *)MODEL)->DISPATCH = VTABLE_ADDRESS_8028E1BC(__vt__9V8029BDD0);
      if (MODEL != NULL) {
        ((MenuFontNative *)MODEL)->DISPATCH = VTABLE_ADDRESS_8028EBE0(__vt__9V8029C13C);
      }
    }
    if (FREE > 0) {
      __dl__FPv(MODEL);
    }
  }
  return MODEL;
}
#endif
PORT_C_END

#pragma push
#pragma cplusplus on
#ifdef __MWERKS__
static inline u8 is_50_hz(void) {
  u32 FLAGS = lbl_80376554;
  u8 RESULT = 0;

  if ((FLAGS & (DISPLAY_PAL | DISPLAY_PAL_60)) && !(FLAGS & DISPLAY_PAL_60)) {
    RESULT = 1;
  }
  return RESULT;
}

#pragma push
#pragma optimization_level 2
#pragma force_active on
// the menu opens
extern "C" void ProgressiveMenuOpened(TimedStartupPrompt *MODEL) {
  PromptOpened();
  {
    f32 TICK = is_50_hz() ? 20.0f : 16.666666f;
    MODEL->TIMEOUT = VIDEO_WAITS / TICK;
  }
  MODEL->ELAPSED = 0;
}
#pragma pop

#pragma force_active on
// the buttons. when the time is over the answer under the cursor counts as picked
extern "C" void ProgressiveMenuInput(TimedStartupPrompt *MODEL, MenuProc *MENU) {
  MenuItemProc *ITEM;

  if (++MODEL->ELAPSED >= MODEL->TIMEOUT) {
    if ((u8)HelpIsOpen(&lbl_8033AD68)) {
      HelpClose(&lbl_8033AD68);
    }
    ITEM = (MenuItemProc *)ProcByNumber(MENU->W.ITEM_INDICES[MENU->W.CURSOR]);
    ITEM->W.MODEL->v9(MENU, ITEM);
    return;
  }
  MenuHandleButtons(MODEL, MENU);
}
#endif
#pragma pop

PORT_C_BEGIN
// it has no sounds at all: for a pick, for yes and no, for its opening and closing, cancel, error and the cursor
s32 ProgressiveMenuSelectSound(void) {
  return 0;
}

s32 ProgressiveMenuYesSound(void) {
  return 0;
}

s32 ProgressiveMenuNoSound(void) {
  return 0;
}

s32 ProgressiveMenuOpenSound(void) {
  return 0;
}

s32 ProgressiveMenuCloseSound(void) {
  return 0;
}

s32 ProgressiveMenuCancelSound(void) {
  return 0;
}

s32 ProgressiveMenuErrorSound(void) {
  return 0;
}

s32 ProgressiveMenuCursorSound(void) {
  return 0;
}
PORT_C_END

#pragma push
#pragma cplusplus on

// the question of the menu
#ifdef __MWERKS__
extern "C" char *PromptGetQuestion(const PromptMenu8013CABC *PROMPT);
#define QUESTION(MODEL) PromptGetQuestion((const PromptMenu8013CABC *)(MODEL))
#else
#define QUESTION(MODEL) MessageGet((MODEL)->TEXT)
#endif

#pragma force_active on
extern "C" {
// draws the window
void ProgressiveMenuDrawWindow(Menu8029BDD0 *MODEL, MenuProc *MENU) {
  GXColor COLOR;

  MODEL->v33(MENU);
  COLOR = PROGRESSIVE_MENU_COLOR;
  ProgressiveDrawWindow(0, 0, MODEL->v18(), MODEL->v19(), &COLOR);
}

// draws the window with the question
void ProgressiveMenuDraw(Menu8029BDD0 *MODEL, MenuProc *MENU) {
  f32 X;
  f32 Y;

  MODEL->v44(MENU);
  if (QUESTION(MODEL) != NULL) {
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(-0.5f);
    Gfx2DStateTexture(0, 0x13);
    Gfx2DStateEnd();
    X = (MODEL->v18() - TextWidth(QUESTION(MODEL), -1, 1.0f)) >> 1;
    Y = (MODEL->v41() - MODEL->v43()) + ((MODEL->v43() - TextLineHeight(-1, 1.0f)) >> 1);
    Gfx2DBeginDraw(6);
    Gfx2DSetTextPosition(X, Y);
    Gfx2DSetShadow(1, 2.0f);
    Gfx2DSetText(QUESTION(MODEL));
    Gfx2DEndDraw();
  }
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(0.5f);
  Gfx2DStateBrightness(0x80);
  Gfx2DStateEnd();
}

// the light goes brighter and darker while the menu takes buttons
static inline void draw_answer_light(MenuProc *MENU, s16 TEXT_WIDTH, s16 ITEM_WIDTH, s16 ROW_HEIGHT) {
  s16 WIDTH;
  s16 Y;
  s16 X;
  u8 ALPHA;
  u8 ACTIVE;

  ACTIVE = 0;
  if (PROC_OF(MENU)->HOLD == 0 && PROC_OF(MENU)->FREEZE == 0) {
    ACTIVE = 1;
  }
  WIDTH = ITEM_WIDTH;
  ALPHA = VIDEO_LIGHT_ALPHA;
  Y = MENU->W.CURSOR_Y + (ROW_HEIGHT >> 1);
  X = MENU->W.CURSOR_X + (TEXT_WIDTH >> 1);
  if (ACTIVE) {
    ALPHA = 51.0f * (0.5f * wave(1500, 1500.0f) + 0.5f) + 25.0f;
  }
  if (ITEM_WIDTH < VIDEO_LIGHT_WIDTH) {
    WIDTH = VIDEO_LIGHT_WIDTH;
  }
  draw_light(X, Y, WIDTH, ALPHA);
}

#pragma use_lmw_stmw on
// draws the cursor, which goes half of the way to its answer in a tick
void ProgressiveMenuDrawCursor(Menu8029BDD0 *MODEL, MenuProc *MENU) {
  s16 Y;
  s16 LINE_HEIGHT;
  s16 TEXT_WIDTH;
  MenuItemProc *ITEM;
  s16 X;
  s16 ROW_HEIGHT;
  s16 ITEM_WIDTH;

  ITEM = (MenuItemProc *)ProcByNumber(MENU->W.ITEM_INDICES[MENU->W.CURSOR]);
  X = ITEM->W.X;
  Y = ITEM->W.Y;
  LINE_HEIGHT = TextLineHeight(-1, 1.0f);
  TEXT_WIDTH = TextWidth(ITEM->W.MODEL->v1(), -1, 1.0f);
  X -= TEXT_WIDTH / 2;
  if (MENU->W.CURSOR_X < 0 || MENU->W.CURSOR_Y < 0) {
    MENU->W.CURSOR_X = X;
    MENU->W.CURSOR_Y = Y;
  } else {
    MENU->W.CURSOR_X = (MENU->W.CURSOR_X + X) / 2;
    MENU->W.CURSOR_Y = (MENU->W.CURSOR_Y + Y) / 2;
  }
  move_depth(-1.0f);
  draw_hand(MENU->W.CURSOR_X, MENU->W.CURSOR_Y + (f32)(0.5f * (f32)(MODEL->v43() - LINE_HEIGHT)));
  if (MODEL->SHOW_PANEL) {
    ITEM_WIDTH = MODEL->v38();
    ROW_HEIGHT = MENU_SIZES(MODEL)->v20();
    move_depth(1.5f);
    draw_answer_light(MENU, TEXT_WIDTH, ITEM_WIDTH, ROW_HEIGHT);
    move_depth(-1.5f);
  }
}
}
#pragma pop

#ifdef __MWERKS__
PORT_C_BEGIN
s32 PromptHelpNop(void);
s16 FrameMenuMarginX(MenuFontNative *MODEL);
s16 FrameMenuMarginY(MenuFontNative *MODEL);
s16 FrameMenuWidth(MenuFontNative *MODEL);
s16 FrameMenuHeight(MenuFontNative *MODEL);
s16 FrameMenuX(MenuFontNative *MODEL);
s16 FrameMenuY(MenuFontNative *MODEL);
s16 FrameMenuOpenTicks(MenuFontNative *MODEL);
s16 FrameMenuCloseTicks(MenuFontNative *MODEL);
f32 FrameMenuDepth(MenuFontNative *MODEL);
s16 FrameMenuShiftX(MenuFontNative *MODEL);
s16 FrameMenuShiftY(MenuFontNative *MODEL);
s32 FrameMenuRowCount(void *MODEL, MenuProc *MENU);
s32 FrameMenuColumnCount(void);
s32 PromptQuestionEnd(void);
s32 PromptAnswersEnd(void);
s32 PromptLineHeight(void);

PORT_SECTION(".data") void *__vt__9V802A59A8[48] = {
  0, 0,
  (void *)MenuTitleDefault, (void *)MenuOpensWithoutCursor, (void *)ProgressiveMenuDraw, (void *)ProgressiveMenuOpened,
  (void *)FrameMenuClosed, (void *)PromptPlaceAnswers, (void *)MenuCancel, (void *)PromptHelpNop,
  (void *)MenuPressZNop, (void *)MenuPressStartNop, (void *)ProgressiveMenuDrawCursor, (void *)PromptMoveCursor,
  (void *)MenuPassLeftRight, (void *)MenuShowCursorOnInput, (void *)ProgressiveMenuInput, (void *)MenuGetItem,
  (void *)FrameMenuMarginX, (void *)FrameMenuMarginY, (void *)FrameMenuWidth, (void *)FrameMenuHeight,
  (void *)PromptRowHeight, (void *)FrameMenuX, (void *)FrameMenuY, (void *)FrameMenuOpenTicks,
  (void *)FrameMenuCloseTicks, (void *)FrameMenuDepth, (void *)ProgressiveMenuOpenSound, (void *)ProgressiveMenuCloseSound,
  (void *)ProgressiveMenuCancelSound, (void *)ProgressiveMenuErrorSound, (void *)ProgressiveMenuSelectSound, (void *)ProgressiveMenuCursorSound,
  (void *)ProgressiveMenuDestroy, (void *)PromptTransform, (void *)FrameMenuShiftX, (void *)FrameMenuShiftY,
  (void *)FrameMenuRowCount, (void *)FrameMenuColumnCount, (void *)PromptAnswerWidth, (void *)ProgressiveMenuYesSound,
  (void *)ProgressiveMenuNoSound, (void *)PromptQuestionEnd, (void *)PromptAnswersEnd, (void *)PromptLineHeight,
  (void *)ProgressiveMenuDrawWindow, 0
};
PORT_C_END
#endif
#pragma force_active off
