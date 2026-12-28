#include "m2c/m2c_prelude.h"
#include "game/menu/unit_window_draw.h"
#include "game/menu/unit_status_display.h"
#include "game/menu/unit_status_strings.h"
#include "game/proto/menu_functions.h"
#include "game/proto/unit_can_use_or_consume.h"
#include "game/proto/unit_stats.h"
#include "game/proto/item_draw.h"
#pragma force_active off
#pragma use_lmw_stmw on

// the first page's list of what the unit carries: weapons and staves above, items below, in grey what it can't use
void UnitStatusDrawItems(const Disp8008A00C *WINDOW) {
  f32 X = 281.0f + WINDOW->PAGE_X;
  f32 Y = WINDOW->PAGE_Y;
  Unit802BB9C4 *UNIT = WINDOW->UNIT;
  ItemSlot *ITEM;
  s32 i;
  f32 ROW_Y;

  DrawItemsPanel(PANEL_ALPHA, 0, X, Y, 264.0f, 256.0f);
  move_depth(-1.0f);
  for (i = 0; i < 8; i++) {
    ITEM = UnitGetItemChecked(UNIT, i);
    if (ITEM->ITEM != NULL) {
      if (i < 4) {
        ROW_Y = 13.0f + Y + i * 28;
      } else {
        ROW_Y = 135.0f + Y + (i - 4) * 28;
      }
      DrawItem(ITEM, UnitCanUseOrConsume(UNIT, ITEM->ITEM), 28.0f + X, ROW_Y);
    }
  }
  move_depth(1.0f);
}
