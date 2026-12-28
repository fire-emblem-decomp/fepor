// two menus of the bases and their items as c++ classes, see include/game/bases/bases_menu_port.h
#include "m2c/m2c_prelude.h"
#include "game/menu/menu_item_at.h"
#include "game/bases/bases_menu_port.h"
#include "game/system/pad_record.h"
#include "game/menu/help_window_record.h"
#include "game/system/game_flags.h"
#include "game/proto/system_functions.h"
#include "game/proto/Prim2D.h"
#include "game/proto/proc.h"
#include "game/proto/text_draw.h"
#include "game/proto/menu.h"
#include "game/proto/icon_sheet.h"
#include "game/proto/bases_draw.h"
#include "game/proto/help_window.h"
#include "game/proto/text_color_get.h"
#ifdef FEPOR_RUNTIME
#include "game/port_runtime.h"
#endif

Menu8029E310::Menu8029E310() : Menu8029C13C(lbl_8029DE90) {
  X = 0x1a;
  Y = 0;
  WIDTH = 0x94;
  HEIGHT = 0x1c0;
  MARGIN_Y = 0x75;
  SHIFT_X = -2;
  ROW_HEIGHT = 0x28;
  FADE = 0;
}

Menu8029E1CC::Menu8029E1CC() : Menu8029C13C(lbl_8029DE84) {
  X = Y = HEIGHT = 0;
  WIDTH = 0x80;
  MARGIN_X = 2;
  MARGIN_Y = 0xc;
  SHIFT_X = 0x10;
  DEPTH = 0.0f;
}

void Menu8029E310::v33(MenuProc *MENU) {
  const f32 ALPHA = MenuGetOpenShare(MENU);
  const f32 SCALE = Ease(5, 0.0f, 1.0f, ALPHA, 1.0f);
  Gfx2DStateBegin();
  Gfx2DStateTransformAround(v21(), v22(), v25(), 0.0f, 0.0f, SCALE, SCALE, 0.0f);
  Gfx2DStateAlpha(255.990005f * ALPHA);
  Gfx2DStateEnd();
}

void Menu8029E310::v2(MenuProc *MENU) {
  v33(MENU);
  PillarDraw(0, 0, 0x10);
  Gfx2DStateBegin();
  Gfx2DStateBrightness(0x80);
  Gfx2DStateEnd();
}

u8 Menu8029E310::v14(MenuProc *MENU) {
  MenuItemProc *ITEM = menu_item_at(MENU, MENU->W.CURSOR);
  Item8028E4B4 *ENTRY = ITEM->W.MODEL;
  if ((lbl_803753B0 & 0x10) && !(lbl_803753B0 & 0x20)) return ENTRY->v13(MENU, ITEM);
  const u32 PRESS = PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held);
  if ((PRESS & 0x100) && !HelpIsOpen(&lbl_8033AD68)) return ENTRY->v9(MENU, ITEM);
  if (PRESS & 0x200) return v6(MENU, ITEM);
  if (PRESS & 0x400) return ENTRY->v10(MENU, ITEM);
  if (PRESS & 0x800) return v7(MENU, ITEM);
  if (PRESS & 0x10) return ENTRY->v11(MENU, ITEM);
  if ((PRESS & 0x1000) && !HelpIsOpen(&lbl_8033AD68)) return v6(MENU, ITEM);
  return ENTRY->v13(MENU, ITEM);
}

void Item8029C0EC::v17(MenuProc *MENU) {
  const Proc802B0BB8 *P = menu_process(MENU);
  Gfx2DStateBegin();
  Gfx2DStateTexture(nullptr, 0x13);
  Gfx2DStateBrightness(!P->HOLD && !P->FREEZE ? 0x80 : 0x40);
  Gfx2DStateEnd();
}

// the original has two draws, one centres an item's text in its row and one starts it at the row's left edge
static void draw_item(Item8029C0EC *SELF, MenuProc *MENU, MenuItemProc *ITEM, bool CENTRED) {
  Menu8029C13C *MODEL = static_cast<Menu8029C13C *>(MENU->W.MODEL);
  SELF->v17(MENU);
  const s32 ICON = SELF->v5() ? 0x18 : 0;
  const s32 DY = (MODEL->v20() - TextLineHeight(-1, 1.0f)) >> 1;
  const s32 IY = (MODEL->v20() - 0x18) >> 1;
  const s16 W = TextWidth(SELF->v4(ITEM), -1, 1.0f);
  const s16 X = ITEM->W.X + (CENTRED ? (MODEL->v38() - W - ICON) >> 1 : 0);
  const s16 Y = ITEM->W.Y;
  Gfx2DBeginDraw(6);
  Gfx2DSetTextPosition(X + ICON, Y + DY);
  if (ITEM->W.STATE == 2) Gfx2DSetGXColor(*TextColorGet(0));
  else Gfx2DSetShadow(1, 2.0f);
  Gfx2DSetText(SELF->v4(ITEM));
  Gfx2DEndDraw();
  if (SELF->v5()) IconSheetDraw(lbl_802FA7E8, X, Y + IY, SELF->v5());
  Gfx2DStateBegin();
  Gfx2DStateBrightness(0x80);
  Gfx2DStateEnd();
}

void Item8029C0EC::v8(MenuProc *MENU, MenuItemProc *ITEM) {
  draw_item(this, MENU, ITEM, true);
}

void port_item_draw_left(Item8029C0EC *SELF, MenuProc *MENU, MenuItemProc *ITEM) {
  draw_item(SELF, MENU, ITEM, false);
}

void Item8029BF54::v17(MenuProc *) {
  Gfx2DStateBegin();
  Gfx2DStateTexture(nullptr, 0x13);
  Gfx2DStateEnd();
}

void Item8029BF54::v8(MenuProc *MENU, MenuItemProc *ITEM) {
  v17(MENU);
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(-0.2f);
  Gfx2DStateEnd();
  const s32 DX = (0x9a - TextWidth(v4(ITEM), -1, 1.0f)) >> 1;
  const s32 DY = (0x24 - TextLineHeight(-1, 1.0f)) >> 1;
  Gfx2DBeginDraw(6);
  Gfx2DSetTextPosition(ITEM->W.X + DX, ITEM->W.Y + DY);
  if (ITEM->W.STATE == 2) Gfx2DSetGXColor(*TextColorGet(0));
  else {
    if (highlighted()) Gfx2DSetGXColor(*TextColorGet(0x13));
    Gfx2DSetShadow(1, 2.0f);
  }
  Gfx2DSetText(v4(ITEM));
  Gfx2DEndDraw();
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(0.1f);
  Gfx2DStateEnd();
  MenuPlateDraw(ITEM->W.X, ITEM->W.Y, ITEM->W.SELECTED, 0x10);
}

MenuProc *port_open_bases_main(Menu8029C13C *MODEL, Proc802B0BB8 *PARENT) {
  MenuProc *MENU = port_menu_open(MODEL, PARENT, 0);
#ifdef FEPOR_RUNTIME
  fepor_input_anchor_next_poll("fepor: bases menu opened");
#endif
  return MENU;
}
