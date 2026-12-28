// the yes or no prompts as c++ classes: the one at start up and the ones built like it
#include "m2c/m2c_prelude.h"
#include "game/port_dc1.h"
#include "game/menu/menu_item_at.h"
#include "game/screen/startup_prompt.h"
#include "game/system/pad_record.h"
#include "game/map/mind_record.h"
#include "game/menu/help_window_record.h"
#include "game/system/game_flags.h"
#include "game/gfx/display_flags.h"
#include "game/proto/system_functions.h"
#include "game/proto/text_functions.h"
#include "game/proto/Prim2D.h"
#include "game/proto/proc.h"
#include "game/proto/text_draw.h"
#include "game/proto/menu.h"
#include "game/proto/menu_frames.h"
#include "game/proto/prompt.h"
#include "game/proto/sound_manager.h"
#include "game/proto/bases_draw.h"
#include "game/proto/help_window.h"
#include "game/proto/text_color_get.h"
#ifdef FEPOR_RUNTIME
#include "game/port_runtime.h"
#endif

PORT_C_BEGIN
u8 *PromptCursorSound(void);
u8 *PromptNoSound(void);
u8 *PromptYesSound(void);
u8 *PromptSmallSelectSound(void);
u8 *PromptOpenSound(void);
u8 *PromptCloseSound(void);
PORT_C_END

Menu8029BDD0::Menu8029BDD0(Item8028E4B4 *const *ITEMS, const char *MESSAGE)
    : Menu8029C13C(ITEMS), TEXT(MESSAGE), SHOW_PANEL(0) {}

char *Item8029BBF4::v1() { return MessageGet(TEXT); }

void Item8029BBF4::v8(MenuProc *MENU, MenuItemProc *ITEM) {
  const s16 X = ITEM->W.X - TextWidth(v1(), -1, 1.0f) / 2;
  const s16 HEIGHT = static_cast<Menu8029BDD0 *>(MENU->W.MODEL)->v43();
  const s16 Y = ITEM->W.Y + (HEIGHT - TextHeight(v1(), -1, 1.0f)) / 2;
  Gfx2DStateBegin();
  Gfx2DStateTexture(nullptr, 0x13);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(6);
  Gfx2DSetTextPosition(X, Y);
  Gfx2DSetGXColor(*TextColorGet(COLOR));
  if (FLAGS & 1) Gfx2DSetShadow(1, 2.0f);
  else if (FLAGS & 2) Gfx2DSetOutline(1, 1.0f);
  Gfx2DSetText(v1());
  Gfx2DEndDraw();
}

s32 Item8029BEF0::v9(MenuProc *MENU, MenuItemProc *) {
  lbl_802F99A8.MODE = 0x81;
  if (char *SOUND = static_cast<Menu8029BDD0 *>(MENU->W.MODEL)->v39()) SFXPlay(SOUND, 100);
  return 5;
}

s32 Item8029BE8C::v9(MenuProc *MENU, MenuItemProc *) {
  lbl_802F99A8.MODE = 0x80;
  if (char *SOUND = static_cast<Menu8029BDD0 *>(MENU->W.MODEL)->v40()) SFXPlay(SOUND, 100);
  return 1;
}

char *Menu8029BDD0::v26() { return reinterpret_cast<char *>(PromptOpenSound()); }
char *Menu8029BDD0::v27() { return reinterpret_cast<char *>(PromptCloseSound()); }
char *Menu8029BDD0::v31() { return reinterpret_cast<char *>(PromptCursorSound()); }
char *Menu8029BDD0::v39() { return reinterpret_cast<char *>(PromptYesSound()); }
char *Menu8029BDD0::v40() { return reinterpret_cast<char *>(PromptNoSound()); }

void Menu8029BDD0::v3(MenuProc *) { PromptOpened(); }

void Menu8029BDD0::v5(MenuProc *MENU) {
  for (s32 i = 0; i < MENU->W.ITEM_COUNT; ++i) {
    MenuItemProc *ITEM = menu_item_at(MENU, i);
    ITEM->W.X = (i + 1) * (v18() / (MENU->W.ITEM_COUNT + 1)) + v16();
    ITEM->W.Y = v42() - v43();
  }
}

void Menu8029BDD0::v11(MenuProc *MENU) {
  if ((lbl_803753B0 & 0x10) && !(lbl_803753B0 & 0x20)) return;
  MenuWork &WORK = MENU->W;
  const u32 PRESS = PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held);
  WORK.PREVIOUS_CURSOR = WORK.CURSOR;
  if (WORK.CURSOR != 0 && (PRESS & 0x01000001)) --WORK.CURSOR;
  if (WORK.CURSOR != WORK.ITEM_COUNT - 1 && (PRESS & 0x02000002)) ++WORK.CURSOR;
  if (WORK.CURSOR == WORK.PREVIOUS_CURSOR) return;
  MenuItemProc *ITEM = menu_item_at(MENU, WORK.CURSOR);
  if (HelpIsOpen(&lbl_8033AD68)) {
    if (char *HELP = ITEM->W.MODEL->v2()) {
      HelpGoToText(&lbl_8033AD68, reinterpret_cast<u8 *>(HELP),
                  WORK.X + ITEM->W.X, WORK.Y + ITEM->W.Y);
    }
  }
  MenuItemProc *PREVIOUS = menu_item_at(MENU, WORK.PREVIOUS_CURSOR);
  PREVIOUS->W.MODEL->v15(MENU, PREVIOUS);
  ITEM->W.MODEL->v14(MENU, ITEM);
  if (char *SOUND = v31()) SFXPlay(SOUND, 100);
}

void Menu8029BDD0::v10(MenuProc *MENU) {
  MenuItemProc *ITEM = menu_item_at(MENU, MENU->W.CURSOR);
  const s16 H = TextLineHeight(-1, 1.0f);
  const s16 W = TextWidth(ITEM->W.MODEL->v1(), -1, 1.0f);
  const s16 X = ITEM->W.X - W / 2;
  const s16 Y = ITEM->W.Y;
  if (MENU->W.CURSOR_X < 0 || MENU->W.CURSOR_Y < 0) {
    MENU->W.CURSOR_X = X;
    MENU->W.CURSOR_Y = Y;
  } else {
    MENU->W.CURSOR_X = (MENU->W.CURSOR_X + X) / 2;
    MENU->W.CURSOR_Y = (MENU->W.CURSOR_Y + Y) / 2;
  }
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(-1.0f);
  Gfx2DStateEnd();
  DrawMovingHand(MENU->W.CURSOR_X, MENU->W.CURSOR_Y + 0.5f * (v43() - H), 1);
  if (SHOW_PANEL) {
    const Proc802B0BB8 *PROCESS = menu_process(MENU);
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(1.5f);
    Gfx2DStateEnd();
    DrawMenuGlow(MENU->W.CURSOR_X + (W >> 1), MENU->W.CURSOR_Y + (v20() >> 1), v38(),
                0x18, 0x19, 0x4C, !PROCESS->HOLD && !PROCESS->FREEZE);
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(-1.5f);
    Gfx2DStateEnd();
  }
}

void Menu8029BDD0::v33(MenuProc *MENU) {
  const f32 ALPHA = MenuGetOpenShare(MENU);
  const f32 SCALE = Ease(5, 0.0f, 1.0f, ALPHA, 1.0f);
  const Proc802B0BB8 *PROCESS = menu_process(MENU);
  Gfx2DStateBegin();
  Gfx2DStateTransformAround(v21(), v22(), v25(), v18() / 2, v19() / 2, SCALE, SCALE, 0.0f);
  Gfx2DStateAlpha(255.990005f * ALPHA);
  Gfx2DStateBrightness(!PROCESS->HOLD && !PROCESS->FREEZE ? 0x80 : 0x40);
  Gfx2DStateEnd();
}

void Menu8029BDD0::v44(MenuProc *MENU) {
  v33(MENU);
  LargePromptDraw(0, 0, 0x10);
}

void Menu8029BDD0::v2(MenuProc *MENU) {
  v44(MENU);
  static char EMPTY[] = "";
  char *LINE = TEXT ? MessageGet(TEXT) : EMPTY;
  if (LINE) {
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(-1.0f);
    Gfx2DStateTexture(nullptr, 0x13);
    Gfx2DStateEnd();
    const s16 X = v18() / 2 - TextWidth(LINE, -1, 1.0f) / 2;
    const s16 Y = v41() - v43() + (v43() - TextLineHeight(-1, 1.0f)) / 2;
    Gfx2DBeginDraw(6);
    Gfx2DSetTextPosition(X, Y);
    Gfx2DSetColor(0, 0, 0, 0xff);
    Gfx2DSetText(LINE);
    Gfx2DEndDraw();
  }
  Gfx2DStateBegin();
  Gfx2DStateBrightness(0x80);
  Gfx2DStateEnd();
}

void port_open_exit_prompt(Proc802B0BB8 *PARENT, const char *MESSAGE, const char *ANCHOR) {
  static Item8029BEF0 YES("M_ASK_Y", 2, 0);
  static Item8029BE8C NO("M_ASK_N", 2, 0);
  static Item8028E4B4 *const ITEMS[] = {&YES, &NO, nullptr};
  Menu8029BDD0 *MODEL = new Menu8029BDD0(ITEMS, MESSAGE);
  MODEL->SHOW_PANEL = 1;
  port_menu_open(MODEL, PARENT, 0);
#ifdef FEPOR_RUNTIME
  fepor_input_anchor_next_poll(ANCHOR);
#endif
}

class Menu8029BD14 : public Menu8029BDD0 {
public:
  Menu8029BD14(Item8028E4B4 *const *ITEMS) : Menu8029BDD0(ITEMS, nullptr) {
    HEIGHT = 0x20;
    Y = 0xf0;
    SHOW_PANEL = 1;
  }
  char *v26() override { return nullptr; }
  char *v27() override { return nullptr; }
  char *v30() override { return reinterpret_cast<char *>(PromptSmallSelectSound()); }
  s16 v41() override { return 0x1c; }
  s16 v42() override { return 0x1c; }
  void v2(MenuProc *MENU) override {
    v33(MENU);
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(-1.0f);
    Gfx2DStateBrightness(0x80);
    Gfx2DStateEnd();
  }
};

void port_open_sized_prompt(Proc802B0BB8 *PARENT, const char *ACCEPT, const char *DENY,
    s16 X, s16 Y, s16 WIDTH, u8 COLOR, u8 FLAGS) {
  static Item8029BEF0 YES(nullptr, 1, 1);
  static Item8029BE8C NO(nullptr, 1, 1);
  static Item8028E4B4 *const ITEMS[] = {&YES, &NO, nullptr};
  YES.TEXT = ACCEPT ? ACCEPT : "M_ASK_Y";
  NO.TEXT = DENY ? DENY : "M_ASK_N";
  YES.COLOR = NO.COLOR = COLOR;
  YES.FLAGS = NO.FLAGS = FLAGS;
  port_dc1_prompt_effects = FLAGS & 3;
  auto *MODEL = new Menu8029BD14(ITEMS);
  MODEL->X = X;
  MODEL->Y = Y;
  MODEL->WIDTH = WIDTH;
  MODEL->HEIGHT = 0x1C;
  MODEL->DEPTH = 50.0f;
  port_menu_open(MODEL, PARENT, 0);
}

void port_open_positioned_prompt(Proc802B0BB8 *PARENT, const char *ACCEPT, const char *DENY,
    s16 X, s16 Y, u8 COLOR, u8 FLAGS) {
  port_open_sized_prompt(PARENT, ACCEPT, DENY, X, Y, 0xC8, COLOR, FLAGS);
}

// the item drop confirm prompt (vtable 8029BC58) has its own button row offsets and frame texture
class Menu8029BC58 : public Menu8029BDD0 {
public:
  Menu8029BC58(Item8028E4B4 *const *ITEMS, const char *MESSAGE) : Menu8029BDD0(ITEMS, MESSAGE) {}
  s16 v41() override { return 0x38; }
  s16 v42() override { return 0x62; }
  void v44(MenuProc *MENU) override {
    v33(MENU);
    SmallPromptDraw(0, 0, 0x10);
  }
};

void port_open_confirm_prompt(Proc802B0BB8 *PARENT, const char *MESSAGE, s16 X, s16 Y, s16 WIDTH, s16 HEIGHT) {
  static Item8029BEF0 YES("M_ASK_Y", 2, 0);
  static Item8029BE8C NO("M_ASK_N", 2, 0);
  static Item8028E4B4 *const ITEMS[] = {&YES, &NO, nullptr};
  Menu8029BDD0 *MODEL = new Menu8029BC58(ITEMS, MESSAGE);
  MODEL->SHOW_PANEL = 1;
  MODEL->X = X;
  MODEL->Y = Y;
  MODEL->WIDTH = WIDTH;
  MODEL->HEIGHT = HEIGHT;
  port_menu_open(MODEL, PARENT, 0);
}

void port_open_shop_prompt(Proc802B0BB8 *PARENT, const char *ACCEPT, const char *DENY) {
  port_open_positioned_prompt(PARENT, ACCEPT, DENY, 0x178, 0x3C, 1, 1);
}

void port_tutorial_choices_start(Proc802B0BB8 *PARENT) {
  static Item8029BEF0 YES("MT_NEED", 2, 0);
  static Item8029BE8C NO("MT_NNEED", 2, 0);
  static Item8028E4B4 *const ITEMS[] = {&YES, &NO, nullptr};
  port_menu_open(new Menu8029BD14(ITEMS), PARENT, 0);
}

TimedStartupPrompt::TimedStartupPrompt(Item8028E4B4 *const *ITEMS, const char *MESSAGE, s16 W, s16 H)
    : Menu8029BDD0(ITEMS, MESSAGE), ELAPSED(0), TIMEOUT(0) {
  WIDTH = W;
  HEIGHT = H;
  X = (0x260 - v18()) >> 1;
  Y = (0x1c0 - v19()) >> 1;
  SHOW_PANEL = 1;
}

void TimedStartupPrompt::v3(MenuProc *MENU) {
  Menu8029BDD0::v3(MENU);
  const u32 FLAGS = lbl_80376554;
  const f32 TICK_MS = (FLAGS & 0x60000) && !(FLAGS & 0x40000) ? 20.0f : (1000.0f / 60.0f);
  TIMEOUT = static_cast<u32>(10000.0f / TICK_MS);
  ELAPSED = 0;
}

u8 TimedStartupPrompt::v14(MenuProc *MENU) {
  if (++ELAPSED < TIMEOUT) return Menu8028E500::v14(MENU);
  if (HelpIsOpen(&lbl_8033AD68)) HelpClose(&lbl_8033AD68);
  MenuItemProc *ITEM = menu_item_at(MENU, MENU->W.CURSOR);
  return ITEM->W.MODEL->v9(MENU, ITEM);
}
