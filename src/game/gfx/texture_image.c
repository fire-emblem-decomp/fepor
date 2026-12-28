#include "m2c/m2c_prelude.h"
#include "game/proto/texture_image.h"
#include "game/gfx/texture_palette.h"
#include "game/gx_ids.h"

// the two halves of an image
#define PICTURE_OF(IMAGE) PORT_PTR(ResFixA, (IMAGE)->a)
#define PALETTE_OF(IMAGE) PORT_PTR(ResFixB, (IMAGE)->b)
#pragma force_active off

#pragma push
#ifdef PORT_GAME_SDK
void GXInitTexObjCI(void *obj, void *image_ptr, u16 width, u16 height, s32 format, s32 wrap_s, s32 wrap_t, u8 mipmap, u32 tlut_name);
void GXInitTexObjLOD(void *obj, s32 min_filt, s32 mag_filt, f32 min_lod, f32 max_lod, f32 lod_bias, u8 bias_clamp, u8 do_edge_lod, s32 max_aniso);
void GXInitTlutObj(void *tlut_obj, void *lut, s32 fmt, u16 n_entries);
#endif

#pragma force_active on
// sets up an image of a .tpl file for the graphics chip, with its palette
void TexturesInitTexObjCI(void *TEXTURES, void *TEXTURE, void *PALETTE, uptr PALETTE_PLACE, s32 INDEX) {
  ResFixPair *IMAGE = PORT_PTR(ResFixPair, ((ResFixHdr *)TEXTURES)->pairs) + INDEX;
  u8 HAS_SMALLER;

  if (PICTURE_OF(IMAGE)->minLOD == PICTURE_OF(IMAGE)->maxLOD) {
    HAS_SMALLER = 0;
  } else {
    HAS_SMALLER = 1;
  }
  GXInitTlutObj(PALETTE, PORT_PTR(void, PALETTE_OF(IMAGE)->data), PALETTE_OF(IMAGE)->format,
    PALETTE_OF(IMAGE)->numEntries);
  GXInitTexObjCI(TEXTURE, PORT_PTR(void, PICTURE_OF(IMAGE)->data), PICTURE_OF(IMAGE)->width, PICTURE_OF(IMAGE)->height,
    PICTURE_OF(IMAGE)->format, PICTURE_OF(IMAGE)->wrapS, PICTURE_OF(IMAGE)->wrapT, HAS_SMALLER, PALETTE_PLACE);
  GXInitTexObjLOD(TEXTURE, PICTURE_OF(IMAGE)->minFilter, PICTURE_OF(IMAGE)->magFilter, PICTURE_OF(IMAGE)->minLOD,
    PICTURE_OF(IMAGE)->maxLOD, PICTURE_OF(IMAGE)->LODBias, 0, PICTURE_OF(IMAGE)->edgeLODEnable, GX_ANISO_1);
}
#pragma pop

#pragma push
#ifdef PORT_GAME_SDK
void GXInitTexObj(void *obj, void *img, u16 w, u16 h, s32 fmt, s32 s, s32 t, u8 mip);
#endif

#pragma force_active on
// the same for an image without a palette
void TexturesInitTexObj(void *TEXTURES, void *TEXTURE, sptr INDEX) {
  ResFixPair *IMAGE = PORT_PTR(ResFixPair, ((ResFixHdr *)TEXTURES)->pairs) + INDEX;
  u8 HAS_SMALLER;

  if (PICTURE_OF(IMAGE)->minLOD == PICTURE_OF(IMAGE)->maxLOD) {
    HAS_SMALLER = 0;
  } else {
    HAS_SMALLER = 1;
  }
  GXInitTexObj(TEXTURE, PORT_PTR(void, PICTURE_OF(IMAGE)->data), PICTURE_OF(IMAGE)->width, PICTURE_OF(IMAGE)->height,
    PICTURE_OF(IMAGE)->format, PICTURE_OF(IMAGE)->wrapS, PICTURE_OF(IMAGE)->wrapT, HAS_SMALLER);
  GXInitTexObjLOD(TEXTURE, PICTURE_OF(IMAGE)->minFilter, PICTURE_OF(IMAGE)->magFilter, PICTURE_OF(IMAGE)->minLOD,
    PICTURE_OF(IMAGE)->maxLOD, PICTURE_OF(IMAGE)->LODBias, 0, PICTURE_OF(IMAGE)->edgeLODEnable, GX_ANISO_1);
}
#pragma pop
