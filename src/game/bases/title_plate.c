#include "m2c/m2c_prelude.h"
#include "game/proto/tex_db.h"
#include "game/proto/text_functions.h"
#include "game/menu/help_window_record.h"
#include "game/proto/text_color_get.h"
#include "game/text/text_colors.h"
#ifndef __MWERKS__
#include "game/bases/bases_help_window.h"
#endif
#pragma force_active off
#pragma readonly_strings on

/* tu file TitlePictureDrawBox */
#pragma push
#pragma cplusplus on
#include "game/proto/Prim2D.h"

#include "game/menu/ui_constructors.h"

extern "C" {
void TitleBandDraw(s16 X, s16 Y, u16 FLAGS);
void TitlePlateDraw(s16 X, s16 Y, u8 PICTURE, u16 FLAGS);
void TitleTallPlateDraw(s16 X, s16 Y, u8 PICTURE, u16 FLAGS);

#pragma push
#pragma force_active on
// the box of a title with a picture: the plate goes on its upper edge
void TitlePictureDrawBox(V8029DD20 *TITLE, BasesListProc *OWNER) {
  TITLE->V2(OWNER);
  TitleBandDraw(0, 0, 0x10);
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth((-0.100000001f));
  Gfx2DStateEnd();
  switch (TITLE->PLATE) {
  case 0:
    TitlePlateDraw(TITLE->PLATE_X, -0x18, TITLE->PICTURE, 0x10);
    break;
  case 1:
    TitleTallPlateDraw(TITLE->PLATE_X, -0x18, TITLE->PICTURE, 0x10);
    break;
  }
}
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file TitleDrawBox */
#pragma push
#pragma cplusplus on

extern "C" {
#pragma push
#pragma force_active on
// the box of a title
void TitleDrawBox(V8029DD4C *TITLE, BasesListProc *OWNER) {
  TITLE->V2(OWNER);
  TitleBandDraw(0, 0, 0x10);
}
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file HelpLineDraw */
#pragma push
#pragma cplusplus on
#pragma force_active off
#pragma pool_strings on
#include "game/str.h"

extern "C" {
#include "game/proto/str_chars.h"
}
#include "game/proto/help_window.h"
extern "C" {
#ifdef PORT_GAME_SDK
char *strstr(char *TEXT, const char *WORD);

char *strcpy(char *, const char *);
char *strcat(char *, const char *);
u32 strlen(const char *);
#endif
s32 TextWidth(const char *TEXT, s32 LENGTH, f32 SCALE);
s32 TextLineHeight(s32 FONT, f32 SCALE);
}

/* strings of the earlier functions in the native tu, ahead of this function's in the pool (shift-jis) */
#pragma push
#pragma force_active off
extern "C" void HelpLineDraw_pad(void) {
  strlen("\x82\xc8\x82\xb5");
  strlen("\x83\x76\x83\x8c\x83\x43\x83\x84\x81\x5b");
  strlen("\x82\x62\x82\x6f");
  strlen("-");
  strlen("C");
  strlen("B");
  strlen("A");
}
#pragma pop

#ifdef __MWERKS__
// as whole words, the function below needs them so
static inline s32 margin_left_word(V8029DD78 *LINE) { return LINE->MARGIN_LEFT; }
static inline s32 margin_top_word(V8029DD78 *LINE) { return LINE->MARGIN_TOP; }
static inline s32 margin_right_word(V8029DD78 *LINE) { return LINE->MARGIN_RIGHT; }

// while the help window is open the line only has the icon of the button and what it does then, to close the window. a note has
// no line
static inline void set_help_text(V8029DD78 *LINE, Str *TEXT) {
  char BUFFER[0x100];
  if (!(u8)HelpIsOpen(&lbl_8033AD68)) {
    return;
  }
  if (lbl_8033AD68.KIND == 0) {
    char *ICON;
    strcpy(BUFFER, StrChars(TEXT));
    ICON = strstr(BUFFER, "#P03");
    if (ICON == NULL) {
      return;
    }
    ICON[5] = 0;
    strcat(BUFFER, MessageGet("MESS_BASES_HELP_STR"));
  } else {
    strcpy(BUFFER, "");
  }
  StrAssignChars(&LINE->LABEL, (sptr)BUFFER, strlen(BUFFER));
}

#pragma force_active on
// draws the help line. its own text is put back afterwards
extern "C" void HelpLineDraw(V8029DD78 *LINE, BasesListProc *OWNER) {
  s16 WIDTH;
  s16 SIZE;
  s16 MARGIN;
  s16 X;
  s32 Y;
  const char *TEXT;
  Str SAVED(StrChars(&LINE->LABEL));

  set_help_text(LINE, &SAVED);
  LINE->V8(OWNER);
  LINE->V3(OWNER);
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth((-1.0f));
  Gfx2DStateTexture(0, LINE->DRAW_FLAGS | 0x13);
  Gfx2DStateEnd();
  WIDTH = (s16)(LINE->RIGHT - LINE->LEFT) - (margin_left_word(LINE) + margin_right_word(LINE));
  if (StrChars(&LINE->LABEL) != NULL) {
    switch (LINE->ALIGN) {
    case LABEL_LEFT:
      X = margin_left_word(LINE);
      break;
    case LABEL_CENTER:
      TEXT = StrChars(&LINE->LABEL);
      MARGIN = margin_left_word(LINE);
      X = MARGIN + ((WIDTH - TextWidth(TEXT, -1, (1.0f))) >> 1);
      break;
    case LABEL_RIGHT:
      TEXT = StrChars(&LINE->LABEL);
      MARGIN = margin_right_word(LINE);
      SIZE = LINE->RIGHT - LINE->LEFT;
      X = SIZE - (MARGIN + TextWidth(TEXT, -1, (1.0f)));
      break;
    }
    MARGIN = margin_top_word(LINE);
    SIZE = LINE->BOTTOM - LINE->TOP;
    Y = (s16)((MARGIN + (SIZE - TextLineHeight(-1, (1.0f)))) >> 1);
    Gfx2DBeginDraw(6);
    Gfx2DSetTextPosition(X, Y);
    Gfx2DSetGXColor(*TextColorGet(LINE->COLOR));
    Gfx2DSetText(StrChars(&LINE->LABEL));
    Gfx2DEndDraw();
  }
  {
    char *OWN = StrChars((const StrRaw *)&SAVED);
    StrAssignChars(&LINE->LABEL, (sptr)OWN, strlen(OWN));
  }
}
#else
extern "C" void HelpLineDraw(V8029DD78 *LINE, BasesListProc *OWNER) {
  LINE->V4(OWNER);
}
#endif
#pragma pop

/* tu file HelpLineDrawBand */
#pragma push
#pragma cplusplus on

extern "C" void HelpBandDrawFading(s32 X, s32 Y, s16 WIDTH, s16 HEIGHT, s32 FLAGS);
extern "C" void HelpBandDraw(s32 X, s32 Y, s16 WIDTH, s16 HEIGHT, s32 FLAGS);

#pragma force_active on
// the band behind the help line
extern "C" void HelpLineDrawBand(V8029DD78 *LINE, BasesListProc *OWNER) {
  LINE->V2(OWNER);
  switch (LINE->STYLE) {
  case 0:
    HelpBandDrawFading(0, 0, LINE->RIGHT - LINE->LEFT, LINE->BOTTOM - LINE->TOP, 0x10);
    break;
  case 1:
    HelpBandDraw(0, 0, LINE->RIGHT - LINE->LEFT, LINE->BOTTOM - LINE->TOP, 0x10);
    break;
  }
}
#pragma pop

#ifndef __MWERKS__
BasesHelpWindow::BasesHelpWindow(s16 LAYER, const f32 &ZERO)
  : V8029DD78(0, 0x190, 0x260, 0x30, LAYER, ZERO) {
  ID = -0x1000;
  DRAW_FLAGS |= 0x10;
  ALIGN = 1;
  port_str_init(&LABEL, "");
}

void BasesHelpWindow::set_label(const char *KEY) {
  const char *TEXT = MessageGet(KEY);
  StrAssignChars(&LABEL, (sptr)TEXT, strlen(TEXT));
}

V8029DD78::~V8029DD78() = default;

void V8029DD78::V4(BasesListProc *OWNER) {
  const char *TEXT = LABEL.data;
  char BUFFER[0x100];
  if (TEXT != NULL && (u8)HelpIsOpen(&lbl_8033AD68)) {
    if (lbl_8033AD68.KIND != 0) {
      TEXT = "";
    } else {
      const char *MARKER = NULL;
      for (u32 i = 0; i + 4 <= LABEL.size; i++) {
        if (TEXT[i] == '#' && TEXT[i + 1] == 'P' && TEXT[i + 2] == '0' && TEXT[i + 3] == '3') {
          MARKER = TEXT + i;
          break;
        }
      }
      if (MARKER != NULL) {
        const char *SUFFIX = MessageGet("MESS_BASES_HELP_STR");
        const u32 OFFSET = MARKER - TEXT + 5;
        const u32 PREFIX = OFFSET < LABEL.size ? OFFSET : LABEL.size;
        const u32 LENGTH = strlen(SUFFIX);
        if (PREFIX + LENGTH < sizeof(BUFFER)) {
          for (u32 i = 0; i < PREFIX; i++) BUFFER[i] = TEXT[i];
          for (u32 i = 0; i <= LENGTH; i++) BUFFER[PREFIX + i] = SUFFIX[i];
          TEXT = BUFFER;
        }
      }
    }
  }
  V2(OWNER);
  if (STYLE == 0) HelpBandDrawFading(0, 0, RIGHT - LEFT, BOTTOM - TOP, 0x10);
  if (STYLE == 1) HelpBandDraw(0, 0, RIGHT - LEFT, BOTTOM - TOP, 0x10);
  draw_label(OWNER, TEXT);
}

void V8029DDA4::V8(BasesListProc *) {
}

void V8029DDA4::V4(BasesListProc *OWNER) {
  LabelDraw(this, OWNER);
}

void V8029DD4C::V8(BasesListProc *OWNER) {
  TitleDrawBox(this, OWNER);
}

void V8029DD20::V8(BasesListProc *OWNER) {
  TitlePictureDrawBox(this, OWNER);
}

void V8029DDA4::draw_label(BasesListProc *OWNER, const char *TEXT) {
  V3(OWNER);
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(-1.0f);
  Gfx2DStateTexture(0, DRAW_FLAGS | 0x13);
  Gfx2DStateEnd();
  if (TEXT == NULL) return;

  const s16 WIDTH = RIGHT - LEFT;
  const s16 HEIGHT = BOTTOM - TOP;
  s16 X = MARGIN_LEFT;
  if (ALIGN == LABEL_CENTER) X += (WIDTH - MARGIN_LEFT - MARGIN_RIGHT - TextWidth(TEXT, -1, 1.0f)) >> 1;
  if (ALIGN == LABEL_RIGHT) X = WIDTH - MARGIN_RIGHT - TextWidth(TEXT, -1, 1.0f);
  const s16 Y = (MARGIN_TOP + HEIGHT - TextLineHeight(-1, 1.0f)) >> 1;
  Gfx2DBeginDraw(6);
  Gfx2DSetTextPosition(X, Y);
  Gfx2DSetGXColor(*TextColorGet(COLOR));
  Gfx2DSetText(TEXT);
  Gfx2DEndDraw();
}

#endif

/* tu file LabelDraw */
#pragma push
#pragma cplusplus on

extern "C" {
static inline s16 margin_left(const V8029DDA4 *LABEL) { return LABEL->MARGIN_LEFT; }
static inline s16 margin_right(const V8029DDA4 *LABEL) { return LABEL->MARGIN_RIGHT; }
static inline s16 margin_top(const V8029DDA4 *LABEL) { return LABEL->MARGIN_TOP; }
static inline s32 centered_x(s16 MARGIN, s16 WIDTH, char *TEXT) {
  return MARGIN + ((WIDTH - TextWidth(TEXT, -1, (1.0f))) >> 1);
}

static inline s32 right_x(s16 WIDTH, s16 MARGIN, char *TEXT) {
  return WIDTH - (MARGIN + TextWidth(TEXT, -1, (1.0f)));
}

static inline s16 middle_y(s16 HEIGHT, s16 MARGIN) {
  return (MARGIN + (HEIGHT - TextLineHeight(-1, (1.0f)))) >> 1;
}

#pragma push
#pragma force_active on
// draws a label: its box, then the text
void LabelDraw(V8029DDA4 *WINDOW, BasesListProc *OWNER) {
  s16 WIDTH;
  s16 X;
  s16 Y;

  WINDOW->V8(OWNER);
  WINDOW->V3(OWNER);
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth((-1.0f));
  Gfx2DStateTexture(0, WINDOW->DRAW_FLAGS | 0x13);
  Gfx2DStateEnd();
  WIDTH = (s16)(WINDOW->RIGHT - WINDOW->LEFT) - (WINDOW->MARGIN_LEFT + WINDOW->MARGIN_RIGHT);
  if (StrChars(&WINDOW->LABEL) == 0) {
    return;
  }
  switch (WINDOW->ALIGN) {
  case LABEL_LEFT:
    X = WINDOW->MARGIN_LEFT;
    break;
  case LABEL_CENTER:
    X = centered_x(margin_left(WINDOW), WIDTH, StrChars(&WINDOW->LABEL));
    break;
  case LABEL_RIGHT:
    X = right_x(WINDOW->RIGHT - WINDOW->LEFT, margin_right(WINDOW), StrChars(&WINDOW->LABEL));
    break;
  }
  Y = middle_y(WINDOW->BOTTOM - WINDOW->TOP, margin_top(WINDOW));
  Gfx2DBeginDraw(6);
  Gfx2DSetTextPosition(X, Y);
  Gfx2DSetGXColor(*TextColorGet(WINDOW->COLOR));
  Gfx2DSetText(StrChars(&WINDOW->LABEL));
  Gfx2DEndDraw();
}
#pragma pop
#pragma force_active off
}

// native pool tail: the weak basic_string code of this tu pools its error strings after the functions
#pragma pool_strings on
extern "C" void LabelDraw_pad(void) {
  strlen("string constructor: n > max_size\n");
  strlen("basic_string::length error.  Resizing out of range\n");
  strlen("Memory allocation failure");
}
#pragma pop
