#include "m2c/m2c_prelude.h"
#include "game/port_float.h"
#include "game/port_wide.h"
#include "game/proto/gfx_functions.h"
#include "game/menu/route_texture.h"
#include "game/gfx/gfx2d_actions.h"
#include "game/unit/unit_record.h"
#include "game/proto/menu_frames.h"
#include "game/proto/text_functions.h"
#include "game/proto/unit_get_max_hp.h"
#include "game/proto/text_functions_apart.h"
#include "game/proto/person_get_name.h"
#include "game/proto/class_get_name.h"
#include "game/proto/text_draw.h"
#include "game/proto/unit_stats.h"
#include "game/proto/texture_image.h"
#include "game/proto/face.h"
#include "game/proto/unit_status.h"
#include "game/proto/text_color_get.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/menu/route_pictures.h"
#include "game/text/text_colors.h"
#include "game/unit/unit_ids.h"
#include "game/menu/xinfo_pictures.h"
#include "game/save/system_record.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
static void tu_pool_lbl_80275B20(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "\223\372\226{\214\352";
  P[5] = "English";
  P[6] = "German";
  P[7] = "French";
  P[8] = "Spanish";
  P[9] = "Italian";
  P[10] = "Dutch";
  P[11] = "";
  P[12] = "D_";
  P[13] = "F_";
  P[14] = "S_";
  P[15] = "I_";
  P[16] = "_D";
  P[17] = "_F";
  P[18] = "_S";
  P[19] = "_I";
  P[20] = "MP_LV";
  P[21] = "%2d";
  P[22] = "MP_EX";
  P[23] = "\201|\201|";
  P[24] = "MP_HP";
  P[25] = "/%2d";
  P[26] = "window/route.tpl";
  P[27] = "window/";
  P[28] = "xinfo.tpl";
}

/* tu file DrawNewItemFrame */
#pragma push
#include "game/tex_obj.h"

void Gfx2DStateBegin(void);
void Gfx2DStateTexture(Gfx2DWords8 *PICTURE, u16 FLAGS);
void Gfx2DStateEnd(void);
void Gfx2DBeginDraw(u8 type);
void Gfx2DSetRect(f32 x, f32 y, f32 w, f32 h);
void Gfx2DSetPictureRect(f32 LEFT, f32 TOP, f32 WIDTH, f32 HEIGHT);
void Gfx2DEndDraw(void);
void Gfx2DStateMoveDepth(f32 STEP);
#ifdef PORT_GAME_SDK
u16 GXGetTexObjHeight(const TexObj *);
u16 GXGetTexObjWidth(const TexObj *);
#endif

// what comes next is nearer by -STEP
static inline void move_depth(f32 STEP) {
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(STEP);
  Gfx2DStateEnd();
}

// what comes next is text
static inline void use_text(void) {
  Gfx2DStateBegin();
  Gfx2DStateTexture(0, 0x13);
  Gfx2DStateEnd();
}

#pragma opt_propagation off
#pragma force_active on
// draws the frame of a new item with the word in the language of the game. only its middle is stretched
void DrawNewItemFrame(s32 X, s32 Y, s32 WIDTH) {
  Tex T;
  s32 PICTURE_ID;

  switch (SYSTEM_RECORD.lang) {
  case LANGUAGE_GERMAN:
    PICTURE_ID = ROUTE_NEW_GERMAN;
    break;
  case LANGUAGE_FRENCH:
    PICTURE_ID = ROUTE_NEW_FRENCH;
    break;
  case LANGUAGE_ITALIAN:
    PICTURE_ID = ROUTE_NEW_ITALIAN;
    break;
  case LANGUAGE_SPANISH:
    PICTURE_ID = ROUTE_NEW_SPANISH;
    break;
  default:
    PICTURE_ID = ROUTE_NEW_ENGLISH;
    break;
  }
  {u16 PICTURE = PICTURE_ID; TexturesInitTexObj(lbl_803757B8, &T.obj, PICTURE);}
  T.w = GXGetTexObjWidth(&T.obj);
  T.h = GXGetTexObjHeight(&T.obj);
  WIDTH -= T.w;
  Gfx2DStateBegin();
  Gfx2DStateTexture(&T.obj, 0x11);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetRect(X, Y, 65.0f, 50.0f);
  Gfx2DSetPictureRect(0.0f, 0.0f, 65.0f, 50.0f);
  Gfx2DEndDraw();
  Gfx2DBeginDraw(1);
  Gfx2DSetRect(X + 65, Y, WIDTH, 50.0f);
  Gfx2DSetPictureRect(65.0f, 0.0f, 65.0f, 50.0f);
  Gfx2DEndDraw();
  Gfx2DBeginDraw(1);
  {s32 END = WIDTH + 65;
  Gfx2DSetRect(X + END, Y, T.w - 65, 50.0f);}
  Gfx2DSetPictureRect(65.0f, 0.0f, T.w, 50.0f);
  Gfx2DEndDraw();
}
#pragma pop

static void pool_unsigned(u32 VALUE) { Gfx2DSetRect(VALUE, VALUE, VALUE, VALUE); }
static void pool_time(void) { Gfx2DSetRect(1500.0f, 1500.0f, 1500.0f, 1500.0f); }
static void pool_angle(void) { Gfx2DSetRect(6.28318405f, 6.28318405f, 6.28318405f, 6.28318405f); }
static const union { u32 BITS; f32 VALUE; } lbl_80377A38__raw = { 0x3F000000 };
static const union { u32 BITS; f32 VALUE; } lbl_80377A3C__raw = { 0x3F800000 };
// their places in the pool are fixed
#define HALF_NUMBER (lbl_80377A38__raw.VALUE)
#define ONE_NUMBER (lbl_80377A3C__raw.VALUE)

/* tu file DrawMenuGlow */
#pragma push
#pragma use_lmw_stmw on

#include "game/gxcolor.h"

#ifdef PORT_GAME_SDK
s64 OSGetTime(void);
f64 sin(f64);
#endif
void Gfx2DSetCorner1(f32, f32, f32, f32);
void Gfx2DSetCorner2(f32, f32, f32, f32);
void Gfx2DSetOtherCorners(void);

void Gfx2DSetGXColor(GXColor);
void Gfx2DSetDrawAlpha(u8);
#include "game/menu/xinfo_texture.h"

// what comes next is a picture, with its size in T
static inline void use_glow(void *PICTURES, Tex *T, s32 PICTURE) {
  TexturesInitTexObj(PICTURES, T, PICTURE);
  T->w = GXGetTexObjWidth(&T->obj);
  T->h = GXGetTexObjHeight(&T->obj);
  Gfx2DStateBegin();
  Gfx2DStateTexture((Gfx2DWords8 *)T, 0x11);
  Gfx2DStateEnd();
}

static inline void finish_glow(u8 COLOR, u8 ALPHA) {
  Gfx2DSetOtherCorners();
  Gfx2DSetGXColor(*TextColorGet(COLOR));
  Gfx2DSetDrawAlpha(ALPHA);
  Gfx2DEndDraw();
}

// goes between two values with the time, a whole TIME is once there and back
static inline u8 pulse(u8 ALPHA_FROM, u8 ALPHA_TO, f32 TIME) {
  f32 WAVE = (f32)sin((6.28318405f) * TIME);
  return HALF_NUMBER * (((f32)ALPHA_TO - (f32)ALPHA_FROM) * (ONE_NUMBER + WAVE)) + (f32)ALPHA_FROM;
}
#pragma force_active on
// the glow behind the entry of a menu the cursor is on, with its middle at X and Y. with PULSE it gets lighter and darker all the
// time, between the two values. TINT is a colour of TextColorGet
void DrawMenuGlow(s32 X, s32 Y, s32 WIDTH, s32 TINT, u8 ALPHA_FROM, u8 ALPHA_TO, u8 PULSE) {
  void *PICTURES;
  s32 HALF_WIDTH;
  s32 BOTTOM;
  s32 LEFT_END;
  Tex PICTURE_TEX;
  s32 END_WIDTH;
  s32 END_HEIGHT;
  u8 ALPHA;
  s32 RIGHT_END;
  s32 LEFT;
  f32 TIME;
  s32 RIGHT;

  PICTURES = lbl_803757BC;
  if (WIDTH <= 0x50) {
    WIDTH = 0x50;
  }
#ifdef PORT_AURORA
  TIME = OSTicksToMilliseconds(OSGetTime()) % 1500 / (1500.0f);
#else
  TIME = (OSGetTime() / ((*(u32 *)0x800000F8 / 4) / 1000)) % 1500 / (1500.0f);
#endif
  if (!PULSE) {
    ALPHA = ALPHA_FROM;
  } else {
    ALPHA = pulse(ALPHA_FROM, ALPHA_TO, TIME);
  }
  use_glow(PICTURES, &PICTURE_TEX, XINFO_GLOW_END);
  END_WIDTH = PICTURE_TEX.w;
  END_HEIGHT = PICTURE_TEX.h;
  Gfx2DBeginDraw(1);
  HALF_WIDTH = WIDTH / 2;
  LEFT = X - HALF_WIDTH;
  Gfx2DSetCorner1(LEFT, Y - 10, 0.0f, 0.0f);
  LEFT_END = END_WIDTH + LEFT;
  BOTTOM = Y - 10 + END_HEIGHT;
  Gfx2DSetCorner2(LEFT_END, BOTTOM, END_WIDTH, END_HEIGHT);
  finish_glow(TINT, ALPHA);
  Gfx2DBeginDraw(1);
  RIGHT = X + HALF_WIDTH;
  RIGHT_END = RIGHT - END_WIDTH;
  Gfx2DSetCorner1(RIGHT_END, Y - 10, END_WIDTH, 0.0f);
  Gfx2DSetCorner2(RIGHT, BOTTOM, 0.0f, END_HEIGHT);
  finish_glow(TINT, ALPHA);
  use_glow(PICTURES, &PICTURE_TEX, XINFO_GLOW_MIDDLE);
  Gfx2DBeginDraw(1);
  Gfx2DSetCorner1(LEFT_END, Y - 10, 0.0f, 0.0f);
  Gfx2DSetCorner2(RIGHT_END, BOTTOM, PICTURE_TEX.w, PICTURE_TEX.h);
  finish_glow(TINT, ALPHA);
}
#pragma pop

/* tu file DrawWideParchment */
#pragma push
#pragma force_active on
// the parchment behind a wide window of the map, in its own size. returns its width
u16 DrawWideParchment(s32 X, s32 Y) {
  Tex S;

  TexturesInitTexObj(lbl_803757BC, &S.obj, XINFO_WIDE_PARCHMENT);
  S.w = GXGetTexObjWidth(&S.obj);
  S.h = GXGetTexObjHeight(&S.obj);
  move_depth(ONE_NUMBER);
  Gfx2DStateBegin();
  Gfx2DStateTexture(&S.obj, 0x10);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetRect(X, Y, S.w, S.h);
  Gfx2DEndDraw();
  move_depth(-1.0f);
  return S.w;
}
#pragma pop

/* tu file DrawParchmentSized */
#pragma push
#pragma force_active on
// the same in any size
u16 DrawParchmentSized(s32 X, s32 Y, s32 WIDTH, s32 HEIGHT) {
  Tex T;

  TexturesInitTexObj(lbl_803757BC, &T, XINFO_PARCHMENT);
  T.w = GXGetTexObjWidth(&T.obj);
  T.h = GXGetTexObjHeight(&T.obj);
  move_depth(ONE_NUMBER);
  Gfx2DStateBegin();
  Gfx2DStateTexture(&T.obj, 0x10);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetRect(X, Y, WIDTH, HEIGHT);
  Gfx2DEndDraw();
  move_depth(-1.0f);
  return T.w;
}
#pragma pop

/* tu file DrawParchment */
#pragma push
#pragma force_active on
// the parchment behind a window of the map, in its own size. returns its width
s32 DrawParchment(s32 X, s32 Y) {
  Tex S;

  TexturesInitTexObj(lbl_803757BC, &S.obj, XINFO_PARCHMENT);
  S.w = GXGetTexObjWidth(&S.obj);
  S.h = GXGetTexObjHeight(&S.obj);
  move_depth(ONE_NUMBER);
  Gfx2DStateBegin();
  Gfx2DStateTexture(&S.obj, 0x10);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetRect(X, Y, S.w, S.h);
  Gfx2DEndDraw();
  move_depth(-1.0f);
  return S.w;
}
#pragma pop

/* tu file DrawCommandPlate */
#pragma push
#pragma use_lmw_stmw on
void Gfx2DStateTransform(f32 X, f32 Y, f32 DEPTH, f32 SCALE);
void Gfx2DStateAlpha(u8 ALPHA);
void Gfx2DSetTextPosition(f32 X, f32 Y);
void Gfx2DSetColor(u8 R, u8 G, u8 B, u8 A);
#ifdef __MWERKS__
void Gfx2DSetText(void *TEXT);
#else
void Gfx2DSetText(const char *TEXT);
#endif

#pragma force_active on
// draws the plate with the name of a command the player has picked. each further PLACE lies in front of the ones before
void DrawCommandPlate(s32 X, s32 Y, s32 ALPHA, s32 PLACE, void *TEXT) {
  Tex T;

  TexturesInitTexObj(lbl_803757BC, &T.obj, XINFO_CAPTION);
  T.w = GXGetTexObjWidth(&T.obj);
  T.h = GXGetTexObjHeight(&T.obj);
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, 20 - PLACE, ONE_NUMBER);
  Gfx2DStateTexture(0, 0x13);
  Gfx2DStateAlpha(ALPHA);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(6);
  Gfx2DSetTextPosition(X + 24, Y - 1);
  Gfx2DSetColor(0xFF, 0xFF, 0xFF, 0xFF);
  Gfx2DSetText(TEXT);
  Gfx2DEndDraw();
  move_depth(ONE_NUMBER);
  Gfx2DStateBegin();
  Gfx2DStateTexture(&T.obj, 0x10);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetRect(X - 8, Y, T.w, T.h);
  Gfx2DEndDraw();
  move_depth(-1.0f);
}
#pragma pop

/* tu file DrawUnitPanel */
#pragma push
u8 *Gfx2DGetMatrix(void *DEPTH);
void Gfx2DStateSetCall(sptr STATE_CALL, void *CONTEXT);

void Gfx2DStateClearCall(void);

#pragma use_lmw_stmw on
#pragma opt_common_subs off
#pragma force_active on
// draws the panel about a unit in the windows of the map and the base: its face, name and class, level, experience and hp
void DrawUnitPanel(void *UNIT, s32 X, s32 Y) {
  extern void DrawUnitPanelCutOff(void *STATE, s32 MIDDLE);
  void *CLASS;
  Tex PICTURE;
  u32 FACE_MIDDLE;
  f32 WIDTH;
  f32 SHIFT;
  Sys8033BFB8 *SYSTEM;
  void *PERSON;
  void *PICTURES;
  FaceProc *FACE;

  FACE = PROC_VIEW_OF(FaceProc, StillFaceOpen(UnitGetSmallPortrait(UNIT), 0));
  PICTURES = lbl_803757BC;
  CLASS = ((Unit802BB9C4 *)UNIT)->CLASS;
  PERSON = ((Unit802BB9C4 *)UNIT)->PERSON;
  TexturesInitTexObj(PICTURES, &PICTURE.obj, XINFO_PANEL_HALF);
  PICTURE.w = GXGetTexObjWidth(&PICTURE.obj);
  PICTURE.h = GXGetTexObjHeight(&PICTURE.obj);
  Gfx2DStateBegin();
  Gfx2DStateTexture(&PICTURE.obj, 0x10);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetRect(X, Y, PICTURE.w, PICTURE.h);
  Gfx2DEndDraw();
  { f32 *MATRIX = (f32 *)Gfx2DGetMatrix(NULL); FACE_MIDDLE = PORT_F2U((192.0f) + (MATRIX[3] + (f32) X)); }
  Gfx2DStateBegin();
#ifdef __MWERKS__
  Gfx2DStateSetCall((sptr)(DrawUnitPanelCutOff), (void *)FACE_MIDDLE);
#else
  port_gfx2d_state_action(port_gfx2d_8008D020, (void *)(uptr)FACE_MIDDLE);
#endif
  Gfx2DStateEnd();
  move_depth(-2.0f);
  if (FACE != NULL) {
    StillFaceDraw(X + 192, Y + 93, 0xFF, FACE);
  }
  move_depth(2.0f);
  Gfx2DStateBegin();
  Gfx2DStateClearCall();
  Gfx2DStateEnd();
  move_depth(-1.0f);
  TexturesInitTexObj(PICTURES, &PICTURE.obj, XINFO_SHORT_NAME_PLATE);
  PICTURE.w = GXGetTexObjWidth(&PICTURE.obj);
  PICTURE.h = GXGetTexObjHeight(&PICTURE.obj);
  Gfx2DStateBegin();
  Gfx2DStateTexture(&PICTURE.obj, 0x10);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetRect(X - 5, Y - 11, PICTURE.w, PICTURE.h);
  Gfx2DEndDraw();
  use_text();
  move_depth(-2.0f);
  WIDTH = TextWidth(PersonGetName(PERSON), -1, ONE_NUMBER);
  TextQueueStyled(((74.0f) + (f32) X) - HALF_NUMBER * WIDTH, Y - 11, TEXT_WHITE, 0, 0, PersonGetName(PERSON), ONE_NUMBER, 0.0f);
  WIDTH = TextWidth(ClassGetName(CLASS), -1, ONE_NUMBER);
  TextQueueStyled(((75.0f) + (f32) X) - HALF_NUMBER * WIDTH, Y + 15, TEXT_BLACK, 0, 0, ClassGetName(CLASS), ONE_NUMBER, 0.0f);
  { char *LABEL = MessageGet("MP_LV"); TextQueueStyled(X + 18, Y + 35, TEXT_BROWN, 0, 0, LABEL, ONE_NUMBER, 0.0f); }
  SYSTEM = &SYSTEM_RECORD;
  if (SYSTEM->lang != LANGUAGE_JAPANESE && (u8)(s8)SYSTEM->lang != LANGUAGE_ENGLISH) {
    SHIFT = 8.0f;
  } else {
    SHIFT = 0.0f;
  }
  TextQueueStyled((f32) (X + 40) + SHIFT, Y + 35, TEXT_BLACK, 0, 0, "%2d", ONE_NUMBER, 0.0f, ((Unit802BB9C4 *)UNIT)->SLEVEL);
  TextQueueStyled(X + 76, Y + 35, TEXT_BROWN, 0, 0, MessageGet("MP_EX"), ONE_NUMBER, 0.0f);
  if (SYSTEM->lang != LANGUAGE_JAPANESE && (u8)(s8)SYSTEM->lang != LANGUAGE_ENGLISH) {
    SHIFT = 4.0f;
  } else {
    SHIFT = 0.0f;
  }
  if (UnitGetExp(UNIT) == EXP_NONE) {
    TextQueueStyled((f32) (X + 106) + SHIFT, Y + 35, TEXT_BLACK, 0, 0, "\201|\201|", ONE_NUMBER, 0.0f);
  } else {
    TextQueueStyled((f32) (X + 106) + SHIFT, Y + 35, TEXT_BLACK, 0, 0, "%2d", ONE_NUMBER, 0.0f, UnitGetExp(UNIT));
  }
  TextQueueStyled(X + 16, Y + 58, TEXT_BROWN, 0, 0, MessageGet("MP_HP"), ONE_NUMBER, 0.0f);
  TextQueueStyled(X + 58, Y + 58, TEXT_BLACK, 0, 0, "%2d", ONE_NUMBER, 0.0f, ((Unit802BB9C4 *)UNIT)->HP);
  TextQueueStyled(X + 84, Y + 58, TEXT_DARK_GREEN, 0, 0, "/%2d", ONE_NUMBER, 0.0f, UnitGetMaxHP(UNIT));
  move_depth(3.0f);
  if (FACE != NULL) {
    FaceClose(FACE);
  }
}
#pragma pop

/* tu file DrawUnitPanelCutOff */
#pragma push
#ifdef PORT_GAME_SDK
void GXSetScissor(u32, u32, u32, u32);
#endif

#pragma force_active on
// a state of the flat layer: nothing is drawn beside the face
void DrawUnitPanelCutOff(void *STATE, s32 MIDDLE) {
  PORT_SCISSOR_2D(MIDDLE - 64, 0, 135, 480);
}

#ifndef __MWERKS__
PORT_C_ENTRY void port_gfx2d_8008D020(void *ARGUMENT) {
  DrawUnitPanelCutOff(NULL, (s32)(sptr)ARGUMENT);
}
#endif
#pragma pop

/* tu file DrawNamePlate */
#pragma push
#pragma force_active on
// draws the plate with the name of a unit, WIDE for the longer one
void DrawNamePlate(Unit802BB9C4 *UNIT, s32 X, s32 Y, u8 WIDE) {
  Tex PLATE;
  char *NAME;

  {void *PICTURES = lbl_803757BC;
  TexturesInitTexObj(PICTURES, &PLATE.obj, (u16)(WIDE ? XINFO_PANEL_LINE : XINFO_PANEL_SHORT_LINE));}
  PLATE.w = GXGetTexObjWidth(&PLATE.obj);
  PLATE.h = GXGetTexObjHeight(&PLATE.obj);
  Gfx2DStateBegin();
  Gfx2DStateTexture(&PLATE.obj, 0x10);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetRect(X, Y, PLATE.w, PLATE.h);
  Gfx2DEndDraw();
  move_depth(-1.0f);
  use_text();
  NAME = PersonGetName(UNIT->PERSON);
  TextQueue((PLATE.w - TextWidth(NAME, -1, ONE_NUMBER)) / 2, Y + 2, TEXT_BLACK, NAME);
  move_depth(ONE_NUMBER);
}
#pragma pop

/* tu file DrawArmyItemsPanel */
#pragma push
#pragma force_active on
// draws the panel for a list of items in the colour of an army. a WIDTH of 0 is the usual one
void DrawArmyItemsPanel(s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, u8 ARMY, u8 ALPHA) {
  s32 PANEL_WIDTH;
  u8 COLORS;

  PANEL_WIDTH = WIDTH;
  COLORS = ARMY;
  if (COLORS == FACTION_ABSENT) {
    COLORS = FACTION_PLAYER;
  }
  if (PANEL_WIDTH == 0) {
    PANEL_WIDTH = 264;
  }
  WindowDrawItemsPanel(ALPHA, COLORS, (f32) X, (f32) Y, (f32) PANEL_WIDTH, (f32) HEIGHT);
}
#pragma pop

/* tu file DrawArrowSide */
#pragma push
void Gfx2DFlipPictureY(void);
void Gfx2DTurnPicture(void);

#pragma force_active on
// draws the green arrow to the side, to the other one with FLIPPED
void DrawArrowSide(s32 X, s32 Y, u8 FLIPPED) {
  Tex ARROW;

  TexturesInitTexObj(lbl_803757B8, &ARROW.obj, ROUTE_ARROW);
  ARROW.w = GXGetTexObjWidth(&ARROW.obj);
  ARROW.h = GXGetTexObjHeight(&ARROW.obj);
  Gfx2DStateBegin();
  Gfx2DStateTexture(&ARROW.obj, 0x10);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(2);
  Gfx2DSetRect(X, Y, ARROW.h, ARROW.w);
  if (FLIPPED != 0) {
    Gfx2DFlipPictureY();
  }
  Gfx2DSetOtherCorners();
  Gfx2DTurnPicture();
  Gfx2DEndDraw();
}
#pragma pop

/* tu file DrawArrow */
#pragma push
#pragma force_active on
// draws the green arrow, up or down
void DrawArrow(s32 X, s32 Y, u8 UP) {
  Tex ARROW;

  TexturesInitTexObj(lbl_803757B8, &ARROW.obj, ROUTE_ARROW);
  ARROW.w = GXGetTexObjWidth(&ARROW.obj);
  ARROW.h = GXGetTexObjHeight(&ARROW.obj);
  Gfx2DStateBegin();
  Gfx2DStateTexture(&ARROW.obj, 0x10);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetRect(X, Y, ARROW.w, ARROW.h);
  if (UP == 0) {
    Gfx2DFlipPictureY();
  }
  Gfx2DEndDraw();
}
#pragma pop

/* tu file DrawHand */
#pragma push
#pragma force_active on
// draws the hand that points at X and Y
void DrawHand(s32 X, s32 Y) {
  Tex HAND;
  TexturesInitTexObj(lbl_803757B8, &HAND.obj, ROUTE_HAND);
  HAND.w = GXGetTexObjWidth(&HAND.obj);
  HAND.h = GXGetTexObjHeight(&HAND.obj);
  Gfx2DStateBegin();
  Gfx2DStateTexture(&HAND.obj, 0x10);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetRect(X - 32, Y + 12, HAND.w, HAND.h);
  Gfx2DEndDraw();
}
#pragma pop

/* tu file DrawMovingHand */
#pragma push
#ifdef PORT_GAME_SDK
u32 OSGetTick(void);
f64 cos(f64);
#endif

static inline f32 wave(f32 TIME) { TIME /= 500.0f; return (f32)cos((6.28318548f) * TIME); }
#pragma force_active on
// the same, and with MOVING it goes up to 8 pixels back and forth twice a second
void DrawMovingHand(s32 X, s32 Y, u8 MOVING) {
  Tex MOVING_HAND;
  Tex HAND;

  if (MOVING == 0) {
    TexturesInitTexObj(lbl_803757B8, &HAND.obj, ROUTE_HAND);
    HAND.w = GXGetTexObjWidth(&HAND.obj);
    HAND.h = GXGetTexObjHeight(&HAND.obj);
    Gfx2DStateBegin();
    Gfx2DStateTexture(&HAND.obj, 0x10);
    Gfx2DStateEnd();
    Gfx2DBeginDraw(1);
    Gfx2DSetRect(X - 32, Y + 12, HAND.w, HAND.h);
    Gfx2DEndDraw();
  } else {
    f32 BACK;

#ifdef PORT_AURORA
    BACK = (f32)(OSTicksToMilliseconds(OSGetTick()) % 500);
#else
    BACK = (f32)(OSGetTick() / (*(u32 *)0x800000F8 / 4 / 1000) % 500);
#endif
    BACK = wave(BACK);
    BACK = 4.0f * (ONE_NUMBER + BACK);
    TexturesInitTexObj(lbl_803757B8, &MOVING_HAND.obj, ROUTE_HAND);
    MOVING_HAND.w = GXGetTexObjWidth(&MOVING_HAND.obj);
    MOVING_HAND.h = GXGetTexObjHeight(&MOVING_HAND.obj);
    Gfx2DStateBegin();
    Gfx2DStateTexture(&MOVING_HAND.obj, 0x10);
    Gfx2DStateEnd();
    Gfx2DBeginDraw(1);
    Gfx2DSetRect((s32)((f32)(X - 32) - BACK), (s32)(BACK * HALF_NUMBER + Y) + 12, MOVING_HAND.w, MOVING_HAND.h);
    Gfx2DEndDraw();
  }
}
#pragma pop

/* tu file DrawMenuFrame */
#pragma push
void Gfx2DFlipPictureX(void);

// what comes next is a part of a frame, with its size in T
static inline void use_frame_picture(Tex *T, s32 PICTURE) {
  TexturesInitTexObj(lbl_803757BC, &T->obj, PICTURE);
  T->w = GXGetTexObjWidth(&T->obj);
  T->h = GXGetTexObjHeight(&T->obj);
  Gfx2DStateBegin();
  Gfx2DStateTexture(&T->obj, 0x10);
  Gfx2DStateEnd();
}

// the frames of the menus on the map
#define FRAME_SILVER 0
#define FRAME_NARROW 1
#define FRAME_BRONZE 2
// the narrow one with a more solid background
#define FRAME_NARROW_SOLID 3

#pragma force_active on
// draws the frame of a menu with its background. the silver and the narrow one always have the width of their pictures
void DrawMenuFrame(s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 FRAME) {
  Tex SOLID;
  Tex SILVER;
  Tex NARROW;
  Tex BRONZE;
  if (FRAME == FRAME_NARROW_SOLID) {
    use_frame_picture(&SOLID, XINFO_NARROW_FILL);
    WIDTH = SOLID.w;
    Gfx2DBeginDraw(1);
    Gfx2DSetRect(X + 4, Y + 8, WIDTH, HEIGHT - 16);
    Gfx2DSetDrawAlpha(0xD1);
    Gfx2DEndDraw();
    goto frame;
  } else if (FRAME == FRAME_SILVER) {
    use_frame_picture(&SILVER, XINFO_SILVER_FILL);
    WIDTH = SILVER.w;
    Gfx2DBeginDraw(1);
    Gfx2DSetRect(X + 4, Y + 14, WIDTH, HEIGHT - 28);
    Gfx2DSetDrawAlpha(0xB3);
    Gfx2DEndDraw();
    move_depth(-1.0f);
    use_frame_picture(&SILVER, XINFO_SILVER_TOP);
    Gfx2DBeginDraw(1);
    Gfx2DSetRect(X, Y, SILVER.w, SILVER.h);
    Gfx2DEndDraw();
    use_frame_picture(&SILVER, XINFO_SILVER_BOTTOM);
    Gfx2DBeginDraw(1);
    Gfx2DSetRect(X, Y + HEIGHT - SILVER.h, SILVER.w, SILVER.h);
    Gfx2DEndDraw();
    use_frame_picture(&SILVER, XINFO_SILVER_SIDE);
    Gfx2DBeginDraw(1);
    Gfx2DSetRect(X, Y + 24, SILVER.w, HEIGHT - 48);
    Gfx2DEndDraw();
    Gfx2DBeginDraw(1);
    Gfx2DSetRect(X + WIDTH, Y + 24, SILVER.w, HEIGHT - 48);
    Gfx2DFlipPictureX();
    Gfx2DEndDraw();
    move_depth(ONE_NUMBER);
  } else if (FRAME == FRAME_NARROW) {
    use_frame_picture(&NARROW, XINFO_NARROW_FILL);
    WIDTH = NARROW.w;
    Gfx2DBeginDraw(1);
    Gfx2DSetRect(X + 4, Y + 8, WIDTH, HEIGHT - 16);
    Gfx2DSetDrawAlpha(0xB3);
    Gfx2DEndDraw();
  frame:
    move_depth(-1.0f);
    use_frame_picture(&NARROW, XINFO_NARROW_TOP);
    Gfx2DBeginDraw(1);
    Gfx2DSetRect(X, Y, NARROW.w, NARROW.h);
    Gfx2DEndDraw();
    use_frame_picture(&NARROW, XINFO_NARROW_BOTTOM);
    Gfx2DBeginDraw(1);
    Gfx2DSetRect(X, Y + HEIGHT - NARROW.h, NARROW.w, NARROW.h);
    Gfx2DEndDraw();
    use_frame_picture(&NARROW, XINFO_NARROW_SIDE);
    Gfx2DBeginDraw(1);
    Gfx2DSetRect(X + 1, Y + 16, NARROW.w, HEIGHT - 32);
    Gfx2DEndDraw();
    Gfx2DBeginDraw(1);
    Gfx2DSetRect(X + WIDTH - 1, Y + 16, NARROW.w, HEIGHT - 32);
    Gfx2DFlipPictureX();
    Gfx2DEndDraw();
    move_depth(ONE_NUMBER);
  } else if (FRAME == FRAME_BRONZE) {
    use_frame_picture(&BRONZE, XINFO_BRONZE_FILL);
    Gfx2DBeginDraw(1);
    Gfx2DSetRect(X + 4, Y + 14, WIDTH - 8, HEIGHT - 28);
    Gfx2DSetDrawAlpha(0xB3);
    Gfx2DEndDraw();
    move_depth(-1.0f);
    use_frame_picture(&BRONZE, XINFO_BRONZE_TOP);
    Gfx2DBeginDraw(1);
    Gfx2DSetRect(X, Y, WIDTH, BRONZE.h);
    Gfx2DEndDraw();
    use_frame_picture(&BRONZE, XINFO_BRONZE_BOTTOM);
    Gfx2DBeginDraw(1);
    Gfx2DSetRect(X, Y + HEIGHT - BRONZE.h, WIDTH, BRONZE.h);
    Gfx2DEndDraw();
    use_frame_picture(&BRONZE, XINFO_BRONZE_SIDE);
    Gfx2DBeginDraw(1);
    Gfx2DSetRect(X, Y + 24, BRONZE.w, HEIGHT - 48);
    Gfx2DEndDraw();
    Gfx2DBeginDraw(1);
    Gfx2DSetRect(X + WIDTH - 8, Y + 24, BRONZE.w, HEIGHT - 48);
    Gfx2DFlipPictureX();
    Gfx2DEndDraw();
    move_depth(ONE_NUMBER);
  }
}
#pragma pop

/* tu file DrawUseText */
#pragma push
#pragma force_active on
void DrawUseText(void) {
  use_text();
}
#pragma pop

/* tu file DrawMoveDepth */
#pragma push
#pragma force_active on
void DrawMoveDepth(f32 STEP) {
  move_depth(STEP);
}
#pragma pop

/* tu file WindowTexturesLoad */
#pragma push
#pragma force_active on
// loads route.tpl, and xinfo.tpl in the language of the game
void WindowTexturesLoad(void) {
  char PATH[0x48];
  TexturesLoadSlot(&lbl_803757B8, "window/route.tpl");
  LanguagePath(PATH, "window/", "xinfo.tpl");
  TexturesLoadSlot(&lbl_803757BC, PATH);
}
#pragma pop
