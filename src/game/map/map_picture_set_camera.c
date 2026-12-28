#include "m2c/m2c_prelude.h"
#include "game/map/map_look_literals.h"
#include "game/map/map_literals.h"
#include "game/proto/map_functions.h"
#include "game/proto/GCamera.h"
#include "game/map/map_picture_view.h"
#include "game/gfx/camera_record.h"
#ifdef __MWERKS__
Cam80375590 *CameraGet(void);
#endif

extern const f32 lbl_8037725C;

// the first step of the picture: the camera looks straight down at its middle, one unit for a tile
void MapPictureSetCamera(void) {
  f32 X = lbl_80375548->x;
  f32 Y = lbl_80375548->y;
  f32 WIDTH = lbl_80375548->texW;
  f32 HEIGHT = lbl_80375548->texH;
  f32 TILES_X = lbl_80375548->w;
  f32 TILES_Y = lbl_80375548->h;
  Cam80375590 *CAMERA = CameraGet();

  CAMERA->at.x = X;
  CAMERA->at.y = Y;
  CAMERA->at.z = lbl_803771F4;
  CAMERA->up.x = lbl_803771F4;
  CAMERA->up.y = lbl_8037723C;
  CAMERA->up.z = lbl_803771F4;
  CAMERA->pos.x = X;
  CAMERA->pos.y = Y;
  CAMERA->pos.z = lbl_8037725C;
  CameraSetViewport(lbl_803771F4, lbl_803771F4, WIDTH, HEIGHT);
  CameraSetScissor(0, 0, WIDTH, HEIGHT);
  CameraSetOrtho(NULL, TILES_X, TILES_Y);
  LightsLoad();
}
