#include "m2c/m2c_prelude.h"
#include "game/menu/unit_window_draw.h"
#include "game/menu/unit_status_display.h"
#include "game/menu/unit_status_strings.h"
#include "game/proto/text_functions.h"
#include "game/proto/menu_functions.h"
#include "game/proto/affinity.h"
#include "game/gfx/icon_sheet_class.h"
#ifdef __MWERKS__
void IconSheetDraw(IconSheet8005A498Native *SHEET, s32 X, s32 Y, u8 ICON);
#else
#include "game/proto/icon_sheet.h"
#endif
#pragma force_active off

// the third page's panel with the unit's affinity
void UnitStatusDrawAffinity(const Disp8008A00C *WINDOW) {
  f32 X = WINDOW->PAGE_X;
  f32 Y = WINDOW->PAGE_Y;
  u8 AFFINITY = WINDOW->UNIT->PERSON->AFFINITY;

  DrawPanel(PANEL_ALPHA, 0, X, Y, 274.0f, 41.0f);
  move_depth(-1.0f);
  draw_title(4.0f + X, 10.0f + Y, 100.0f, TEXT_STEEL_BLUE, MessageGet(XINFO_STR_MD_ATTR_E));
  use_text();
  TextQueueStyled(144.0f + X, 8.0f + Y, TEXT_GREEN, 1, 0, AffinityGetName(AFFINITY), 1.0f, 0.0f);
  IconSheetDraw(lbl_802FA7E8, 6.0f + (144.0f + X + TextWidth(AffinityGetName(AFFINITY), -1, 1.0f)), 10.0f + Y, AffinityGetIcon(AFFINITY));
  move_depth(1.0f);
}
