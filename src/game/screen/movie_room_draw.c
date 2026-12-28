#include "m2c/m2c_prelude.h"
#include "game/port_wide.h"
#include "game/screen/movie_room_strings.h"
#include "game/screen/movie_room_movies.h"
#include "game/screen/movie_room_work.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/gfx/texture_palette.h"
#include "game/gxcolor.h"
#include "game/text/text_colors.h"
#include "game/proto/system_functions.h"
#include "game/proto/text_functions.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/Prim2D.h"
#include "game/proto/text_draw.h"
#include "game/proto/unit_status.h"
#include "game/proto/menu_frames.h"
#include "game/proto/text_color_get.h"
#pragma force_active off
#pragma use_lmw_stmw on

f32 Ease(s32 TYPE, f32 FROM, f32 TO, f32 TIME, f32 LENGTH);

static inline void move_depth(f32 STEP) {
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(STEP);
  Gfx2DStateEnd();
}

static inline void use_text(void) {
  Gfx2DStateBegin();
  Gfx2DStateTexture(NULL, 0x13);
  Gfx2DStateEnd();
}

// a picture of window/movieroom.tpl
static inline void draw_picture(MovieRoomMenu *MENU, u16 PICTURE, f32 X, f32 Y, f32 U, f32 V) {
  GXColor COLOR;
  ResFixA *SIZE;
  u16 WIDTH;
  u16 HEIGHT;
  COLOR = *TextColorGet(TEXT_WHITE);
  SIZE = PORT_PTR(ResFixA, TexturesGet(MENU->PICTURES, PICTURE)->a);
  WIDTH = SIZE->width;
  HEIGHT = SIZE->height;
  Gfx2DStateBegin();
  Gfx2DStatePicture(MENU->PICTURES, PICTURE, 0x11);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetCorner1(X, Y, U, V);
  Gfx2DSetCorner2(X + WIDTH, Y + HEIGHT, U + WIDTH, V + HEIGHT);
  Gfx2DSetColor(COLOR.r, COLOR.g, COLOR.b, 0xFF);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
}

// the same with left and right changed
static inline void draw_mirrored(MovieRoomMenu *MENU, u16 PICTURE, f32 X, f32 Y, f32 U, f32 V) {
  GXColor COLOR;
  ResFixA *SIZE;
  u16 WIDTH;
  u16 HEIGHT;
  COLOR = *TextColorGet(TEXT_WHITE);
  SIZE = PORT_PTR(ResFixA, TexturesGet(MENU->PICTURES, PICTURE)->a);
  WIDTH = SIZE->width;
  HEIGHT = SIZE->height;
  Gfx2DStateBegin();
  Gfx2DStatePicture(MENU->PICTURES, PICTURE, 0x11);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetCorner1(X, Y, U + WIDTH, V);
  Gfx2DSetCorner2(X + WIDTH, Y + HEIGHT, U, V + HEIGHT);
  Gfx2DSetColor(COLOR.r, COLOR.g, COLOR.b, 0xFF);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
}

// draws the movie room
void MovieRoomDraw(void *PARENT) {
  u16 PICTURE;
  s32 i;
  s32 TICK;
  MovieRoomMenu *MENU;
  u16 WIDTH;

  MENU = ((MovieRoomProc *)PARENT)->W.MENU;
  if (MENU->FLAGS & MOVIE_ROOM_HIDDEN) {
    return;
  }
  if (MENU->MOVE_TICKS > 0) {
    MENU->MOVE_TICKS--;
    TICK = MOVIE_CURSOR_TICKS - MENU->MOVE_TICKS;
    MENU->CURSOR_X = Ease(4, MENU->FROM_X, MENU->TO_X, TICK, 4.0f);
    MENU->CURSOR_Y = Ease(4, MENU->FROM_Y, MENU->TO_Y, TICK, 4.0f);
  }
  // the movie the cursor is on gets bright, the others dark
  for (i = 0; i < MOVIES; i++) {
    if (i == MENU->SELECTED) {
      MENU->CELLS[i].SELECTED = 1;
    } else {
      MENU->CELLS[i].SELECTED = 0;
    }
    if (MENU->CELLS[i].SELECTED) {
      MENU->CELLS[i].BRIGHTNESS += 10;
      if (MENU->CELLS[i].BRIGHTNESS > 0x80) {
        MENU->CELLS[i].BRIGHTNESS = 0x80;
      }
    } else {
      MENU->CELLS[i].BRIGHTNESS -= 10;
      if (MENU->CELLS[i].BRIGHTNESS < 0x20) {
        MENU->CELLS[i].BRIGHTNESS = 0x20;
      }
    }
  }
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, 100.0f, 1.0f);
  Gfx2DStateAlpha(0xFF);
  Gfx2DStateEnd();
  // the background, the band under the title in two halves, and the title
  draw_picture(MENU, 0, 0.0f, 0.0f, 0.0f, 0.0f);
  PORT_WIDE_ART("window/movieroom");
  move_depth(-1.0f);
  draw_picture(MENU, 3, 0.0f, 47.0f, 0.0f, 0.0f);
  draw_mirrored(MENU, 3, 304.0f, 47.0f, 0.0f, 0.0f);
  move_depth(-1.0f);
  use_text();
  TextQueueStyled(240, 61, 2, 0, 0, MessageGet(MOVIE_ROOM_TEXT(0x129, "MMR_NAVI_SELECT")), 1.0f, 0.0f);
  move_depth(-1.0f);
  draw_picture(MENU, 1, 23.0f, 18.0f, 0.0f, 0.0f);
  move_depth(-1.0f);
  draw_picture(MENU, 2, 39.0f, 26.0f, 0.0f, 0.0f);
  move_depth(3.0f);
  // the frame around the movies, then each with its name over its picture
  draw_picture(MENU, 4, MENU->GRID_X, MENU->GRID_Y, 0.0f, 0.0f);
  move_depth(-1.0f);
  for (i = 0; i < MOVIES; i++) {
    Gfx2DStateBegin();
    Gfx2DStateBrightness(MENU->CELLS[i].BRIGHTNESS);
    Gfx2DStateEnd();
    use_text();
    WIDTH = TextWidth(MessageGet(MOVIE_ROOM_MOVIES[i].NAME), -1, 1.0f);
    TextQueueStyled(MENU->CELLS[i].X + 60 - WIDTH / 2, MENU->CELLS[i].Y, 1, 1, 0, MessageGet(MOVIE_ROOM_MOVIES[i].NAME), 1.0f, 0.0f);
    PICTURE = MOVIE_ROOM_MOVIES[i].PICTURE + 5;
    draw_picture(MENU, PICTURE, MENU->CELLS[i].X + 4, MENU->CELLS[i].Y + 40, 0.0f, 0.0f);
    Gfx2DStateBegin();
    Gfx2DStateBrightness(0x80);
    Gfx2DStateEnd();
  }
  move_depth(1.0f);
  move_depth(-5.0f);
  DrawMovingHand(MENU->CURSOR_X, MENU->CURSOR_Y, 1);
  move_depth(5.0f);
  DrawHintLine(MENU->HINTS, 0);
  Gfx2DStateBegin();
  Gfx2DStateAlpha(0xFF);
  Gfx2DStateEnd();
}
