#include "m2c/m2c_prelude.h"
#include "game/proto/GAnim.h"
#include "game/proto/debug_functions.h"
#include "game/proto/ident_base.h"
#include "game/proto/GActor.h"
#include "game/proto/GCamera.h"
#include "game/proto/GMaterial.h"
#include "game/proto/gx_cache.h"
#include "game/proto/texture_image.h"
#include "game/proto/arena.h"
#include "game/model/model_record_names.h"
#include "game/gfx/light_fog.h"
#include "game/gxcolor.h"
#include "game/mtx.h"
#include "game/gx_ids.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
static void tu_pool_lbl_802745B8(const char **P) {
  P[0] = "";
  P[1] = "GMaterial.c";
  P[2] = "TexMap\220\224\202\2528\202\360\211z\202\246\202\334\202\265\202\275";
  P[3] = "TexCoord\220\224\202\2528\202\360\211z\202\246\202\334\202\265\202\275";
  P[4] = "TEV\203X\203e\201[\203W\202\25216\202\360\211z\202\246\202\334\202\265\202\275";
  P[5] = "TexMtx\220\224\202\25210\202\360\211z\202\246\202\334\202\265\202\275";
  P[6] = "ind\220\224\202\2524\202\360\211z\202\246\202\334\202\265\202\275";
}

/* tu file ModelAddCallback */
#pragma push
#ifdef PORT_GAME_SDK
s32 strcmp(const char *, const char *);
#endif

// into the first free place, unless the function is there already
static inline void put_on(Mat80068CB4 *MATERIAL, void *FUNCTION, s32 WHEN) {
  s32 i;
  if (FUNCTION) {
    if (PORT_PTR(Mat80068CB4Cb, MATERIAL->CALLBACKS) == NULL) {
      PORT_SET(Mat80068CB4Cb, MATERIAL->CALLBACKS, ArenaAlloc(MATERIAL_CALLBACKS * sizeof(Mat80068CB4Cb), "", 0));
      PORT_PTR(Mat80068CB4Cb, MATERIAL->CALLBACKS)[0] = 0;
      PORT_PTR(Mat80068CB4Cb, MATERIAL->CALLBACKS)[1] = 0;
      PORT_PTR(Mat80068CB4Cb, MATERIAL->CALLBACKS)[2] = 0;
      PORT_PTR(Mat80068CB4Cb, MATERIAL->CALLBACKS)[3] = 0;
      PORT_PTR(Mat80068CB4Cb, MATERIAL->CALLBACKS)[4] = 0;
      PORT_PTR(Mat80068CB4Cb, MATERIAL->CALLBACKS)[5] = 0;
      PORT_PTR(Mat80068CB4Cb, MATERIAL->CALLBACKS)[6] = 0;
      PORT_PTR(Mat80068CB4Cb, MATERIAL->CALLBACKS)[7] = 0;
    }
    {
      i = 0;
      if (PORT_PTR(Mat80068CB4Cb, MATERIAL->CALLBACKS)[0] == (Mat80068CB4Cb)FUNCTION) goto DONE;
      if (PORT_PTR(Mat80068CB4Cb, MATERIAL->CALLBACKS)[0] == 0) {
        PORT_PTR(Mat80068CB4Cb, MATERIAL->CALLBACKS)[i] = (Mat80068CB4Cb)FUNCTION;
        goto DONE;
      }
      i = 1;
      if (PORT_PTR(Mat80068CB4Cb, MATERIAL->CALLBACKS)[1] == (Mat80068CB4Cb)FUNCTION) goto DONE;
      if (PORT_PTR(Mat80068CB4Cb, MATERIAL->CALLBACKS)[1] == 0) {
        PORT_PTR(Mat80068CB4Cb, MATERIAL->CALLBACKS)[i] = (Mat80068CB4Cb)FUNCTION;
        goto DONE;
      }
      i = 2;
      if (PORT_PTR(Mat80068CB4Cb, MATERIAL->CALLBACKS)[2] == (Mat80068CB4Cb)FUNCTION) goto DONE;
      if (PORT_PTR(Mat80068CB4Cb, MATERIAL->CALLBACKS)[2] == 0) {
        PORT_PTR(Mat80068CB4Cb, MATERIAL->CALLBACKS)[i] = (Mat80068CB4Cb)FUNCTION;
        goto DONE;
      }
      i = 3;
      if (PORT_PTR(Mat80068CB4Cb, MATERIAL->CALLBACKS)[3] == (Mat80068CB4Cb)FUNCTION) goto DONE;
      if (PORT_PTR(Mat80068CB4Cb, MATERIAL->CALLBACKS)[3] == 0) {
        PORT_PTR(Mat80068CB4Cb, MATERIAL->CALLBACKS)[i] = (Mat80068CB4Cb)FUNCTION;
        goto DONE;
      }
      i = 4;
      if (PORT_PTR(Mat80068CB4Cb, MATERIAL->CALLBACKS)[4] == (Mat80068CB4Cb)FUNCTION) goto DONE;
      if (PORT_PTR(Mat80068CB4Cb, MATERIAL->CALLBACKS)[4] == 0) {
        PORT_PTR(Mat80068CB4Cb, MATERIAL->CALLBACKS)[i] = (Mat80068CB4Cb)FUNCTION;
        goto DONE;
      }
      i = 5;
      if (PORT_PTR(Mat80068CB4Cb, MATERIAL->CALLBACKS)[5] == (Mat80068CB4Cb)FUNCTION) goto DONE;
      if (PORT_PTR(Mat80068CB4Cb, MATERIAL->CALLBACKS)[5] == 0) {
        PORT_PTR(Mat80068CB4Cb, MATERIAL->CALLBACKS)[i] = (Mat80068CB4Cb)FUNCTION;
        goto DONE;
      }
      i = 6;
      if (PORT_PTR(Mat80068CB4Cb, MATERIAL->CALLBACKS)[6] == (Mat80068CB4Cb)FUNCTION) goto DONE;
      if (PORT_PTR(Mat80068CB4Cb, MATERIAL->CALLBACKS)[6] == 0) {
        PORT_PTR(Mat80068CB4Cb, MATERIAL->CALLBACKS)[i] = (Mat80068CB4Cb)FUNCTION;
        goto DONE;
      }
      i = 7;
      if (PORT_PTR(Mat80068CB4Cb, MATERIAL->CALLBACKS)[7] == (Mat80068CB4Cb)FUNCTION) goto DONE;
      if (PORT_PTR(Mat80068CB4Cb, MATERIAL->CALLBACKS)[7] == 0) {
        PORT_PTR(Mat80068CB4Cb, MATERIAL->CALLBACKS)[i] = (Mat80068CB4Cb)FUNCTION;
        goto DONE;
      }
    }
DONE:
    MATERIAL->FLAGS |= WHEN & (MATERIAL_CALLS_INSTEAD | MATERIAL_CALLS_AFTER);
  }
}

#pragma optimization_level 2
#pragma opt_propagation off
#pragma use_lmw_stmw on
#pragma opt_loop_invariants off
#pragma force_active on
// puts a function on a material, which runs whenever something of this material is drawn. NULL for the name means every
// material of the model, NULL for the model a material that is known by its name
u8 ModelAddCallback(Model8006CFD0 *MODEL, char *NAME, void *FUNCTION, s32 WHEN) {
  s32 OFFSET;
  s32 i;
  Mat80068CB4 *MATERIAL;

  MATERIAL = NULL;
  if (MODEL != NULL && NAME == NULL) {
    for (i = 0, OFFSET = 0; i < MODEL->nmats; OFFSET += sizeof(Mat80068CB4), i++) {
      put_on((Mat80068CB4 *)((u8 *)PORT_PTR(Mat80068CB4, MODEL->mats) + OFFSET), FUNCTION, WHEN);
    }
    return 1;
  }
  if (MODEL == NULL) {
    MATERIAL = IdentFind(NAME);
  } else {
    s32 PLACE;
    s32 j;
    j = 0;
    PLACE = j;
    for (; j < MODEL->nmats; PLACE += sizeof(Mat80068CB4), j++) {
      if (strcmp(PORT_PTR(char, ((Mat80068CB4 *)((u8 *)PORT_PTR(Mat80068CB4, MODEL->mats) + PLACE))->NAME), NAME) == 0) {
        MATERIAL = &PORT_PTR(Mat80068CB4, MODEL->mats)[j];
        break;
      }
    }
  }
  if (MATERIAL != NULL) {
    put_on(MATERIAL, FUNCTION, WHEN);
    return 1;
  }
  return 0;
}
#pragma pop

/* tu file ModelHasMaterial */
#pragma push
#pragma force_active on
// whether a model has a material of this name
u8 ModelHasMaterial(void *MODEL, const char *NAME) {
  s32 i;

  for (i = 0; i < ((Model8006CFD0 *)MODEL)->nmats; i++) {
    if (strcmp(PORT_PTR(char, PORT_PTR(Mat80068CB4, ((Model8006CFD0 *)MODEL)->mats)[i].NAME), NAME) == 0) {
      return 1;
    }
  }
  return 0;
}
#pragma pop

/* tu file MaterialApply */
/* tu file MaterialSetSides */
/* tu file MaterialSetLight */
/* tu file MaterialSetTexture */
/* tu file MaterialSetColor */
/* tu file ChipReset */
/* tu file ChipEndIndirect */
/* tu file ChipTakeIndirect */
/* tu file ChipTakeMatrix */
/* tu file ChipCountCoords */
/* tu file ChipTakeCoord */
/* tu file ChipTakeTexture */
/* tu file ChipCountStages */
/* tu file ChipLastStage */
/* tu file ChipTakeStage */
#pragma push
PORT_ALIGNED(4, static const GXColor lbl_80377570__raw) = {0xFF, 0xFF, 0xFF, 0xFF};
#define WHITE lbl_80377570__raw
// the numbers of this file, each named by its value
static const u32 lbl_80377574__raw = 0x3FC00000;
#define K_1_5 (*(const f32 *)&lbl_80377574__raw)
static const u32 lbl_80377580__raw = 0x00000000;
#define K_0 (*(const f32 *)&lbl_80377580__raw)
static const u32 lbl_80377584__raw = 0xBF000000;
#define K_MINUS_0_5 (*(const f32 *)&lbl_80377584__raw)
static const u32 lbl_80377588__raw = 0x3C8EFA35;
#define K_DEGREE (*(const f32 *)&lbl_80377588__raw)
static const u32 lbl_8037758C__raw = 0x3F000000;
#define K_0_5 (*(const f32 *)&lbl_8037758C__raw)
static const u32 lbl_80377590__raw = 0x3F800000;
#define K_1 (*(const f32 *)&lbl_80377590__raw)
static const u32 lbl_80377594__raw = 0xBF800000;
#define K_MINUS_1 (*(const f32 *)&lbl_80377594__raw)
extern u32 lbl_8028FE50[];

/* tu file MaterialApply */
#pragma push
#ifdef __MWERKS__
extern s32 lbl_8028FDA8[];
#else
static s32 lbl_8028FDA8[16] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
#endif
// how much of the graphics chip the material that is set up has taken so far: stages, textures, texture coordinates, texture
// matrices and stages that bend a texture. each number is taken from one of the lists below
extern u8 lbl_80375598;
extern u8 lbl_80375599;
extern u8 lbl_8037559A;
extern u8 lbl_8037559B;
extern u8 lbl_8037559C;

static inline void nothing_taken(void) {
  lbl_80375598 = 0;
  lbl_80375599 = 0;
  lbl_8037559A = 0;
  lbl_8037559B = 0;
  lbl_8037559C = 0;
}

static inline void set_counts(void) {
  GXCacheNumTevStages(lbl_80375598);
  GXCacheNumTexGens(lbl_8037559A);
  GXCacheNumIndStages(lbl_8037559C);
}

#pragma use_lmw_stmw on
#pragma force_active on
// sets the graphics chip up for a mesh of an actor: textures, colour, light and which sides show. returns 0 when nothing of it
// would show
u8 MaterialApply(u32 *arg0, void *ANIMATION, Mesh803755A4 *MESH, Mat80068CB4 *MATERIAL) {
  uptr TEXTURES;
  s32 i;
  s32 j;
  s32 STAGE;

  TEXTURES = (uptr)ActorGetTextures((GNode *)arg0);
  nothing_taken();
  if (!(*arg0 & NODE_NO_CALLBACKS) && (MATERIAL->FLAGS & MATERIAL_CALLS_INSTEAD)) {
    if (PORT_PTR(Mat80068CB4Cb, MATERIAL->CALLBACKS) != NULL) {
      for (i = 0; i < MATERIAL_CALLBACKS; i++) {
        if (PORT_PTR(Mat80068CB4Cb, MATERIAL->CALLBACKS)[i] != NULL) {
          PORT_PTR(Mat80068CB4Cb, MATERIAL->CALLBACKS)[i](MATERIAL, TEXTURES);
        }
      }
    }
    set_counts();
    return 1;
  }
  if (!(*arg0 & NODE_NO_TEXTURES) && MATERIAL->LAYERS != 0) {
    MaterialSetTexture((GNode *)arg0, (AnimSet *)ANIMATION, MESH, PORT_PTR(TexInfo_80068804, MATERIAL->TEXTURES), (ResFixHdr *)TEXTURES);
  } else {
    STAGE = lbl_8028FDA8[lbl_80375598++];
    GXCacheTevOrder(STAGE, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXCacheTevOp(STAGE, GX_PASSCLR);
  }
  if (!MaterialSetColor((GNode *)arg0, ANIMATION, MESH, MATERIAL)) {
    return 0;
  }
  MaterialSetLight(arg0, MESH, MATERIAL);
  if (*arg0 & NODE_MIRRORED) {
    switch (MESH->flags & MESH_SIDES) {
    case MESH_HIDES_FRONT:
      GXCacheCullMode(GX_CULL_BACK);
      break;
    case MESH_HIDES_BACK:
      GXCacheCullMode(GX_CULL_FRONT);
      break;
    case MESH_SHOWS_BOTH:
      GXCacheCullMode(GX_CULL_ALL);
      break;
    }
  } else {
    switch (MESH->flags & MESH_SIDES) {
    case MESH_HIDES_FRONT:
      GXCacheCullMode(GX_CULL_FRONT);
      break;
    case MESH_HIDES_BACK:
      GXCacheCullMode(GX_CULL_BACK);
      break;
    case MESH_SHOWS_BOTH:
      GXCacheCullMode(GX_CULL_NONE);
      break;
    }
  }
  if (!(*arg0 & NODE_NO_CALLBACKS) && (MATERIAL->FLAGS & MATERIAL_CALLS_AFTER) && PORT_PTR(Mat80068CB4Cb, MATERIAL->CALLBACKS) != NULL) {
    for (j = 0; j < MATERIAL_CALLBACKS; j++) {
      if (PORT_PTR(Mat80068CB4Cb, MATERIAL->CALLBACKS)[j] != NULL) {
        PORT_PTR(Mat80068CB4Cb, MATERIAL->CALLBACKS)[j](MATERIAL, TEXTURES);
      }
    }
  }
  set_counts();
  return 1;
}
#pragma pop

/* tu file MaterialSetSides */
#pragma push
#pragma force_active on
// which sides of the triangles of a mesh show. a mirrored actor has them the other way round
void MaterialSetSides(s32 *arg0, void *arg1) {
  const Mesh803755A4 *MESH = (const Mesh803755A4 *)arg1;
  s32 SIDES;
  s32 SIDES_PLAIN;

  if (*arg0 & NODE_MIRRORED) {
    SIDES = MESH->flags & MESH_SIDES;
    switch (SIDES) {
    case MESH_HIDES_FRONT:
      GXCacheCullMode(GX_CULL_BACK);
      return;
    case MESH_HIDES_BACK:
      GXCacheCullMode(GX_CULL_FRONT);
      return;
    case MESH_SHOWS_BOTH:
      GXCacheCullMode(GX_CULL_ALL);
      return;
    }
  } else {
    SIDES_PLAIN = MESH->flags & MESH_SIDES;
    switch (SIDES_PLAIN) {
    case MESH_HIDES_FRONT:
      GXCacheCullMode(GX_CULL_FRONT);
      return;
    case MESH_HIDES_BACK:
      GXCacheCullMode(GX_CULL_BACK);
      return;
    case MESH_SHOWS_BOTH:
      GXCacheCullMode(GX_CULL_NONE);
      return;
    }
  }
}
#pragma pop

/* tu file MaterialSetLight */
#pragma push
#pragma use_lmw_stmw on
#pragma opt_common_subs off

static inline u8 brighter(u8 VALUE) {
  if (VALUE > 170) {
    return 255;
  }
  return VALUE * K_1_5;
}

#pragma force_active on
// the light on a mesh: which lights reach it and with what, and the light that comes from everywhere
void MaterialSetLight(void *arg0, void *arg1, void *arg2) {
  const GNode *NODE = (const GNode *)arg0;
  const Mesh803755A4 *MESH = (const Mesh803755A4 *)arg1;
  const Mat80068CB4 *MATERIAL = (const Mat80068CB4 *)arg2;
  GXColor AMBIENT;
  s32 FORMAT;
  s32 COLOR_SOURCE;
  s32 ALPHA_SOURCE;
  s32 ATTENUATION;
  s32 DIFFUSE;
  s32 LIGHT_MASK;
  Light80067370 *LIGHT;

  if (MESH->flags & MESH_NO_LIGHT) {
    return;
  }
  FORMAT = MESH->FORMAT;
  COLOR_SOURCE = GX_SRC_REG;
  ALPHA_SOURCE = GX_SRC_REG;
  if (FORMAT & VERTEX_COLOR) {
    COLOR_SOURCE = GX_SRC_VTX;
    if (FORMAT & VERTEX_ALPHA) {
      ALPHA_SOURCE = GX_SRC_VTX;
    }
  }
  GXCacheNumChans(1);
  if (NODE->flags & NODE_UNLIT) {
    GXCacheChanCtrl(GX_COLOR0, 0, GX_SRC_REG, COLOR_SOURCE, 0, GX_DF_CLAMP, GX_AF_NONE);
    GXCacheChanCtrl(GX_ALPHA0, 0, GX_SRC_REG, ALPHA_SOURCE, 0, GX_DF_NONE, GX_AF_NONE);
    GXCacheAmbColor(GX_COLOR0A0, WHITE);
    return;
  }
  LIGHT = LightGet(NODE->LIGHT);
  ATTENUATION = GX_AF_SPOT;
  DIFFUSE = GX_DF_CLAMP;
  LIGHT_MASK = NODE->LIGHT_MASK;
  AMBIENT = LIGHT->AMBIENT_RGBA;
  if (MATERIAL->FLAGS & MATERIAL_SHINY) {
    // the lights 2 and 3 in place of 0 and 1
    LIGHT_MASK = ((LIGHT_MASK << 2) & 0xC) | (LIGHT_MASK & 0xF0);
    ATTENUATION = GX_AF_SPEC;
    DIFFUSE = GX_DF_NONE;
  } else if (MESH->flags & MESH_FLAT_LIGHT) {
    LIGHT_MASK = 0;
    AMBIENT.r = (AMBIENT.r + LIGHT->DIFFUSE_RGBA.r) >> 1;
    AMBIENT.g = (AMBIENT.g + LIGHT->DIFFUSE_RGBA.g) >> 1;
    AMBIENT.b = (AMBIENT.b + LIGHT->DIFFUSE_RGBA.b) >> 1;
  }
  if (NODE->flags & NODE_BRIGHTER) {
    AMBIENT.r = brighter(AMBIENT.r);
    if (AMBIENT.g > 170) {
      AMBIENT.g = 255;
    } else {
      AMBIENT.g = AMBIENT.g * K_1_5;
    }
    if (AMBIENT.b > 170) {
      AMBIENT.b = 255;
    } else {
      AMBIENT.b = AMBIENT.b * K_1_5;
    }
  }
  GXCacheChanCtrl(GX_COLOR0, 1, GX_SRC_REG, COLOR_SOURCE, LIGHT_MASK, DIFFUSE, ATTENUATION);
  GXCacheChanCtrl(GX_ALPHA0, 0, GX_SRC_REG, ALPHA_SOURCE, 0, GX_DF_NONE, GX_AF_NONE);
  GXCacheAmbColor(GX_COLOR0A0, AMBIENT);
}
#pragma pop

/* tu file MaterialSetTexture */
#pragma push
#pragma use_lmw_stmw on
#pragma opt_common_subs off

#ifdef PORT_GAME_SDK
typedef struct { u8 pad[0x20]; } GXTexObj;
typedef struct { u8 pad[0xC]; } GXTlutObj;

void PSMTXRotRad(Mtx m, s32 axis, f32 rad);
void PSMTXIdentity(Mtx m);
void PSMTXTrans(Mtx m, f32 x, f32 y, f32 z);
void PSMTXScale(Mtx m, f32 x, f32 y, f32 z);
void PSMTXConcat(Mtx a, Mtx b, Mtx ab);
void GXLoadTexMtxImm(Mtx m, u32 id, s32 type);
u8 GXGetTexObjMipMap(GXTexObj *obj);
s32 GXGetTexObjFmt(GXTexObj *obj);
u16 GXGetTexObjHeight(GXTexObj *obj);
u16 GXGetTexObjWidth(GXTexObj *obj);
void *GXGetTexObjData(GXTexObj *obj);
void GXInitTexObj(GXTexObj *obj, void *data, u16 w, u16 h, s32 fmt, s32 s, s32 t, u8 mip);
void GXLoadTlut(GXTlutObj *obj, u32 id);
void GXLoadTexObj(GXTexObj *obj, s32 id);
#endif
// the stages, textures, texture coordinates and texture matrices of the chip, in the order they are taken
#ifdef __MWERKS__
static s32 lbl_8028FDA8[16] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
#endif
static s32 lbl_8028FDE8[8] = { 0, 1, 2, 3, 4, 5, 6, 7 };
static s32 lbl_8028FE08[8] = { 0, 1, 2, 3, 4, 5, 6, 7 };
static s32 lbl_8028FE28[10] = { 0x1E, 0x21, 0x24, 0x27, 0x2A, 0x2D, 0x30, 0x33, 0x36, 0x39 };

static inline s32 take_texture(void) {
  if (lbl_80375599 >= 8) {
    DebugStop(("GMaterial.c"), (void *)(0x4F), "TexMap\220\224\202\2528\202\360\211z\202\246\202\334\202\265\202\275");
  }
  return lbl_8028FDE8[lbl_80375599++];
}

static inline s32 take_coordinates(void) {
  if (lbl_8037559A >= 8) {
    DebugStop(("GMaterial.c"), (void *)(0x70), "TexCoord\220\224\202\2528\202\360\211z\202\246\202\334\202\265\202\275");
  }
  return lbl_8028FE08[lbl_8037559A++];
}

static inline s32 take_stage(void) {
  if (lbl_80375598 >= 0x10) {
    DebugStop(("GMaterial.c"), (void *)(0x2C), "TEV\203X\203e\201[\203W\202\25216\202\360\211z\202\246\202\334\202\265\202\275");
  }
  return lbl_8028FDA8[lbl_80375598++];
}

static inline void take_matrix(s32 *MATRIX) {
  if (lbl_8037559B >= 0x3C) {
    DebugStop(("GMaterial.c"), (void *)(0x96), "TexMtx\220\224\202\25210\202\360\211z\202\246\202\334\202\265\202\275");
  }
  *MATRIX = lbl_8028FE28[lbl_8037559B++];
}

#pragma force_active on
// loads the first texture of a material, moved, turned and stretched as the material and the animation say
void MaterialSetTexture(GNode *NODE, AnimSet *ANIMATION, Mesh803755A4 *MESH, TexInfo_80068804 *LAYER, ResFixHdr *TEXTURES) {
  GXTlutObj PALETTE;
  GXTexObj TEXTURE;
  Mtx STRETCH;
  Mtx TURN;
  Mtx MOVE;
  Mtx MATRIX;
  s32 TEXTURE_ID;
  s32 COORDINATES;
  s32 STAGE;
  Anim_80068804 *TRACKS;
  s32 MATRIX_ID;
  f32 ROTATION;
  f32 X;
  f32 Y;
  f32 SCALE_X;
  f32 SCALE_Y;

  TexturesInitTexObj(TEXTURES, &TEXTURE, LAYER->idx);
  TEXTURE_ID = take_texture();
  COORDINATES = take_coordinates();
  STAGE = take_stage();
  if ((ANIMATION == NULL || PORT_PTR(Hdr_80061930, ANIMATION->MATERIALS) == NULL) && (LAYER->flags & TEXTURE_PLAIN)) {
    GXCacheTexCoordGen(COORDINATES, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
  } else {
    ROTATION = LAYER->rot;
    X = LAYER->tx;
    Y = LAYER->ty;
    SCALE_X = LAYER->sx;
    SCALE_Y = LAYER->sy;
    if (ANIMATION != NULL && (TRACKS = PORT_PTR(Hdr_80061930, ANIMATION->MATERIALS)) != NULL) {
      if (PORT_PTR(Sub_80061930, TRACKS->rot) != NULL) {
        ROTATION = AnimGetTextureRotation(ANIMATION, MESH->MATERIAL, NODE->FRAME);
      }
      if (PORT_PTR(Sub_80061930, TRACKS->tx) != NULL) {
        X = AnimGetTextureOffsetX(ANIMATION, MESH->MATERIAL, NODE->FRAME);
      }
      if (PORT_PTR(Sub_80061930, TRACKS->ty) != NULL) {
        Y = AnimGetTextureOffsetY(ANIMATION, MESH->MATERIAL, NODE->FRAME);
      }
      if (PORT_PTR(Sub_80061930, TRACKS->sx) != NULL) {
        SCALE_X = AnimGetTextureScaleX(ANIMATION, MESH->MATERIAL, NODE->FRAME);
      }
      if (PORT_PTR(Sub_80061930, TRACKS->sy) != NULL) {
        SCALE_Y = AnimGetTextureScaleY(ANIMATION, MESH->MATERIAL, NODE->FRAME);
      }
    }
    // it turns around its middle and stretches from its lower edge
    PSMTXIdentity(MATRIX);
    if (K_0 != ROTATION) {
      PSMTXTrans(MOVE, K_MINUS_0_5, K_MINUS_0_5, K_0);
      PSMTXRotRad(TURN, 'z', K_DEGREE * -ROTATION);
      PSMTXConcat(TURN, MOVE, TURN);
      PSMTXTrans(MOVE, K_0_5, K_0_5, K_0);
      PSMTXConcat(MOVE, TURN, MATRIX);
    }
    if (K_1 != SCALE_X || K_1 != SCALE_Y) {
      PSMTXTrans(MOVE, K_0, K_MINUS_1, K_0);
      PSMTXScale(STRETCH, SCALE_X, SCALE_Y, K_1);
      PSMTXConcat(STRETCH, MOVE, STRETCH);
      PSMTXTrans(MOVE, K_0, K_1, K_0);
      PSMTXConcat(MOVE, STRETCH, STRETCH);
      PSMTXConcat(STRETCH, MATRIX, MATRIX);
    }
    if (K_0 != X || K_0 != Y) {
      PSMTXTrans(MOVE, X, -Y, K_0);
      PSMTXConcat(MOVE, MATRIX, MATRIX);
    }
    take_matrix(&MATRIX_ID);
    GXLoadTexMtxImm(MATRIX, MATRIX_ID, GX_MTX2x4);
    GXCacheTexCoordGen(COORDINATES, GX_TG_MTX2x4, GX_TG_TEX0, MATRIX_ID);
  }
  if (LAYER->flags & TEXTURE_REPEATS) {
    GXInitTexObj(&TEXTURE, GXGetTexObjData(&TEXTURE), GXGetTexObjWidth(&TEXTURE), GXGetTexObjHeight(&TEXTURE),
                 GXGetTexObjFmt(&TEXTURE), GX_REPEAT, GX_REPEAT, GXGetTexObjMipMap(&TEXTURE));
  }
  if (PORT_PTR(ResFixB, PORT_PTR(ResFixPair, TEXTURES->pairs)[LAYER->idx].b) != NULL) {
    TexturesInitTexObjCI(TEXTURES, &TEXTURE, &PALETTE, 0, LAYER->idx);
    GXLoadTlut(&PALETTE, 0);
  }
  GXLoadTexObj(&TEXTURE, TEXTURE_ID);
  GXCacheTevOrder(STAGE, COORDINATES, TEXTURE_ID, GX_COLOR0A0);
  GXCacheTevOp(STAGE, GX_MODULATE);
}
#pragma pop

/* tu file MaterialSetColor */
#pragma push
u8 AnimGetMaterialAlpha(Anim8006387C *P, s32 I, f32 T, u8 *OUT);

#ifdef PORT_GAME_SDK
void GXSetTevColor(s32 id, GXColor c);
#endif

static inline void set_register(s32 REGISTER, u8 RED, u8 GREEN, u8 BLUE, u8 ALPHA) {
  GXColor COLOR = { RED, GREEN, BLUE, ALPHA };
  GXSetTevColor(REGISTER, COLOR);
}

static inline void set_material_color(s32 CHANNEL, u8 RED, u8 GREEN, u8 BLUE, u8 ALPHA) {
  GXColor COLOR = { RED, GREEN, BLUE, ALPHA };
  GXCacheMatColor(CHANNEL, COLOR);
}

static inline void set_register_opaque(s32 REGISTER, u8 RED, u8 GREEN, u8 BLUE) {
  GXColor COLOR = { RED, GREEN, BLUE };
  GXSetTevColor(REGISTER, COLOR);
}

#pragma force_active on
// the colour of a mesh: that of its material and its animation, darker or brighter by the colour of the actor, 0x80 leaves it
// as it is. returns 0 when it is fully transparent
u8 MaterialSetColor(GNode *NODE, void *ANIMATION, Mesh803755A4 *MESH, Mat80068CB4 *MATERIAL) {
  GXColor COLOR;

  COLOR.r = MATERIAL->COLOR.r;
  COLOR.g = MATERIAL->COLOR.g;
  COLOR.b = MATERIAL->COLOR.b;
  COLOR.a = MATERIAL->COLOR.a;
  if ((NODE->flags & (NODE_WRITES_ALPHA | NODE_TRANSLUCENT)) == NODE_WRITES_ALPHA) {
    COLOR.a = NODE->OPAQUE_ALPHA;
  } else {
    if (AnimGetMaterialAlpha(ANIMATION, MESH->MATERIAL, NODE->FRAME, (u8 *)&COLOR)) {
      COLOR.a = (0.00392156886f) * (NODE->col.a * COLOR.a);
      if (MESH->flags & MESH_DARKENS) {
        COLOR.r = COLOR.g = COLOR.b = COLOR.a;
      }
    } else {
      COLOR.a = (0.00392156886f) * (NODE->col.a * COLOR.a);
    }
    if (COLOR.a == 0) {
      return 0;
    }
  }
  AnimGetMaterialColor(ANIMATION, MESH->MATERIAL, &COLOR, NODE->FRAME);
  if (NODE->col.r < 0x80) {
    COLOR.r = (NODE->col.r * COLOR.r) >> 7;
  }
  if (NODE->col.g < 0x80) {
    COLOR.g = (NODE->col.g * COLOR.g) >> 7;
  }
  if (NODE->col.b < 0x80) {
    COLOR.b = (NODE->col.b * COLOR.b) >> 7;
  }
  // the colours of the vertices take the place of the material's, so a stage of its own makes them darker
  if ((MESH->FORMAT & VERTEX_COLOR) && (NODE->col.r < 0x80 || NODE->col.g < 0x80 || NODE->col.b < 0x80)) {
    s32 STAGE = take_stage();
    set_register(GX_TEVREG2, COLOR.r, COLOR.g, COLOR.b, COLOR.a);
    GXCacheTevOrder(STAGE, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXCacheTevColorIn(STAGE, GX_CC_ZERO, GX_CC_CPREV, GX_CC_C2, GX_CC_ZERO);
    GXCacheTevColorOp(STAGE, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    GXCacheTevAlphaIn(STAGE, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
    GXCacheTevAlphaOp(STAGE, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
  }
  set_material_color(GX_COLOR0A0, COLOR.r, COLOR.g, COLOR.b, COLOR.a);
  // brighter: what is above 0x80 is mixed in as white, more of it the higher the value is
  if (NODE->col.r > 0x80 || NODE->col.g > 0x80 || NODE->col.b > 0x80) {
    s32 RED = ((NODE->col.r - 0x80) * 0xFF) >> 7;
    s32 GREEN = ((NODE->col.g - 0x80) * 0xFF) >> 7;
    s32 BLUE = ((NODE->col.b - 0x80) * 0xFF) >> 7;
    if (RED < 0) {
      RED = 0;
    }
    if (GREEN < 0) {
      GREEN = 0;
    }
    if (BLUE < 0) {
      BLUE = 0;
    }
    {
      s32 STAGE = take_stage();
      set_register_opaque(GX_TEVREG1, RED, GREEN, BLUE);
      GXCacheTevOrder(STAGE, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
      GXCacheTevColorIn(STAGE, GX_CC_ZERO, GX_CC_ONE, GX_CC_C1, GX_CC_CPREV);
      GXCacheTevColorOp(STAGE, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
      GXCacheTevAlphaIn(STAGE, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
      GXCacheTevAlphaOp(STAGE, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    }
  }
  return 1;
}
#pragma pop

/* tu file ChipReset */
#pragma push
#pragma force_active on
void ChipReset(void) {
  nothing_taken();
}
#pragma pop

/* tu file ChipEndIndirect */
#pragma push
#ifdef PORT_GAME_SDK
void GXSetTevDirect(u32 arg0);
#endif

#pragma force_active on
// nothing bends a texture any more
void ChipEndIndirect(void) {
  s32 i;
  if (lbl_8037559C) {
    for (i = 0; i < 8; i++) {
      GXSetTevDirect(lbl_8028FDA8[i]);
    }
    GXCacheNumIndStages(0);
  }
}
#pragma pop

/* tu file ChipTakeIndirect */
#pragma push
#pragma force_active on
// the next stage that bends a texture. the functions below take or count the other parts of the chip, for the functions
// on a material
s32 ChipTakeIndirect(void) {
  s32 STAGE;

  if (lbl_8037559C >= 4) {
    DebugStop("GMaterial.c", (void *)0xb5, "ind\220\224\202\2524\202\360\211z\202\246\202\334\202\265\202\275");
  }
  STAGE = (*(s32 (*)[])&(*(s32 (*)[])&lbl_8028FE50))[lbl_8037559C++];
  return STAGE;
}
#pragma pop

/* tu file ChipTakeMatrix */
#pragma push
#pragma force_active on
s32 ChipTakeMatrix(void) {
  s32 MATRIX;

  take_matrix(&MATRIX);
  return MATRIX;
}
#pragma pop

/* tu file ChipCountCoords */
#pragma push
#pragma force_active on
u8 ChipCountCoords(void) {
  return lbl_8037559A;
}
#pragma pop

/* tu file ChipTakeCoord */
#pragma push
#pragma force_active on
s32 ChipTakeCoord(void) {
  s32 COORDINATES;

  if (lbl_8037559A >= 8) {
    DebugStop("GMaterial.c", (void *)0x70, "TexCoord\220\224\202\2528\202\360\211z\202\246\202\334\202\265\202\275");
  }
  COORDINATES = lbl_8028FE08[lbl_8037559A++];
  return COORDINATES;
}
#pragma pop

/* tu file ChipTakeTexture */
#pragma push
#pragma force_active on
s32 ChipTakeTexture(void) {
  s32 TEXTURE;

  if (lbl_80375599 >= 8) {
    DebugStop("GMaterial.c", (void *)0x4f, "TexMap\220\224\202\2528\202\360\211z\202\246\202\334\202\265\202\275");
  }
  TEXTURE = lbl_8028FDE8[lbl_80375599++];
  return TEXTURE;
}
#pragma pop

/* tu file ChipCountStages */
#pragma push
#pragma force_active on
u8 ChipCountStages(void) {
  return lbl_80375598;
}
#pragma pop

/* tu file ChipLastStage */
#pragma push
#pragma force_active on
// the last stage that was taken
s32 ChipLastStage(void) {
  if (lbl_80375598 == 0) {
    return 0;
  }
  return lbl_8028FDA8[lbl_80375598 - 1];
}
#pragma pop

/* tu file ChipTakeStage */
#pragma push
#pragma force_active on
s32 ChipTakeStage(void) {
  s32 STAGE;

  if (lbl_80375598 >= 0x10) {
    DebugStop("GMaterial.c", (void *)0x2c, "TEV\203X\203e\201[\203W\202\25216\202\360\211z\202\246\202\334\202\265\202\275");
  }
  STAGE = lbl_8028FDA8[lbl_80375598++];
  return STAGE;
}
#pragma pop
#pragma force_active on
PORT_SECTION(".data") u32 lbl_8028FE50[4] = {0x00000000, 0x00000001, 0x00000002, 0x00000003};
#pragma pop
