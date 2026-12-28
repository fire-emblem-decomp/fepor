#include "m2c/m2c_prelude.h"
#include "game/map/map_literals.h"
#include "game/proto/map_functions.h"
#include "game/map/map_picture_view.h"

#ifdef PORT_GAME_SDK
void GXInitTexObj(void *obj, void *image, u16 w, u16 h, s32 fmt, s32 ws, s32 wt, u8 mip);
void GXInitTexObjLOD(void *obj, s32 min, s32 mag, f32 minlod, f32 maxlod, f32 bias, u8 clamp, u8 edge, s32 aniso);
#endif

// the picture of the map as a texture
void MapPictureInitTexture(void *MAP, void *TEXTURE) {
  GXInitTexObj(TEXTURE, lbl_80375548->buf, lbl_80375548->texW, lbl_80375548->texH, 4, 0, 0, 0);
  GXInitTexObjLOD(TEXTURE, 0, 0, lbl_803771F4, lbl_803771F4, lbl_803771F4, 0, 0, 0);
}
