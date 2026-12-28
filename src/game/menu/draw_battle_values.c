#include "m2c/m2c_prelude.h"
#include "game/menu/unit_window_draw.h"
#include "game/menu/unit_status_strings.h"
#include "game/battle/battle_record.h"
#include "game/item/item_ids.h"
#include "game/item/item_record.h"
#include "game/proto/item_functions.h"
#include "game/proto/menu_functions.h"
#include "game/proto/unit_stats.h"
#pragma force_active off

#ifdef PORT_GAME_SDK
int strcmp(const char *, const char *);
#endif

static inline void draw_panel(f32 X, f32 Y, s32 PICTURE) {
  ResFixA *HEADER;
  f32 HEIGHT;
  f32 WIDTH;
  f32 U;
  f32 V;
  ResFixHdr *PICTURES;
  GXColor COLOR;
  f32 LEFT;

  HEADER = picture_header(lbl_803757BC, PICTURE);
  HEIGHT = (f32) HEADER->height * K_1;
  WIDTH = (f32) HEADER->width * K_1;
  COLOR = *TextColorGet(TEXT_WHITE);
  PICTURES = xinfo_pictures();
  HEADER = picture_header(PICTURES, PICTURE);
  U = (f32) HEADER->width;
  V = (f32) HEADER->height;
  use_picture(PICTURES, PICTURE);
  Gfx2DBeginDraw(1);
  Gfx2DSetDrawDepth(K_0);
  LEFT = X;
  Gfx2DSetCorner1(LEFT, Y, K_0, K_0);
  Gfx2DSetCorner2(LEFT + WIDTH, Y + HEIGHT, U, V);
  finish_quad(&COLOR, 0xFF);
}

// one battle value behind its label on the panel. the range goes from its lowest to its highest tile, and a value that needs a
// weapon is two dashes without one. KEY only tells the range from the others
static inline void draw_value(Battle8033AEACSide *SIDE, u8 NEEDS_WEAPON, f32 X, f32 Y, char *KEY, s16 VALUE, s16 HIGHEST) {
  use_text();
  if (NEEDS_WEAPON == 1 && UnitGetWeapon(&SIDE->unit) == NULL) {
    TextQueueStyled(K_36 + X, Y, TEXT_BLACK, 0, 0, XINFO_STR_TWO_DASHES, K_1, K_0);
  } else if (strcmp(KEY, XINFO_STR_MP_RNG) == 0) {
    if (VALUE == HIGHEST) {
      TextQueueStyled(K_40 + X, Y, TEXT_BLACK, 0, 0, XINFO_STR_NUMBER_2, K_1, K_0, VALUE);
    } else {
      f32 LEFT;
      f32 TOP;
      TextQueueStyled(K_28 + (LEFT = X), (TOP = Y), TEXT_BLACK, 0, 0, XINFO_STR_NUMBER_2, K_1, K_0, VALUE);
      TextQueueStyled(K_48 + LEFT, TOP - K_2, TEXT_BLACK, 0, 0, XINFO_STR_DASH, K_1, K_0);
      if (HIGHEST >= 10) {
        TextQueueStyled(K_57 + LEFT, TOP, TEXT_BLACK, 0, 0, XINFO_STR_NUMBER_2, K_1, K_0, HIGHEST);
      } else {
        TextQueueStyled(K_52 + LEFT, TOP, TEXT_BLACK, 0, 0, XINFO_STR_NUMBER_2, K_1, K_0, HIGHEST);
      }
    }
  } else {
    TextQueueStyled(K_35 + X, Y, TEXT_BLACK, 0, 0, XINFO_STR_NUMBER_3, K_1, K_0, VALUE);
  }
}

static inline u8 highest_range(Battle8033AEACSide *SIDE) { return SIDE->HELD.ITEM != NULL ? (u8)ItemGetMaxRange(SIDE->HELD.ITEM) : 0; }
static inline u8 lowest_range(Battle8033AEACSide *SIDE) { return SIDE->HELD.ITEM != NULL ? SIDE->HELD.ITEM->COMBAT[ITEM_MIN_RANGE] : 0; }

#pragma opt_common_subs off
// the panel with the battle values of a unit: attack, hit and avoid, critical, what it takes off an enemy's critical, the range,
// and the kinds of classes the weapon is effective against
void DrawBattleValues(Battle8033AEACSide *SIDE, u8 NEEDS_WEAPON, f32 X, f32 Y) {
  s32 HIGHEST;

  draw_panel(X, Y, XINFO_PANEL_BATTLE);
  move_depth(K_MINUS_1);
  draw_value(SIDE, NEEDS_WEAPON, K_19 + X, K_19 + Y, XINFO_STR_MP_ATK, SIDE->attack, 0);
  draw_value(SIDE, NEEDS_WEAPON, K_99 + X, K_19 + Y, XINFO_STR_MP_HIT, SIDE->ACCURACY, 0);
  draw_value(SIDE, 0, K_178 + X, K_19 + Y, XINFO_STR_MP_AVO, SIDE->AVOID, 0);
  draw_value(SIDE, NEEDS_WEAPON, K_19 + X, K_50 + Y, XINFO_STR_MP_CRIT, SIDE->CRITICAL, 0);
  draw_value(SIDE, 0, K_99 + X, K_50 + Y, XINFO_STR_MP_CAVO, SIDE->CRITICAL_AVOID, 0);
  HIGHEST = highest_range(SIDE);
  draw_value(SIDE, NEEDS_WEAPON, K_178 + X, K_50 + Y, XINFO_STR_MP_RNG, lowest_range(SIDE), HIGHEST);
  DrawEffectiveKinds(XINFO_STR_MP_SFX, &SIDE->EFFECTIVE_AGAINST, K_18 + X, K_82 + Y);
  move_depth(K_1);
}
