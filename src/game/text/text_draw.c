#include "m2c/m2c_prelude.h"
#include "game/port_text_log.h"
#include "game/port_button_icons.h"
#include "game/gx_batch.h"
#include "game/proto/gfx_functions.h"
#include "game/system/global_destructors.h"
#ifndef __MWERKS__
PORT_C_BEGIN
s32 FontTakeLetter(const char **ps);
s32 FontLetterAdvance(const u8 *s);
PORT_C_END
#endif
#include "game/game_new.h"
#include "game/proto/file_cache.h"
#ifndef __MWERKS__
#include "m2c/port_runtime.h"
#include "game/text/font_file.h"
#endif
#ifdef PORT_GAME_SDK
#include <dolphin/gx/GXEnum.h>
#endif
#include "game/gfx/texture_palette.h"
#include "game/proto/texture_image.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
static void tu_pool_lbl_80270B40(const char **P) {
  P[0] = "Fonts/fe_font.gcf";
  P[1] = "Fonts/talk.gcf";
  P[2] = "Fonts/bigkana.gcf";
  P[3] = "Fonts/alpha.gcf";
  P[4] = "window/icon.tpl";
}
void TextIconsBegin(void);
void TextIconsEnd(void);
#pragma push
#pragma cplusplus on
#include "game/text/text_icon_sheet.h"
extern "C" {
void TextIconsLoadPicture(TextIconSheet *SHEET);
}
#pragma pop
// the same sheet for c
typedef struct TextIcons {
  void *VTABLE;
  struct ResFixHdr *ICON;
} TextIcons;
TextIcons *TextIconsDestroy(TextIcons *SHEET, s16 FLAGS);
char *TextIconsFileName(void);
s32 TextIconsIconWidth(void);
s32 TextIconsIconHeight(void);

#pragma push
#pragma cplusplus on
#include "game/gxcolor.h"
extern "C" {
PORT_SECTION(".sdata2") GXColor lbl_80376EE8 = { 0xff, 0xff, 0xff, 0xff };
}
#include "game/vec3.h"
extern "C" {
s32 TextIconsRowCount(TextIconSheet *SHEET);
s32 TextIconsColumnCount(TextIconSheet *SHEET);
u16 TextIconsPictureHeight(TextIconSheet *SHEET);
u16 TextIconsPictureWidth(TextIconSheet *SHEET);
s32 TextIconsPaletteSlot(void);
s32 TextIconsPictureIndex(void);
void TextIconsDraw(TextIconSheet *SHEET, s32 ICON, GXColor COLOR, f32 X, f32 Y, f32 Z);
void TextIconsLoadMatrix(TextIconSheet *SHEET);
}

#pragma force_active on
extern "C" {
// where the eight black copies go that make an outline. TextDraw fills in the four slanted ones
PORT_SECTION(".data") Vec lbl_8028D800[8] = { { 1.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f }, { -1.0f, 0.0f, 0.0f }, { 0.0f, -1.0f, 0.0f } };
// the vtable of a sheet without a picture, and lbl_8028DE14 the one of the text's icons
PORT_SECTION(".data") void * lbl_8028D860[17] = {(void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)&TextIconsBegin, (void *)&TextIconsEnd, (void *)&TextIconsLoadPicture, (void *)&TextIconsLoadMatrix, (void *)&TextIconsDraw, (void *)0x00000000, (void *)&TextIconsPictureIndex, (void *)&TextIconsPaletteSlot, (void *)&TextIconsPictureWidth, (void *)&TextIconsPictureHeight, (void *)&TextIconsColumnCount, (void *)&TextIconsRowCount, (void *)0x00000000, (void *)0x00000000};
}
#pragma pop
static f32 SEED_80376EEC(void) {
  return 1.0f;
}
PORT_SECTION(".sdata2") f32 lbl_80376EF0 = 0.015625f;
#define K_1_64 lbl_80376EF0
PORT_SECTION(".sdata2") f32 lbl_80376EF4 = 0.0625f;
#define K_1_16 lbl_80376EF4
static f32 SEED_80376EF8(void) {
  return 0.0f;
}
static f32 SEED_80376EFC(void) {
  return 0.003921568859368563f;
}
static f32 SEED_80376F00(void) {
  return 0.5f;
}
static f32 SEED_80376F04(void) {
  return 24.0f;
}
PORT_SECTION(".sdata2") f32 lbl_80376F08 = 0.00390625f;
#define K_1_256 lbl_80376F08
static f64 SEED_80376F10(void) {
  return 0.7853981852531433;
}
static f64 SEED_80376F18(void) {
  return 2.356194496154785;
}
static f64 SEED_80376F20(void) {
  return 3.9269909858703613;
}
static f64 SEED_80376F28(void) {
  return 5.4977874755859375;
}
static f32 SEED_UNSIGNED(u32 VALUE) {
  return (f32)VALUE;
}
static f32 SEED_SIGNED(s32 VALUE) {
  return (f32)VALUE;
}
extern void * lbl_8028DE14[];

/* tu file TextDraw */
#pragma push
#pragma cplusplus on
#ifdef PORT_GAME_SDK
#include "game/tex_obj.h"
typedef TexObj GXTexObj;
#endif
#include "game/mtx.h"
// the parts of a font file and of one of its letters that the drawing needs
typedef struct TextFont { u8 pad0[8]; u16 BASELINE; u8 padA[0xE]; u16 FORMAT; u8 pad1A[4]; u16 SHEET_WIDTH; u16 SHEET_HEIGHT; } TextFont;
typedef struct TextLetter { u8 pad0[8]; u8 WIDTH; u8 HEIGHT; s8 LEFT; s8 TOP; } TextLetter;
#include "game/ppcwgpipe.h"
#define GXWGFifo (*(volatile PPCWGPipe *)0xCC008000)
extern "C" {
void *FontGetCurrentFile(void);
#ifdef __MWERKS__
GXColor *TextColorGet(s32 idx);
#else
GXColor *TextColorGet(u8 idx);
#endif
s32 FontLineHeight(void);
TextLetter *FontFindLetter(char *TEXT);
char *FontGetLetter(char *TEXT, void **PICTURE, s32 *U, s32 *V, s32 *ADVANCE);
#ifdef PORT_GAME_SDK
void GXBegin(s32, s32, u16);
s32 GXGetTexObjMinFilt(GXTexObj *);
void GXInitTexObj(GXTexObj *, void *, u16, u16, s32, s32, s32, u8);
void GXInitTexObjFilter(GXTexObj *, s32, s32);
void GXLoadTexMtxImm(void *, s32, s32);
void GXLoadTexObj(GXTexObj *, s32);
void PSMTXScale(void *, f32, f32, f32);
f64 cos(f64);
f64 sin(f64);
#endif
}
#include "game/text/font_numbers.h"
#ifndef __MWERKS__
extern "C" {
void *lbl_802B9300[FONTS];
}
#endif
extern "C" {
#ifdef __MWERKS__
extern Mgr80375408 *lbl_80375408;
#else
static Mgr80375408 lbl_80375400;
static Mgr80375408 *lbl_80375408;
#endif
// the last result of multiply_color, and whether the slanted directions of the outline are there
extern GXColor lbl_80375414;
extern s8 lbl_80375418;
}

#ifndef PORT_AURORA
static inline void GXPosition3f32(const f32 x, const f32 y, const f32 z) { GXWGFifo.f32 = x; GXWGFifo.f32 = y; GXWGFifo.f32 = z; }
static inline void GXColor4u8(const u8 r, const u8 g, const u8 b, const u8 a) { GXWGFifo.u8 = r; GXWGFifo.u8 = g; GXWGFifo.u8 = b; GXWGFifo.u8 = a; }
static inline void GXTexCoord2f32(const f32 s, const f32 t) { GXWGFifo.f32 = s; GXWGFifo.f32 = t; }
#endif

// reads a number of so many hex digits and goes on behind it
static inline s32 read_hex(char *&TEXT, u8 DIGITS) {
  u8 *VALUES = (u8 *)__alloca(DIGITS);
  u8 i;
  s32 NUMBER;
  s16 j;
  s16 SHIFT;
  for (i = 0; i < DIGITS; i++) {
    s8 LETTER = *TEXT++;
    if (LETTER >= '0' && LETTER <= '9') {
      VALUES[i] = LETTER - '0';
    } else if (LETTER >= 'a' && LETTER <= 'f') {
      VALUES[i] = LETTER - 'a' + 10;
    } else if (LETTER >= 'A' && LETTER <= 'F') {
      VALUES[i] = LETTER - 'A' + 10;
    }
  }
  NUMBER = 0;
  SHIFT = 0;
  for (j = DIGITS - 1; j >= 0; j--, SHIFT += 4) {
    NUMBER += VALUES[j] << SHIFT;
  }
  return NUMBER;
}

static inline GXColor multiply_color(u8 RED, u8 GREEN, u8 BLUE, u8 ALPHA, GXColor *BY) {
  lbl_80375414.r = 0.003921569f * (RED * BY->r);
  lbl_80375414.g = 0.003921569f * (GREEN * BY->g);
  lbl_80375414.b = 0.003921569f * (BLUE * BY->b);
  lbl_80375414.a = 0.003921569f * (ALPHA * BY->a);
  return lbl_80375414;
}

#ifdef PORT_AURORA
#define SEND_BLACK(ALPHA) GXColor4u8(0, 0, 0, (u8)(ALPHA))
#else
#define SEND_BLACK(ALPHA) GXWGFifo.u8 = 0; GXWGFifo.u8 = 0; GXWGFifo.u8 = 0; GXWGFifo.u8 = ALPHA
#endif
// the four corners of a letter, clockwise from the upper left one. the slant has moved the upper and the lower edge
#define SEND_LETTER() \
  GXPosition3f32(X0, Y0, Z); \
  GXColor4u8(UPPER.r, UPPER.g, UPPER.b, UPPER.a); \
  GXTexCoord2f32(U0, V0); \
  GXPosition3f32(X1, Y0, Z); \
  GXColor4u8(UPPER.r, UPPER.g, UPPER.b, UPPER.a); \
  GXTexCoord2f32(U1, V0); \
  GXPosition3f32(X2, Y1, Z); \
  GXColor4u8(LOWER.r, LOWER.g, LOWER.b, LOWER.a); \
  GXTexCoord2f32(U1, V1); \
  GXPosition3f32(X3, Y1, Z); \
  GXColor4u8(LOWER.r, LOWER.g, LOWER.b, LOWER.a); \
  GXTexCoord2f32(U0, V1)

#pragma use_lmw_stmw on
#pragma push
#pragma force_active on
// draws a text. codes in it change how it goes on, the small letter mostly takes back what the large one did:
//   #Cxx a colour of text_colors.h, #c back to the one before, #Rxx #Gxx #Bxx #Axx one part of the colour
//   #Sxx the size in 64ths, #Xxx and #Yxx only the width or the height
//   #Ixx leans the letters, in 16ths of their size
//   #E a shadow, #O an outline, #D everything back to normal
//   #Pxxx an icon, #Fxx another font, ## the sign itself
// SHADOW and OUTLINE are how far those reach in 256ths of a pixel, 0 for a text without. BRIGHTNESS is 128 for the plain colour, and
// the two colours tint the upper and the lower edge of the letters
extern "C" void TextDraw(f32 LEFT, f32 TOP, f32 Z, f32 SCALE, f32 SLANT, s16 SHADOW, s16 OUTLINE, u8 BRIGHTNESS, GXColor *__restrict TOP_COLOR, GXColor *__restrict BOTTOM_COLOR, char *TEXT) {
  f32 SCALE_X;
  f32 SCALE_Y;
  f32 CODE_SCALE_X;
  Mtx MATRIX;
  GXTexObj TEXTURE;
  Mgr80375408 *ICONS;
  s32 LIGHT;
  TextFont *FONT;
  void *LOADED;
  bool HAS_SHADOW;
  bool HAS_OUTLINE;
  u8 LAST_RED;
  u8 LAST_GREEN;
  u8 LAST_BLUE;
  u8 LAST_ALPHA;
  u8 CHANGED;
  s32 ICON;
  s32 i;
  f32 CODE_SCALE_Y;
  f32 SLANT_NOW;
  f32 X;
  f32 ADVANCE;
  char LETTER;

  PORT_TEXT_DRAWN(TEXT);
  FONT = (TextFont *)FontGetCurrentFile();
  SLANT_NOW = SLANT;
  CODE_SCALE_Y = CODE_SCALE_X = 1.0f;
  HAS_SHADOW = SHADOW != 0;
  HAS_OUTLINE = OUTLINE != 0;
  GXColor COLOR = lbl_80376EE8;
  LOADED = NULL;
  // how far, if a code asks for one
  if (!HAS_SHADOW) {
    SHADOW = 0x200;
  }
  if (!HAS_OUTLINE) {
    OUTLINE = 0x100;
  }
  if ((ICONS = lbl_80375408) != NULL) {
    ICONS->load_picture();
    ICONS->load_picture_matrix();
  }
  PSMTXScale(MATRIX, 1.0f / FONT->SHEET_WIDTH, 1.0f / FONT->SHEET_HEIGHT, 1.0f);
  GXLoadTexMtxImm(MATRIX, 0x1e, PORT_SDK_ENUM(GXTexMtxType, 1));
  LIGHT = BRIGHTNESS;
  X = LEFT;
  while ((LETTER = *TEXT) != 0) {
    ICON = -1;
    if (LETTER == '#') {
      LETTER = TEXT[1];
      TEXT += 2;
      switch (LETTER) {
      case 'C':
        LAST_RED = COLOR.r;
        LAST_GREEN = COLOR.g;
        LAST_BLUE = COLOR.b;
        LAST_ALPHA = COLOR.a;
        COLOR = *TextColorGet((u8)read_hex(TEXT, 2));
        continue;
      case 'R':
        COLOR.r = read_hex(TEXT, 2);
        continue;
      case 'G':
        COLOR.g = read_hex(TEXT, 2);
        continue;
      case 'B':
        COLOR.b = read_hex(TEXT, 2);
        continue;
      case 'A':
        COLOR.a = read_hex(TEXT, 2);
        continue;
      case 'c':
        COLOR.a = LAST_ALPHA;
        COLOR.r = LAST_RED;
        COLOR.g = LAST_GREEN;
        COLOR.b = LAST_BLUE;
        continue;
      case 'S': {
        u32 NUMBER = read_hex(TEXT, 2);
        CODE_SCALE_Y = NUMBER * K_1_64;
        CODE_SCALE_X = CODE_SCALE_Y;
        continue;
      }
      case 's':
        CODE_SCALE_Y = 1.0f;
        CODE_SCALE_X = CODE_SCALE_Y;
        continue;
      case 'X': {
        u32 NUMBER = read_hex(TEXT, 2);
        CODE_SCALE_X = NUMBER * K_1_64;
        continue;
      }
      case 'x':
        CODE_SCALE_X = 1.0f;
        continue;
      case 'Y': {
        u32 NUMBER = read_hex(TEXT, 2);
        CODE_SCALE_Y = NUMBER * K_1_64;
        continue;
      }
      case 'y':
        CODE_SCALE_Y = 1.0f;
        continue;
      case 'I': {
        u32 NUMBER = read_hex(TEXT, 2);
        SLANT_NOW = NUMBER * K_1_16;
        continue;
      }
      case 'i':
        SLANT_NOW = 0.0f;
        continue;
      case 'E':
        HAS_SHADOW = 1;
        continue;
      case 'e':
        HAS_SHADOW = 0;
        continue;
      case 'O':
        HAS_OUTLINE = 1;
        continue;
      case 'o':
        HAS_OUTLINE = 0;
        continue;
      case 'D':
        COLOR = *TextColorGet(1);
        CODE_SCALE_Y = 1.0f;
        HAS_SHADOW = 0;
        HAS_OUTLINE = 0;
        CODE_SCALE_X = CODE_SCALE_Y;
        SLANT_NOW = 0.0f;
        continue;
      case '#':
        TEXT--;
        break;
      case 'P':
        ICON = read_hex(TEXT, 3);
        break;
      case 'F':
        set_font(read_hex(TEXT, 2));
        FONT = (TextFont *)FontGetCurrentFile();
        PSMTXScale(MATRIX, 1.0f / FONT->SHEET_WIDTH, 1.0f / FONT->SHEET_HEIGHT, 1.0f);
        GXLoadTexMtxImm(MATRIX, 0x1e, PORT_SDK_ENUM(GXTexMtxType, 1));
        continue;
      }
    }
    GXColor LIT;
    LIT.r = (COLOR.r * LIGHT) >> 7;
    LIT.g = (COLOR.g * LIGHT) >> 7;
    LIT.b = (COLOR.b * LIGHT) >> 7;
    LIT.a = COLOR.a;
    GXColor UPPER = multiply_color(LIT.r, LIT.g, LIT.b, LIT.a, TOP_COLOR);
    GXColor LOWER = multiply_color(LIT.r, LIT.g, LIT.b, LIT.a, BOTTOM_COLOR);
    SCALE_X = CODE_SCALE_X * SCALE;
    SCALE_Y = CODE_SCALE_Y * SCALE;
    if (ICON >= 0) {
      s32 HEIGHT;
      ICONS->begin_icons();
      HEIGHT = FontLineHeight();
      LIT.r = LIT.g = LIT.b = (LIGHT * 0xff) >> 7;
      LIT.a = (UPPER.a + LOWER.a + 1) >> 1;
      {
        f32 MIDDLE = 0.5f * (SCALE_Y * HEIGHT - 24.0f);
        ICONS->draw(ICON, &LIT, X, TOP + MIDDLE, Z, SCALE_Y * HEIGHT);
      }
      ICONS->begin_letters();
      ADVANCE = ICONS->icon_width();
    } else {
      void *PICTURE;
      s32 LETTER_U;
      s32 LETTER_V;
      s32 ADVANCE_UNITS;
      TextLetter *SHAPE = FontFindLetter(TEXT);
      f32 SHAPE_WIDTH = SHAPE->WIDTH;
      f32 SHAPE_HEIGHT = SHAPE->HEIGHT;
      f32 WIDTH = SHAPE_WIDTH * SCALE_X;
      f32 HEIGHT = SHAPE_HEIGHT * SCALE_Y;
      f32 X_LEFT = (f32)SHAPE->LEFT * SCALE_X + X;
      f32 Y0 = -((f32)SHAPE->TOP * SCALE_Y - ((f32)FONT->BASELINE * SCALE_Y + TOP));
      f32 LEAN = SLANT_NOW * SCALE_X;
      f32 LEAN_TOP = LEAN * ((f32)SHAPE->TOP / (f32)FONT->BASELINE);
      f32 LEAN_BOTTOM = LEAN * ((f32)(SHAPE->TOP - SHAPE->HEIGHT) / (f32)FONT->BASELINE);
      f32 U0, U1, V0, V1;
      f32 X0, X1, X2, Y1, X3;
      CHANGED = 0;
      TEXT = FontGetLetter(TEXT, &PICTURE, &LETTER_U, &LETTER_V, &ADVANCE_UNITS);
      U0 = LETTER_U;
      U1 = U0 + SHAPE_WIDTH;
      V0 = LETTER_V;
      V1 = V0 + SHAPE_HEIGHT;
      ADVANCE = ADVANCE_UNITS * SCALE_X;
      if (LOADED != PICTURE) {
        GXInitTexObj(&TEXTURE, PICTURE, FONT->SHEET_WIDTH, FONT->SHEET_HEIGHT, PORT_SDK_ENUM(GXTexFmt, FONT->FORMAT), PORT_SDK_ENUM(GXTexWrapMode, 0), PORT_SDK_ENUM(GXTexWrapMode, 0), 0);
        LOADED = PICTURE;
        CHANGED = 1;
      }
      if (1.0f == SCALE_X && 1.0f == SCALE_Y) {
        if (GXGetTexObjMinFilt(&TEXTURE) != 0) {
          GXInitTexObjFilter(&TEXTURE, PORT_SDK_ENUM(GXTexFilter, 0), PORT_SDK_ENUM(GXTexFilter, 0));
          CHANGED = 1;
        }
      } else if (GXGetTexObjMinFilt(&TEXTURE) != 1) {
        GXInitTexObjFilter(&TEXTURE, PORT_SDK_ENUM(GXTexFilter, 1), PORT_SDK_ENUM(GXTexFilter, 1));
        CHANGED = 1;
      }
      if (CHANGED) {
        GXLoadTexObj(&TEXTURE, PORT_SDK_ENUM(GXTexMapID, 0));
      }
      if (HAS_SHADOW) {
        f32 DISTANCE = SHADOW * K_1_256;
        f32 SHIFT_X = DISTANCE * SCALE_X;
        f32 SHIFT_Y = DISTANCE * SCALE_Y;
        GXBegin(PORT_SDK_ENUM(GXPrimitive, 0x80), PORT_SDK_ENUM(GXVtxFmt, 0), 4);
        X0 = X_LEFT + LEAN_TOP;
        X3 = X_LEFT + LEAN_BOTTOM;
        X1 = WIDTH + X0;
        X2 = WIDTH + X3;
        Y1 = Y0 + HEIGHT;
        GXPosition3f32(SHIFT_X + X0, Y0 + SHIFT_Y, Z);
        SEND_BLACK(0.5f * UPPER.a);
        GXTexCoord2f32(U0, V0);
        GXPosition3f32(SHIFT_X + X1, Y0 + SHIFT_Y, Z);
        SEND_BLACK(0.5f * UPPER.a);
        GXTexCoord2f32(U1, V0);
        GXPosition3f32(SHIFT_X + X2, SHIFT_Y + Y1, Z);
        SEND_BLACK(0.5f * LOWER.a);
        GXTexCoord2f32(U1, V1);
        GXPosition3f32(SHIFT_X + X3, SHIFT_Y + Y1, Z);
        SEND_BLACK(0.5f * LOWER.a);
        GXTexCoord2f32(U0, V1);
#ifdef PORT_AURORA
        GXEnd();
#endif
        GXBegin(PORT_SDK_ENUM(GXPrimitive, 0x80), PORT_SDK_ENUM(GXVtxFmt, 0), 4);
        SEND_LETTER();
#ifdef PORT_AURORA
        GXEnd();
#endif
      } else if (HAS_OUTLINE) {
        f32 DISTANCE;
        if (!lbl_80375418) {
          lbl_8028D800[4].x = cos(0.7853982f);
          lbl_8028D800[4].y = sin(0.7853982f);
          lbl_8028D800[5].x = cos(2.3561945f);
          lbl_8028D800[5].y = sin(2.3561945f);
          lbl_8028D800[6].x = cos(3.926991f);
          lbl_8028D800[6].y = sin(3.926991f);
          lbl_8028D800[7].x = cos(5.4977875f);
          lbl_8028D800[7].y = sin(5.4977875f);
          lbl_80375418 = 1;
        }
        DISTANCE = OUTLINE * K_1_256;
        GXBegin(PORT_SDK_ENUM(GXPrimitive, 0x80), PORT_SDK_ENUM(GXVtxFmt, 0), 0x20);
        X0 = X_LEFT + LEAN_TOP;
        X3 = X_LEFT + LEAN_BOTTOM;
        Y1 = Y0 + HEIGHT;
        X1 = WIDTH + X0;
        X2 = WIDTH + X3;
        for (i = 0; i < 8; i++) {
          f32 SHIFT_X = DISTANCE * lbl_8028D800[i].x;
          f32 SHIFT_Y = DISTANCE * lbl_8028D800[i].y;
          GXPosition3f32(SHIFT_X + X0, Y0 + SHIFT_Y, Z);
          GXColor4u8(0, 0, 0, UPPER.a);
          GXTexCoord2f32(U0, V0);
          GXPosition3f32(SHIFT_X + X1, Y0 + SHIFT_Y, Z);
          GXColor4u8(0, 0, 0, UPPER.a);
          GXTexCoord2f32(U1, V0);
          GXPosition3f32(SHIFT_X + X2, SHIFT_Y + Y1, Z);
          GXColor4u8(0, 0, 0, LOWER.a);
          GXTexCoord2f32(U1, V1);
          GXPosition3f32(SHIFT_X + X3, SHIFT_Y + Y1, Z);
          GXColor4u8(0, 0, 0, LOWER.a);
          GXTexCoord2f32(U0, V1);
        }
#ifdef PORT_AURORA
        GXEnd();
#endif
        GXBegin(PORT_SDK_ENUM(GXPrimitive, 0x80), PORT_SDK_ENUM(GXVtxFmt, 0), 4);
        SEND_LETTER();
#ifdef PORT_AURORA
        GXEnd();
#endif
      } else {
        GXBegin(PORT_SDK_ENUM(GXPrimitive, 0x80), PORT_SDK_ENUM(GXVtxFmt, 0), 4);
        X0 = X_LEFT + LEAN_TOP;
        X3 = X_LEFT + LEAN_BOTTOM;
        Y1 = Y0 + HEIGHT;
        X1 = WIDTH + X0;
        X2 = WIDTH + X3;
        SEND_LETTER();
#ifdef PORT_AURORA
        GXEnd();
#endif
      }
    }
    X += ADVANCE;
  }
}
#pragma pop
#undef GXWGFifo
#pragma pop

/* tu file TextQueueStyled */
#pragma push
#ifdef __MWERKS__
typedef struct {
  char gpr;
  char fpr;
  char reserved[2];
  char *input_arg_area;
  char *reg_save_area;
} VaList[1];
#else
typedef __builtin_va_list VaList;
#endif
#include "game/proto/Prim2D.h"
#ifdef PORT_GAME_SDK
s32 vsprintf(char *, const char *, VaList);
#endif

#pragma use_lmw_stmw on
#pragma force_active on
// queues a text for the flat layer, put together as printf does. COLOR is a TextColor
PORT_C_ENTRY void TextQueueStyled(s16 X, s16 Y, s32 COLOR, u8 SHADOW, u8 OUTLINE, const char *FORMAT, f32 SCALE, f32 SLANT, ...) {
  VaList ARGUMENTS;
  char TEXT[0x100];

#ifdef __MWERKS__
  __builtin_va_info(&ARGUMENTS);
#else
  __builtin_va_start(ARGUMENTS, SLANT);
#endif
  vsprintf(TEXT, FORMAT, ARGUMENTS);
  Gfx2DBeginDraw(6);
  Gfx2DSetTextPosition(X, Y);
  Gfx2DSetGXColor(*TextColorGet(COLOR));
  Gfx2DSetScale(SCALE);
  Gfx2DSetSlant(SLANT);
  Gfx2DSetShadow(SHADOW, (2.0f));
  Gfx2DSetOutline(OUTLINE, (1.0f));
  Gfx2DSetText(TEXT);
  Gfx2DEndDraw();
}
#pragma pop

/* tu file TextQueue */
#pragma push
#include "game/gxcolor.h"

#pragma force_active on
// the same without a scale, a slant, a shadow or an outline
PORT_C_ENTRY void TextQueue(s16 X, s16 Y, s32 COLOR, const char *FORMAT, ...) {
  VaList ARGUMENTS;
  char TEXT[0x100];

#ifdef __MWERKS__
  __builtin_va_info(&ARGUMENTS);
#else
  __builtin_va_start(ARGUMENTS, FORMAT);
#endif
  vsprintf(TEXT, FORMAT, ARGUMENTS);
  Gfx2DBeginDraw(6);
  Gfx2DSetTextPosition(X, Y);
  Gfx2DSetGXColor(*TextColorGet(COLOR));
  Gfx2DSetText(TEXT);
  Gfx2DEndDraw();
}
#pragma pop

/* tu file TextLineHeight */
#pragma push
#pragma force_active on
// the height of a line in a font
PORT_C_ENTRY s32 TextLineHeight(s32 FONT, f32 SCALE) {
  s32 BEFORE;
  s32 HEIGHT;

  BEFORE = set_font(FONT);
  HEIGHT = (s32)(SCALE * (f32)FontLineHeight());
  set_font(BEFORE);
  return HEIGHT;
}
#pragma pop

/* tu file TextNextLetterWidth */
#pragma push
#ifdef __MWERKS__
s32 FontTakeLetter(void *arg0);
#endif

#pragma force_active on
// the width of the next letter of a text, and goes on behind it
PORT_C_ENTRY s32 TextNextLetterWidth(const char **TEXT, s32 FONT, f32 SCALE) {
  s32 BEFORE;
  s32 WIDTH;

  BEFORE = set_font(FONT);
  WIDTH = (s32)(SCALE * (f32)FontTakeLetter(TEXT));
  set_font(BEFORE);
  return WIDTH;
}
#pragma pop

/* tu file TextLetterWidth */
#pragma push
#ifdef __MWERKS__
s32 FontLetterAdvance(const u8 *s);
#endif

#pragma force_active on
// the width of the first letter
PORT_C_ENTRY s32 TextLetterWidth(const char *TEXT, s32 FONT, f32 SCALE) {
  s32 BEFORE;
  s32 WIDTH;

  BEFORE = set_font(FONT);
  WIDTH = (s32)(SCALE * (f32)FontLetterAdvance((const u8 *)TEXT));
  set_font(BEFORE);
  return WIDTH;
}
#pragma pop

/* tu file TextCodeLength */
#pragma push
/* tu file TextCodeLength */
#pragma push
#pragma force_active on
// how long the code at the start of a text is, 0 when there is none
PORT_C_ENTRY s32 TextCodeLength(const char *TEXT) {
  // rule: bytes the markup prefix starts with the hash character
  if (*TEXT != '#') {
    return 0;
  }
  // rule: bytes the next character is the markup code
  switch (*(TEXT + 1)) {
  case 'A':
  case 'B':
  case 'C':
  case 'F':
  case 'G':
  case 'I':
  case 'R':
  case 'S':
  case 'X':
  case 'Y':
    return 4;
  case 'P':
    return 5;
  case '#':
  case 'D':
  case 'c':
  case 'e':
  case 'i':
  case 'o':
  case 's':
  case 'x':
  case 'y':
    return 2;
  }
  return -1;
}
#pragma pop
#pragma force_active on
#pragma pop

/* tu file TextHeight */
#pragma push
#pragma cplusplus on

#pragma use_lmw_stmw on
#pragma force_active on
// the height of a text, that of its highest letter
extern "C" s32 TextHeight(char *TEXT, s32 FONT, f32 SCALE) {
  s32 BEFORE;
  s32 HIGHEST;
  f32 CODE_SCALE;
  s32 HEIGHT;

  BEFORE = set_font(FONT);
  CODE_SCALE = (1.0f);
  HIGHEST = 0;
  while (*TEXT != 0) {
    if (*TEXT++ == '#') {
      switch (*TEXT++) {
      case 'A':
      case 'B':
      case 'C':
      case 'G':
      case 'I':
      case 'R':
      case 'X':
      case 'x':
        TEXT += 2;
        break;
      case 'P':
        TEXT += 3;
        break;
      case 'F':
        set_font(read_hex(TEXT, 2));
        break;
      case 'S':
      case 'Y': {
        u32 NUMBER = read_hex(TEXT, 2); f32 WANTED = NUMBER * K_1_64;
        if (WANTED > CODE_SCALE) {
          CODE_SCALE = WANTED;
        }
        break;
      }
      case '#': case 'c': case 'n': case 'p':
      case 'y':
        continue;
      }
    } else {
      HEIGHT = SCALE * (CODE_SCALE * FontLineHeight());
      if (HIGHEST < HEIGHT) {
        HIGHEST = HEIGHT;
      }
    }
  }
  set_font(BEFORE);
  return HIGHEST;
}
#pragma pop

/* tu file TextWidth */
#pragma push
#pragma cplusplus on
extern "C" {
char *FontSkipLetter(char *TEXT, s32 *WIDTH);
}

#pragma use_lmw_stmw on
#pragma force_active on
// the width of a text
extern "C" s32 TextWidth(char *TEXT, s32 FONT, f32 SCALE) {
  s32 BEFORE;
  f32 TOTAL;
  f32 CODE_SCALE;
  char LETTER;

  BEFORE = set_font(FONT);
  TOTAL = (0.0f);
  CODE_SCALE = (1.0f);
  while ((LETTER = *TEXT) != 0) {
    u8 ICON = 0;
    if (LETTER == '#') {
      // rule: bytes the next character is the markup code
      LETTER = *(TEXT + 1);
      TEXT += 2;
      switch (LETTER) {
      case 'A':
      case 'B':
      case 'C':
      case 'G':
      case 'I':
      case 'R':
      case 'Y':
      case 'y':
        TEXT += 2;
        continue;
      case 'S':
      case 'X': {
        u32 NUMBER = read_hex(TEXT, 2);
        CODE_SCALE = NUMBER * K_1_64;
        continue;
      }
      case 'D':
      case 's':
      case 'x':
        CODE_SCALE = (1.0f);
        continue;
      case '#':
        TEXT--;
        break;
      case 'P':
        ICON = 1;
        TEXT += 3;
        break;
      case 'F':
        set_font(read_hex(TEXT, 2));
        continue;
      case 'E':
      case 'O':
      case 'c':
      case 'e':
      case 'i':
      case 'o':
        continue;
      }
    }
    {
      f32 WIDTH;
      if (!ICON) {
        s32 UNITS;
        TEXT = FontSkipLetter(TEXT, &UNITS);
        WIDTH = SCALE * (UNITS * CODE_SCALE);
      } else {
        WIDTH = lbl_80375408->icon_width();
      }
      TOTAL += WIDTH;
    }
  }
  set_font(BEFORE);
  return TOTAL;
}
#pragma pop

/* tu file FontTouchCurrentFile */
#pragma push
#pragma force_active on
// asks for the current font file and does nothing with it, called once at start up
PORT_C_ENTRY void FontTouchCurrentFile(void) {
  FontGetCurrentFile();
}
#pragma pop

/* tu file FontSet */
#pragma push
#pragma force_active on
// sets the font for the next texts and gives the one before
PORT_C_ENTRY s32 FontSet(s32 NUMBER) {
  return set_font(NUMBER);
}
#pragma pop

/* tu file FontsLoad */
#pragma push
#pragma cplusplus on
#ifdef __MWERKS__
extern "C" {
typedef struct LoadedFont LoadedFont;
typedef struct {
  void *DEFAULT;
  LoadedFont *LOADED[4];
} FontTable;
void *__nw__FUl(u32 size);
LoadedFont *FontConstruct(void *MEMORY);
void *FontLoad(void *C, void *NAME, s32 ARG2);
extern Mgr80375408 lbl_80375400;

#define FONT_TABLE (*(FontTable *)&lbl_802B9300)

static inline LoadedFont *new_font(void) {
  void *FONT = __nw__FUl(0x10);
  if (FONT != NULL) {
    FONT = FontConstruct(FONT);
  }
  return (LoadedFont *)FONT;
}

static inline Mgr80375408 *use_icons(void) {
  lbl_80375408 = &lbl_80375400;
  return &lbl_80375400;
}
}
#else
PORT_C_BEGIN
FontHdr *FontLoad(FontCtx *C, void *NAME, s32 ARG2);
FontCtx *FontDestroy(FontCtx *P, s16 F);
PORT_C_END

static void destroy_draw_manager(void *OBJECT) {
  Mgr80375408 *ICONS = (Mgr80375408 *)OBJECT;
  if (ICONS->ICON != NULL) {
    CacheRelease(ICONS->ICON);
    ICONS->ICON = NULL;
  }
  for (s32 i = FONTS - 1; i > 0; --i) {
    FontDestroy((FontCtx *)lbl_802B9300[i], 1);
    lbl_802B9300[i] = NULL;
  }
  lbl_80375408 = NULL;
}
#endif

#pragma force_active on
extern "C" {
// loads the four fonts and the icons for texts
void FontsLoad(void) {
#ifdef __MWERKS__
  FONT_TABLE.LOADED[0] = new_font();
  FontLoad(FONT_TABLE.LOADED[0], "Fonts/fe_font.gcf", 0);
  FONT_TABLE.LOADED[1] = new_font();
  FontLoad(FONT_TABLE.LOADED[1], "Fonts/talk.gcf", 0);
  FONT_TABLE.LOADED[2] = new_font();
  FontLoad(FONT_TABLE.LOADED[2], "Fonts/bigkana.gcf", 0);
  FONT_TABLE.LOADED[3] = new_font();
  FontLoad(FONT_TABLE.LOADED[3], "Fonts/alpha.gcf", 0);
  {
    Mgr80375408 *ICONS = use_icons();
    if (ICONS->ICON == NULL) {
      TexturesLoadSlot(&ICONS->ICON, ICONS->path());
    }
  }
#else
  static char NAMES[4][18] = {
    "Fonts/fe_font.gcf", "Fonts/talk.gcf", "Fonts/bigkana.gcf", "Fonts/alpha.gcf"
  };
  static char ICON_NAME[] = "window/icon.tpl";
  for (s32 i = 0; i < FONTS - 1; ++i) {
    if (lbl_802B9300[i + 1] == NULL) {
      FontCtx *FONT = (FontCtx *)__nw__FUl(sizeof(FontCtx));
      if (FONT != NULL) {
        *FONT = FontCtx();
        FontLoad(FONT, NAMES[i], 0);
        lbl_802B9300[i + 1] = FONT;
      }
    }
  }
  if (lbl_80375408 == NULL) {
    lbl_80375408 = &lbl_80375400;
  }
  if (lbl_80375400.ICON == NULL) {
    lbl_80375400.ICON = (ResFixHdr *)CacheLoad(ICON_NAME);
    if (lbl_80375400.ICON != NULL) {
      resFixup(lbl_80375400.ICON);
    }
  }
#endif
}
#pragma force_active off
}
#pragma pop

/* tu file FontInitDefault */
#pragma push
PORT_C_BEGIN
sptr FontGetCurrent(void);
s32 FontLoadDefault(s32 ARG0);
// whether the default font is there, and whether that has been set to no
extern s32 lbl_8037540C;
extern s8 lbl_80375410;
PORT_C_END

#pragma force_active on
// makes the default font, once
PORT_C_ENTRY void FontInitDefault(void) {
  sptr FONT;

  if (lbl_80375410 == 0) {
    lbl_8037540C = 0;
    lbl_80375410 = 1;
  }
  if (lbl_8037540C == 0) {
    FontLoadDefault(0);
    FontSetCurrent(0);
    FONT = FontGetCurrent();
    lbl_8037540C = 1;
#ifdef __MWERKS__
    (*(s32 (*)[])&(*(s32 (*)[])&lbl_802B9300))[0] = FONT;
#else
    lbl_802B9300[0] = (FontCtx *)FONT;
#endif
  }
}
#pragma pop

/* tu file TextGetIcons */
#pragma push
#pragma force_active on
PORT_C_ENTRY struct Mgr80375408 *TextGetIcons(void) {
  return lbl_80375408;
}
#pragma pop

// the methods of the icon sheet, the last one first: how many icons are below and beside each other, how large the picture is, its
// number in the file and the slot of its colours

/* tu file TextIconsRowCount */
#pragma push
#pragma cplusplus on

#pragma force_active on
extern "C" s32 TextIconsRowCount(TextIconSheet *SHEET) {
  s32 HEIGHT = SHEET->icon_height();
  return SHEET->picture_height() / HEIGHT;
}
#pragma pop

/* tu file TextIconsColumnCount */
#pragma push
#pragma cplusplus on

#pragma force_active on
extern "C" s32 TextIconsColumnCount(TextIconSheet *SHEET) {
  s32 WIDTH = SHEET->icon_width();
  return SHEET->picture_width() / WIDTH;
}
#pragma pop

/* tu file TextIconsPictureHeight */
#pragma push
#pragma cplusplus on

#pragma force_active on
extern "C" u16 TextIconsPictureHeight(TextIconSheet *SHEET) {
  return PORT_PTR(ResFixA, TexturesGet(SHEET->ICON, SHEET->picture_index())->a)->height;
}
#pragma pop

/* tu file TextIconsPictureWidth */
#pragma push
#pragma cplusplus on

#pragma force_active on
extern "C" u16 TextIconsPictureWidth(TextIconSheet *SHEET) {
  return PORT_PTR(ResFixA, TexturesGet(SHEET->ICON, SHEET->picture_index())->a)->width;
}
#pragma pop

/* tu file TextIconsPaletteSlot */
#pragma push
#pragma force_active on
s32 TextIconsPaletteSlot(void) {
  return 0;
}
#pragma pop

/* tu file TextIconsPictureIndex */
#pragma push
#pragma force_active on
s32 TextIconsPictureIndex(void) {
  return 0;
}
#pragma pop

/* tu file TextIconsDraw */
#pragma push
#pragma cplusplus on
#define GXWGFifo (*(volatile PPCWGPipe *)0xCC008000)
extern "C" {
#ifdef PORT_GAME_SDK
f64 pow(f64, f64);
#endif
extern const f64 lbl_80376F48;
extern const f64 lbl_80376F50;
}

// rounded to whole pixels, to 10 to the power of 0 parts of one
static inline f32 round_to_pixel(f32 VALUE) {
  f32 ROUNDED;
  f32 PARTS = pow(lbl_80376F48, lbl_80376F50);
  ROUNDED = (s32)(PARTS * (VALUE + (0.5f) / PARTS)) / PARTS;
  return ROUNDED;
}

static inline void send_position(f32 X, f32 Y, f32 Z) {
  GXPosition3f32(X, Y, Z);
}

static inline void send_color(u8 RED, u8 GREEN, u8 BLUE, u8 ALPHA) {
  GXColor4u8(RED, GREEN, BLUE, ALPHA);
}

static inline void send_place(f32 U, f32 V) {
  GXTexCoord2f32(U, V);
}

#pragma force_active on
// draws an icon
extern "C" void TextIconsDraw(TextIconSheet *SHEET, s32 ICON, GXColor COLOR, f32 LEFT, f32 TOP, f32 Z) {
  f32 X, Y, U, V, WIDTH, HEIGHT;

  if (ICON >= 0) {
    X = round_to_pixel(LEFT);
    Y = round_to_pixel(TOP);
    U = (ICON % SHEET->columns()) * SHEET->icon_width();
    V = (ICON / SHEET->columns()) * SHEET->icon_height();
    WIDTH = SHEET->icon_width();
    HEIGHT = SHEET->icon_height();
    GXBegin(PORT_SDK_ENUM(GXPrimitive, 0x80), PORT_SDK_ENUM(GXVtxFmt, 0), 4);

    send_position(X, Y, Z);
    send_color(COLOR.r, COLOR.g, COLOR.b, COLOR.a);
    send_place(U, V);
    send_position(X + WIDTH, Y, Z);
    send_color(COLOR.r, COLOR.g, COLOR.b, COLOR.a);
    send_place(U + WIDTH, V);
    send_position(X + WIDTH, Y + HEIGHT, Z);
    send_color(COLOR.r, COLOR.g, COLOR.b, COLOR.a);
    send_place(U + WIDTH, V + HEIGHT);
    send_position(X, Y + HEIGHT, Z);
    send_color(COLOR.r, COLOR.g, COLOR.b, COLOR.a);
    send_place(U, V + HEIGHT);
    GX_BATCH_END();
  }
}
#pragma pop

/* tu file TextIconsLoadMatrix */
#pragma push
#pragma cplusplus on
#pragma force_active on
extern "C" {
// loads the matrix that turns pixels of the picture into texture coordinates
void TextIconsLoadMatrix(TextIconSheet *SHEET) {
  f32 MATRIX[3][4];
  f32 PIXEL_Y = 1.0f / (f32)SHEET->picture_height();
  PSMTXScale(MATRIX, 1.0f / (f32)SHEET->picture_width(), PIXEL_Y, 1.0f);
  GXLoadTexMtxImm(MATRIX, 0x21, PORT_SDK_ENUM(GXTexMtxType, 1));
}
#pragma force_active off
}
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_8028DE14[17] = {(void *)0x00000000, (void *)0x00000000, (void *)&TextIconsDestroy, (void *)&TextIconsBegin, (void *)&TextIconsEnd, (void *)&TextIconsLoadPicture, (void *)&TextIconsLoadMatrix, (void *)&TextIconsDraw, (void *)&TextIconsFileName, (void *)&TextIconsPictureIndex, (void *)&TextIconsPaletteSlot, (void *)&TextIconsPictureWidth, (void *)&TextIconsPictureHeight, (void *)&TextIconsColumnCount, (void *)&TextIconsRowCount, (void *)&TextIconsIconWidth, (void *)&TextIconsIconHeight};
#pragma pop

// 10 and the number of digits behind the point that a place keeps, for TextIconsDraw
PORT_SECTION(".sdata2") const f64 lbl_80376F48 = 10.0;
PORT_SECTION(".sdata2") const f64 lbl_80376F50 = 0.0;

/* tu file TextIconsLoadPicture */
#pragma push
#pragma cplusplus on
#include "game/proto/gx_cache.h"

#ifdef PORT_GAME_SDK
typedef struct TlutObj {
  u32 d[3];
} TlutObj;
#else
typedef GXTexObj TexObj;
typedef GXTlutObj TlutObj;
#endif

extern "C" {
#ifdef PORT_GAME_SDK
void GXLoadTlut(TlutObj *, void *);
#endif

#pragma push
#pragma force_active on
// loads the picture of the icons
void TextIconsLoadPicture(TextIconSheet *SHEET) {
  TexObj TEXTURE;
  TlutObj PALETTE;

  TexturesInitTexObjCI(SHEET->ICON, (&TEXTURE), (void *)(&PALETTE), (uptr)(SHEET->palette_slot()), SHEET->picture_index());
  GXInitTexObjFilter(&TEXTURE, GX_NEAR, GX_NEAR);
  GXLoadTexObj(&TEXTURE, GX_TEXMAP1);
#ifdef PORT_AURORA
  GXLoadTlut(&PALETTE, (u32)(uptr)SHEET->palette_slot());
#else
  GXLoadTlut(&PALETTE, SHEET->palette_slot());
#endif
}
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file TextIconsEnd */
#pragma push
#pragma force_active on
// sets the drawing up for letters again, which are shapes that take the colour
void TextIconsEnd(void) {
  GXCacheTexCoordGen(0, 1, 4, 0x1E);
  GXCacheTevColorIn(0, 0xF, 0xF, 0xF, 0xA);
  GXCacheTevColorOp(0, 0, 0, 0, 1, 0);
  GXCacheTevAlphaIn(0, 7, 4, 5, 7);
  GXCacheTevAlphaOp(0, 0, 0, 0, 1, 0);
  GXCacheTevOrder(0, 0, 0, 4);
}
#pragma pop

/* tu file TextIconsBegin */
#pragma push
#pragma force_active on
// sets the drawing up for icons, which have colours of their own
void TextIconsBegin(void) {
  GXCacheTexCoordGen(0, 1, 4, 0x21);
  GXCacheTevOp(0, 0);
  GXCacheTevOrder(0, 0, 1, 4);
}
#pragma pop

/* tu file TextIconsStaticInit */
#pragma push
#ifdef __MWERKS__
void __register_global_object(void *, void *, void *);
#define SHEET_WORDS (*(void *(*)[2])&lbl_80375400)

#pragma push
#pragma force_active on
void TextIconsStaticInit(void) {
  SHEET_WORDS[0] = (*(u8 (*)[])&lbl_8028D860);
  SHEET_WORDS[1] = 0;
  SHEET_WORDS[0] = (*(u8 (*)[])&lbl_8028DE14);
  __register_global_object(SHEET_WORDS, TextIconsDestroy, &lbl_802B9314);
}
#pragma pop

// its .ctors entry belongs to this unit
#pragma push
#pragma force_active on
PORT_CTOR_ENTRY static void *const TextIconsStaticInit__ctor = (void *)TextIconsStaticInit;
#pragma pop
#else
PORT_C_ENTRY void TextIconsStaticInit(void) {
  lbl_80375400.ICON = NULL;
  port_rt_register_global_object(&lbl_80375400, destroy_draw_manager);
}
#endif
#pragma pop

/* tu file TextIconsFileName */
#pragma push
#pragma force_active on
char *TextIconsFileName(void) {
  return "window/icon.tpl";
}
#pragma pop

/* tu file TextIconsIconWidth */
#pragma push
#pragma force_active on
s32 TextIconsIconWidth(void) {
  return 24;
}
#pragma pop

/* tu file TextIconsIconHeight */
#pragma push
#pragma force_active on
s32 TextIconsIconHeight(void) {
  return 24;
}
#pragma pop

/* tu file TextIconsDestroy */
#pragma push
#ifdef __MWERKS__
void __dl__FPv(void *);
#endif

#pragma force_active on
// the destructor of the icon sheet
TextIcons *TextIconsDestroy(TextIcons *SHEET, s16 FLAGS) {
  if (SHEET) {
    SHEET->VTABLE = (*(u8 (*)[])&lbl_8028DE14);
    if (SHEET) {
      SHEET->VTABLE = (*(u8 (*)[])&lbl_8028D860);
      if (SHEET->ICON) TexturesReleaseSlot(&SHEET->ICON);
    }
    if (FLAGS > 0) __dl__FPv(SHEET);
  }
  return SHEET;
}
#pragma pop

#ifndef __MWERKS__
// a text loads the sheet once at its start. an icon of ours (port_button_icons.h) takes its place until the next cell of the sheet
static s32 SHEET_LOADED;

static const ResFixPair *icon_pair(const Mgr80375408 *ICONS) {
  return ICONS->ICON && ICONS->ICON->count ? PORT_PTR(ResFixPair, ICONS->ICON->pairs) : NULL;
}

void Mgr80375408::begin_icons() {
  TextIconsBegin();
}

void Mgr80375408::begin_letters() {
  TextIconsEnd();
}

void Mgr80375408::load_picture() {
  const ResFixPair *PAIR = icon_pair(this);
  if (PAIR == NULL || PORT_PTR(ResFixA, PAIR->a) == NULL || PORT_PTR(ResFixB, PAIR->b) == NULL) {
    return;
  }
  TexObj TEXOBJ;
  TlutObj TLUT;
  TexturesInitTexObjCI(ICON, &TEXOBJ, &TLUT, 0, 0);
  GXInitTexObjFilter(&TEXOBJ, GX_NEAR, GX_NEAR);
  GXLoadTexObj(&TEXOBJ, GX_TEXMAP1);
  GXLoadTlut(&TLUT, 0);
  SHEET_LOADED = TRUE;
}

void Mgr80375408::load_picture_matrix() {
  const ResFixPair *PAIR = icon_pair(this);
  const ResFixA *IMAGE = PAIR ? PORT_PTR(ResFixA, PAIR->a) : NULL;
  if (IMAGE == NULL || IMAGE->width == 0 || IMAGE->height == 0) {
    return;
  }
  f32 MATRIX[3][4];
  PSMTXScale(MATRIX, 1.0f / IMAGE->width, 1.0f / IMAGE->height, 1.0f);
  GXLoadTexMtxImm(MATRIX, 0x21, PORT_SDK_ENUM(GXTexMtxType, 1));
}

static void icon_quad(f32 X, f32 Y, f32 Z, f32 W, f32 H, f32 U, f32 V, f32 SPAN_U, f32 SPAN_V, const GXColor *COLOR) {
  GXBegin(PORT_SDK_ENUM(GXPrimitive, 0x80), PORT_SDK_ENUM(GXVtxFmt, 0), 4);
  for (s32 i = 0; i < 4; ++i) {
    const s32 RIGHT = i == 1 || i == 2;
    const s32 LOW = i >= 2;
    send_position(X + (RIGHT ? W : 0), Y + (LOW ? H : 0), Z);
    send_color(COLOR->r, COLOR->g, COLOR->b, COLOR->a);
    send_place(U + (RIGHT ? SPAN_U : 0), V + (LOW ? SPAN_V : 0));
  }
  GX_BATCH_END();
}

#ifdef FEPOR_RUNTIME
static void restore_sheet(Mgr80375408 *ICONS) {
  if (!SHEET_LOADED) {
    ICONS->load_picture();
    ICONS->load_picture_matrix();
  }
  SHEET_LOADED = TRUE;
}
#endif

void Mgr80375408::draw(s32 INDEX, GXColor *COLOR, f32 X, f32 Y, f32 Z, f32) {
  const ResFixPair *PAIR = icon_pair(this);
  const ResFixA *IMAGE = PAIR ? PORT_PTR(ResFixA, PAIR->a) : NULL;
  const s32 WIDTH = TextIconsIconWidth();
  const s32 HEIGHT = TextIconsIconHeight();
  if (INDEX < 0 || IMAGE == NULL || IMAGE->width < WIDTH) {
    return;
  }
  const s32 COLS = IMAGE->width / WIDTH;
  X = round_to_pixel(X);
  Y = round_to_pixel(Y);
#ifdef FEPOR_RUNTIME
  FeporIconCell CELL;
  if (fepor_icon_cell(INDEX, &CELL)) {
    if (CELL.TEXTURE != NULL) {
      f32 MATRIX[3][4];
      PSMTXScale(MATRIX, 1.0f / CELL.SPAN, 1.0f / HEIGHT, 1.0f);
      GXLoadTexMtxImm(MATRIX, 0x21, PORT_SDK_ENUM(GXTexMtxType, 1));
      GXLoadTexObj(CELL.TEXTURE, GX_TEXMAP1);
      icon_quad(X, Y, Z, WIDTH, HEIGHT, CELL.U, 0.0f, WIDTH, HEIGHT, COLOR);
      SHEET_LOADED = FALSE;
      return;
    }
    restore_sheet(this);
    {
      // another button of the sheet, in the middle of the code's cells. the first half draws it
      const f32 SCALE = CELL.CELLS > CELL.WIDE ? 0.5f : 1.0f;
      const f32 W = CELL.CELLS * WIDTH * SCALE;
      const f32 H = HEIGHT * SCALE;
      if (CELL.HALF == 0) {
        icon_quad(X + (CELL.WIDE * WIDTH - W) * 0.5f, Y + (HEIGHT - H) * 0.5f, Z, W, H, (CELL.CELL % COLS) * WIDTH, (CELL.CELL / COLS) * HEIGHT,
                  CELL.CELLS * WIDTH, HEIGHT, COLOR);
      }
    }
    return;
  }
  restore_sheet(this);
#endif
  icon_quad(X, Y, Z, WIDTH, HEIGHT, (INDEX % COLS) * WIDTH, (INDEX / COLS) * HEIGHT, WIDTH, HEIGHT, COLOR);
}

s32 Mgr80375408::icon_width() {
  return TextIconsIconWidth();
}
#endif
