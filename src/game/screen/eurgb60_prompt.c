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
#include "game/screen/eurgb60_prompt_work.h"
#include "game/screen/eurgb60_message_work.h"
#include "game/system/proc_record.h"
#include "game/map/mind_record.h"
#include "game/game_new.h"
#ifdef FEPOR_RUNTIME
#include "game/port_runtime.h"
#endif
#include "game/system/proc_commands.h"
#include "game/menu/prompt_menu.h"
#include "game/strraw.h"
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
#include "game/proto/tex_db.h"
#include "game/proto/prompt.h"
#include "game/proto/help_window.h"
#include "game/proto/memory_card.h"
#include "game/proto/eurgb60_prompt.h"

PORT_C_BEGIN
// the pictures in window/eurgb60hz.tpl
extern ResFixHdr *EURGB60_PICTURES;
PORT_C_END
#define VIDEO_PICTURES EURGB60_PICTURES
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
  P[25] = "EuRgb60HzProc";
  P[26] = "EuRgb60HzMessageProc";
  P[27] = "MESS_EURGB60HZ_60HZ";
  P[28] = "MESS_EURGB60HZ_50HZ";
  P[29] = "window/eurgb60hz.tpl";
  P[30] = "LOGO";
  P[31] = "MESS_EURGB60HZ_YES";
  P[32] = "MESS_EURGB60HZ_NO";
  P[33] = "MESS_EURGB60HZ_ASK";
  P[34] = "E_Menu";
  P[35] = "#E%s";
  P[36] = "DefaultMenuItem";
  P[37] = "DefaultMenu";
  P[38] = "basic_string::append results in string > max_size";
  P[39] = "basic_string::length error.  Resizing out of range\012";
  P[40] = "Memory allocation failure";
}

// 60 pictures a second, for a television in europe that can do it. "EuRgb60HzProc" asks for it at the start, and
// "EuRgb60HzMessageProc" tells which it is

#ifdef PORT_GAME_SDK
u32 OSGetEuRgb60Mode(void);
void OSSetEuRgb60Mode(u32 ON);
#endif

void EuRgb60MessageClose(EuRgb60HzMessageProc *PROC);
s32 EuRgb60MessageIsWanted(void);
void EuRgb60MessagePreload(void);
void EuRgb60MessageLoad(EuRgb60HzMessageProc *PROC);
void EuRgb60MessagePlace(EuRgb60HzMessageProc *PROC);
void EuRgb60MessageDraw(EuRgb60HzMessageProc *PROC);
void EuRgb60DrawWindow(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, const GXColor *COLOR);
void EuRgb60MessageCome(EuRgb60HzMessageProc *PROC);
void EuRgb60MessageStay(EuRgb60HzMessageProc *PROC);
void EuRgb60MessageGo(EuRgb60HzMessageProc *PROC);
void EuRgb60PromptClose(EuRgb60HzPromptProc *PROC);
s32 EuRgb60PromptIsWanted(void);
void EuRgb60PromptPreload(EuRgb60HzPromptProc *PROC);
void EuRgb60PromptLoad(EuRgb60HzPromptProc *PROC);
void EuRgb60PromptOpen(EuRgb60HzPromptProc *PROC);
void EuRgb60PromptApply(void);
void EuRgb60PromptWaitForMenu(Proc802B0BB8 *PROC);

// whether yes and no were made
extern s8 EURGB60_YES_READY;
extern s8 EURGB60_NO_READY;

#pragma force_active on

// the messages by the language
PORT_SECTION(".data") char *EURGB60_MESSAGE_FILES[7] = {
  "Mess/videomode.m", "Mess/videomode.m", "Mess/d_videomode.m", "Mess/f_videomode.m",
  "Mess/s_videomode.m", "Mess/i_videomode.m", "Mess/videomode.m"
};

#ifdef __MWERKS__
PORT_SECTION(".data") void *EURGB60_ANSWERS[3] = {&EURGB60_YES, &EURGB60_NO, 0};
#endif

PORT_SECTION(".data") ProcWord EURGB60_PROMPT_SCRIPT[21] = {
  0x00002003, (ProcWord)"EuRgb60HzProc",
  0x0000100A,
  0x00002004, (ProcWord)&EuRgb60PromptClose,
  0x00012011, (ProcWord)&EuRgb60PromptIsWanted,
  0x0000200F, (ProcWord)&EuRgb60PromptPreload,
  0x0000201A, (ProcWord)&EuRgb60PromptLoad,
  0x00001001,
  0x0000200F, (ProcWord)&EuRgb60PromptOpen,
  0x0000200F, (ProcWord)&EuRgb60PromptApply,
  0x00001023,
  0x0000201A, (ProcWord)&EuRgb60PromptWaitForMenu,
  0x00011001,
  0x00000000
};

PORT_SECTION(".data") ProcWord EURGB60_MESSAGE_SCRIPT[26] = {
  0x00002003, (ProcWord)"EuRgb60HzMessageProc",
  0x0000100A,
  0x00002004, (ProcWord)&EuRgb60MessageClose,
  0x00012011, (ProcWord)&EuRgb60MessageIsWanted,
  0x0000200F, (ProcWord)&EuRgb60MessagePreload,
  0x0000201A, (ProcWord)&EuRgb60MessageLoad,
  0x0000200F, (ProcWord)&EuRgb60MessagePlace,
  0x00002005, (ProcWord)&EuRgb60MessageDraw,
  0x0000200F, (ProcWord)&EuRgb60MessageCome,
  0x0000100B,
  0x0000200F, (ProcWord)&EuRgb60MessageStay,
  0x0000100B,
  0x0000200F, (ProcWord)&EuRgb60MessageGo,
  0x0000100B,
  0x00011001,
  0x00000000
};

// the background of the menu and of the message
PORT_SECTION(".sdata2") const GXColor EURGB60_MENU_COLOR = {0x1A, 0x1E, 0x28, 0xE6};
PORT_SECTION(".sdata2") const GXColor EURGB60_MESSAGE_COLOR = {0x1A, 0x1E, 0x28, 0xCC};

s32 EuRgb60MessageIsOpen(void) {
  return ProcFind(EURGB60_MESSAGE_SCRIPT) != 0;
}

static inline EuRgb60HzMessageProc *start_message(void) {
  EuRgb60HzMessageProc *PROC = PROC_VIEW_OF(EuRgb60HzMessageProc, ProcStart(EURGB60_MESSAGE_SCRIPT, (Proc802B0BB8 *)PROC_PRIORITY_DEFAULT));

  if (PROC != NULL) {
    PROC->W.MODULE = NULL;
  }
  return PROC;
}

// tells which mode it is, but not after a reset
void *EuRgb60MessageStart(void) {
  EuRgb60HzMessageProc *PROC;

  if (lbl_80376554 & DISPLAY_DONT_ASK) {
    return NULL;
  }
  if (lbl_80376554 & DISPLAY_60_HZ) {
    PROC = start_message();
    PROC->W.MESSAGE = "MESS_EURGB60HZ_60HZ";
    return PROC;
  }
  PROC = start_message();
  PROC->W.MESSAGE = "MESS_EURGB60HZ_50HZ";
  return PROC;
}

void EuRgb60MessageClose(EuRgb60HzMessageProc *PROC) {
  if (EURGB60_PICTURES != NULL) {
    TexturesReleaseSlot(&EURGB60_PICTURES);
  }
  if (PROC->W.MODULE != NULL) {
    ModuleRelease(PROC->W.MODULE);
    PROC->W.MODULE = NULL;
  }
}

s32 EuRgb60MessageIsWanted(void) {
  return !(lbl_80376554 & DISPLAY_DONT_ASK);
}

void EuRgb60MessagePreload(void) {
  CachePreloadWithFlags("window/eurgb60hz.tpl", 0);
  CachePreloadWithFlags(EURGB60_MESSAGE_FILES[(u8)ConsoleGetLanguage()], 0);
}

#pragma push
#pragma opt_common_subs off
// waits for the files
void EuRgb60MessageLoad(EuRgb60HzMessageProc *PROC) {
  if (!CacheIsReady("window/eurgb60hz.tpl") || !CacheIsReady(EURGB60_MESSAGE_FILES[(u8)ConsoleGetLanguage()])) {
    return;
  }
  if (EURGB60_PICTURES == NULL) {
    TexturesLoadSlot(&EURGB60_PICTURES, "window/eurgb60hz.tpl");
  }
  PROC->W.MODULE = (Hdr80375060 *)ModuleLoad(EURGB60_MESSAGE_FILES[(u8)ConsoleGetLanguage()]);
  ProcWake(PROC_OF(PROC));
}
#pragma pop

// a window around the text in the middle of the screen
void EuRgb60MessagePlace(EuRgb60HzMessageProc *PROC) {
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
static inline f32 opening(EuRgb60HzMessageProc *PROC) {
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

void EuRgb60MessageDraw(EuRgb60HzMessageProc *PROC) {
  GXColor COLOR;
  f32 SCALE;

  SCALE = Ease(EASE_OUT_3, 0.0f, 1.0f, opening(PROC), 1.0f);
  Gfx2DStateBegin();
  Gfx2DStateTransformAround(PROC->W.X, PROC->W.Y, PROC->W.DEPTH, PROC->W.WIDTH >> 1, PROC->W.HEIGHT >> 1, SCALE, SCALE, 0.0f);
  Gfx2DStateAlpha(255.99f * opening(PROC));
  Gfx2DStateBrightness(0x80);
  Gfx2DStateEnd();
  COLOR = EURGB60_MESSAGE_COLOR;
  EuRgb60DrawWindow(0, 0, PROC->W.WIDTH, PROC->W.HEIGHT, &COLOR);
  move_depth(-0.1f);
  use_text();
  TextQueueStyled(16, 32, TEXT_WHITE, 1, 0, MessageGet(PROC->W.MESSAGE), 1.0f, 0.0f);
  move_depth(0.1f);
}

#pragma push
#pragma use_lmw_stmw on
#pragma always_inline on
void EuRgb60DrawWindow(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, const GXColor *COLOR) {
  draw_video_window(X, Y, WIDTH, HEIGHT, COLOR);
}
#pragma pop

void EuRgb60MessageCome(EuRgb60HzMessageProc *PROC) {
  PROC->W.PHASE = VIDEO_MESSAGE_COMES;
  PROC_OF(PROC)->TIMER = VIDEO_FADE - 1;
}

void EuRgb60MessageStay(EuRgb60HzMessageProc *PROC) {
  PROC->W.PHASE = VIDEO_MESSAGE_STAYS;
  PROC_OF(PROC)->TIMER = VIDEO_STAYS;
}

void EuRgb60MessageGo(EuRgb60HzMessageProc *PROC) {
  PROC->W.PHASE = VIDEO_MESSAGE_GOES;
  PROC_OF(PROC)->TIMER = VIDEO_FADE - 1;
#ifdef FEPOR_RUNTIME
  fepor_input_anchor_next_poll("fepor: input boot");
#endif
}

s32 EuRgb60PromptIsOpen(void) {
  return ProcFind(EURGB60_PROMPT_SCRIPT) != 0;
}

void *EuRgb60PromptStart(void) {
  EuRgb60HzPromptProc *PROC = PROC_VIEW_OF(EuRgb60HzPromptProc, ProcStart(EURGB60_PROMPT_SCRIPT, (Proc802B0BB8 *)PROC_PRIORITY_DEFAULT));

  if (PROC != NULL) {
    PROC->W.MODULE = 0;
    PROC->W.PREVIOUS_HEAP = 0;
    PROC->W.LOGO_HEAP = 0;
  }
  PROC->W.PREVIOUS_HEAP = (s32)ArenaGetHeap();
  PROC->W.LOGO_HEAP = (s32)(sptr)ArenaFindHeap("LOGO");
  return PROC;
}

void EuRgb60PromptClose(EuRgb60HzPromptProc *PROC) {
  if (EURGB60_PICTURES != NULL) {
    TexturesReleaseSlot(&EURGB60_PICTURES);
  }
  if (PROC->W.MODULE != NULL) {
    ModuleRelease(PROC->W.MODULE);
    PROC->W.MODULE = NULL;
  }
}

s32 EuRgb60PromptIsWanted(void) {
  return !(lbl_80376554 & DISPLAY_DONT_ASK);
}

void EuRgb60PromptPreload(EuRgb60HzPromptProc *PROC) {
  stop_threads();
  CacheSetHeap(PROC->W.LOGO_HEAP);
  CachePreloadWithFlags("window/eurgb60hz.tpl", 0);
  CachePreloadWithFlags(EURGB60_MESSAGE_FILES[(u8)ConsoleGetLanguage()], 0);
  CacheSetHeap(PROC->W.PREVIOUS_HEAP);
  let_threads_go();
}

#pragma push
#pragma opt_common_subs off
void EuRgb60PromptLoad(EuRgb60HzPromptProc *PROC) {
  if (!CacheIsReady("window/eurgb60hz.tpl") || !CacheIsReady(EURGB60_MESSAGE_FILES[(u8)ConsoleGetLanguage()])) {
    return;
  }
  if (EURGB60_PICTURES == NULL) {
    TexturesLoadSlot(&EURGB60_PICTURES, "window/eurgb60hz.tpl");
  }
  PROC->W.MODULE = (Hdr80375060 *)ModuleLoad(EURGB60_MESSAGE_FILES[(u8)ConsoleGetLanguage()]);
  ProcWake(PROC_OF(PROC));
}
#pragma pop
PORT_C_END

#pragma push
#pragma cplusplus on
#include "game/screen/startup_prompt.h"

extern "C" {
void EuRgb60MenuDrawWindow(Menu8029BDD0 *MODEL, MenuProc *MENU);
void EuRgb60MenuDraw(Menu8029BDD0 *MODEL, MenuProc *MENU);
void EuRgb60MenuDrawCursor(Menu8029BDD0 *MODEL, MenuProc *MENU);
}

static inline bool is_50_hz_now(void) {
  return !OSGetEuRgb60Mode();
}

#ifdef __MWERKS__
#include "game/menu/framed_menu_classes.h"

extern "C" {
void PromptAnswerConstructNo(Prompt80339EF0 *ANSWER);
void PromptAnswerConstructYes(Prompt80339EF0 *ANSWER);
void *MenuOpen(void *MODEL, Proc802B0BB8 *PARENT, u8 LAYER);
}

// the menu, a TimedStartupPrompt
struct V802A5B9C : V8029BDD0 {
  virtual ~V802A5B9C();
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

  V802A5B9C() : V8029BDD0((sptr)&EURGB60_ANSWERS) {
    fC = 448;
    fE = 200;
    f8 = (608 - V18()) >> 1;
    fA = (448 - V19()) >> 1;
    f24 = 1;
  }
};

#pragma force_active on
// opens the menu with the question, the cursor on what the console is set to
extern "C" void EuRgb60PromptOpen(EuRgb60HzPromptProc *PROC) {
  V802A5B9C *MODEL;
  MenuProc *MENU;
  bool CURSOR;

  if (EURGB60_YES_READY == 0) {
    PromptAnswerConstructYes(&EURGB60_YES);
    EURGB60_YES_READY = 1;
  }
  if (EURGB60_NO_READY == 0) {
    PromptAnswerConstructNo(&EURGB60_NO);
    EURGB60_NO_READY = 1;
  }
  EURGB60_YES.TEXT = "MESS_EURGB60HZ_YES";
  EURGB60_YES.COLOR = TEXT_WHITE;
  EURGB60_YES.FLAGS |= (u8)PROMPT_TEXT_SHADOW;
  EURGB60_NO.TEXT = "MESS_EURGB60HZ_NO";
  EURGB60_NO.COLOR = TEXT_WHITE;
  EURGB60_NO.FLAGS |= (u8)PROMPT_TEXT_SHADOW;
  stop_threads();
  ArenaUseHeap((sptr)PROC->W.LOGO_HEAP);
  MODEL = new V802A5B9C;
  ArenaUseHeap((sptr)PROC->W.PREVIOUS_HEAP);
  let_threads_go();
  MODEL->f20 = (sptr)"MESS_EURGB60HZ_ASK";
  MENU = (MenuProc *)MenuOpen(MODEL, PROC_OF(PROC), 0);
  CURSOR = is_50_hz_now();
  MENU->W.CURSOR = CURSOR;
  MENU->W.PREVIOUS_CURSOR = CURSOR;
}
#else
class Menu802A5B9C : public TimedStartupPrompt {
public:
  Menu802A5B9C(Item8028E4B4 *const *ITEMS) : TimedStartupPrompt(ITEMS, "MESS_EURGB60HZ_ASK", 448, 200) {}
  void v2(MenuProc *MENU) MENU_OVERRIDE { EuRgb60MenuDraw(this, MENU); }
  void v10(MenuProc *MENU) MENU_OVERRIDE { EuRgb60MenuDrawCursor(this, MENU); }
  void v44(MenuProc *MENU) MENU_OVERRIDE { EuRgb60MenuDrawWindow(this, MENU); }
  s16 v42() MENU_OVERRIDE { return 184; }
  s32 v6(MenuProc *, MenuItemProc *) MENU_OVERRIDE { return 0; }
};

extern "C" void EuRgb60PromptOpen(EuRgb60HzPromptProc *PROC) {
  static Item8029BEF0 YES("MESS_EURGB60HZ_YES", TEXT_WHITE, PROMPT_TEXT_SHADOW);
  static Item8029BE8C NO("MESS_EURGB60HZ_NO", TEXT_WHITE, PROMPT_TEXT_SHADOW);
  static Item8028E4B4 *const ITEMS[] = {&YES, &NO, NULL};

  stop_threads();
  ArenaUseHeap((sptr)PROC->W.LOGO_HEAP);
  Menu802A5B9C *MODEL = new Menu802A5B9C(ITEMS);
  ArenaUseHeap((sptr)PROC->W.PREVIOUS_HEAP);
  let_threads_go();
  MenuProc *MENU = port_menu_open(MODEL, process_of(PROC), 0);
  MENU->W.CURSOR = MENU->W.PREVIOUS_CURSOR = is_50_hz_now();
}
#endif
#pragma pop

PORT_C_BEGIN
void *EuRgb60MenuDestroy(void *MODEL, s16 FREE);

void EuRgb60PromptApply(void) {
  switch (lbl_802F99A8.MODE) {
  case PROMPT_YES:
    lbl_80376554 |= DISPLAY_60_HZ;
    OSSetEuRgb60Mode(1);
    break;
  case PROMPT_NO:
    lbl_80376554 &= ~DISPLAY_60_HZ;
    OSSetEuRgb60Mode(0);
    break;
  }
}

// waits until the menu is gone
void EuRgb60PromptWaitForMenu(Proc802B0BB8 *PROC) {
  if (ProcFindByName("E_Menu") == 0) {
    ProcWake(PROC);
  }
}

// the slots of the menu. most are those of the other prompts

#ifdef __MWERKS__
void __dl__FPv(void *OBJECT);

// the destructor: one class after the other, and the memory with FREE above 0
void *EuRgb60MenuDestroy(void *MODEL, s16 FREE) {
  if (MODEL != NULL) {
    ((MenuFontNative *)MODEL)->DISPATCH = &__vt__9V802A5B9C;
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
extern "C" void EuRgb60MenuOpened(TimedStartupPrompt *MODEL) {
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
extern "C" void EuRgb60MenuInput(TimedStartupPrompt *MODEL, MenuProc *MENU) {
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
// the lower end of the answers
s32 EuRgb60MenuAnswersBottom(void) {
  return 184;
}

// b does nothing
s32 EuRgb60MenuCancel(void) {
  return 0;
}

// it has no sounds at all: for a pick, for yes and no, for its opening and closing, cancel, error and the cursor
s32 EuRgb60MenuSelectSound(void) {
  return 0;
}

s32 EuRgb60MenuYesSound(void) {
  return 0;
}

s32 EuRgb60MenuNoSound(void) {
  return 0;
}

s32 EuRgb60MenuOpenSound(void) {
  return 0;
}

s32 EuRgb60MenuCloseSound(void) {
  return 0;
}

s32 EuRgb60MenuCancelSound(void) {
  return 0;
}

s32 EuRgb60MenuErrorSound(void) {
  return 0;
}

s32 EuRgb60MenuCursorSound(void) {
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
void EuRgb60MenuDrawWindow(Menu8029BDD0 *MODEL, MenuProc *MENU) {
  GXColor COLOR;

  MODEL->v33(MENU);
  COLOR = EURGB60_MENU_COLOR;
  EuRgb60DrawWindow(0, 0, MODEL->v18(), MODEL->v19(), &COLOR);
}

#ifdef __MWERKS__
#include "game/proto/str_chars.h"

char *FontNextLetter(char *TEXT);

struct Str {
  u32 SIZE, CAPACITY;
  char *DATA;

  Str() : CAPACITY(0), SIZE(0), DATA(0) { CAPACITY = 0; }
  ~Str();
};
#endif

// draws the window with the question, which has several lines
#pragma push
#pragma opt_loop_invariants off
void EuRgb60MenuDraw(Menu8029BDD0 *MODEL, MenuProc *MENU) {
#ifdef __MWERKS__
  f32 Y;
  f32 X;
  char *TEXT;
  char *NEXT;
  u8 DONE;

  MODEL->v44(MENU);
  if (QUESTION(MODEL) != NULL) {
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(-0.5f);
    Gfx2DStateTexture(0, 0x13);
    Gfx2DStateEnd();
    Y = 16.0f;
    TEXT = QUESTION(MODEL);
    X = 24.0f;
    for (;; TEXT++) {
      Str LINE;
      DONE = 0;
      while (!DONE) {
        switch (*TEXT) {
        case '\n':
        case 0:
          StrAppendFill((StrBytes *)&LINE, 1, 0);
          DONE = 1;
          break;
        default:
          NEXT = FontNextLetter(TEXT);
          while (TEXT != NEXT) {
            StrAppendFill((StrBytes *)&LINE, 1, (s8)*(u8 *)TEXT);
            TEXT++;
          }
          break;
        }
      }
      TextQueue(X, Y, TEXT_WHITE, "#E%s", StrChars(&LINE));
      if (*TEXT == '\n') {
        Y += TextLineHeight(-1, 1.0f);
        continue;
      }
      if (*TEXT == 0) {
        break;
      }
    }
  }
#else
  MODEL->v44(MENU);
  if (const char *LINE = QUESTION(MODEL)) {
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(-0.5f);
    Gfx2DStateTexture(0, 0x13);
    Gfx2DStateEnd();
    s16 Y = 16.0f;
    for (;;) {
      const char *END = LINE;
      while (*END && *END != '\n') ++END;
      TextQueue(24.0f, Y, TEXT_WHITE, "#E%.*s", (int)(END - LINE), LINE);
      if (!*END) break;
      Y += TextLineHeight(-1, 1.0f);
      LINE = END + 1;
    }
  }
#endif
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(0.5f);
  Gfx2DStateBrightness(0x80);
  Gfx2DStateEnd();
}
#pragma pop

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
void EuRgb60MenuDrawCursor(Menu8029BDD0 *MODEL, MenuProc *MENU) {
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
s32 PromptLineHeight(void);

PORT_SECTION(".data") void *__vt__9V802A5B9C[47] = {
  0, 0,
  (void *)MenuTitleDefault, (void *)MenuOpensWithoutCursor, (void *)EuRgb60MenuDraw, (void *)EuRgb60MenuOpened,
  (void *)FrameMenuClosed, (void *)PromptPlaceAnswers, (void *)EuRgb60MenuCancel, (void *)PromptHelpNop,
  (void *)MenuPressZNop, (void *)MenuPressStartNop, (void *)EuRgb60MenuDrawCursor, (void *)PromptMoveCursor,
  (void *)MenuPassLeftRight, (void *)MenuShowCursorOnInput, (void *)EuRgb60MenuInput, (void *)MenuGetItem,
  (void *)FrameMenuMarginX, (void *)FrameMenuMarginY, (void *)FrameMenuWidth, (void *)FrameMenuHeight,
  (void *)PromptRowHeight, (void *)FrameMenuX, (void *)FrameMenuY, (void *)FrameMenuOpenTicks,
  (void *)FrameMenuCloseTicks, (void *)FrameMenuDepth, (void *)EuRgb60MenuOpenSound, (void *)EuRgb60MenuCloseSound,
  (void *)EuRgb60MenuCancelSound, (void *)EuRgb60MenuErrorSound, (void *)EuRgb60MenuSelectSound, (void *)EuRgb60MenuCursorSound,
  (void *)EuRgb60MenuDestroy, (void *)PromptTransform, (void *)FrameMenuShiftX, (void *)FrameMenuShiftY,
  (void *)FrameMenuRowCount, (void *)FrameMenuColumnCount, (void *)PromptAnswerWidth, (void *)EuRgb60MenuYesSound,
  (void *)EuRgb60MenuNoSound, (void *)PromptQuestionEnd, (void *)EuRgb60MenuAnswersBottom, (void *)PromptLineHeight,
  (void *)EuRgb60MenuDrawWindow
};
PORT_C_END
#endif
#pragma force_active off
