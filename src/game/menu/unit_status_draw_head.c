#include "m2c/m2c_prelude.h"
#include "game/menu/unit_window_draw.h"
#include "game/proto/text_draw.h"
#include "game/proto/unit_functions.h"
#ifndef __MWERKS__
#include "game/proto/icon_sheet.h"
#endif
#include "game/menu/unit_status_strings.h"
#include "game/gfx/gfx2d_actions.h"
#include "game/proto/menu_functions.h"
#include "game/proto/text_functions.h"
#include "game/proto/person_get_name.h"
#include "game/proto/class_get_name.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/unit_stats.h"
#include "game/proto/unit_map_model.h"
#include "game/proto/face.h"
#include "game/unit/unit_record.h"
#include "game/menu/unit_status_display.h"
#include "game/map/game_state.h"
#include "game/save/system_record.h"
#include "game/proto/GActor.h"
#pragma force_active off
#pragma use_lmw_stmw on
#include "game/mtx.h"
#include "game/vec3.h"

#ifdef __MWERKS__
void IconSheetDraw(void *, s16, s16, s32);
#endif

#ifdef PORT_GAME_SDK
void PSMTXRotRad(Mtx m, s32 axis, f32 farg0);
void PSMTXConcat(Mtx a, Mtx b, Mtx ab);
void PSMTXTrans(Mtx m, f32 x, f32 y, f32 z);
void PSMTXScale(Mtx m, f32 x, f32 y, f32 z);
void PSMTXMultVec(Mtx m, Vec *src, Vec *dst);
void PSMTXCopy(Mtx src, f32 *dst);
#endif

#ifdef __MWERKS__
#include "game/gfx/icon_sheet_class.h"
#endif
extern s8 lbl_80375780;
extern s16 lbl_80375784[4];
#include "game/proto/unit_get_max_hp.h"
#include "game/proto/unit_get_weight.h"

// PICTURES, LEFT and TOP get what was drawn from and where
static inline void draw_picture_at(f32 X, f32 Y, s32 PICTURE, ResFixHdr **PICTURES, f32 *LEFT) {
  f32 HEIGHT;
  f32 WIDTH;
  f32 U;
  f32 V;
  ResFixA *HEADER;
  GXColor COLOR;
  HEADER = picture_header(lbl_803757BC, PICTURE);
  HEIGHT = (f32) HEADER->height * K_1;
  WIDTH = (f32) HEADER->width * K_1;
  COLOR = *TextColorGet(TEXT_WHITE);
  *PICTURES = xinfo_pictures();
  HEADER = picture_header(*PICTURES, PICTURE);
  U = (f32) HEADER->width;
  V = (f32) HEADER->height;
  use_picture(*PICTURES, PICTURE);
  Gfx2DBeginDraw(1);
  Gfx2DSetDrawDepth(K_0);
  *LEFT = X;
  Gfx2DSetCorner1(*LEFT, Y, K_0, K_0);
  Gfx2DSetCorner2(*LEFT + WIDTH, Y + HEIGHT, U, V);
  finish_quad(&COLOR, 0xFF);
}

// an arrow of xinfo.tpl points down, upside down it points up
static inline void draw_arrow_up(f32 X, f32 Y, s32 PICTURE, s32 TINT, ResFixHdr **PICTURES, f32 *LEFT, f32 *TOP) {
  f32 HEIGHT;
  f32 WIDTH;
  f32 V;
  f32 U;
  ResFixA *HEADER;
  GXColor COLOR;
  HEADER = picture_header(lbl_803757BC, PICTURE);
  HEIGHT = (f32) HEADER->height * K_1;
  WIDTH = (f32) HEADER->width * K_1;
  COLOR = *TextColorGet(TINT);
  *PICTURES = xinfo_pictures();
  HEADER = picture_header(*PICTURES, PICTURE);
  U = (f32) HEADER->width;
  V = (f32) HEADER->height;
  use_picture(*PICTURES, PICTURE);
  Gfx2DBeginDraw(1);
  Gfx2DSetDrawDepth(K_0);
  *LEFT = X;
  *TOP = Y;
  Gfx2DSetCorner1(*LEFT, *TOP, K_0, V);
  Gfx2DSetCorner2(*LEFT + WIDTH, *TOP + HEIGHT, U, K_0);
  finish_quad(&COLOR, 0xFF);
}

static inline void draw_arrow_down(f32 X, f32 Y, s32 PICTURE, s32 TINT, ResFixHdr **PICTURES, f32 *LEFT, f32 *TOP) {
  f32 HEIGHT;
  f32 WIDTH;
  f32 U;
  f32 V;
  ResFixA *HEADER;
  GXColor COLOR;
  HEADER = picture_header(lbl_803757BC, PICTURE);
  HEIGHT = (f32) HEADER->height * K_1;
  WIDTH = (f32) HEADER->width * K_1;
  COLOR = *TextColorGet(TINT);
  *PICTURES = xinfo_pictures();
  HEADER = picture_header(*PICTURES, PICTURE);
  U = (f32) HEADER->width;
  V = (f32) HEADER->height;
  use_picture(*PICTURES, PICTURE);
  Gfx2DBeginDraw(1);
  Gfx2DSetDrawDepth(K_0);
  *LEFT = X;
  *TOP = Y;
  Gfx2DSetCorner1(*LEFT, *TOP, K_0, K_0);
  Gfx2DSetCorner2(*LEFT + WIDTH, *TOP + HEIGHT, U, V);
  finish_quad(&COLOR, 0xFF);
}

#pragma opt_common_subs off
#pragma opt_loop_invariants off
// draws the upper part of the unit window, which stays the same on all three pages
void UnitStatusDrawHead(Disp8008A00C *WINDOW) {
  Mtx MATRIX;
  Mtx SCALE;
  Mtx MOVE;
  Mtx TURN_OVER;
  Mtx TURN;
  Mtx TILT;
  Vec SHIFT;
  f32 PLATE_X;
  f32 TURNS_X;
  f32 PANEL_X;
  f32 NAME_PLATE_X;
  f32 GREAT_Y;
  f32 GREAT_X;
  f32 AWFUL_Y;
  f32 AWFUL_X;
  f32 GOOD_Y;
  f32 GOOD_X;
  f32 BAD_Y;
  f32 BAD_X;
  f32 NAME_WIDTH;
  f32 LEVEL_Y;
  f32 EXP_SHIFT;
  f32 MOVE_Y;
  f32 LINK_Y;
  f32 LINK_WIDTH;
  f32 STATES_X;
  f32 SHIFT_Y;
  f32 SHIFT_X;
  void *PERSON;
  s32 STATE_SHIFT;
  f32 HP_Y;
  f32 WEIGHT_X;
  f32 LABELS_X;
  f32 X;
  s16 ICON_Y;
  ResFixHdr *PLATE_PICTURES;
  ResFixHdr *PANEL_PICTURES;
  ResFixHdr *NAME_PLATE_PICTURES;
  ResFixHdr *GREAT_PICTURES;
  ResFixHdr *AWFUL_PICTURES;
  ResFixHdr *GOOD_PICTURES;
  ResFixHdr *BAD_PICTURES;
  f32 RHYTHM;
  Unit802BB9C4 *UNIT;
  s32 i;
  f32 Y;
  void *CLASS;

  UNIT = WINDOW->UNIT;
  X = WINDOW->HEAD_X;
  PERSON = UNIT->PERSON;
  CLASS = UNIT->CLASS;
  Y = WINDOW->HEAD_Y;
  if (!lbl_80375780) {
    lbl_80375780 = 1;
  }
  Gfx2DStateBegin();
  Gfx2DStateAlpha(WINDOW->HEAD_ALPHA);
  Gfx2DStateTransform(K_0, K_0, K_170, K_1);
  Gfx2DStateEnd();
  // the plate with the number of the page
  draw_picture_at(K_442 + X, Y - K_27, XINFO_PAGE_PLATE, &PLATE_PICTURES, &PLATE_X);
  move_depth(K_MINUS_1);
  draw_picture_at(X, Y, XINFO_PANEL_UNIT, &PANEL_PICTURES, &PANEL_X);
  use_text();
  TextQueueStyled(K_466 + X, Y - K_27, TEXT_WHITE, 0, 1, XINFO_STR_NUMBER, K_1, K_0, WINDOW->SPAGE + 1);
  WEIGHT_X = K_483 + X;
  TextQueueStyled(WEIGHT_X, Y - K_27, TEXT_YELLOW, 0, 1, XINFO_STR_SLASH, K_1, K_0);
  TextQueueStyled(K_498 + X, Y - K_27, TEXT_YELLOW, 0, 1, XINFO_STR_3, K_1, K_0);
  move_depth(K_MINUS_1);
  draw_picture_at(K_36 + X, Y - K_11, XINFO_NAME_PLATE, &NAME_PLATE_PICTURES, &NAME_PLATE_X);
  // an arrow behind the unit for its biorhythm: large for the best and the worst, up for good and down for bad
  RHYTHM = UnitGetRhythm(UNIT, RhythmDay(&lbl_8033A708.F3C0));
  if (RHYTHM >= K_0_8) {
    draw_arrow_up(K_96 + X, K_12 + Y, XINFO_BIG_ARROW, TEXT_MID_GREEN, &GREAT_PICTURES, &GREAT_X, &GREAT_Y);
  } else if (RHYTHM <= K_MINUS_0_8) {
    draw_arrow_down(K_96 + X, K_12 + Y, XINFO_BIG_ARROW, TEXT_RED, &AWFUL_PICTURES, &AWFUL_X, &AWFUL_Y);
  } else if (RHYTHM >= K_0_4) {
    draw_arrow_up(K_112 + X, K_24 + Y, XINFO_SMALL_ARROW, TEXT_MID_GREEN, &GOOD_PICTURES, &GOOD_X, &GOOD_Y);
  } else if (RHYTHM <= K_MINUS_0_4) {
    draw_arrow_down(K_112 + X, K_24 + Y, XINFO_SMALL_ARROW, TEXT_RED, &BAD_PICTURES, &BAD_X, &BAD_Y);
  }
  // the face, cut off at the sides of its place
  if (WINDOW->FACE) {
    lbl_80375784[0] = K_218 + X;
    lbl_80375784[1] = 0;
    lbl_80375784[2] = 140;
    lbl_80375784[3] = 480;
    Gfx2DStateBegin();
#ifdef __MWERKS__
    Gfx2DStateSetCall(UnitStatusCutOffFace, lbl_80375784);
#else
    port_gfx2d_state_action(port_gfx2d_8008662C, lbl_80375784);
#endif
    Gfx2DStateEnd();
    StillFaceDraw(K_290 + X, K_94 + Y, 0xFF, WINDOW->FACE);
    Gfx2DStateBegin();
    Gfx2DStateClearCall();
    Gfx2DStateEnd();
  }
  move_depth(K_MINUS_1);
  use_text();
  // name and class, level and experience, hp
  NAME_WIDTH = TextWidth(PersonGetName(PERSON), -1, K_1);
  TextQueueStyled(K_136 + X - K_0_5 * NAME_WIDTH, Y - K_11, TEXT_WHITE, 0, 0, PersonGetName(PERSON), K_1, K_0);
  if (CLASS) {
    TextQueueStyled(K_96 + X, K_14 + Y, TEXT_BLACK, 0, 0, ClassGetName(CLASS), K_1, K_0);
  }
  TextQueueStyled(K_98 + X, (LEVEL_Y = K_35 + Y), TEXT_BROWN, 0, 0, MessageGet(XINFO_STR_MP_LV), K_1, K_0);
  TextQueueStyled(K_128 + X, LEVEL_Y, TEXT_BLACK, 0, 0, XINFO_STR_NUMBER_2, K_1, K_0, UNIT->SLEVEL);
  TextQueueStyled(K_156 + X, LEVEL_Y, TEXT_BROWN, 0, 0, MessageGet(XINFO_STR_MP_EX), K_1, K_0);
  if (SYSTEM_RECORD.lang != LANGUAGE_JAPANESE && (u8)(s8)SYSTEM_RECORD.lang != LANGUAGE_ENGLISH) {
    EXP_SHIFT = K_4;
  } else {
    EXP_SHIFT = K_0;
  }
  if (UnitGetExp(UNIT) == EXP_NONE) {
    TextQueueStyled(186.0f + X + EXP_SHIFT, LEVEL_Y, TEXT_BLACK, 0, 0, XINFO_STR_TWO_DASHES, K_1, K_0);
  } else {
    TextQueueStyled(186.0f + X + EXP_SHIFT, LEVEL_Y, TEXT_BLACK, 0, 0, XINFO_STR_NUMBER_2, K_1, K_0, UnitGetExp(UNIT));
  }
  TextQueueStyled(K_96 + X, (HP_Y = K_58 + Y), TEXT_BROWN, 0, 0, MessageGet(XINFO_STR_MP_HP), K_1, K_0);
  TextQueueStyled(K_138 + X, HP_Y, TEXT_BLACK, 0, 0, XINFO_STR_NUMBER_2, K_1, K_0, UNIT->HP);
  TextQueueStyled(K_164 + X, HP_Y, TEXT_DARK_GREEN, 0, 0, XINFO_STR_SLASH_NUMBER_2, K_1, K_0, UnitGetMaxHP(UNIT));
  // movement, weight and who the unit carries or is carried by
  TextQueueStyled((LABELS_X = K_358 + X), (MOVE_Y = K_10 + Y), TEXT_BROWN, 0, 0, MessageGet(XINFO_STR_MP_IDO), K_1, K_0);
  TextQueueStyled(K_400 + X, MOVE_Y, TEXT_BLACK, 0, 0, XINFO_STR_NUMBER_2, K_1, K_0, UnitGetMove(UNIT));
  TextQueueStyled(K_438 + X, MOVE_Y, TEXT_BROWN, 0, 0, MessageGet(XINFO_STR_MP_WGT), K_1, K_0);
  TextQueueStyled(WEIGHT_X, MOVE_Y, TEXT_BLACK, 0, 0, XINFO_STR_NUMBER_2, K_1, K_0, UnitGetWeight(UNIT));
  TextQueueStyled(LABELS_X, (LINK_Y = K_33 + Y), TEXT_BROWN, 0, 0, MessageGet(XINFO_STR_MP_LINK), K_1, K_0);
  if (UNIT->LINK) {
    LINK_WIDTH = TextWidth(PersonGetName(UNIT->LINK->PERSON), -1, K_1);
    TextQueueStyled(K_450 + X - K_0_5 * LINK_WIDTH, LINK_Y, TEXT_BLACK, 0, 0, PersonGetName(UNIT->LINK->PERSON), K_1, K_0);
  }
  // the icons of its states with the turns they last
  TextQueueStyled(LABELS_X, HP_Y, TEXT_BROWN, 0, 0, MessageGet(XINFO_STR_MP_COND), K_1, K_0);
  STATES_X = K_396 + X;
  TURNS_X = K_16 + STATES_X;
  ICON_Y = HP_Y;
  for (i = 0, STATE_SHIFT = 0; i < 5; i++, STATE_SHIFT += 26) {
    if (WINDOW->STATE_ICONS[i] == -1) {
      break;
    }
#ifdef __MWERKS__
    IconSheetDraw(lbl_802FA7E8, STATES_X + STATE_SHIFT, ICON_Y, WINDOW->STATE_ICONS[i]);
#else
    IconSheetDraw(lbl_802FA7E8, (s16)(STATES_X + STATE_SHIFT), (s16)(ICON_Y), WINDOW->STATE_ICONS[i]);
#endif
    use_text();
    move_depth(K_MINUS_1);
    TextQueueStyled(TURNS_X + STATE_SHIFT, HP_Y, TEXT_PINK, 0, 1, XINFO_STR_NUMBER, K_1, K_0, WINDOW->STATE_TURNS[i]);
    move_depth(K_1);
  }
  move_depth(K_3);
  // the model turns around the middle of its body, a little seen from above
  UnitGetModelShift(UNIT, &SHIFT, K_4);
  SHIFT_Y = SHIFT.y;
  PSMTXRotRad(MATRIX, 'z', K_DEGREE * WINDOW->TURN);
  PSMTXMultVec(MATRIX, &SHIFT, &SHIFT);
  SHIFT_X = SHIFT.x;
  PSMTXScale(SCALE, K_4, K_4, K_4);
  PSMTXRotRad(TURN_OVER, 'x', K_PI);
  PSMTXRotRad(TURN, 'y', K_DEGREE * (K_30 + WINDOW->TURN));
  PSMTXRotRad(TILT, 'x', K_PI_6);
  PSMTXTrans(MOVE, 60.0f + X + SHIFT_X, 85.0f + Y + SHIFT_Y, K_120);
  PSMTXConcat(TURN_OVER, SCALE, MATRIX);
  PSMTXConcat(TURN, MATRIX, MATRIX);
  PSMTXConcat(TILT, MATRIX, MATRIX);
  PSMTXConcat(MOVE, MATRIX, MATRIX);
  PSMTXCopy(MATRIX, (f32 *)WINDOW->MODEL->m10);
  ActorSetAlpha(WINDOW->MODEL, WINDOW->HEAD_ALPHA);
  ActorSetOpaqueAlpha(WINDOW->MODEL, 0xFF);
  ActorAdvance(WINDOW->MODEL);
  ActorUpdate(WINDOW->MODEL);
  Gfx2DStateBegin();
  Gfx2DStateTransform(K_0, K_0, K_120, K_1);
  Gfx2DStateTexture(0, 0x410);
  Gfx2DStateAlpha(0xFF);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(0xB);
#ifdef __MWERKS__
  Gfx2DSetCall((sptr)UnitStatusDrawModel, WINDOW->MODEL);
#else
  port_gfx2d_draw_action(port_gfx2d_800865BC, WINDOW->MODEL);
#endif
  Gfx2DEndDraw();
  UnitOutlinesDrawFlat(0x32);
}
