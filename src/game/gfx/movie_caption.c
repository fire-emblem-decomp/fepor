#include "m2c/m2c_prelude.h"
// colours are copied as a word only as a c struct
#include "game/gxcolor.h"
#pragma push
#pragma cplusplus on
// the class has to be known before a c header names it
#include "game/text/text_icon_sheet.h"
#pragma pop
#include "game/system/cache_flags.h"
#include "game/save/system_record.h"
#include "game/gfx/movie_caption_work.h"
#include "game/system/proc_record.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/text/font_file.h"
#include "game/gfx/display_flags.h"
#include "game/game_new.h"
#include "game/gfx/gfx2d_actions.h"
#include "game/gx_batch.h"
#include "game/gx_fifo.h"
#include "game/gx_ids.h"
#include "game/gx_texobj.h"
#include "game/mtx.h"
#include "game/text/text_colors.h"
#include "game/vec3.h"
#include "game/proto/text_functions.h"
#include "game/proto/module_release.h"
#include "game/proto/system_functions_apart.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/Prim2D.h"
#include "game/proto/proc.h"
#ifndef __MWERKS__
#include "game/proto/text_draw.h"
#endif
#include "game/proto/file_cache.h"
#include "game/proto/gx_cache.h"
#include "game/proto/arena.h"
#include "game/proto/movie_caption.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
// the strings of this file in the original's order. the function itself is stripped
static void tu_pool_strings(const char **P) {
  P[0] = "\223\372\226{\214\352";
  P[1] = "English";
  P[2] = "German";
  P[3] = "French";
  P[4] = "Spanish";
  P[5] = "Italian";
  P[6] = "Dutch";
  P[7] = "";
  P[8] = "D_";
  P[9] = "F_";
  P[10] = "S_";
  P[11] = "I_";
  P[12] = "_D";
  P[13] = "_F";
  P[14] = "_S";
  P[15] = "_I";
  P[16] = "E_MovieCaption";
  P[17] = "MovieCaptionData.bin";
}

PORT_SECTION(".sdata2") const GXColor CAPTION_WHITE = {0xFF, 0xFF, 0xFF, 0xFF};

// the captions of the movies, for every language but english, as the people in the movies speak english

// a tick is 20 milliseconds long at 50 hz
#define LINE_HEIGHT 25.0f
#define ROLLING_LINE_HEIGHT 30.0f

typedef struct CaptionQuad {
  s32 X;
  s32 Y;
  s32 Z;
  GXColor COLOR;
  void *TEXT;
} CaptionQuad;

#ifdef PORT_GAME_SDK
s32 strcmp(const char *TEXT, const char *OTHER);
char *strncpy(char *TARGET, const char *TEXT, u32 SIZE);
#endif
#ifdef __MWERKS__
// the native declaration has the two scales in front of the text, which orders the loads
void TextQueueStyled(s32 X, s32 Y, s32 COLOR, u8 SHADOW, u8 OUTLINE, f32 SCALE, f32 SLANT, char *FORMAT, ...);
s32 TextWidth(char *TEXT, s32 FONT, f32 SCALE);
#define QUEUE_LINE(X, Y, TEXT) TextQueueStyled(X, Y, TEXT_WHITE, 0, 1, 1.0f, 0.0f, TEXT)
void *__nw__FUl(u32 SIZE);
void __dl__FPv(void *OBJECT);
#else
#define QUEUE_LINE(X, Y, TEXT) TextQueueStyled(X, Y, TEXT_WHITE, 0, 1, TEXT, 1.0f, 0.0f)
#endif

void CaptionLoad(MovieCaptionProc *PROC);
void CaptionClose(MovieCaptionProc *PROC);
void CaptionUpdate(MovieCaptionProc *PROC);
void CaptionOpen(MovieCaptionProc *PROC);

#pragma force_active on

PORT_SECTION(".data") ProcWord CAPTION_SCRIPT[13] = {
  0x00002003, (ProcWord)"E_MovieCaption",
  0x0002100A,
  0x00002004, (ProcWord)&CaptionClose,
  0x0000200F, (ProcWord)&CaptionOpen,
  0x0000201A, (ProcWord)&CaptionLoad,
  0x0000201A, (ProcWord)&CaptionUpdate,
  // CAPTION_END
  0x00051001,
  0x00000000
};
#define CAPTION_END 5

// where the eight black copies go that make an outline. the four slanted ones are filled in by the first text
PORT_SECTION(".data") Vec CAPTION_OUTLINE[8] = {{1.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}, {-1.0f, 0.0f, 0.0f}, {0.0f, -1.0f, 0.0f}};

#pragma push
#pragma cplusplus on
#pragma force_active off

extern "C" {
FontGlyph *FontFindLetter(const u8 *TEXT);
FontHdr *FontGetCurrentFile(void);
const char *FontGetLetter(const char *TEXT, u8 **PICTURE, s32 *U, s32 *V, s32 *ADVANCE);
#ifdef PORT_GAME_SDK
void GXBegin(s32 PRIMITIVE, s32 FORMAT, u16 COUNT);
s32 GXGetTexObjMinFilt(GXTexObj *TEXTURE);
void GXInitTexObj(GXTexObj *TEXTURE, void *DATA, u16 WIDTH, u16 HEIGHT, u32 FORMAT, s32 WRAP_S, s32 WRAP_T, u8 MIPMAP);
void GXInitTexObjFilter(GXTexObj *TEXTURE, s32 MIN, s32 MAG);
void GXLoadTexMtxImm(Mtx MATRIX, u32 PLACE, s32 TYPE);
void GXLoadTexObj(GXTexObj *TEXTURE, s32 MAP);
void PSMTXScale(Mtx MATRIX, f32 X, f32 Y, f32 Z);
f64 cos(f64 ANGLE);
f64 sin(f64 ANGLE);
#endif
#ifdef __MWERKS__
Mgr80375408 *TextGetIcons(void);
#endif
// the last result of multiply_color, and whether the slanted directions of the outline are there
extern GXColor CAPTION_TINT;
extern s8 CAPTION_OUTLINE_READY;
void CaptionDrawLine(s16 OUTLINE, u8 BRIGHTNESS, const GXColor *TOP_COLOR, const GXColor *BOTTOM_COLOR, const char *TEXT, f32 LEFT, f32 TOP, f32 Z, f32 SCALE);
}

static inline u8 brighten(s32 VALUE, u8 BRIGHTNESS) {
  return (VALUE * BRIGHTNESS) >> 7;
}

static u8 multiply(u8 VALUE, u8 BY) {
  return (s32)(VALUE * BY) * 0.003921569f;
}

static inline const GXColor &multiply_color(const GXColor &COLOR, u8 BRIGHTNESS, const GXColor &BY) {
  CAPTION_TINT.r = multiply(brighten(COLOR.r, BRIGHTNESS), BY.r);
  CAPTION_TINT.g = multiply(brighten(COLOR.g, BRIGHTNESS), BY.g);
  CAPTION_TINT.b = multiply(brighten(COLOR.b, BRIGHTNESS), BY.b);
  CAPTION_TINT.a = multiply(COLOR.a, BY.a);
  return CAPTION_TINT;
}

static inline u8 alpha_of(const GXColor &COLOR) {
  return COLOR.a;
}

#define IS_UNSCALED(SCALE_X, SCALE_Y) (1.0f == (SCALE_X) && 1.0f == (SCALE_Y))

// the four corners of a letter, clockwise from the upper left one
#define SEND_LETTER(Z) \
  GXPosition3f32(X0, Y0, Z); \
  GXColor4u8(UPPER.r, UPPER.g, UPPER.b, UPPER.a); \
  GXTexCoord2f32(U0, V0); \
  GXPosition3f32(X1, Y0, Z); \
  GXColor4u8(UPPER.r, UPPER.g, UPPER.b, UPPER.a); \
  GXTexCoord2f32(U1, V0); \
  GXPosition3f32(X1, Y1, Z); \
  GXColor4u8(LOWER.r, LOWER.g, LOWER.b, LOWER.a); \
  GXTexCoord2f32(U1, V1); \
  GXPosition3f32(X0, Y1, Z); \
  GXColor4u8(LOWER.r, LOWER.g, LOWER.b, LOWER.a); \
  GXTexCoord2f32(U0, V1);

#pragma use_lmw_stmw on
#pragma force_active on
// draws a line, as TextDraw does but without codes in the text. the letter covers its own outline, so it is drawn first and a little
// nearer
void CaptionDrawLine(s16 OUTLINE, u8 BRIGHTNESS, const GXColor *TOP_COLOR, const GXColor *BOTTOM_COLOR, const char *TEXT, f32 LEFT, f32 TOP, f32 Z, f32 SCALE) {
  Mtx MATRIX;
  GXTexObj TEXTURE;
  GXColor COLOR;
  GXColor UPPER;
  GXColor LOWER;
  u8 *PICTURE;
  s32 LETTER_U;
  s32 LETTER_V;
  s32 ADVANCE_UNITS;
  FontHdr *FONT;
  Mgr80375408 *ICONS;
  FontGlyph *SHAPE;
  void *LOADED;
  u8 HAS_OUTLINE;
  u8 CHANGED;
  s32 i;
  f32 X1;
  // the size and the width of the outline, which codes in the text can change in TextDraw
  f32 CODE_SCALE;
  f32 SIZE;
  f32 SHAPE_WIDTH;
  f32 SHAPE_HEIGHT;
  f32 X;
  f32 Y1;
  f32 ADVANCE;
  f32 WIDTH;
  f32 HEIGHT;
  f32 X0;
  f32 Y0;
  f32 U0;
  f32 LETTER_Z;
  f32 U1;
  f32 V0;
  f32 V1;

  FONT = FontGetCurrentFile();
  HAS_OUTLINE = OUTLINE != 0;
  COLOR = CAPTION_WHITE;
  LOADED = NULL;
  ICONS = TextGetIcons();
  if (ICONS) {
    ICONS->load_picture();
    ICONS->load_picture_matrix();
  }
  PSMTXScale(MATRIX, 1.0f / FONT->PAGE_WIDTH, 1.0f / FONT->PAGE_HEIGHT, 1.0f);
  GXLoadTexMtxImm(MATRIX, 0x1E, PORT_SDK_ENUM(GXTexMtxType, 1));
  X = LEFT;
  CODE_SCALE = 1.0f;
  SIZE = CODE_SCALE * SCALE;
  while (*(s8 *)TEXT != 0) {
    UPPER = multiply_color(COLOR, BRIGHTNESS, *TOP_COLOR);
    LOWER = multiply_color(COLOR, BRIGHTNESS, *BOTTOM_COLOR);
    SHAPE = FontFindLetter((const u8 *)TEXT);
    CHANGED = 0;
    SHAPE_WIDTH = SHAPE->WIDTH;
    WIDTH = SHAPE_WIDTH * SIZE;
    SHAPE_HEIGHT = SHAPE->HEIGHT;
    HEIGHT = SHAPE_HEIGHT * SIZE;
    X0 = SHAPE->LEFT * SIZE + X;
    Y0 = -(SHAPE->TOP * SIZE - (FONT->BASELINE * SIZE + TOP));
    TEXT = FontGetLetter(TEXT, &PICTURE, &LETTER_U, &LETTER_V, &ADVANCE_UNITS);
    U0 = LETTER_U;
    U1 = U0 + SHAPE_WIDTH;
    V0 = LETTER_V;
    V1 = V0 + SHAPE_HEIGHT;
    ADVANCE = ADVANCE_UNITS * SIZE;
    if (LOADED != PICTURE) {
      GXInitTexObj(&TEXTURE, PICTURE, FONT->PAGE_WIDTH, FONT->PAGE_HEIGHT, PORT_SDK_ENUM(GXTexFmt, FONT->FORMAT), PORT_SDK_ENUM(GXTexWrapMode, 0), PORT_SDK_ENUM(GXTexWrapMode, 0), 0);
      LOADED = PICTURE;
      CHANGED = 1;
    }
    if (IS_UNSCALED(SIZE, SIZE)) {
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
    if (HAS_OUTLINE) {
      if (CAPTION_OUTLINE_READY == 0) {
        CAPTION_OUTLINE[4].x = cos(0.78539818525314331);
        CAPTION_OUTLINE[4].y = sin(0.78539818525314331);
        CAPTION_OUTLINE[5].x = cos(2.3561944961547852);
        CAPTION_OUTLINE[5].y = sin(2.3561944961547852);
        CAPTION_OUTLINE[6].x = cos(3.9269909858703613);
        CAPTION_OUTLINE[6].y = sin(3.9269909858703613);
        CAPTION_OUTLINE[7].x = cos(5.4977874755859375);
        CAPTION_OUTLINE[7].y = sin(5.4977874755859375);
        CAPTION_OUTLINE_READY = 1;
      }
      GXCacheAlphaCompare(GX_GREATER, 0, 0, GX_ALWAYS, 0);
      GXCacheZCompLoc(0);
      GXCacheZMode(1, GX_LEQUAL, 1);
      GXBegin(PORT_SDK_ENUM(GXPrimitive, 0x80), PORT_SDK_ENUM(GXVtxFmt, 0), 4);
      LETTER_Z = Z - 0.01f;
      X1 = X0 + WIDTH;
      Y1 = Y0 + HEIGHT;
      SEND_LETTER(LETTER_Z)
      GX_BATCH_END();
      GXCacheAlphaCompare(GX_ALWAYS, 0, 0, GX_ALWAYS, 0);
      GXCacheZCompLoc(1);
      GXCacheZMode(1, GX_LEQUAL, 1);
      GXBegin(PORT_SDK_ENUM(GXPrimitive, 0x80), PORT_SDK_ENUM(GXVtxFmt, 0), 4 * 8);
      for (i = 0; i < 8; i++) {
        f32 SHIFT_X = CODE_SCALE * CAPTION_OUTLINE[i].x;
        f32 SHIFT_Y = CODE_SCALE * CAPTION_OUTLINE[i].y;
        GXPosition3f32(X0 + SHIFT_X, Y0 + SHIFT_Y, Z);
        GXColor4u8(0, 0, 0, alpha_of(UPPER));
        GXTexCoord2f32(U0, V0);
        GXPosition3f32(SHIFT_X + X1, Y0 + SHIFT_Y, Z);
        GXColor4u8(0, 0, 0, alpha_of(UPPER));
        GXTexCoord2f32(U1, V0);
        GXPosition3f32(SHIFT_X + X1, SHIFT_Y + Y1, Z);
        GXColor4u8(0, 0, 0, alpha_of(LOWER));
        GXTexCoord2f32(U1, V1);
        GXPosition3f32(X0 + SHIFT_X, SHIFT_Y + Y1, Z);
        GXColor4u8(0, 0, 0, alpha_of(LOWER));
        GXTexCoord2f32(U0, V1);
      }
      GX_BATCH_END();
    } else {
      GXBegin(PORT_SDK_ENUM(GXPrimitive, 0x80), PORT_SDK_ENUM(GXVtxFmt, 0), 4);
      X1 = X0 + WIDTH;
      Y1 = Y0 + HEIGHT;
      SEND_LETTER(Z)
      GX_BATCH_END();
    }
    X += ADVANCE;
  }
}
#pragma pop

static inline void draw_quad(CaptionQuad *QUAD) {
  GXColor *COLOR = &QUAD->COLOR;

  CaptionDrawLine(1, 0x80, COLOR, COLOR, (const char *)QUAD->TEXT, QUAD->X, QUAD->Y, QUAD->Z, 1.0f);
}

// draws the lines of a caption that rolls up
void CaptionDrawRolling(CaptionLines *LINES) {
  u32 i;

  LINES->QUAD->X = LINES->X;
  LINES->QUAD->Z = 0;
  LINES->QUAD->COLOR.r = 0xFF;
  LINES->QUAD->COLOR.g = 0xFF;
  LINES->QUAD->COLOR.b = 0xFF;
  LINES->QUAD->COLOR.a = LINES->ALPHA;
  for (i = 0; i < LINES->COUNT; i++) {
    LINES->QUAD->Y = ROLLING_LINE_HEIGHT * i + LINES->Y;
    LINES->QUAD->TEXT = LINES->LINES[i];
    draw_quad(LINES->QUAD);
  }
}

#ifndef __MWERKS__
PORT_C_ENTRY void port_gfx2d_80206EF4(void *ARGUMENT) {
  CaptionDrawRolling((CaptionLines *)ARGUMENT);
}
#endif

// starts the captions of the movie NAME
void CaptionStart(const char *NAME, void *PARENT) {
  MovieCaptionProc *PROC;

  if (SYSTEM_RECORD.lang != LANGUAGE_ENGLISH) {
    PROC = (MovieCaptionProc *)ProcStart(CAPTION_SCRIPT, (Proc802B0BB8 *)PARENT);
    strncpy(PROC->W.NAME, NAME, 0x17);
    PROC->W.NAME[0x17] = 0;
  }
}

static inline u32 read_word(MovieCaptionProc *PROC) {
  PORT_BE32(u32) *CURSOR = PROC->W.CURSOR;
  u32 WORD = PORT_RD32(u32, *CURSOR);

  PROC->W.CURSOR = CURSOR + 1;
  return WORD;
}

static inline u8 is_50_hz(void) {
  u8 RESULT = 0;

  if ((lbl_80376554 & (DISPLAY_PAL | DISPLAY_PAL_60)) != 0 && (lbl_80376554 & DISPLAY_PAL_60) == 0) {
    RESULT = 1;
  }
  return RESULT;
}

// how long a tick is, in milliseconds
static inline f32 tick_time(void) {
  return is_50_hz() ? 20.0f : 16.666666f;
}

#pragma push
#pragma use_lmw_stmw on
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
// waits for the file, finds the movie in it and gets its first caption ready. a movie without captions ends the process
void CaptionLoad(MovieCaptionProc *PROC) {
  u32 i;
  u32 *TO;
  u32 *AT;
  u32 j;
  u32 WIDTHS[CAPTION_LINES];
  u32 *OTHER;
  u32 VALUE;
  f32 TICK;

  if (CacheGetFlags("MovieCaptionData.bin") & CACHE_READY) {
    PROC->W.CURSOR = PROC->W.BASE;
    PROC->W.ENTRY_COUNT = PORT_RD32(u32, *PROC->W.CURSOR++);
    for (i = 0; i < PROC->W.ENTRY_COUNT; i++) {
      if (strcmp(PORT_GADDR(const char *, read_word(PROC)), PROC->W.NAME) == 0) {
        PROC->W.CURSOR = PORT_GADDR(PORT_BE32(u32) *, PORT_RD32(u32, *PROC->W.CURSOR));
        PROC->W.TEXT = MessageGet(PORT_GADDR(char *, read_word(PROC)));
        VALUE = PORT_RD32(u32, *PROC->W.CURSOR++);
        if (is_50_hz()) {
          TICK = 20.0f;
        } else {
          TICK = 16.666666f;
        }
        PROC->W.LINES->START = (f32)VALUE / TICK;
        VALUE = PORT_RD32(u32, *PROC->W.CURSOR++);
        if (is_50_hz()) {
          TICK = 20.0f;
        } else {
          TICK = 16.666666f;
        }
        PROC->W.LINES->END = (f32)VALUE / TICK;
        PROC->W.LINES->MODE = PORT_RD32(u32, *PROC->W.CURSOR++);
        break;
      }
      PROC->W.CURSOR++;
      if (i == PROC->W.ENTRY_COUNT - 1) {
        PROC->W.SKIP = 1;
      }
    }
    if (PROC->W.SKIP == 0) {
      CaptionSplitLines(PROC);
      if (PROC->W.TEXT != 0) {
        // the longest line is in the middle, and the others begin where it does
        i = 0;
        AT = WIDTHS;
        TO = AT;
        for (; i < CAPTION_LINES; i++, TO++) {
          // the cast to its own type changes how the address is made
          *TO = TextWidth(((CaptionLines *)PROC->W.LINES)->LINES[i], -1, 1.0f);
        }
        for (i = 0; i < CAPTION_LINES; i++, AT++) {
          OTHER = &WIDTHS[i + 1];
          for (j = i + 1; j < CAPTION_LINES; OTHER++, j++) {
            if (*AT < *OTHER) {
              VALUE = *OTHER;
              *OTHER = *AT;
              *AT = VALUE;
            }
          }
        }
        PROC->W.LINES->X = 304 - (WIDTHS[0] >> 1);
        if (PROC->W.LINES->MODE == CAPTION_STANDS) {
          PROC->W.LINES->Y = 400.0f - LINE_HEIGHT * (f32)PROC->W.LINES->COUNT / 2.0f;
        } else {
          PROC->W.LINES->Y = 450.0f;
        }
      }
      ProcWake(PROC_OF(PROC));
    } else {
      ProcGoto(PROC_OF(PROC), CAPTION_END);
    }
  }
}
#pragma pop

static inline void free_lines(CaptionLines *LINES) {
  u32 i;

  for (i = 0; i < CAPTION_LINES; i++) {
    __dl__FPv(LINES->LINES[i]);
    LINES->LINES[i] = NULL;
  }
  __dl__FPv(LINES->QUAD);
  LINES->QUAD = NULL;
}

static inline void delete_lines(CaptionLines *LINES) {
  if (LINES != NULL) {
    free_lines(LINES);
    __dl__FPv(LINES);
  }
}

#pragma push
#pragma use_lmw_stmw on
void CaptionClose(MovieCaptionProc *PROC) {
  delete_lines(PROC->W.LINES);
  PROC->W.LINES = NULL;
  ModuleRelease((struct Hdr80375060 *)PROC->W.BASE);
}

static inline void draw_standing_lines(MovieCaptionProc *PROC) {
  u32 i;

  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, 100.0f, 1.0f);
  Gfx2DStateMoveDepth(-1.0f);
  Gfx2DStateTexture(0, 0x15);
  Gfx2DStateAlpha(0xFF);
  Gfx2DStateEnd();
  for (i = 0; i < PROC->W.LINES->COUNT; i++) {
    QUEUE_LINE((s16)PROC->W.LINES->X, (s16)(LINE_HEIGHT * i + PROC->W.LINES->Y), PROC->W.LINES->LINES[i]);
  }
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(1.0f);
  Gfx2DStateEnd();
}

static inline void place_lines(MovieCaptionProc *PROC) {
  u32 k;
  u32 i;
  u32 j;
  u32 WIDTHS[CAPTION_LINES];

  for (i = 0; i < CAPTION_LINES; i++) {
    WIDTHS[i] = TextWidth(PROC->W.LINES->LINES[i], -1, 1.0f);
  }
  for (k = 0; k < CAPTION_LINES; k++) {
    for (j = k + 1; j < CAPTION_LINES; j++) {
      u32 WIDTH = WIDTHS[k];
      u32 OTHER = WIDTHS[j];
      if (WIDTH < OTHER) {
        WIDTHS[j] = WIDTH;
        WIDTHS[k] = OTHER;
      }
    }
  }
  PROC->W.LINES->X = 304 - (WIDTHS[0] >> 1);
  if (PROC->W.LINES->MODE == CAPTION_STANDS) {
    PROC->W.LINES->Y = 400.0f - LINE_HEIGHT * PROC->W.LINES->COUNT / 2.0f;
  } else {
    PROC->W.LINES->Y = 450.0f;
  }
}

// draws the caption in its time and gets the next one after it. a rolling one goes up to the middle and fades out after 21.7 seconds
void CaptionUpdate(MovieCaptionProc *PROC) {
  CaptionLines *LINES = PROC->W.LINES;
  u32 FRAME = PROC->W.FRAME;

  if (FRAME >= LINES->START && FRAME <= LINES->END) {
    if (LINES->MODE == CAPTION_STANDS) {
      draw_standing_lines(PROC);
    } else {
      if (LINES->Y >= (s32)((448.0f - ROLLING_LINE_HEIGHT * LINES->COUNT) / 2.0f)) {
        LINES->Y = LINES->Y - 0.25f;
      }
      if (PROC->W.LINES->TICK >= 21667.0f / tick_time()) {
        PROC->W.LINES->ALPHA -= 2;
        if (PROC->W.LINES->ALPHA <= 0) {
          PROC->W.LINES->ALPHA = 0;
        }
      }
      PROC->W.LINES->TICK++;
      Gfx2DStateBegin();
      Gfx2DStateTransform(0.0f, 0.0f, 100.0f, 1.0f);
      Gfx2DStateMoveDepth(-1.0f);
      Gfx2DStateTexture(0, 0x415);
      Gfx2DStateAlpha(0xFF);
      Gfx2DStateEnd();
      Gfx2DBeginDraw(0xB);
#ifdef __MWERKS__
      Gfx2DSetCall((sptr)CaptionDrawRolling, PROC->W.LINES);
#else
      port_gfx2d_draw_action(port_gfx2d_80206EF4, PROC->W.LINES);
#endif
      Gfx2DEndDraw();
    }
  } else if (FRAME >= LINES->END) {
    uptr VALUE;

    PROC->W.INDEX++;
    PROC->W.TEXT = NULL;
    VALUE = PORT_RD32(u32, *PROC->W.CURSOR);
    PROC->W.CURSOR++;
    if (VALUE != 0) {
      PROC->W.TEXT = MessageGet(PORT_GADDR(char *, VALUE));
      VALUE = PORT_RD32(u32, *PROC->W.CURSOR++);
      PROC->W.LINES->START = VALUE / tick_time();
      VALUE = PORT_RD32(u32, *PROC->W.CURSOR++);
      PROC->W.LINES->END = VALUE / tick_time();
      PROC->W.LINES->MODE = PORT_RD32(u32, *PROC->W.CURSOR++);
    } else {
      ProcWake(PROC_OF(PROC));
    }
    CaptionSplitLines(PROC);
    if (PROC->W.TEXT != NULL) {
      place_lines(PROC);
    }
  }
  PROC->W.FRAME++;
}
#pragma pop

static inline void make_lines(CaptionLines *LINES) {
  u32 i;

  for (i = 0; i < CAPTION_LINES; i++) {
    LINES->LINES[i] = (char *)ArenaAllocPlain(CAPTION_LINE_LENGTH);
  }
  for (i = 0; i < CAPTION_LINES; i++) {
    LINES->LINES[i][0] = 0;
  }
  LINES->QUAD = (CaptionQuad *)__nw__FUl(sizeof(CaptionQuad));
}

void CaptionOpen(MovieCaptionProc *PROC) {
  u32 i;
  CaptionLines *LINES;

  PROC->W.BASE = NULL;
  PROC->W.CURSOR = NULL;
  PROC->W.ENTRY_COUNT = 0;
  PROC->W.INDEX = 0;
  PROC->W.FRAME = 0;
  PROC->W.TEXT = NULL;
  PROC->W.SKIP = 0;
  LINES = (CaptionLines *)__nw__FUl(sizeof(*LINES));
  if (LINES != NULL) {
    LINES->START = 0;
    LINES->END = 0;
    LINES->MODE = 0;
    LINES->X = 0.0f;
    LINES->Y = 0.0f;
    LINES->COUNT = 0;
    LINES->TICK = 0;
    LINES->ALPHA = 0xFF;
    for (i = 0; i < CAPTION_LINES; i++) {
      LINES->LINES[i] = 0;
    }
  }
  PROC->W.LINES = LINES;
  make_lines(PROC->W.LINES);
  PROC->W.BASE = (PORT_BE32(u32) *)ModuleLoad("MovieCaptionData.bin");
}
#pragma force_active off
