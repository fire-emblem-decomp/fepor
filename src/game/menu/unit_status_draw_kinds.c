#include "m2c/m2c_prelude.h"
#include "game/menu/unit_window_draw.h"
#include "game/menu/unit_status_display.h"
#include "game/menu/unit_status_strings.h"
#include "game/proto/text_functions.h"
#include "game/proto/menu_functions.h"
#include "game/unit/unit_ids.h"
#pragma force_active off

// the second page's panel with what the unit's class is, one word below the other. effective weapons ask for the same kinds
void UnitStatusDrawKinds(const Disp8008A00C *WINDOW) {
  f32 X = 124.0f + WINDOW->PAGE_X;
  f32 Y = WINDOW->PAGE_Y;
  Unit802BB9C4Class *CLASS = WINDOW->UNIT->CLASS;
  s32 ROW = 0;

  DrawPanel(PANEL_ALPHA, 0, X, Y, 118.0f, 139.0f);
  move_depth(-1.0f);
  draw_title(5.0f + X, 10.0f + Y, 75.0f, TEXT_STEEL_BLUE, MessageGet(XINFO_STR_MD_TYPE_E));
  use_text();
#define DRAW_KIND(KIND, KEY) \
  if (CLASS->KINDS & (KIND)) { \
    TextQueueStyled(10.0f + X, 35.0f + Y + (f32)(ROW * 32), TEXT_WHITE, 1, 0, MessageGet(KEY), 1.0f, 0.0f); \
    ROW++; \
  }
  DRAW_KIND(CLASS_IS_HUMAN, XINFO_STR_MSFX_HUM)
  DRAW_KIND(CLASS_IS_LAGUZ, XINFO_STR_MSFX_ANI)
  DRAW_KIND(CLASS_IS_KNIGHT, XINFO_STR_MSFX_KNI)
  DRAW_KIND(CLASS_IS_ARMOR, XINFO_STR_MSFX_ARM)
  DRAW_KIND(CLASS_IS_BEAST, XINFO_STR_MSFX_BEAST)
  DRAW_KIND(CLASS_IS_BIRD, XINFO_STR_MSFX_BIRD)
  DRAW_KIND(CLASS_IS_FLIER, XINFO_STR_MSFX_FLY)
  DRAW_KIND(CLASS_IS_DRAGON, XINFO_STR_MSFX_DRA)
  move_depth(1.0f);
}
