#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/map/map_picture_view.h"
#pragma force_active off
#pragma cplusplus on

// where the middle of a tile lies on the picture of the map, in pixels. returns 0 when it is outside
extern "C" s32 MapPictureFindTile(void *MAP, s32 X, s32 Y, f32 *PLACE) {
  f32 HALF = lbl_80377210;
  register View80375548 *PICTURE = lbl_80375548;
  register f32 TILES_Y;
  register f32 PIXELS;
  register f32 SIZE;
  SIZE = PICTURE->texW;
  f32 TILES_X = PICTURE->w;
  TILES_Y = PICTURE->h;
  PIXELS = SIZE / TILES_X;
#ifdef __MWERKS__
  asm { fmr TILES_Y, TILES_Y }
#endif
  f32 LEFT = PICTURE->x - TILES_X * HALF;
  f32 TOP = PICTURE->y - TILES_Y * HALF;
  PLACE[0] = PIXELS * ((HALF + (f32)X) - LEFT);
  PLACE[1] = PIXELS * ((HALF + (f32)Y) - TOP);
  PLACE[2] = 0.0f;
  if (PLACE[0] < 0.0f || PLACE[1] < 0.0f || PLACE[0] > SIZE || PLACE[1] > SIZE) {
    return 0;
  }
  return 1;
}
