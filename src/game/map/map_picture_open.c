#include "m2c/m2c_prelude.h"
#include "game/map/map_look_literals.h"
#include "game/map/map_pool.h"
#include "game/map/map_roof_scripts.h"
#include "game/system/proc_record.h"

#include "game/map/map_strings.h"
#include "game/game_new.h"
#include "game/proto/map_functions.h"
#include "game/proto/proc.h"
#include "game/proto/arena.h"
#include "game/map/map_picture_view.h"
#ifdef __MWERKS__
void *__nw__FUl(s32 arg0);
#endif

#ifdef PORT_GAME_SDK
void DCInvalidateRange(void *, u32);
u32 GXGetTexBufferSize(u16, u16, u32, u8, u8);
#endif

// makes a picture of the map as the base shows it, WIDTH by HEIGHT pixels. X and Y are the tile in the middle, and at least
// TILES_WIDE and TILES_HIGH fit into it. with a PARENT it is drawn in a process of its own
void MapPictureOpen(void *MAP, Proc802B0BB8 *PARENT, f32 X, f32 Y, f32 TILES_WIDE, f32 TILES_HIGH, f32 WIDTH, f32 HEIGHT) {
  f32 TILES;
  u32 SIZE;

  lbl_80375548 = (View80375548 *)__nw__FUl(sizeof(*lbl_80375548));
  TILES = TILES_WIDE;
  lbl_80375548->x = X;
  lbl_80375548->y = Y;
  lbl_80375548->texW = WIDTH;
  lbl_80375548->texH = HEIGHT;
  if ((TILES_WIDE * HEIGHT) / WIDTH < TILES_HIGH) {
    TILES = TILES_HIGH;
  }
  // 64, the longest a map can be
  if (TILES > lbl_80377240) {
    TILES = lbl_80377240;
  }
  lbl_80375548->w = TILES;
  lbl_80375548->h = TILES;
  if (WIDTH > HEIGHT) {
    lbl_80375548->w *= WIDTH / HEIGHT;
  } else {
    lbl_80375548->h *= HEIGHT / WIDTH;
  }
  SIZE = GXGetTexBufferSize(WIDTH, HEIGHT, 4, 0, 0);
  lbl_80375548->buf = ArenaAllocForFile(-SIZE, MAP_STRING(EMPTY), 0);
  DCInvalidateRange(lbl_80375548->buf, SIZE);
  if (PARENT == 0) {
    MapPictureDraw(MAP);
  } else {
    ProcStartBlocking(lbl_8028F698, PARENT);
  }
}
