#include "m2c/m2c_prelude.h"
#include "game/map/map_shader_script.h"
#include "game/map/map_shader_work.h"
#include "game/map/map_camera_above.h"
#include "game/gfx/camera_record.h"
#include "game/map/map_ripple_buffer.h"
#include "game/map/map_record.h"
#include "game/gfx/light_fog.h"
#include "game/gx_ids.h"
#include "game/gxcolor.h"
#include "game/mtx.h"
#include "game/port_wide.h"
#include "game/tex_obj.h"
#include "game/vec3.h"
#include "game/proto/debug_functions.h"
#include "game/proto/map_functions.h"
#include "game/proto/map_functions_apart.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/model_functions.h"
#include "game/proto/proc.h"
#include "game/proto/map_buildings.h"
#include "game/proto/unit_map_model.h"
#include "game/proto/gfx_tools.h"
#include "game/proto/GActor.h"
#include "game/proto/GAnim.h"
#include "game/proto/GCamera.h"
#include "game/proto/GMaterial.h"
#include "game/proto/GShape.h"
#include "game/proto/gx_cache.h"
#include "game/proto/texture_image.h"
#include "game/proto/arena.h"
#include "game/proto/map_shader.h"
#ifdef __MWERKS__
#define MATERIAL_NAME(MWERKS_AT, HOST_AT) (lbl_8027BF24 + MWERKS_AT)
#else
#include "game/port_dc1.h"
#include "game/map/map_shader_strings.h"
#define MATERIAL_NAME(MWERKS_AT, HOST_AT) (lbl_8027BF41 + HOST_AT)
#endif

// the materials of a map that need more than a texture (E_MapShader): ground that two textures share, water, shadows from a
// picture, and roofs that let the units below them through. each is a function on a material, which sets the graphics chip up
// for a mesh in place of MaterialApply and returns 1. most lay a picture over the map as if a slide projector hung above it

PORT_C_BEGIN
extern char lbl_8027BF24[];
extern void *MapMirrorPicture;
extern void *MapRipplePictures[2];
extern void *MapRippleShown;
void GXInvalidateTexAll(void);
Ent8037554C *MapFindBuildingOfKind(Obj8037554C *MAP, uptr KIND);
#ifdef PORT_GAME_SDK
void C_MTXLightOrtho(Mtx MATRIX, f32 TOP, f32 BOTTOM, f32 LEFT, f32 RIGHT, f32 SCALE_S, f32 SCALE_T, f32 MOVE_S, f32 MOVE_T);
void C_MTXLightPerspective(Mtx MATRIX, f32 ANGLE, f32 ASPECT, f32 SCALE_S, f32 SCALE_T, f32 MOVE_S, f32 MOVE_T);
void C_MTXLookAt(Mtx MATRIX, Vec *EYE, Vec *UP, Vec *TARGET);
void DCFlushRange(void *MEMORY, u32 BYTES);
void GXCopyTex(void *TO, u8 CLEARS);
u32 GXGetTexBufferSize(u16 WIDTH, u16 HEIGHT, u32 FORMAT, u8 MIPMAP, u8 MAX_LOD);
void GXInitTexObj(TexObj *TEXTURE, void *IMAGE, u16 WIDTH, u16 HEIGHT, s32 FORMAT, s32 WRAP_S, s32 WRAP_T, u8 MIPMAP);
void GXInitTexObjLOD(TexObj *TEXTURE, s32 MIN_FILTER, s32 MAG_FILTER, f32 MIN_LOD, f32 MAX_LOD, f32 LOD_BIAS, u8 BIAS_CLAMP, u8 EDGE_LOD, s32 ANISOTROPY);
void GXLoadTexMtxImm(Mtx MATRIX, s32 SLOT, s32 TYPE);
void GXLoadTexObj(TexObj *TEXTURE, s32 MAP);
void GXPixModeSync(void);
void GXSetIndTexCoordScale(s32 STAGE, s32 SCALE_S, s32 SCALE_T);
void GXSetIndTexMtx(s32 SLOT, f32 MATRIX[2][3], s8 EXPONENT);
void GXSetIndTexOrder(s32 STAGE, s32 COORD, s32 MAP);
void GXSetTevColor(s32 REGISTER, GXColor COLOR);
void GXSetTevIndWarp(s32 STAGE, s32 INDIRECT_STAGE, u8 IS_SIGNED, u8 REPLACES, s32 MATRIX);
void GXSetTevKAlphaSel(s32 STAGE, s32 SOURCE);
void GXSetTevKColor(s32 REGISTER, GXColor COLOR);
void GXSetTevKColorSel(s32 STAGE, s32 SOURCE);
void GXSetTexCopyDst(u16 WIDTH, u16 HEIGHT, s32 FORMAT, u8 MIPMAP);
void GXSetTexCopySrc(u16 LEFT, u16 TOP, u16 WIDTH, u16 HEIGHT);
void PSMTXConcat(Mtx LEFT, Mtx RIGHT, Mtx TO);
void PSMTXCopy(Mtx FROM, Mtx TO);
void PSMTXMultVec(Mtx MATRIX, Vec *FROM, Vec *TO);
void PSMTXRotRad(Mtx MATRIX, char AXIS, f32 ANGLE);
f32 PSVECMag(Vec *VECTOR);
void PSVECNormalize(Vec *FROM, Vec *TO);
void PSVECSubtract(Vec *LEFT, Vec *RIGHT, Vec *TO);
double sin(double ANGLE);
#endif
PORT_C_END

#define DEGREE 0.0174532924f
// the picture of what the water mirrors
#define MIRROR_WIDTH 304
#define MIRROR_HEIGHT 224
#define TEX_MAP(MAP) PORT_SDK_ENUM(GXTexMapID, MAP)
#define TEV_STAGE(STAGE) PORT_SDK_ENUM(GXTevStageID, STAGE)

#pragma force_active on
#pragma defer_codegen on
#pragma use_lmw_stmw on

// looks at the map from below the water, the camera mirrored at HEIGHT. the angle is the mirrored one
static inline void mirror_camera(Cam80375590 *CAMERA, f32 HEIGHT, f32 ANGLE) {
  Mtx TILT;
  Mtx TURN;
  CAMERA->up.x = 0.0f;
  CAMERA->fFC.y = ANGLE;
  CAMERA->at.z = HEIGHT;
  CAMERA->up.y = -1.0f;
  CAMERA->up.z = 0.0f;
  CAMERA->pos.x = 0.0f;
  CAMERA->pos.y = 0.0f;
  CAMERA->pos.z = -CAMERA->fF8;
  PSMTXRotRad(TILT, 'X', DEGREE * ANGLE);
  PSMTXRotRad(TURN, 'Z', DEGREE * CAMERA->fFC.x);
  PSMTXConcat(TURN, TILT, TURN);
  PSMTXMultVec(TURN, &CAMERA->pos, &CAMERA->pos);
  PSMTXMultVec(TURN, &CAMERA->up, &CAMERA->up);
  CAMERA->pos.x = CAMERA->pos.x + CAMERA->at.x;
  CAMERA->pos.y = CAMERA->pos.y + CAMERA->at.y;
  CAMERA->pos.z = CAMERA->pos.z + CAMERA->at.z;
}

// draws the background and the map upside down into the picture for the water. the joint "ref" of the water has its height
// and, in its size, how much it mirrors
PORT_C_ENTRY void MapShaderDrawMirror(void) {
  Cam80375590 CAMERA;
  Vec POSITION;
  Obj8037554C *MAP;
  Obj8037554C *CURRENT;
  GNode *WATER;
  MapShaderProc *SHADER;
  s32 JOINT;
  sptr OLD_CAMERA;
  f32 LEVEL;
  f32 STRENGTH;
  f32 HEIGHT;
  f32 ANGLE;

  MAP = (Obj8037554C *)MapGetCurrent();
  if (MAP == NULL) return;
  SHADER = (MapShaderProc *)MAP->SHADER;
  if (SHADER == NULL) return;
  WATER = SHADER->W.WATER;
  if (WATER == NULL) return;
  LEVEL = 0.0f;
  STRENGTH = LEVEL;
  JOINT = ActorFindJoint((u8 *)WATER, (sptr)MATERIAL_NAME(0x7F, 98));
  if (JOINT >= 0) {
    ActorGetJointPosition(WATER, JOINT, &POSITION);
    LEVEL = POSITION.y;
    STRENGTH = ActorGetJointScale(WATER, JOINT) / MAP->SCALE;
  }
  SHADER->W.MIRROR = STRENGTH;
  if (0.0f == STRENGTH) return;
  OLD_CAMERA = (sptr)CameraGet();
  CameraSet((sptr)&CAMERA);
  CameraCopy((Cam80375590 *)OLD_CAMERA, &CAMERA);
  CURRENT = (Obj8037554C *)MapGetCurrent();
  if (CURRENT != NULL) {
    switch (CURRENT->MODE) {
    case MAP_FIELD:
      ANGLE = 180.0f - CAMERA.fFC.y;
      HEIGHT = LEVEL + (LEVEL - CAMERA.at.z);
      mirror_camera(&CAMERA, HEIGHT, ANGLE);
      break;
    case MAP_BATTLE:
      CAMERA.pos.y = LEVEL + (LEVEL - CAMERA.pos.y);
      CAMERA.at.y = LEVEL + (LEVEL - CAMERA.at.y);
      break;
    }
  }
  CameraSetScissor(0, 0, MIRROR_WIDTH, MIRROR_HEIGHT);
  CameraSetViewport(0.0f, 0.0f, 304.0f, 224.0f);
  CameraSetPerspective(NULL);
  CameraSetPass(PASS_TRANSLUCENT);
  if (MAP->BACKGROUND != NULL) {
    ActorDrawNow((sptr)MAP->BACKGROUND);
  }
  CameraSetPass(PASS_OPAQUE);
  MapDrawMeshes(MAP, 0, 0, 1);
  CameraSetPass(PASS_CUTOUT);
  MapDrawMeshes(MAP, 1, 0, 1);
  CameraRestore(NULL);
  CameraSet(OLD_CAMERA);
  CameraSetPass(PASS_CURRENT);
  GXSetTexCopySrc(0, 0, MIRROR_WIDTH, MIRROR_HEIGHT);
  GXSetTexCopyDst(MIRROR_WIDTH, MIRROR_HEIGHT, GX_TF_RGB565, 0);
  GXCopyTex(MapMirrorPicture, 1);
  GXPixModeSync();
  GXInvalidateTexAll();
}

// the matrix that lays a picture over the map with a camera above it
static inline void project_down(Mtx TO, Mtx MODEL, Vec *UP, Vec *TARGET, Vec *EYE, f32 TOP, f32 BOTTOM, f32 LEFT, f32 RIGHT) {
  Mtx VIEW;
  Mtx PROJECTION;
  Obj8037554C *MAP = (Obj8037554C *)MapGetCurrent();
  PSMTXMultVec(MAP->MTX, EYE, EYE);
  PSMTXMultVec(MAP->MTX, TARGET, TARGET);
  PSMTXMultVec(MAP->MTX, UP, UP);
  C_MTXLookAt(VIEW, EYE, UP, TARGET);
  C_MTXLightOrtho(PROJECTION, TOP, BOTTOM, LEFT, RIGHT, 0.5f, 0.5f, 0.5f, 0.5f);
  PSMTXConcat(VIEW, MODEL, VIEW);
  PSMTXConcat(PROJECTION, VIEW, TO);
}

// the same with the middle of the picture at NEW_X and NEW_Z of the map
#define PROJECT_DOWN_AT(NEW_X, NEW_Z, TOP, BOTTOM, LEFT, RIGHT) { \
    Vec TARGET; \
    Vec EYE; \
    Vec MAP_UP; \
    Vec MAP_TARGET; \
    Vec MAP_EYE; \
    f32 PLACE_Z = NEW_Z; \
    f32 PLACE_X = NEW_X; \
    EYE = DOWN->pos; \
    EYE.x = PLACE_X; \
    EYE.z = PLACE_Z; \
    MAP_EYE = EYE; \
    TARGET = DOWN->target; \
    TARGET.x = PLACE_X; \
    TARGET.z = PLACE_Z; \
    MAP_TARGET = TARGET; \
    MAP_UP = DOWN->up; \
    project_down(TO_TEXTURE, MODEL, &MAP_UP, &MAP_TARGET, &MAP_EYE, TOP, BOTTOM, LEFT, RIGHT); \
  }

static inline void add_color(s32 STAGE, s32 A, s32 B, s32 C, s32 D, s32 REGISTER) {
  GXCacheTevColorOp(STAGE, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, REGISTER);
  GXCacheTevColorIn(STAGE, A, B, C, D);
}

static inline void add_alpha(s32 STAGE, s32 A, s32 B, s32 C, s32 D, s32 REGISTER) {
  GXCacheTevAlphaOp(STAGE, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, REGISTER);
  GXCacheTevAlphaIn(STAGE, A, B, C, D);
}

// the colour of an actor for the chip, 0x80 in it leaves the material as it is
static inline void set_actor_color(GXColor *COLOR, GNode *ACTOR) {
  COLOR->r = ACTOR->col.r * 255 / 128;
  COLOR->g = ACTOR->col.g * 255 / 128;
  COLOR->b = ACTOR->col.b * 255 / 128;
  COLOR->a = ACTOR->col.a * 255 / 255;
#ifdef __MWERKS__
  {
    // the call through a pointer keeps mwcc from making a second copy, eabi passes the address either way
    GXColor COPY = *COLOR;
    ((void (*)(s32, GXColor *))GXCacheMatColor)(GX_COLOR0A0, &COPY);
  }
#else
  GXCacheMatColor(GX_COLOR0A0, *COLOR);
  port_dc1_floor(PORT_GXCOLOR_TO_WORD(*COLOR));
#endif
}

static inline void set_register_2(GXColor *COLOR) {
  GXColor COPY = {COLOR->r, COLOR->g, COLOR->b, COLOR->a};
  GXSetTevColor(GX_TEVREG2, COPY);
}

#pragma push
#pragma opt_propagation off
// the ground and the walls of a map: the material's texture twice, with both of the mesh's coordinates, and a second picture
// over the whole map that says how much of each shows
s32 MapShaderGround(Mat80068CB4 *MATERIAL, void *TEXTURES) {
  s32 STAGE;
  Obj8037554C *MAP;
  GNode *ACTOR;
  void *MESH;
  s32 COORD;
  CameraParams8027BEC0 *DOWN = &MapCameraAbove;
  s32 IMAGE;
  s32 MATRIX;
  u16 PICTURE;
  Mtx TO_TEXTURE;
  Mtx MODEL;
  TexObj TEXTURE;
  GXColor COLOR;
  f32 X;
  f32 Z;

  MAP = (Obj8037554C *)MapGetCurrent();
  ACTOR = (GNode *)ShapeGetActor();
  MESH = ShapeGetMesh();
  ShapeGetMatrix(MODEL);
  Z = 64 - MAP->EXTRA[1];
  X = 64 - MAP->EXTRA[0];
  PROJECT_DOWN_AT(X, Z, -64.0f, 64.0f, -64.0f, 64.0f);
  MaterialSetLight(ACTOR, MESH, MATERIAL);
  set_actor_color(&COLOR, ACTOR);
  PICTURE = PORT_PTR(TexInfo_80068804, MATERIAL->TEXTURES)->idx;
  TexturesInitTexObj(TEXTURES, &TEXTURE, PICTURE);
  COORD = ChipTakeCoord();
  STAGE = ChipTakeStage();
  IMAGE = ChipTakeTexture();
  GXLoadTexObj(&TEXTURE, TEX_MAP(IMAGE));
  GXCacheTevOrder(STAGE, COORD, IMAGE, GX_COLOR0A0);
  GXCacheTexCoordGen(COORD, GX_TG_MTX3x4, GX_TG_TEX0, GX_IDENTITY);
  add_color(STAGE, GX_CC_ZERO, GX_CC_TEXC, GX_CC_RASC, GX_CC_ZERO, GX_TEVREG0);
  add_alpha(STAGE, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_TEVREG0);
  COORD = ChipTakeCoord();
  STAGE = ChipTakeStage();
  IMAGE = ChipTakeTexture();
  GXLoadTexObj(&TEXTURE, TEX_MAP(IMAGE));
  GXCacheTevOrder(STAGE, COORD, IMAGE, GX_COLOR0A0);
  GXCacheTexCoordGen(COORD, GX_TG_MTX3x4, GX_TG_TEX1, GX_IDENTITY);
  add_color(STAGE, GX_CC_ZERO, GX_CC_TEXC, GX_CC_RASC, GX_CC_ZERO, GX_TEVREG1);
  add_alpha(STAGE, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_TEVREG1);
  MATRIX = ChipTakeMatrix();
  GXLoadTexMtxImm(TO_TEXTURE, MATRIX, GX_MTX3x4);
  COORD = ChipTakeCoord();
  GXCacheTexCoordGen(COORD, GX_TG_MTX3x4, GX_TG_POS, MATRIX);
  STAGE = ChipTakeStage();
  IMAGE = ChipTakeTexture();
  TexturesInitTexObj(TEXTURES, &TEXTURE, PICTURE + 1);
  GXLoadTexObj(&TEXTURE, TEX_MAP(IMAGE));
  GXCacheTevOrder(STAGE, COORD, IMAGE, GX_COLOR0A0);
  add_color(STAGE, GX_CC_C0, GX_CC_C1, GX_CC_TEXC, GX_CC_ZERO, GX_TEVPREV);
  add_alpha(STAGE, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST, GX_TEVPREV);
  if (COLOR.r < 0xFF || COLOR.g < 0xFF || COLOR.b < 0xFF) {
    STAGE = ChipTakeStage();
    set_register_2(&COLOR);
    GXCacheTevOrder(STAGE, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXCacheTevColorIn(STAGE, GX_CC_ZERO, GX_CC_CPREV, GX_CC_C2, GX_CC_ZERO);
    GXCacheTevColorOp(STAGE, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    GXCacheTevAlphaIn(STAGE, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
    GXCacheTevAlphaOp(STAGE, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
  }
  GXCacheCullMode(GX_CULL_BACK);
  return 1;
}
#pragma pop

// lets a picture darken what is below it. TO_TEXTURE lays it over the map
static inline void darken(Mtx TO_TEXTURE, TexObj *TEXTURE, void *TEXTURES, s32 PICTURE, s32 STAGE, s32 COORD, s32 IMAGE, s32 MATRIX) {
  GXLoadTexMtxImm(TO_TEXTURE, MATRIX, GX_MTX3x4);
  GXCacheTexCoordGen(COORD, GX_TG_MTX3x4, GX_TG_POS, MATRIX);
  TexturesInitTexObj(TEXTURES, TEXTURE, PICTURE);
  GXLoadTexObj(TEXTURE, TEX_MAP(IMAGE));
  GXCacheTevOrder(STAGE, COORD, IMAGE, GX_COLOR0A0);
  add_color(STAGE, GX_CC_ZERO, GX_CC_CPREV, GX_CC_TEXC, GX_CC_ZERO, GX_TEVPREV);
  add_alpha(STAGE, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV, GX_TEVPREV);
}

#pragma push
#pragma opt_propagation off
// the shadows on the map, in a picture that EXTRA places: its middle and its size in tiles
s32 MapShaderShadows(Mat80068CB4 *MATERIAL, void *TEXTURES) {
  CameraParams8027BEC0 *DOWN = &MapCameraAbove;
  Mtx TO_TEXTURE;
  Mtx MODEL;
  TexObj TEXTURE;
  Obj8037554C *MAP;
  s32 STAGE;
  s32 COORD;
  s32 IMAGE;
  s32 MATRIX;
  u16 PICTURE;
  f32 HALF;
  f32 Z;
  f32 X;

  ShapeGetMatrix(MODEL);
  STAGE = ChipTakeStage();
  IMAGE = ChipTakeTexture();
  COORD = ChipTakeCoord();
  PICTURE = PORT_PTR(TexInfo_80068804, MATERIAL->TEXTURES)[MATERIAL->LAYERS - 1].idx;
  MAP = (Obj8037554C *)MapGetCurrent();
  HALF = MAP->EXTRA[4] >> 1;
  Z = MAP->EXTRA[3];
  X = MAP->EXTRA[2];
  PROJECT_DOWN_AT(X, Z, -HALF, HALF, -HALF, HALF);
  MATRIX = ChipTakeMatrix();
  darken(TO_TEXTURE, &TEXTURE, TEXTURES, PICTURE, STAGE, COORD, IMAGE, MATRIX);
  return 1;
}
#pragma pop

#ifdef __MWERKS__
#define AMBIENT_COLOR() (*(GXColor *)LightsGet())
#else
#define AMBIENT_COLOR() (((const Light80067370 *)LightsGet())->AMBIENT_RGBA)
#endif

// water on a map: two layers of its texture that flow over each other. seen from the side it is less transparent. the picture
// behind the texture is where the water is
s32 MapShaderWater(Mat80068CB4 *MATERIAL, void *TEXTURES) {
  s32 STAGE;
  s32 COORD;
  s32 IMAGE;
  s32 MATRIX;
  Obj8037554C *MAP;
  GNode *ACTOR;
  AnimSet *ANIMATION;
  CameraParams8027BEC0 *const DOWN = &MapCameraAbove;
  u16 PICTURE;
  f32 TIME;
  f32 SIZE = 3.2f;
  f32 ANGLE;
  Mtx TO_TEXTURE;
  Mtx MODEL;
  TexObj TEXTURE;
  Vec FLOW_1;
  Vec FLOW_2;
  GXColor COLOR;
  f32 X;
  f32 Z;

  ACTOR = (GNode *)ShapeGetActor();
  ANIMATION = (AnimSet *)ActorGetAnimation(ACTOR);
  FLOW_1 = DOWN->FLOW_1;
  FLOW_2 = DOWN->FLOW_2;
  TIME = 0.0f;
  PICTURE = PORT_PTR(TexInfo_80068804, MATERIAL->TEXTURES)->idx;
  GXCacheNumChans(1);
  GXCacheChanCtrl(GX_COLOR0, 1, GX_SRC_REG, GX_SRC_REG, 1, GX_DF_CLAMP, GX_AF_NONE);
  GXCacheChanCtrl(GX_ALPHA0, 0, GX_SRC_REG, GX_SRC_REG, 0, GX_DF_CLAMP, GX_AF_NONE);
  COLOR.r = ACTOR->col.r * 0xFF / 128;
  COLOR.g = ACTOR->col.g * 0xFF / 128;
  COLOR.b = ACTOR->col.b * 0xFF / 128;
  COLOR.a = ACTOR->col.a * 0xFF / 255;
  GXCacheMatColor(GX_COLOR0A0, COLOR);
  GXCacheAmbColor(GX_COLOR0A0, AMBIENT_COLOR());
  ShapeGetMatrix(MODEL);
  // the animation of the water has the speeds of the layers as its first four frames
  if (ANIMATION) {
    FLOW_1.x = AnimGetTextureOffsetX(ANIMATION, 0, 0.0f);
    FLOW_1.y = AnimGetTextureOffsetX(ANIMATION, 0, 1.0f);
    FLOW_2.x = AnimGetTextureOffsetX(ANIMATION, 0, 2.0f);
    FLOW_2.y = AnimGetTextureOffsetX(ANIMATION, 0, 3.0f);
  }
  MAP = (Obj8037554C *)MapGetCurrent();
  if (MAP) {
    TIME = ((MapShaderProc *)MAP->SHADER)->W.FLOW;
  }
  FLOW_1.x *= TIME;
  FLOW_1.y *= TIME;
  FLOW_2.x *= TIME;
  FLOW_2.y *= TIME;
  PROJECT_DOWN_AT(-FLOW_1.x, -FLOW_1.y, -SIZE, SIZE, -SIZE, SIZE);
  MATRIX = ChipTakeMatrix();
  GXLoadTexMtxImm(TO_TEXTURE, MATRIX, GX_MTX3x4);
  COORD = ChipTakeCoord();
  STAGE = ChipTakeStage();
  IMAGE = ChipTakeTexture();
  TexturesInitTexObj(TEXTURES, &TEXTURE, PICTURE);
  GXLoadTexObj(&TEXTURE, TEX_MAP(IMAGE));
  GXCacheTexCoordGen(COORD, GX_TG_MTX3x4, GX_TG_POS, MATRIX);
  GXCacheTevOrder(STAGE, COORD, IMAGE, GX_COLOR0A0);
  ANGLE = CameraGet()->fFC.y;
  if (ANGLE < 0.0f) {
    ANGLE = 0.0f;
  }
  if (ANGLE > 90.0f) {
    ANGLE = 90.0f;
  }
  COLOR.a = EaseStraight(224.0f, 192.0f, 90.0f, ANGLE);
  GXSetTevKColor(GX_KCOLOR3, COLOR);
  GXSetTevKAlphaSel(TEV_STAGE(STAGE), GX_TEV_KASEL_K3_A);
  GXCacheTevColorIn(STAGE, GX_CC_ZERO, GX_CC_TEXC, GX_CC_RASC, GX_CC_ZERO);
  GXCacheTevColorOp(STAGE, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
  GXCacheTevAlphaIn(STAGE, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
  GXCacheTevAlphaOp(STAGE, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
  // the second layer is upside down, and the two together have half the light
  PROJECT_DOWN_AT(-FLOW_2.x, -FLOW_2.y, SIZE, -SIZE, -SIZE, SIZE);
  MATRIX = ChipTakeMatrix();
  GXLoadTexMtxImm(TO_TEXTURE, MATRIX, GX_MTX3x4);
  COORD = ChipTakeCoord();
  STAGE = ChipTakeStage();
  IMAGE = ChipTakeTexture();
  GXLoadTexObj(&TEXTURE, TEX_MAP(IMAGE));
  GXCacheTexCoordGen(COORD, GX_TG_MTX3x4, GX_TG_POS, MATRIX);
  GXCacheTevOrder(STAGE, COORD, IMAGE, GX_COLOR0A0);
  GXCacheTevColorIn(STAGE, GX_CC_ZERO, GX_CC_TEXC, GX_CC_RASC, GX_CC_CPREV);
  GXCacheTevColorOp(STAGE, GX_TEV_ADD, GX_TB_ZERO, GX_CS_DIVIDE_2, 1, GX_TEVPREV);
  GXCacheTevAlphaIn(STAGE, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
  GXCacheTevAlphaOp(STAGE, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
  GXCacheCullMode(GX_CULL_BACK);
  if (MATERIAL->LAYERS > 1) {
    Z = 64 - MAP->EXTRA[1];
    X = 64 - MAP->EXTRA[0];
    PROJECT_DOWN_AT(X, Z, -64.0f, 64.0f, -64.0f, 64.0f);
    MATRIX = ChipTakeMatrix();
    GXLoadTexMtxImm(TO_TEXTURE, MATRIX, GX_MTX3x4);
    COORD = ChipTakeCoord();
    STAGE = ChipTakeStage();
    IMAGE = ChipTakeTexture();
    TexturesInitTexObj(TEXTURES, &TEXTURE, PICTURE + 1);
    GXLoadTexObj(&TEXTURE, TEX_MAP(IMAGE));
    GXCacheTexCoordGen(COORD, GX_TG_MTX3x4, GX_TG_POS, MATRIX);
    GXCacheTevOrder(STAGE, COORD, IMAGE, GX_COLOR0A0);
    GXCacheTevColorIn(STAGE, GX_CC_ZERO, GX_CC_TEXC, GX_CC_HALF, GX_CC_CPREV);
    GXCacheTevColorOp(STAGE, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    GXCacheTevAlphaIn(STAGE, GX_CA_ZERO, GX_CA_TEXA, GX_CA_KONST, GX_CA_APREV);
    GXCacheTevAlphaOp(STAGE, GX_TEV_SUB, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
  }
  return 1;
}

// roofs and trees let a unit behind them through: takes three quarters of the alpha away where the picture of the units has one
s32 MapShaderSeeThrough(void) {
  Mtx TO_TEXTURE;
  Mtx PROJECTION;
  Mtx VIEW;
  Mtx MODEL;
  TexObj TEXTURE;
  s32 STAGE;
  s32 COORD;
  s32 IMAGE;
  s32 MATRIX;
  Cam80375590 *CAMERA;

  COORD = ChipTakeCoord();
  STAGE = ChipTakeStage();
  IMAGE = ChipTakeTexture();
  MATRIX = ChipTakeMatrix();
  CAMERA = CameraGet();
  C_MTXLookAt(VIEW, &CAMERA->pos, &CAMERA->up, &CAMERA->at);
  C_MTXLightPerspective(PROJECTION, 30.0f, PORT_WIDE_VIEW_ASPECT(1.3333334f), 0.5f, -0.5f, 0.5f, 0.5f);
  ShapeGetMatrix(MODEL);
  PSMTXConcat(VIEW, MODEL, TO_TEXTURE);
  PSMTXConcat(PROJECTION, TO_TEXTURE, TO_TEXTURE);
  UnitSpotsInitTexture(&TEXTURE);
  GXLoadTexObj(&TEXTURE, TEX_MAP(IMAGE));
  GXLoadTexMtxImm(TO_TEXTURE, MATRIX, GX_MTX3x4);
  GXCacheTexCoordGen(COORD, GX_TG_MTX3x4, GX_TG_POS, MATRIX);
  GXCacheTevOrder(STAGE, COORD, IMAGE, GX_COLOR0A0);
  GXCacheTevColorIn(STAGE, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_CPREV);
  GXCacheTevColorOp(STAGE, GX_TEV_SUB, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
  GXSetTevKAlphaSel(TEV_STAGE(STAGE), GX_TEV_KASEL_3_4);
  GXCacheTevAlphaIn(STAGE, GX_CA_ZERO, GX_CA_KONST, GX_CA_TEXA, GX_CA_APREV);
  GXCacheTevAlphaOp(STAGE, GX_TEV_SUB, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
  GXCacheAlphaCompare(GX_GREATER, 0, GX_AOP_OR, GX_NEVER, 0);
  return 1;
}

#pragma push
#pragma opt_propagation off
// the shadows on the ground of a battle, which is SCALE as large as a map
s32 MapShaderBattleShadows(Mat80068CB4 *MATERIAL, void *TEXTURES) {
  CameraParams8027BEC0 *DOWN = &MapCameraAbove;
  Mtx TO_TEXTURE;
  Mtx MODEL;
  TexObj TEXTURE;
  Obj8037554C *MAP;
  s32 STAGE;
  s32 COORD;
  s32 IMAGE;
  s32 MATRIX;
  s32 PICTURE;
  f32 X;
  f32 Z;
  f32 SCALE;
  f32 HALF;

  ShapeGetMatrix(MODEL);
  STAGE = ChipTakeStage();
  IMAGE = ChipTakeTexture();
  COORD = ChipTakeCoord();
  PICTURE = PORT_PTR(TexInfo_80068804, MATERIAL->TEXTURES)[MATERIAL->LAYERS - 1].idx;
  MAP = (Obj8037554C *)MapGetCurrent();
  SCALE = MAP->SCALE;
  HALF = 5.0f * (MAP->EXTRA[4] * SCALE) / 2.0f;
  Z = 5.0f * (MAP->EXTRA[3] * SCALE);
  X = 5.0f * (MAP->EXTRA[2] * SCALE);
  PROJECT_DOWN_AT(X, Z, -HALF, HALF, -HALF, HALF);
  MATRIX = ChipTakeMatrix();
  darken(TO_TEXTURE, &TEXTURE, TEXTURES, PICTURE, STAGE, COORD, IMAGE, MATRIX);
  return 1;
}
#pragma pop

static inline void to_axis(Vec *TO, Vec PLACE) {
  PLACE.x = 0.0f;
  PLACE.z = 0.0f;
  *TO = PLACE;
}

// bends the last texture that was loaded with the picture of the ripples
static inline void add_ripples(CameraParams8027BEC0 *DOWN, TexObj *TEXTURE, f32 STRENGTH[2][3], Mtx TO_TEXTURE, Mtx MODEL) {
  s32 INDIRECT;
  s32 IMAGE;
  s32 MATRIX;
  s32 COORD;
  s32 STAGE;
  Vec EYE;
  Vec TARGET;
  Vec UP;

  GXInitTexObj(TEXTURE, MapRippleShown, 4, 16, GX_TF_IA8, GX_REPEAT, GX_REPEAT, 0);
  GXInitTexObjLOD(TEXTURE, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, 0, 0, GX_ANISO_1);
  STAGE = ChipLastStage();
  COORD = ChipTakeCoord();
  MATRIX = ChipTakeMatrix();
  IMAGE = ChipTakeTexture();
  INDIRECT = ChipTakeIndirect();
  STRENGTH[0][0] = 0.005f;
  STRENGTH[0][1] = 0.0f;
  STRENGTH[0][2] = 0.0f;
  STRENGTH[1][0] = 0.0f;
  STRENGTH[1][1] = 0.005f;
  STRENGTH[1][2] = 0.0f;
  GXSetIndTexMtx(GX_ITM_0, STRENGTH, 1);
  to_axis(&EYE, DOWN->pos);
  to_axis(&TARGET, DOWN->target);
  UP = DOWN->up;
  project_down(TO_TEXTURE, MODEL, &UP, &TARGET, &EYE, -1.0f, 1.0f, -1.0f, 1.0f);
  GXLoadTexMtxImm(TO_TEXTURE, MATRIX, GX_MTX3x4);
  GXCacheTexCoordGen(COORD, GX_TG_MTX3x4, GX_TG_POS, MATRIX);
  GXLoadTexObj(TEXTURE, TEX_MAP(IMAGE));
  GXSetIndTexOrder(PORT_SDK_ENUM(GXIndTexStageID, INDIRECT), PORT_SDK_ENUM(GXTexCoordID, COORD), TEX_MAP(IMAGE));
  GXSetIndTexCoordScale(PORT_SDK_ENUM(GXIndTexStageID, INDIRECT), GX_ITS_1, GX_ITS_1);
  GXSetTevIndWarp(TEV_STAGE(STAGE), PORT_SDK_ENUM(GXIndTexStageID, INDIRECT), 1, 0, GX_ITM_0);
}

static inline void add_ripples_at(CameraParams8027BEC0 *DOWN, TexObj *TEXTURE, f32 STRENGTH[2][3], Mtx TO_TEXTURE, Mtx MODEL, s32 *STAGE, s32 *COORD, s32 *MATRIX, s32 *IMAGE, s32 *INDIRECT) {
  Vec EYE;
  Vec TARGET;
  Vec UP;

  GXInitTexObj(TEXTURE, MapRippleShown, 4, 16, GX_TF_IA8, GX_REPEAT, GX_REPEAT, 0);
  GXInitTexObjLOD(TEXTURE, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, 0, 0, GX_ANISO_1);
  (*STAGE) = ChipLastStage();
  (*COORD) = ChipTakeCoord();
  (*MATRIX) = ChipTakeMatrix();
  (*IMAGE) = ChipTakeTexture();
  (*INDIRECT) = ChipTakeIndirect();
  STRENGTH[0][0] = 0.005f;
  STRENGTH[0][1] = 0.0f;
  STRENGTH[0][2] = 0.0f;
  STRENGTH[1][0] = 0.0f;
  STRENGTH[1][1] = 0.005f;
  STRENGTH[1][2] = 0.0f;
  GXSetIndTexMtx(GX_ITM_0, STRENGTH, 1);
  to_axis(&EYE, DOWN->pos);
  to_axis(&TARGET, DOWN->target);
  UP = DOWN->up;
  project_down(TO_TEXTURE, MODEL, &UP, &TARGET, &EYE, -1.0f, 1.0f, -1.0f, 1.0f);
  GXLoadTexMtxImm(TO_TEXTURE, (*MATRIX), GX_MTX3x4);
  GXCacheTexCoordGen((*COORD), GX_TG_MTX3x4, GX_TG_POS, (*MATRIX));
  GXLoadTexObj(TEXTURE, TEX_MAP((*IMAGE)));
  GXSetIndTexOrder(PORT_SDK_ENUM(GXIndTexStageID, (*INDIRECT)), PORT_SDK_ENUM(GXTexCoordID, (*COORD)), TEX_MAP((*IMAGE)));
  GXSetIndTexCoordScale(PORT_SDK_ENUM(GXIndTexStageID, (*INDIRECT)), GX_ITS_1, GX_ITS_1);
  GXSetTevIndWarp(TEV_STAGE((*STAGE)), PORT_SDK_ENUM(GXIndTexStageID, (*INDIRECT)), 1, 0, GX_ITM_0);
}

// the water of a battle: its own texture, over it the mirrored picture the more the flatter the camera looks, both bent by the
// ripples
s32 MapShaderPond(Mat80068CB4 *MATERIAL, void *TEXTURES) {
  CameraParams8027BEC0 *const DOWN = &MapCameraAbove;
  GNode *ACTOR;
  void *ANIMATION;
  void *MESH;
  TexInfo_80068804 *LAYER;
  Cam80375590 *CAMERA;
  Obj8037554C *MAP;
  MapShaderProc *SHADER;
  f32 STEEPNESS;
  Mtx TO_TEXTURE;
  Mtx MODEL;
  Mtx44 PROJECTION;
  Mtx VIEW;
  Mtx MATRIX;
  TexObj TEXTURE;
  f32 STRENGTH[2][3];
  Vec LOOK;
  s32 RIPPLE_STAGE;
  s32 RIPPLE_INDIRECT;
  s32 RIPPLE_COORD;
  s32 RIPPLE_IMAGE;
  s32 RIPPLE_MATRIX;

  ACTOR = (GNode *)ShapeGetActor();
  ANIMATION = ActorGetAnimation(ACTOR);
  MESH = ShapeGetMesh();
  LAYER = PORT_PTR(TexInfo_80068804, MATERIAL->TEXTURES);
  ShapeGetMatrix(MODEL);
  MaterialSetSides((s32 *)ACTOR, MESH);
  MaterialSetLight(ACTOR, MESH, MATERIAL);
  MaterialSetColor(ACTOR, ANIMATION, (Mesh803755A4 *)MESH, MATERIAL);
  MaterialSetTexture(ACTOR, (AnimSet *)ANIMATION, (Mesh803755A4 *)MESH, LAYER, (ResFixHdr *)TEXTURES);
  CAMERA = CameraGet();
  LOOK = DOWN->UPWARDS;
  PSVECSubtract(&CAMERA->at, &CAMERA->pos, &LOOK);
  if (PSVECMag(&LOOK) > 0.0f) {
    PSVECNormalize(&LOOK, &LOOK);
    if (LOOK.y < 0.0f) {
      LOOK.y *= -1.0f;
    }
  }
  STEEPNESS = LOOK.y;
  MAP = (Obj8037554C *)MapGetCurrent();
  if (MAP == NULL) {
    return 1;
  }
  add_ripples_at(DOWN, &TEXTURE, STRENGTH, TO_TEXTURE, MODEL, &RIPPLE_STAGE, &RIPPLE_COORD, &RIPPLE_MATRIX, &RIPPLE_IMAGE, &RIPPLE_INDIRECT);
  SHADER = (MapShaderProc *)MAP->SHADER;
  if (SHADER != NULL && SHADER->W.MIRROR) {
    s32 STAGE;
    s32 COORD;
    s32 SLOT;
    s32 IMAGE;
    s32 OPACITY;
    GXInitTexObj(&TEXTURE, MapMirrorPicture, MIRROR_WIDTH, MIRROR_HEIGHT, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, 0);
    GXInitTexObjLOD(&TEXTURE, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, 0, 0, GX_ANISO_1);
    COORD = ChipTakeCoord();
    STAGE = ChipTakeStage();
    IMAGE = ChipTakeTexture();
    SLOT = ChipTakeMatrix();
    C_MTXLightPerspective(PROJECTION, 30.0f, PORT_WIDE_VIEW_ASPECT(1.3333334f), 0.5f, 0.5f, 0.5f, 0.5f);
    PSMTXCopy(*CameraGetView(), VIEW);
    PSMTXConcat(VIEW, MODEL, MATRIX);
    PSMTXConcat(PROJECTION, MATRIX, MATRIX);
    GXLoadTexMtxImm(MATRIX, SLOT, GX_MTX3x4);
    GXCacheTexCoordGen(COORD, GX_TG_MTX3x4, GX_TG_POS, SLOT);
    GXLoadTexObj(&TEXTURE, TEX_MAP(IMAGE));
    GXCacheTevOrder(STAGE, COORD, IMAGE, GX_COLOR0A0);
    OPACITY = EaseStraight(64.0f, 128.0f, 1.0f, STEEPNESS);
    OPACITY *= SHADER->W.MIRROR;
    if (OPACITY < 0) {
      OPACITY = 0;
    }
    if (OPACITY > 0xFF) {
      OPACITY = 0xFF;
    }
    {
      GXColor COLOR = {OPACITY, OPACITY, OPACITY, OPACITY};
      GXSetTevKColor(GX_KCOLOR3, COLOR);
    }
    GXSetTevKColorSel(TEV_STAGE(STAGE), GX_TEV_KCSEL_K3);
    GXSetTevKAlphaSel(TEV_STAGE(STAGE), GX_TEV_KASEL_K3_A);
    GXCacheTevColorIn(STAGE, GX_CC_CPREV, GX_CC_TEXC, GX_CC_KONST, GX_CC_ZERO);
    GXCacheTevColorOp(STAGE, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    GXCacheTevAlphaIn(STAGE, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
    GXCacheTevAlphaOp(STAGE, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
  }
  add_ripples_at(DOWN, &TEXTURE, STRENGTH, TO_TEXTURE, MODEL, &RIPPLE_STAGE, &RIPPLE_COORD, &RIPPLE_MATRIX, &RIPPLE_IMAGE, &RIPPLE_INDIRECT);
  return 1;
}

PORT_C_ENTRY void MapShaderEnd(void) {
  if ((u8 *)MapMirrorPicture != NULL) {
    ArenaFree((u8 *)MapMirrorPicture);
    MapMirrorPicture = NULL;
  }
  if (MapRipplePictures[0] != NULL) {
    ArenaFree((u8 *)MapRipplePictures[0]);
    MapRipplePictures[0] = NULL;
  }
  if (MapRipplePictures[1] != NULL) {
    ArenaFree((u8 *)MapRipplePictures[1]);
    MapRipplePictures[1] = NULL;
  }
}

// a texel of the ripples, which way it bends (0x80 is not at all) down and across
typedef struct {
  u8 I;
  u8 A;
} RippleTexel;

static inline void set_ripple(RippleTexel *TEXELS, s32 INDEX, u8 VALUE) {
  RippleTexel *TEXEL = &TEXELS[INDEX];
  TEXEL->I = VALUE;
  TEXEL->A = 0x80;
}

static inline void set_ripple_bytes(RippleTexel *TEXELS, s32 OFFSET, u8 VALUE) {
  RippleTexel *TEXEL = (RippleTexel *)((u8 *)TEXELS + OFFSET);
  TEXEL->I = VALUE;
  TEXEL->A = 0x80;
}

#ifdef __MWERKS__
extern const f64 lbl_80378340;
#endif

typedef union {
  f64 VALUE;
  struct { u32 HIGH; u32 LOW; } WORD;
} Conversion;

// the conversion of a number to a float, written out so that its first word stays in one register
static inline f32 to_float(s32 INPUT, u32 HIGH, Conversion *BITS) {
  register f64 VALUE;
  register f64 OFFSET;
  register f32 RESULT;
#ifdef __MWERKS__
  BITS->WORD.HIGH = HIGH;
  BITS->WORD.LOW = (u32)INPUT ^ 0x80000000;
  VALUE = BITS->VALUE;
  OFFSET = lbl_80378340;
  asm { fsubs RESULT, VALUE, OFFSET }
#else
  RESULT = (f32)INPUT;
#endif
  return RESULT;
}

static inline void multiply(f32 X, f32 Y, f32 *RESULT) {
  *RESULT = X * Y;
}

static inline f32 product(f32 X, f32 Y) {
  return X * Y;
}

static inline f32 sum(f32 X, f32 Y) {
  return X + Y;
}

#pragma push
#pragma fp_contract off
// a tick: makes the picture of the ripples anew, a wave of 16 lines that moves on, in the one of two that isn't drawn with.
// no plain form gives the original's registers, so a few moves are assembly
PORT_C_ENTRY void MapShaderUpdate(register MapShaderProc *PROC) {
  s32 i;
  register RippleTexel *FRONT;
  register MapShaderProc *SHADER;
  register u32 HIGH;
  RippleTexel *BACK;
  Conversion BITS;
  s32 INDEX;
  f32 START;
  f32 HEIGHT;
  register s32 OFFSET0;
  register s32 OFFSET2;
  register s32 OFFSET1;

#ifdef __MWERKS__
  asm { or SHADER, PROC, PROC }
#else
  SHADER = PROC;
#endif
  FRONT = (RippleTexel *)MapRippleShown;
  if (FRONT != NULL) {
    HIGH = 0x43300000;
#ifdef __MWERKS__
    asm { mr HIGH, HIGH }
#endif
    BACK = (RippleTexel *)MapRippleNext[0];
    START = to_float(SHADER->W.TICKS, HIGH, &BITS) / 64.0f;
    for (i = 0; i < 16; i++) {
      HEIGHT = 128.0f + 64.0f * (f32)sin((f32)(6.28318 * sum(product(to_float(i, HIGH, &BITS), 0.0625f), START)));
      INDEX = ((i & 3) << 2) + ((i >> 2) << 4);
      OFFSET0 = INDEX << 1;
#ifdef __MWERKS__
      asm { mr OFFSET0, OFFSET0 }
#endif
      set_ripple_bytes(BACK, OFFSET0, HEIGHT);
      OFFSET1 = (INDEX + 1) << 1;
#ifdef __MWERKS__
      asm { mr OFFSET1, OFFSET1 }
#endif
      set_ripple_bytes(BACK, OFFSET1, HEIGHT);
      OFFSET2 = (INDEX + 2) << 1;
#ifdef __MWERKS__
      asm { mr OFFSET2, OFFSET2 }
#endif
      set_ripple_bytes(BACK, OFFSET2, HEIGHT);
      set_ripple(BACK, INDEX + 3, HEIGHT);
    }
    DCFlushRange(BACK, 0x80);
    MapRippleNext[0] = FRONT;
    MapRippleShown = BACK;
  }
  if (SHADER->W.WATER != NULL) {
    CameraAddDrawAt(PASS_FIRST, 1, (void *)MapShaderDrawMirror, 0);
  }
  SHADER->W.TICKS++;
  SHADER->W.FLOW += 0.01f;
}
#pragma pop

void MapShaderInit(MapShaderProc *SHADER);

// starts E_MapShader for the map that has just been loaded
void *MapShaderStart(void) {
  void *PROC = ProcStart(MapShaderScript, (Proc802B0BB8 *)4);
  MapShaderInit((MapShaderProc *)PROC);
  return PROC;
}

#define SET_MATERIAL(NAME, FUNCTION, WANTED, LAST) \
  MapAddMaterialCallback(MAP, (sptr)(NAME), (sptr)&FUNCTION, WANTED, 0, LAST)

#pragma push
#pragma opt_propagation off
#pragma opt_common_subs off
// puts the functions on the materials of the map that has just been loaded, by the MAP_SHADER_ flags in its file
void MapShaderInit(MapShaderProc *SHADER) {
  void **RIPPLES;
  Obj8037554C *MAP;
  void *WATER;
  u32 BYTES;

  RIPPLES = MapRipplePictures;
  SHADER->W.FLOW = 0.0f;
  SHADER->W.TICKS = 0;
  SHADER->W.MIRROR = 0.0f;
  SHADER->W.WATER = NULL;
  MapMirrorPicture = NULL;
  MapRipplePictures[0] = NULL;
  RIPPLES[1] = NULL;
  MapRippleShown = NULL;
  MapRippleNext[0] = NULL;
  MAP = (Obj8037554C *)MapGetCurrent();
  switch (MAP->MODE) {
  case MAP_FIELD:
    SET_MATERIAL(MATERIAL_NAME(0x29, 12), MapShaderGround, 0, 0x4000);
    SET_MATERIAL(MATERIAL_NAME(0x32, 21), MapShaderGround, 0, 0x4000);
    if (MAP->FLAGS & MAP_SHADER_SHADOWS) {
      SET_MATERIAL(0, MapShaderShadows, 0x110, 0x8000);
    }
    if (MAP->FLAGS & MAP_SHADER_SEE_THROUGH) {
      SET_MATERIAL(0, MapShaderSeeThrough, 0x2000, 0x8000);
    }
    if (MAP->FLAGS & MAP_SHADER_WATER) {
      SET_MATERIAL(MATERIAL_NAME(0x3B, 30), MapShaderWater, 0, 0x4000);
    }
    break;
  case MAP_BATTLE:
    if (MAP->FLAGS & MAP_SHADER_SHADOWS) {
      SET_MATERIAL(MATERIAL_NAME(0x45, 40), MapShaderBattleShadows, 0x110, 0x8000);
      SET_MATERIAL(MATERIAL_NAME(0x4E, 49), MapShaderBattleShadows, 0x110, 0x8000);
      SET_MATERIAL(MATERIAL_NAME(0x58, 59), MapShaderBattleShadows, 0x110, 0x8000);
      SET_MATERIAL(MATERIAL_NAME(0x62, 69), MapShaderBattleShadows, 0x110, 0x8000);
      SET_MATERIAL(MATERIAL_NAME(0x6C, 79), MapShaderBattleShadows, 0x110, 0x8000);
    }
    WATER = SET_MATERIAL(MATERIAL_NAME(0x76, 89), MapShaderPond, 0, 0x4000);
    if (WATER) {
      SHADER->W.WATER = &MapFindBuildingOfKind(MAP, (uptr)WATER)->MODEL;
      BYTES = GXGetTexBufferSize(MIRROR_WIDTH, MIRROR_HEIGHT, GX_TF_RGB565, 0, 0);
      MapMirrorPicture = ArenaAllocForFile(BYTES, MATERIAL_NAME(0x7E, 97), 0);
      DCFlushRange(MapMirrorPicture, BYTES);
      BYTES = 0;
      BYTES += GXGetTexBufferSize(4, 16, GX_TF_IA8, 0, 0);
      MapRipplePictures[0] = ArenaAllocForFile(BYTES, MATERIAL_NAME(0x7E, 97), 0);
      RIPPLES[1] = ArenaAllocForFile(BYTES, MATERIAL_NAME(0x7E, 97), 0);
      DCFlushRange(MapRipplePictures[0], BYTES);
      DCFlushRange(RIPPLES[1], BYTES);
      MapRippleShown = MapRipplePictures[0];
      MapRippleNext[0] = RIPPLES[1];
      if (ActorFindJoint((u8 *)SHADER->W.WATER, (sptr)MATERIAL_NAME(0x7F, 98)) < 0) {
        ConsoleSetHidden(0);
      }
    }
    break;
  }
}
#pragma pop
