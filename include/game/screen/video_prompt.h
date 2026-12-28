// how the two questions about the picture at the start of the game are drawn, progressive mode (progressive_prompt.c) and 60 hz
// (eurgb60_prompt.c). each has a file with the same pictures, which its unit names in VIDEO_PICTURES before it includes this
#ifndef GAME_VIDEO_PROMPT_H
#define GAME_VIDEO_PROMPT_H

#include "game/system/ease_types.h"
#include "game/gfx/flat_draw.h"
#include "game/screen/progressive_message_work.h"
#include "game/gfx/display_flags.h"
#include "game/gxcolor.h"
#include "game/port_os_clock.h"
#include "game/tex_obj.h"
#include "game/proto/Prim2D.h"
#include "game/proto/text_draw.h"
#include "game/proto/texture_image.h"
#include "game/proto/text_color_get.h"

#ifdef PORT_GAME_SDK
PORT_C_BEGIN
u16 GXGetTexObjHeight(void *TEXTURE);
u16 GXGetTexObjWidth(void *TEXTURE);
s32 OSDisableInterrupts(void);
void OSDisableScheduler(void);
void OSEnableScheduler(void);
u32 OSGetTick(void);
s32 OSRestoreInterrupts(s32 LEVEL);
f64 cos(f64 ANGLE);
PORT_C_END
#endif

// the pictures: the hand, the light behind an answer in two parts, and the corners and sides of the frame
enum {
  VIDEO_HAND,
  VIDEO_LIGHT_END,
  VIDEO_LIGHT_MIDDLE,
  VIDEO_TOP_LEFT,
  VIDEO_BOTTOM_LEFT,
  VIDEO_LEFT,
  VIDEO_RIGHT,
  VIDEO_TOP,
  VIDEO_BOTTOM,
  VIDEO_TOP_RIGHT,
  VIDEO_BOTTOM_RIGHT
};

// the width of the shortest light, and how solid it is while the menu waits for something else
#define VIDEO_LIGHT_WIDTH 80
#define VIDEO_LIGHT_ALPHA 25

// how many ticks a message takes to come and to go, and how long it stays
#define VIDEO_FADE 5
#define VIDEO_STAYS 210
// milliseconds until a question takes the answer the cursor is on
#define VIDEO_WAITS 10000.0f

// the heap of the logos is used for the files and for the menu. no other thread runs meanwhile, as all of them share the choice
static inline void stop_threads(void) {
  s32 LEVEL = OSDisableInterrupts();

  OSDisableScheduler();
  OSRestoreInterrupts(LEVEL);
}

static inline void let_threads_go(void) {
  s32 LEVEL = OSDisableInterrupts();

  OSEnableScheduler();
  OSRestoreInterrupts(LEVEL);
}

static inline void get_texture(Tex *TEXTURE, s32 PICTURE) {
  TexturesInitTexObj(VIDEO_PICTURES, &TEXTURE->obj, PICTURE);
  TEXTURE->w = GXGetTexObjWidth(&TEXTURE->obj);
  TEXTURE->h = GXGetTexObjHeight(&TEXTURE->obj);
}

static inline void use_texture(Tex *TEXTURE) {
  Gfx2DStateBegin();
  Gfx2DStateTexture((Gfx2DWords8 *)&TEXTURE->obj, 0x10);
  Gfx2DStateEnd();
}

#define DRAW_TEXTURE(TEXTURE, X, Y, WIDTH, HEIGHT) \
  use_texture(TEXTURE); \
  Gfx2DBeginDraw(1); \
  Gfx2DSetRect(X, Y, WIDTH, HEIGHT); \
  Gfx2DEndDraw();

static inline u32 milliseconds(void) {
#ifdef PORT_AURORA
  return OSTicksToMilliseconds(OSGetTick());
#else
  return OSGetTick() / ((GAME_OS_BUS_CLOCK / 4) / 1000);
#endif
}

// from 1 to -1 and back, once in PERIOD milliseconds
static inline f32 wave(u32 PERIOD, f32 LENGTH) {
  f32 VALUE = (f32)(milliseconds() % PERIOD) / LENGTH;

  VALUE = cos(6.28318548f * VALUE);
  return VALUE;
}

// the hand, which moves a little all the time
static inline void draw_hand(s16 X, s16 Y) {
  Tex TEXTURE;
  f32 SWING;

  get_texture(&TEXTURE, VIDEO_HAND);
  use_texture(&TEXTURE);
  SWING = 4.0f * (1.0f + wave(500, 500.0f));
  Gfx2DBeginDraw(1);
  Gfx2DSetRect((f32)(X - 32) - SWING, 0.5f * SWING + (f32)(Y + 12), TEXTURE.w, TEXTURE.h);
  Gfx2DEndDraw();
}

// the light behind an answer: an end, the same mirrored, and the middle
static inline void draw_light(s16 X, s16 Y, s16 WIDTH, u8 ALPHA) {
  Tex TEXTURE;
  s32 TOP;
  s16 END_WIDTH;
  s32 MIDDLE;
  s16 HALF;

  HALF = WIDTH >> 1;
  get_texture(&TEXTURE, VIDEO_LIGHT_END);
  use_texture(&TEXTURE);
  Gfx2DBeginDraw(1);
  Gfx2DSetRect(X - HALF, TOP = Y - 10, TEXTURE.w, TEXTURE.h);
  Gfx2DSetGXColor(*TextColorGet(0x18));
  Gfx2DSetDrawAlpha(ALPHA);
  Gfx2DEndDraw();
  Gfx2DBeginDraw(1);
  Gfx2DSetRect(X + HALF - TEXTURE.w, TOP, TEXTURE.w, TEXTURE.h);
  Gfx2DFlipPictureX();
  Gfx2DSetGXColor(*TextColorGet(0x18));
  Gfx2DSetDrawAlpha(ALPHA);
  Gfx2DEndDraw();
  END_WIDTH = TEXTURE.w;
  MIDDLE = WIDTH - END_WIDTH * 2;
  if (MIDDLE > 0) {
    get_texture(&TEXTURE, VIDEO_LIGHT_MIDDLE);
    use_texture(&TEXTURE);
    Gfx2DBeginDraw(1);
    Gfx2DSetRect(END_WIDTH + (X - HALF), TOP, MIDDLE, TEXTURE.h);
    Gfx2DSetGXColor(*TextColorGet(0x18));
    Gfx2DSetDrawAlpha(ALPHA);
    Gfx2DEndDraw();
  }
}

// the frame of a window and its background
static inline void draw_video_window(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, const GXColor *COLOR) {
  Tex BOTTOM_RIGHT;
  Tex TOP_RIGHT;
  Tex BOTTOM;
  Tex TOP;
  Tex RIGHT;
  Tex LEFT;
  Tex BOTTOM_LEFT;
  Tex TOP_LEFT;

  get_texture(&TOP_LEFT, VIDEO_TOP_LEFT);
  get_texture(&BOTTOM_LEFT, VIDEO_BOTTOM_LEFT);
  get_texture(&LEFT, VIDEO_LEFT);
  get_texture(&RIGHT, VIDEO_RIGHT);
  get_texture(&TOP, VIDEO_TOP);
  get_texture(&BOTTOM, VIDEO_BOTTOM);
  get_texture(&TOP_RIGHT, VIDEO_TOP_RIGHT);
  get_texture(&BOTTOM_RIGHT, VIDEO_BOTTOM_RIGHT);
  DRAW_TEXTURE(&TOP_LEFT, X, Y, TOP_LEFT.w, TOP_LEFT.h)
  DRAW_TEXTURE(&BOTTOM_LEFT, X, Y + (HEIGHT - BOTTOM_LEFT.h), BOTTOM_LEFT.w, BOTTOM_LEFT.h)
  DRAW_TEXTURE(&LEFT, X, Y + TOP_LEFT.h, LEFT.w, HEIGHT - (TOP_LEFT.h + BOTTOM_LEFT.h))
  DRAW_TEXTURE(&RIGHT, X + (WIDTH - RIGHT.w) - -4, Y + TOP_RIGHT.h, RIGHT.w, HEIGHT - (TOP_RIGHT.h + BOTTOM_RIGHT.h))
  DRAW_TEXTURE(&TOP, X + TOP_LEFT.w, Y + 2, WIDTH - (TOP_LEFT.w + TOP_RIGHT.w), TOP.h)
  DRAW_TEXTURE(&BOTTOM, X + BOTTOM_LEFT.w, Y + (HEIGHT - BOTTOM.h) + -1, WIDTH - (BOTTOM_LEFT.w + BOTTOM_RIGHT.w), BOTTOM.h)
  DRAW_TEXTURE(&TOP_RIGHT, X + (WIDTH - TOP_RIGHT.w), Y, TOP_RIGHT.w, TOP_RIGHT.h)
  DRAW_TEXTURE(&BOTTOM_RIGHT, X + (WIDTH - TOP_RIGHT.w), Y + (HEIGHT - BOTTOM_RIGHT.h), BOTTOM_RIGHT.w, BOTTOM_RIGHT.h)
  move_depth(1.0f);
  use_plain();
  Gfx2DBeginDraw(1);
  Gfx2DSetRect(X, Y + 2, WIDTH, HEIGHT - 4);
  Gfx2DSetGXColor(*COLOR);
  Gfx2DEndDraw();
  move_depth(-1.0f);
}

#endif
