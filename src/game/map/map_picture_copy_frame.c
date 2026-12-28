#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/proto/GCamera.h"
#include "game/gfx/camera_record.h"
#include "game/map/map_picture_view.h"
#ifdef PORT_GAME_SDK
void GXCopyTex(void *, s32);
#endif
void GXInvalidateTexAll(void);
#ifdef PORT_GAME_SDK
void GXPixModeSync(void);
void GXSetTexCopyDst(u16, u16, s32, s32);
void GXSetTexCopySrc(u16, u16, u16, u16);
#endif

// the last step of the picture: copies the frame buffer into it
void MapPictureCopyFrame(void) {
  s32 WIDTH;
  s32 HEIGHT;

  WIDTH = (s32) lbl_80375548->texW;
  HEIGHT = (s32) lbl_80375548->texH;
  GXSetTexCopySrc(0, 0, WIDTH, HEIGHT);
  GXSetTexCopyDst(WIDTH, HEIGHT, 4, 0);
  GXCopyTex(lbl_80375548->buf, 1);
  GXPixModeSync();
  GXInvalidateTexAll();
  CameraRestore(0);
  LightsLoad();
}
