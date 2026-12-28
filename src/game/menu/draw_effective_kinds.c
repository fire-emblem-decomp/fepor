#include "m2c/m2c_prelude.h"
#include "game/menu/unit_window_draw.h"
#include "game/menu/unit_status_display.h"
#include "game/menu/unit_status_strings.h"
#include "game/proto/text_functions.h"
#include "game/proto/menu_functions.h"
#include "game/save/system_record.h"
#include "game/unit/unit_ids.h"
#pragma force_active off

// the kinds of classes an attack is effective against, side by side on the line Effect of the battle panel. LABEL isn't used
void DrawEffectiveKinds(char *LABEL, u16 *KINDS, f32 X, f32 Y) {
  f32 LEFT;
  f32 STEP;
  s32 COLUMN = 0;

  switch (SYSTEM_RECORD.lang) {
  case LANGUAGE_JAPANESE:
    LEFT = 45.0f + X;
    STEP = 90.0f;
    break;
  case LANGUAGE_SPANISH:
    LEFT = 45.0f + X;
    STEP = 94.0f;
    break;
  case LANGUAGE_FRENCH:
    LEFT = 45.0f + X;
    STEP = 90.0f;
    break;
  default:
    LEFT = 50.0f + X;
    STEP = 90.0f;
    break;
  }
  use_text();
#define DRAW_KIND(KIND, KEY) \
  if (*KINDS & (KIND)) { \
    TextQueueStyled(LEFT + COLUMN * STEP, Y, TEXT_BLACK, 0, 0, MessageGet(KEY), 1.0f, 0.0f); \
    COLUMN++; \
  }
  DRAW_KIND(CLASS_IS_HUMAN, XINFO_STR_MSFX_HUM)
  DRAW_KIND(CLASS_IS_LAGUZ, XINFO_STR_MSFX_ANI)
  DRAW_KIND(CLASS_IS_KNIGHT, XINFO_STR_MSFX_KNI)
  DRAW_KIND(CLASS_IS_ARMOR, XINFO_STR_MSFX_ARM)
  DRAW_KIND(CLASS_IS_BEAST, XINFO_STR_MSFX_BEAST)
  DRAW_KIND(CLASS_IS_BIRD, XINFO_STR_MSFX_BIRD)
  DRAW_KIND(CLASS_IS_FLIER, XINFO_STR_MSFX_FLY)
  DRAW_KIND(CLASS_IS_DRAGON, XINFO_STR_MSFX_DRA)
}
