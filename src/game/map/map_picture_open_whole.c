// without copy propagation the six float locals keep the conversions in source order. their declaration order fixes the
// registers
#include "m2c/m2c_prelude.h"
#include "game/map/map_picture_view.h"
#include "game/proto/map_functions.h"
#include "game/proto/map_functions_apart.h"
#pragma force_active off

#include "game/map/current_map.h"

#pragma push
#pragma opt_propagation off
// a picture of the whole map without its border
void MapPictureOpenWhole(Obj8037554C *MAP, s32 WIDTH, s32 HEIGHT, Proc802B0BB8 *PARENT) {
  f32 HALF = lbl_80377210;
  s32 BORDERS = MAP->BORDER * 2;
  s32 TILES_Y = MAP->H;
  s32 TILES_X = MAP->W;
  f32 CENTER_X = TILES_X * HALF;
  f32 CENTER_Y = TILES_Y * HALF;
  f32 WIDE = TILES_X - BORDERS;
  f32 HIGH = TILES_Y - BORDERS;
  f32 PIXELS_X = WIDTH;
  f32 PIXELS_Y = HEIGHT;
  MapPictureOpen(MAP, PARENT, CENTER_X, CENTER_Y, WIDE, HIGH, PIXELS_X, PIXELS_Y);
}
#pragma pop
