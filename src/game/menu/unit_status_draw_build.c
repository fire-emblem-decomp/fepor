#include "m2c/m2c_prelude.h"
#include "game/menu/unit_window_draw.h"
#include "game/menu/unit_status_display.h"
#include "game/menu/unit_status_strings.h"
#include "game/proto/text_functions.h"
#include "game/proto/menu_functions.h"
#include "game/proto/unit_get_build.h"
#include "game/proto/attribute_get_icon.h"
#include "game/unit/class_attribute.h"
#include "game/gfx/icon_sheet_class.h"
#ifdef __MWERKS__
void IconSheetDraw(IconSheet8005A498Native *SHEET, s32 X, s32 Y, u8 ICON);
#else
#include "game/proto/icon_sheet.h"
#endif
#pragma force_active off

#ifdef PORT_GAME_SDK
int sprintf(char *, const char *, ...);
#endif

// the second page's panel with the unit's build and the icons of the two attributes of its class
void UnitStatusDrawBuild(const Disp8008A00C *WINDOW) {
  f32 X = 1.0f + WINDOW->PAGE_X;
  f32 Y = WINDOW->PAGE_Y;
  Unit802BB9C4Class *CLASS = WINDOW->UNIT->CLASS;
  char TEXT[4];
  s16 WIDTH;
  s32 ICON_X;
  ClassAttribute800A8AE0 FIRST;
  ClassAttribute800A8AE0 SECOND;

  DrawPanel(PANEL_ALPHA, 0, X, Y, 118.0f, 139.0f);
  move_depth(-1.0f);
  draw_title(5.0f + X, 10.0f + Y, 75.0f, TEXT_STEEL_BLUE, MessageGet(XINFO_STR_MD_BUILD_E));
  use_text();
  sprintf(TEXT, XINFO_STR_NUMBER, UnitGetBuild(WINDOW->UNIT));
  WIDTH = TextWidth(TEXT, -1, 1.0f);
  TextQueueStyled(60.0f + X - WIDTH / 2, 35.0f + Y, TEXT_WHITE, 1, 0, TEXT, 1.0f, 0.0f);
  FIRST = ClassGetAttribute(CLASS, 0);
  IconSheetDraw(lbl_802FA830, ICON_X = 45.0f + X, 65.0f + Y, AttributeGetIcon(&FIRST.VALUE));
  SECOND = ClassGetAttribute(CLASS, 1);
  IconSheetDraw(lbl_802FA830, ICON_X, 99.0f + Y, AttributeGetIcon(&SECOND.VALUE));
  move_depth(1.0f);
}
