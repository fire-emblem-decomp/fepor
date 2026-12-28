#include "m2c/m2c_prelude.h"
#ifndef __MWERKS__
#include "m2c/port_runtime.h"
#endif
#include "game/menu/menu_backdrop_strings.h"
#include "game/menu/menu_backdrop_work.h"
#include "game/menu/backdrop_letter_work.h"
#include "game/menu/menu_backdrop_scripts.h"
#include "game/rect16.h"
#include "game/port_wide.h"
#include "game/system/proc_commands.h"
#include "game/tex_obj.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/proc.h"
#include "game/proto/texture_image.h"
#include "game/proto/menu_backdrop.h"
#include "game/proto/arena.h"
#pragma force_active off

// the backdrop of the menus (E_BackDraw): a picture that moves up slowly, with old letters (E_BackLetter) drifting over it that
// come and go

#ifdef PORT_GAME_SDK
u16 GXGetTexObjWidth(TexObj *);
u16 GXGetTexObjHeight(TexObj *);
double cos(double);
#endif
#ifdef __MWERKS__
void *__construct_new_array(void *, void (*)(void *), void (*)(void *), u32, u32);
// the caller passes the phase as a first word the definition never reads
void Gfx2DSetPictureRect(s32, f32, f32, f32, f32);
#define SET_PICTURE_RECT(PHASE, U0, V0, U1, V1) Gfx2DSetPictureRect(PHASE, U0, V0, U1, V1)
#else
void Gfx2DSetPictureRect(f32 LEFT, f32 TOP, f32 RIGHT, f32 BOTTOM);
#define SET_PICTURE_RECT(PHASE, U0, V0, U1, V1) Gfx2DSetPictureRect(U0, V0, U1, V1)
#endif
u8 RectsTouch(Rect16 *FIRST, Rect16 *SECOND);
void RectMoveToOrigin(Rect16 *RECT);
s32 GetRnd(s32 LIMIT);
u32 GameGetTicks(void);
void Gfx2DStateBegin(void);
void Gfx2DStateTransform(f32 X, f32 Y, f32 Z, f32 SCALE);
void Gfx2DStatePicture(void *PICTURES, s32 PICTURE, u16 FLAGS);
void Gfx2DStateTexture(TexObj *TEXTURE, u16 FLAGS);
void Gfx2DStateEnd(void);
void Gfx2DBeginDraw(u8 TYPE);
void Gfx2DSetRect(f32 X, f32 Y, f32 WIDTH, f32 HEIGHT);
void Gfx2DSetColor(u8 RED, u8 GREEN, u8 BLUE, u8 ALPHA);
void Gfx2DSetDrawDepth(f32 DEPTH);
void Gfx2DEndDraw(void);

extern char lbl_80277538[];

// the two sheets of pictures. each has the backdrop, a plain layer for it and the letters
enum Backdrop { BACKDROP_1, BACKDROP_2 };
#define BACKDROP_LETTERS 32
#define FIRST_LETTER 2
#define LETTER_PICTURES 8
// the backdrop comes round after 1024 ticks and moves half a pixel in each, the letters with it
#define BACKDROP_TICKS 1024
#define BACKDROP_LENGTH 512

typedef struct {
  char *PATHS[2];
} BackdropPaths;

static inline BackdropPaths get_paths(void) {
  const BackdropPaths PATHS = {{lbl_80277528, lbl_80277538}};
  return PATHS;
}

static inline void set_rect(Rect16 *RECT, s16 LEFT, s16 TOP, s16 RIGHT, s16 BOTTOM) {
  RECT->x0 = LEFT;
  RECT->y0 = TOP;
  RECT->x1 = RIGHT;
  RECT->y1 = BOTTOM;
}

void BackdropRectInit(void *RECT);

// starts the backdrop and scatters its letters so that none touches another. after 100 misses in all, a letter without a place is
// left out
static inline void start_backdrop(void *PARENT, s32 KIND) {
  Tex PICTURE;
  BackdropPieceProc *LETTER;
  s16 X;
  Rect16 *PLACE;
  Rect16 *OTHER;
  s16 Y;
  BackdropProc *BACKDROP;
  void *PICTURES;
  s32 TRIES;
#ifndef __MWERKS__
  void *BLOCK;
#endif
  Rect16 *PLACES;
  s32 i;
  s32 INDEX;
  s32 j;

  BACKDROP = (BackdropProc *)ProcStart(MENU_BACKDROP_SCRIPT, (Proc802B0BB8 *)PARENT);
  {
    BackdropPaths FILES = get_paths();
    TexturesLoadSlot(&BACKDROP->W.TEXTURE, FILES.PATHS[KIND]);
  }
  PICTURES = BACKDROP->W.TEXTURE;
  TRIES = 100;
#ifdef __MWERKS__
  PLACES = __construct_new_array(ArenaAllocPlain(BACKDROP_LETTERS * sizeof(Rect16) + 0x10), BackdropRectInit, 0, sizeof(Rect16), BACKDROP_LETTERS);
#else
  BLOCK = ArenaAllocPlain(BACKDROP_LETTERS * sizeof(Rect16) + PORT_RT_ARRAY_HEADER_SIZE);
  PLACES = port_rt_construct_new_array(BLOCK, BackdropRectInit, NULL, sizeof(Rect16), BACKDROP_LETTERS);
#endif
  for (i = 0, PLACE = PLACES; i < BACKDROP_LETTERS; i++, PLACE++) {
    INDEX = GetRnd(LETTER_PICTURES) + FIRST_LETTER;
    TexturesInitTexObj(PICTURES, &PICTURE.obj, (u16)INDEX);
    PICTURE.w = GXGetTexObjWidth(&PICTURE.obj);
    PICTURE.h = GXGetTexObjHeight(&PICTURE.obj);
    set_rect(PLACE, 0, 0, PICTURE.w, PICTURE.h);
  retry:
    Y = GetRnd(BACKDROP_LENGTH);
    X = GetRnd(PICTURE.w + 608) - ((u32)PICTURE.w >> 1);
    PLACE->x0 += X;
    PLACE->y0 += Y;
    PLACE->x1 += X;
    PLACE->y1 += Y;
    for (j = 0, OTHER = PLACES; j < i; OTHER++, j++) {
      if (RectsTouch(PLACE, OTHER)) {
        RectMoveToOrigin(PLACE);
        if (--TRIES < 0) goto next;
        goto retry;
      }
    }
    LETTER = (BackdropPieceProc *)ProcStart(BACKDROP_LETTER_SCRIPT, PROC_OF(BACKDROP));
    LETTER->W.X = PLACE->x0;
    LETTER->W.Y = PLACE->y0;
    LETTER->W.TEXTURE_ID = INDEX;
    LETTER->W.PARENT = BACKDROP;
    LETTER->W.PERIOD = 5.0f;
    LETTER->W.TIME = LETTER->W.PERIOD / 32768.0f * GetRnd(32768);
  next:;
  }
  if (PLACES != NULL) {
#ifdef __MWERKS__
    // rule: bytes the array allocation starts before the first rectangle
    ArenaFreeTagged((u8 *)PLACES - 0x10);
#else
    ArenaFreeTagged(BLOCK);
#endif
  }
}

#pragma push
#pragma use_lmw_stmw on
#pragma force_active on
void MenuBackdropOpen2(void *PARENT) {
  start_backdrop(PARENT, BACKDROP_2);
}
#pragma pop

#pragma push
#pragma force_active on
// the constructor of a rectangle
void BackdropRectInit(void *RECT) {
}
#pragma pop

#pragma push
#pragma use_lmw_stmw on
#pragma force_active on
void MenuBackdropOpen(void *PARENT) {
  start_backdrop(PARENT, BACKDROP_1);
}
#pragma pop

#pragma push
#pragma force_active on
// a letter gets brighter and darker in 5 seconds and moves up at the speed of the backdrop
void BackdropLetterDraw(BackdropPieceProc *LETTER) {
  Tex PICTURE;
  f32 BRIGHTNESS;
  f32 WAVE;

  WAVE = cos((6.2831855f / LETTER->W.PERIOD) * LETTER->W.TIME);
  BRIGHTNESS = 0.5f * WAVE + 0.5f;
  LETTER->W.TIME += 0.0166666675f;
  if (LETTER->W.TIME > LETTER->W.PERIOD) {
    LETTER->W.TIME -= LETTER->W.PERIOD;
  }
  TexturesInitTexObj(LETTER->W.PARENT->W.TEXTURE, &PICTURE.obj, (u16)LETTER->W.TEXTURE_ID);
  PICTURE.w = GXGetTexObjWidth(&PICTURE.obj);
  PICTURE.h = GXGetTexObjHeight(&PICTURE.obj);
  Gfx2DStateBegin();
  Gfx2DStateTexture(&PICTURE.obj, 0x20);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetRect(LETTER->W.X,
    ((s32)(512.0f + LETTER->W.Y - LETTER->W.PARENT->W.PHASE / 2) & (BACKDROP_LENGTH - 1)) - 32,
    PICTURE.w, PICTURE.h);
  Gfx2DSetColor(192, 192, 255, 160.0f * BRIGHTNESS);
  Gfx2DSetDrawDepth(-1.0f);
  Gfx2DEndDraw();
  PORT_WIDE_BACKDROP_SCRIPT(&PICTURE.obj, LETTER->W.X, (s32)(512.0f + LETTER->W.Y - LETTER->W.PARENT->W.PHASE / 2),
    PICTURE.w, PICTURE.h, (u8)(160.0f * BRIGHTNESS));
}

void MenuBackdropKill(BackdropProc *BACKDROP) {
  TexturesReleaseSlot(&BACKDROP->W.TEXTURE);
}

void MenuBackdropDraw(BackdropProc *BACKDROP) {
  f32 TOP;
  s32 PHASE;

  BACKDROP->W.PHASE = (s32)(GameGetTicks() & (BACKDROP_TICKS - 1));
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, 900.0f, 1.0f);
  Gfx2DStatePicture(BACKDROP->W.TEXTURE, 0, 0);
  PORT_WIDE_ART("window/back");
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetRect(0.0f, 0.0f, 608.0f, 480.0f);
  PHASE = BACKDROP->W.PHASE;
  TOP = (1.0f / BACKDROP_TICKS) * (f32)PHASE;
  SET_PICTURE_RECT(PHASE, 0.0f, TOP, 1.0f, 480.0f / BACKDROP_LENGTH + TOP);
  Gfx2DSetDrawDepth(8.0f);
  Gfx2DEndDraw();
  Gfx2DStateBegin();
  Gfx2DStatePicture(BACKDROP->W.TEXTURE, 1, 0x30);
  PORT_WIDE_ART("window/back");
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetRect(0.0f, 0.0f, 608.0f, 480.0f);
  Gfx2DSetColor(50, 50, 50, 0);
  Gfx2DSetDrawDepth(-2.0f);
  Gfx2DEndDraw();
}
#pragma pop
