#include "m2c/m2c_prelude.h"
#include "game/gx_fifo.h"
#include "game/gx_batch.h"
#include "game/gx_ids.h"
#include "game/port_interp.h"
#include "game/proto/debug_functions.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/model_functions.h"
#include "game/gfx/camera_record.h"
#include "game/proto/GCamera.h"
#include "game/proto/GActor.h"
#include "game/proto/GParticle.h"
#include "game/proto/GShape.h"
#include "game/proto/gx_cache.h"
#include "game/proto/texture_image.h"
#include "game/proto/arena.h"
#include "game/model/model_record_names.h"
#include "game/proto/GAnim.h"
#include "game/model/node_record.h"
#include "game/model/particles.h"
#include "game/mtx.h"
#ifdef PORT_GAME_SDK
#include "game/gx_texobj.h"
#endif
#include "game/model/particle_strings.h"
#pragma force_active off
#pragma pool_strings on
#pragma readonly_strings on
static void SEED_STRINGS(const char **P) {
  P[0] = "GUtil.h";
  P[1] = "GPoseGetMtx():\210\331\217\355\202\310\203^\203C\203v\202\305\202\267";
  P[2] = "GParticle.cpp";
  P[3] = "\203p\201[\203e\203B\203N\203\213\203A\203j\203\201\203C\203\223\203f\203b\203N\203X\202\252\210\331\217\355\202\305\202\267";
}
static const char *SEED_EMPTY(void) { return ""; }

// degrees to radians
#define DEGREE 0.01745329238474369f
// halfwords of the file with a size, a place or an angle in them
#define FROM_FILE 0.015625f
#define QUARTER_TURN 1.57079637f

#pragma push
#pragma force_active on
// the matrices of the graphics chip, which take ten quads at a time
PORT_SECTION(".data") s16 lbl_8029DB10[10] = {
  GX_PNMTX0, GX_PNMTX1, GX_PNMTX2, GX_PNMTX3, GX_PNMTX4, GX_PNMTX5, GX_PNMTX6, GX_PNMTX7, GX_PNMTX8, GX_PNMTX9
};
#pragma pop
#define QUADS_AT_ONCE 10

#ifdef PORT_GAME_SDK
void PSMTXRotRad(Mtx m, s32 axis, f32 rad);
void C_QUATMtx(f32 *q, Mtx m);
void GXBegin(u8, u8, u16);
void GXClearVtxDesc(void);
void GXLoadPosMtxImm(Mtx m, u32 id);
void GXSetLineWidth(u8 width, s32 texOffsets);
void GXSetVtxAttrFmt(s32, s32, s32, s32, u8);
void GXSetVtxDesc(s32, s32);
void PSMTXConcat(Mtx a, Mtx b, Mtx ab);
void PSMTXCopy(const f32 *src, Mtx dst);
void PSMTXScale(Mtx m, f32 x, f32 y, f32 z);
void PSMTXTrans(Mtx m, f32 x, f32 y, f32 z);
void GXLoadTexMtxImm(Mtx m, u32 id, s32 type);
void GXLoadTexObj(GXTexObj *obj, s32 id);
void PSMTXIdentity(Mtx m);
void PSMTXMultVec(Mtx m, Vec *src, Vec *dst);
void PSMTXTranspose(Mtx src, Mtx xpose);
void PSVECSubtract(const Vec *A, const Vec *B, Vec *RESULT);
double atan(double);
void GXEnableTexOffsets(s32 coord, u8 line, u8 point);
void GXSetPointSize(u8 size, s32 fmt);
#endif

// GPoseGetMtx() of GUtil.h, as in GShape.c
static inline void pose_matrix(GNode *NODE, f32 *POSE, Mtx MATRIX) {
  Mtx SIZE;
  Mtx MOVE;
  Mtx FIRST;
  Mtx SECOND;
  Mtx THIRD;

  switch (NODE->ORDER) {
  case POSE_XYZ:
    PSMTXRotRad(FIRST, 'X', DEGREE * NODE->TRS.R[0]);
    PSMTXRotRad(SECOND, 'Y', DEGREE * NODE->TRS.R[1]);
    PSMTXRotRad(THIRD, 'Z', DEGREE * NODE->TRS.R[2]);
    break;
  case POSE_YZX:
    PSMTXRotRad(FIRST, 'Y', DEGREE * NODE->TRS.R[1]);
    PSMTXRotRad(SECOND, 'Z', DEGREE * NODE->TRS.R[2]);
    PSMTXRotRad(THIRD, 'X', DEGREE * NODE->TRS.R[0]);
    break;
  case POSE_ZXY:
    PSMTXRotRad(FIRST, 'Z', DEGREE * NODE->TRS.R[2]);
    PSMTXRotRad(SECOND, 'X', DEGREE * NODE->TRS.R[0]);
    PSMTXRotRad(THIRD, 'Y', DEGREE * NODE->TRS.R[1]);
    break;
  case POSE_XZY:
    PSMTXRotRad(FIRST, 'X', DEGREE * NODE->TRS.R[0]);
    PSMTXRotRad(SECOND, 'Z', DEGREE * NODE->TRS.R[2]);
    PSMTXRotRad(THIRD, 'Y', DEGREE * NODE->TRS.R[1]);
    break;
  case POSE_YXZ:
    PSMTXRotRad(FIRST, 'Y', DEGREE * NODE->TRS.R[1]);
    PSMTXRotRad(SECOND, 'X', DEGREE * NODE->TRS.R[0]);
    PSMTXRotRad(THIRD, 'Z', DEGREE * NODE->TRS.R[2]);
    break;
  case POSE_ZYX:
    PSMTXRotRad(FIRST, 'Z', DEGREE * NODE->TRS.R[2]);
    PSMTXRotRad(SECOND, 'Y', DEGREE * NODE->TRS.R[1]);
    PSMTXRotRad(THIRD, 'X', DEGREE * NODE->TRS.R[0]);
    break;
  case POSE_QUATERNION:
    // no file uses it: the numbers of the position are taken for the quaternion, too
    PSMTXScale(SIZE, NODE->TRS.S[0], NODE->TRS.S[1], NODE->TRS.S[2]);
    PSMTXTrans(MOVE, NODE->TRS.T[0], NODE->TRS.T[1], NODE->TRS.T[2]);
#ifdef PORT_AURORA
    {
      Quaternion ROTATION = {NODE->TRS.T[0], NODE->TRS.T[1], NODE->TRS.T[2], NODE->TRS.R[0]};
      PSMTXQuat(FIRST, &ROTATION);
    }
#else
    C_QUATMtx(POSE, FIRST);
#endif
    PSMTXConcat(FIRST, SIZE, MATRIX);
    PSMTXConcat(FIRST, MATRIX, MATRIX);
    PSMTXConcat(MOVE, MATRIX, MATRIX);
    return;
  case POSE_MATRIX:
#ifdef PORT_AURORA
    PSMTXCopy(NODE->m10, MATRIX);
#else
    PSMTXCopy(POSE, MATRIX);
#endif
    return;
  default:
    DebugStop(("GUtil.h"), (void *)(0xB8), "GPoseGetMtx():\210\331\217\355\202\310\203^\203C\203v\202\305\202\267");
    break;
  }
  PSMTXScale(SIZE, NODE->TRS.S[0], NODE->TRS.S[1], NODE->TRS.S[2]);
  PSMTXTrans(MOVE, NODE->TRS.T[0], NODE->TRS.T[1], NODE->TRS.T[2]);
  PSMTXConcat(FIRST, SIZE, MATRIX);
  PSMTXConcat(SECOND, MATRIX, MATRIX);
  PSMTXConcat(THIRD, MATRIX, MATRIX);
  PSMTXConcat(MOVE, MATRIX, MATRIX);
}

PORT_C_BEGIN
void ParticlesDrawQuads(GNode *NODE, ParticleSystem *SYSTEM, Particle *PARTICLES, Mat80068CB4 *MATERIAL, void *TEXTURES);
void ParticlesDrawPoints(ParticleSystem *SYSTEM, Particle *PARTICLES, Mat80068CB4 *MATERIAL, void *TEXTURES);
PORT_C_END

/* tu file ParticlesDraw */
#pragma push
#pragma use_lmw_stmw on
#pragma force_active on
// draws the particles of an actor, one system after the other: how it goes with what is there already, its matrix, and then its
// points, lines or quads
void ParticlesDraw(GNode *NODE) {
  Mtx MATRIX;
  Particle *PARTICLE;
  s32 j;
  Particle *NEXT;
  Model8006CFD0 *MODEL;
  Mat80068CB4 *MATERIAL;
  s32 ROW;
  f32 *POSE;
  Particles *PARTICLES;
  ParticleFile *FILE_DATA;
  ParticleSystem *SYSTEM;
  void *TEXTURES;
  Particle *FIRST;
  s32 i;
  s32 WIDTH;
  f32 TAIL;

  MODEL = (Model8006CFD0 *)ActorGetModel(NODE);
  ActorGetAnimation(NODE);
  PARTICLES = (Particles *)NODE->PARTICLES;
  FILE_DATA = PARTICLES->FILE;
  SYSTEM = FILE_DATA->SYSTEMS;
  TEXTURES = ActorGetTextures(NODE);
  ActorBeginPass(NODE, PASS_TRANSLUCENT);
  POSE = NODE->TRS.T;
  for (i = 0, ROW = 0; i < FILE_DATA->COUNT; ROW += sizeof(Particle *), i++, SYSTEM++) {
    if ((NODE->flags & NODE_MARKED_MESHES_ONLY) && !(SYSTEM->flags & PARTICLE_MARKED)) {
      continue;
    }
    MATERIAL = PORT_PTR(Mat80068CB4, MODEL->mats) + SYSTEM->MATERIAL;
    FIRST = *(Particle **)((u8 *)PARTICLES->ROWS + ROW);
    GXCacheNumChans(1);
    GXCacheChanCtrl(GX_COLOR0, 0, GX_SRC_REG, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
    GXCacheChanCtrl(GX_ALPHA0, 0, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
    GXCacheBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    if (SYSTEM->flags & PARTICLE_ADDS) {
      GXCacheBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_CLEAR);
    }
    if (SYSTEM->flags & PARTICLE_SUBTRACTS) {
      GXCacheBlendMode(GX_BM_SUBTRACT, GX_BL_ZERO, GX_BL_ZERO, GX_LO_CLEAR);
    }
    if (SYSTEM->flags & PARTICLE_IN_FRONT) {
      GXCacheZMode(0, GX_LEQUAL, 0);
    }
    if (SYSTEM->flags & PARTICLE_LIT) {
      GXCacheChanCtrl(GX_COLOR0, 1, GX_SRC_REG, GX_SRC_VTX, 1, GX_DF_NONE, GX_AF_NONE);
    }
    pose_matrix(NODE, POSE, MATRIX);
    PSMTXConcat(*CameraGetView(), MATRIX, MATRIX);
    PORT_INTERP_GROUP(PARTICLES, FILE_DATA, i, PARTICLES->TIME,
      (SYSTEM->flags & PARTICLE_KIND) == PARTICLE_QUADS && (SYSTEM->flags & PARTICLE_FACING) != PARTICLE_SHEET_FACES);
    GXLoadPosMtxImm(MATRIX, GX_PNMTX0);
    GXCacheCurrentMtx(GX_PNMTX0);
    switch (SYSTEM->flags & PARTICLE_KIND) {
    case PARTICLE_POINTS:
      ParticlesDrawPoints(SYSTEM, FIRST, MATERIAL, TEXTURES);
      break;
    case PARTICLE_LINES:
      NEXT = FIRST;
      GXClearVtxDesc();
      GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
      GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
      GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
      GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
      GXCacheNumTexGens(0);
      GXCacheNumTevStages(1);
      GXCacheTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
      GXCacheTevOp(GX_TEVSTAGE0, GX_PASSCLR);
      GXCacheCullMode(GX_CULL_NONE);
      TAIL = FROM_FILE * SYSTEM->TAIL_ALPHA;
      WIDTH = FROM_FILE * SYSTEM->LINE_WIDTH;
      // the chip takes sixths of a pixel, 255 at most
      if (WIDTH > 40) {
        WIDTH = 40;
      }
      GXSetLineWidth(6.0f * WIDTH, GX_TO_ZERO);
      for (j = 0; j < SYSTEM->COUNT; j++) {
        PARTICLE = NEXT++;
        if (PARTICLE->a) {
          PORT_INTERP_MEMBER(j, PARTICLE->AGE);
          GXBegin(GX_LINES, GX_VTXFMT0, 2);
          GXPosition3f32(PARTICLE->POSITION.x, PARTICLE->POSITION.y, PARTICLE->POSITION.z);
          GXColor4u8(PARTICLE->r, PARTICLE->g, PARTICLE->b, PARTICLE->a);
          GXPosition3f32(PARTICLE->POSITION.x - PARTICLE->VELOCITY[0] * PARTICLE->WIDTH,
            PARTICLE->POSITION.y - PARTICLE->VELOCITY[1] * PARTICLE->WIDTH, PARTICLE->POSITION.z - PARTICLE->VELOCITY[2] * PARTICLE->WIDTH);
          GXColor4u8(PARTICLE->r, PARTICLE->g, PARTICLE->b, PARTICLE->a * TAIL);
          GX_BATCH_END();
        }
      }
      break;
    case 3:
      break;
    case PARTICLE_QUADS:
      ParticlesDrawQuads(NODE, SYSTEM, FIRST, MATERIAL, TEXTURES);
      break;
    }
  }
  GXCacheZMode(1, GX_LEQUAL, 0);
  GXCacheBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_OR);
  ActorEndPass(NODE, PASS_TRANSLUCENT);
}
#pragma pop

/* tu file ParticlesDrawQuads */
/* tu file ParticlesDrawPoints */
#pragma push
// the numbers of this file by their names, where the original loads them as constants and not as literals. GParticle.json gives
// the literals these names, the function makes them in the native order and is stripped
static void SEED_NUMBERS(f32 *OUT) {
  OUT[0] = 0.0f;
  OUT[1] = -0.5f;
  OUT[2] = 0.5f;
  OUT[3] = 1.0f;
  OUT[4] = -1.0f;
  OUT[5] = QUARTER_TURN;
}
PORT_C_BEGIN
extern const f32 lbl_80378BD0;
extern const f32 lbl_80378BD4;
extern const f32 lbl_80378BD8;
extern const f32 lbl_80378BDC;
extern const f32 lbl_80378BE0;
PORT_C_END
#define K_0 lbl_80378BD0
#define K_MINUS_0_5 lbl_80378BD4
#define K_0_5 lbl_80378BD8
#define K_1 lbl_80378BDC
#define K_MINUS_1 lbl_80378BE0

extern s16 lbl_8029DB10[10];

static inline u8 has_texture_motion(Anim8006387C *ANIMATION) {
  if (ANIMATION == NULL) {
    return 0;
  }
  if (PORT_PTR(Hdr_80061930, ANIMATION->MATERIALS) == NULL) {
    return 0;
  }
  if (PORT_PTR(Sub_80061930, PORT_PTR(Hdr_80061930, ANIMATION->MATERIALS)->rot)) {
    return 1;
  }
  if (PORT_PTR(Sub_80061930, PORT_PTR(Hdr_80061930, ANIMATION->MATERIALS)->tx)) {
    return 1;
  }
  if (PORT_PTR(Sub_80061930, PORT_PTR(Hdr_80061930, ANIMATION->MATERIALS)->ty)) {
    return 1;
  }
  if (PORT_PTR(Sub_80061930, PORT_PTR(Hdr_80061930, ANIMATION->MATERIALS)->sx)) {
    return 1;
  }
  if (PORT_PTR(Sub_80061930, PORT_PTR(Hdr_80061930, ANIMATION->MATERIALS)->sy)) {
    return 1;
  }
  return 0;
}

#pragma cplusplus on
#include "game/proto/GAnim.h"
// sets the matrix of the texture for a particle: its turn, scale and offset at the particle's age, as if the whole animation were
// one life. the angle is a reference, the original keeps it in the register of the caller's local
static inline void load_texture_matrix(Anim8006387C *ANIMATION, TexInfo_80068804 *TEXTURE, ParticleSystem *SYSTEM, Particle *PARTICLE, f32 &ANGLE) {
  Mtx SCALE;
  Mtx TURN;
  Mtx MOVE;
  Mtx MATRIX;
  Hdr_80061930 *CURVES;
  f32 X;
  f32 Y;
  f32 SCALE_X;
  f32 SCALE_Y;

  CURVES = PORT_PTR(Hdr_80061930, ANIMATION->MATERIALS);
  ANGLE = TEXTURE->rot;
  X = TEXTURE->tx;
  Y = TEXTURE->ty;
  SCALE_X = TEXTURE->sx;
  SCALE_Y = TEXTURE->sy;
  if (CURVES) {
    f32 TIME = (f32)ANIMATION->LAST_FRAME * PARTICLE->AGE;
    if (PORT_PTR(Sub_80061930, CURVES->rot)) {
      ANGLE = AnimGetTextureRotation(ANIMATION, SYSTEM->MATERIAL, TIME);
    }
    if (PORT_PTR(Sub_80061930, CURVES->tx)) {
      X = AnimGetTextureOffsetX(ANIMATION, SYSTEM->MATERIAL, TIME);
    }
    if (PORT_PTR(Sub_80061930, CURVES->ty)) {
      Y = AnimGetTextureOffsetY(ANIMATION, SYSTEM->MATERIAL, TIME);
    }
    if (PORT_PTR(Sub_80061930, CURVES->sx)) {
      SCALE_X = AnimGetTextureScaleX(ANIMATION, SYSTEM->MATERIAL, TIME);
    }
    if (PORT_PTR(Sub_80061930, CURVES->sy)) {
      SCALE_Y = AnimGetTextureScaleY(ANIMATION, SYSTEM->MATERIAL, TIME);
    }
  }
  PSMTXIdentity(MATRIX);
  if (K_0 != ANGLE) {
    PSMTXTrans(MOVE, K_MINUS_0_5, K_MINUS_0_5, K_0);
    PSMTXRotRad(TURN, 'z', DEGREE * -ANGLE);
    PSMTXConcat(TURN, MOVE, TURN);
    PSMTXTrans(MOVE, K_0_5, K_0_5, K_0);
    PSMTXConcat(MOVE, TURN, MATRIX);
  }
  if (K_1 != SCALE_X || K_1 != SCALE_Y) {
    PSMTXTrans(MOVE, K_0, K_MINUS_1, K_0);
    PSMTXScale(SCALE, SCALE_X, SCALE_Y, K_1);
    PSMTXConcat(SCALE, MOVE, SCALE);
    PSMTXTrans(MOVE, K_0, K_1, K_0);
    PSMTXConcat(MOVE, SCALE, SCALE);
    PSMTXConcat(SCALE, MATRIX, MATRIX);
  }
  if (K_0 != X || K_0 != Y) {
    PSMTXTrans(MOVE, X, -Y, 0.0f);
    PSMTXConcat(MOVE, MATRIX, MATRIX);
  }
  GXLoadTexMtxImm(MATRIX, GX_TEXMTX0, GX_MTX2x4);
}

// the same, but here it is the time that stays in the caller's register
static inline void load_texture_matrix_at(Anim8006387C *ANIMATION, TexInfo_80068804 *TEXTURE, ParticleSystem *SYSTEM, Particle *PARTICLE,
    Hdr_80061930 *CURVES, f32 &TIME) {
  Mtx SCALE;
  Mtx TURN;
  Mtx MOVE;
  Mtx MATRIX;
  f32 X;
  f32 Y;
  f32 SCALE_X;
  f32 SCALE_Y;
  f32 ANGLE;

  TIME = 0.0f;
  ANGLE = TEXTURE->rot;
  X = TEXTURE->tx;
  Y = TEXTURE->ty;
  SCALE_X = TEXTURE->sx;
  SCALE_Y = TEXTURE->sy;
  if (CURVES) {
    TIME = (f32)ANIMATION->LAST_FRAME * PARTICLE->AGE;
    if (PORT_PTR(Sub_80061930, CURVES->rot)) {
      ANGLE = AnimGetTextureRotation(ANIMATION, SYSTEM->MATERIAL, TIME);
    }
    if (PORT_PTR(Sub_80061930, CURVES->tx)) {
      X = AnimGetTextureOffsetX(ANIMATION, SYSTEM->MATERIAL, TIME);
    }
    if (PORT_PTR(Sub_80061930, CURVES->ty)) {
      Y = AnimGetTextureOffsetY(ANIMATION, SYSTEM->MATERIAL, TIME);
    }
    if (PORT_PTR(Sub_80061930, CURVES->sx)) {
      SCALE_X = AnimGetTextureScaleX(ANIMATION, SYSTEM->MATERIAL, TIME);
    }
    if (PORT_PTR(Sub_80061930, CURVES->sy)) {
      SCALE_Y = AnimGetTextureScaleY(ANIMATION, SYSTEM->MATERIAL, TIME);
    }
  }
  PSMTXIdentity(MATRIX);
  if (K_0 != ANGLE) {
    PSMTXTrans(MOVE, K_MINUS_0_5, K_MINUS_0_5, K_0);
    PSMTXRotRad(TURN, 'z', DEGREE * -ANGLE);
    PSMTXConcat(TURN, MOVE, TURN);
    PSMTXTrans(MOVE, K_0_5, K_0_5, K_0);
    PSMTXConcat(MOVE, TURN, MATRIX);
  }
  if (K_1 != SCALE_X || K_1 != SCALE_Y) {
    PSMTXTrans(MOVE, K_0, K_MINUS_1, K_0);
    PSMTXScale(SCALE, SCALE_X, SCALE_Y, K_1);
    PSMTXConcat(SCALE, MOVE, SCALE);
    PSMTXTrans(MOVE, K_0, K_1, K_0);
    PSMTXConcat(MOVE, SCALE, SCALE);
    PSMTXConcat(SCALE, MATRIX, MATRIX);
  }
  if (K_0 != X || K_0 != Y) {
    PSMTXTrans(MOVE, X, -Y, 0.0f);
    PSMTXConcat(MOVE, MATRIX, MATRIX);
  }
  GXLoadTexMtxImm(MATRIX, GX_TEXMTX0, GX_MTX2x4);
}

#pragma cplusplus off
// a quad at a place, HALF_WIDTH and HALF_HEIGHT to each side
static inline void draw_quad_at(Particle *PARTICLE, f32 X, f32 Y, f32 Z, f32 HALF_WIDTH, f32 HALF_HEIGHT) {
  GXBegin(GX_QUADS, GX_VTXFMT0, 4);
  GXPosition3f32(X - HALF_WIDTH, Y - HALF_HEIGHT, Z);
  GXColor4u8(PARTICLE->r, PARTICLE->g, PARTICLE->b, PARTICLE->a);
  GXTexCoord2f32(K_0, K_0);
  GXPosition3f32(X + HALF_WIDTH, Y - HALF_HEIGHT, Z);
  GXColor4u8(PARTICLE->r, PARTICLE->g, PARTICLE->b, PARTICLE->a);
  GXTexCoord2f32(K_1, K_0);
  GXPosition3f32(X + HALF_WIDTH, Y + HALF_HEIGHT, Z);
  GXColor4u8(PARTICLE->r, PARTICLE->g, PARTICLE->b, PARTICLE->a);
  GXTexCoord2f32(K_1, K_1);
  GXPosition3f32(X - HALF_WIDTH, Y + HALF_HEIGHT, Z);
  GXColor4u8(PARTICLE->r, PARTICLE->g, PARTICLE->b, PARTICLE->a);
  GXTexCoord2f32(K_0, K_1);
  GX_BATCH_END();
}

// one around the origin, its place is in the matrix
static inline void draw_quad(Particle *PARTICLE, f32 HALF_WIDTH, f32 HALF_HEIGHT) {
  register f32 ZERO;
  GXBegin(GX_QUADS, GX_VTXFMT0, 4);
  ZERO = K_0;
  GXPosition3f32(ZERO - HALF_WIDTH, ZERO - HALF_HEIGHT, ZERO);
  GXColor4u8(PARTICLE->r, PARTICLE->g, PARTICLE->b, PARTICLE->a);
  GXTexCoord2f32(K_0, K_0);
  GXPosition3f32(ZERO + HALF_WIDTH, ZERO - HALF_HEIGHT, ZERO);
  GXColor4u8(PARTICLE->r, PARTICLE->g, PARTICLE->b, PARTICLE->a);
  GXTexCoord2f32(K_1, K_0);
  GXPosition3f32(ZERO + HALF_WIDTH, ZERO + HALF_HEIGHT, ZERO);
  GXColor4u8(PARTICLE->r, PARTICLE->g, PARTICLE->b, PARTICLE->a);
  GXTexCoord2f32(K_1, K_1);
  GXPosition3f32(ZERO - HALF_WIDTH, ZERO + HALF_HEIGHT, ZERO);
  GXColor4u8(PARTICLE->r, PARTICLE->g, PARTICLE->b, PARTICLE->a);
  GXTexCoord2f32(K_0, K_1);
  GX_BATCH_END();
}

// loads the matrices of the next ten particles from INDEX on, each at its place and turned by TO_CAMERA, and returns how many
// of them show. PLACES_TURN turns the places around the y axis first
static inline s32 load_turned_quad_matrices(ParticleSystem *SYSTEM, Particle *FIRST, s32 INDEX, Mtx ACTOR, Mtx TO_CAMERA, Mtx PLACES_TURN) {
  Mtx MATRIX;
  Mtx MOVE;
  s16 *SLOTS;
  Particle *PARTICLE;
  s32 COUNT;
  s32 j;

  COUNT = 0;
  SLOTS = lbl_8029DB10;
  PARTICLE = FIRST;
  j = COUNT;
  for (; j + INDEX < SYSTEM->COUNT && j < QUADS_AT_ONCE; j++, PARTICLE++) {
    if (PARTICLE->a && 0.0f != PARTICLE->AGE) {
      Vec PLACE = PARTICLE->POSITION;
      PSMTXMultVec(PLACES_TURN, &PLACE, &PLACE);
      PSMTXTrans(MOVE, PLACE.x, PLACE.y, PLACE.z);
      PSMTXConcat(ACTOR, MOVE, MATRIX);
      PSMTXTrans(MOVE, MATRIX[0][3], MATRIX[1][3], MATRIX[2][3]);
      PSMTXConcat(MOVE, TO_CAMERA, MATRIX);
      PSMTXConcat(*CameraGetView(), MATRIX, MATRIX);
      if (0.0f != PARTICLE->ROTATION) {
        PSMTXRotRad(MOVE, 'z', DEGREE * PARTICLE->ROTATION);
        PSMTXConcat(MATRIX, MOVE, MATRIX);
      }
      GXLoadPosMtxImm(MATRIX, *SLOTS);
      SLOTS++;
      COUNT++;
    }
  }
  return COUNT;
}

static inline s32 load_quad_matrices(ParticleSystem *SYSTEM, Particle *FIRST, s32 INDEX, Mtx ACTOR, Mtx TO_CAMERA) {
  Mtx MATRIX;
  Mtx MOVE;
  Particle *PARTICLE;
  s32 COUNT;
  s32 j;
  s16 *SLOTS;

  COUNT = 0;
  SLOTS = lbl_8029DB10;
  PARTICLE = FIRST;
  j = COUNT;
  for (; j + INDEX < SYSTEM->COUNT && j < QUADS_AT_ONCE; j++, PARTICLE++) {
    if (PARTICLE->a && 0.0f != PARTICLE->AGE) {
      Vec PLACE = PARTICLE->POSITION;
      PSMTXTrans(MOVE, PLACE.x, PLACE.y, PLACE.z);
      PSMTXConcat(ACTOR, MOVE, MATRIX);
      PSMTXTrans(MOVE, MATRIX[0][3], MATRIX[1][3], MATRIX[2][3]);
      PSMTXConcat(MOVE, TO_CAMERA, MATRIX);
      PSMTXConcat(*CameraGetView(), MATRIX, MATRIX);
      if (0.0f != PARTICLE->ROTATION) {
        PSMTXRotRad(MOVE, 'z', DEGREE * PARTICLE->ROTATION);
        PSMTXConcat(MATRIX, MOVE, MATRIX);
      }
      GXLoadPosMtxImm(MATRIX, *SLOTS);
      SLOTS++;
      COUNT++;
    }
  }
  return COUNT;
}

#pragma use_lmw_stmw on
#pragma force_active on
// draws the quads of a system, each with the texture of the material. they face the camera, how is in PARTICLE_FACING
PORT_C_ENTRY void ParticlesDrawQuads(GNode *NODE, ParticleSystem *SYSTEM, Particle *PARTICLES, Mat80068CB4 *MATERIAL, void *TEXTURES) {
  register f32 KEPT;
  register Hdr_80061930 *CURVES;
  Anim8006387C *ANIMATION;
  TexInfo_80068804 *TEXTURE;
  u8 TEXTURE_MOVES;
  s32 LOADED;
  s32 SLOT;
  Particle *PARTICLE;
  Mtx MATRIX;
  Mtx ACTOR;
  Mtx TO_CAMERA;
  Mtx MOVE;
  Mtx UNTURNED;
  Mtx PLACES_TURN;
  GXTexObj IMAGE;
  Vec LOOK;

  if (PORT_PTR(TexInfo_80068804, MATERIAL->TEXTURES)) {
    ANIMATION = (Anim8006387C *)ActorGetAnimation(NODE);
    TEXTURE = PORT_PTR(TexInfo_80068804, MATERIAL->TEXTURES);
    TEXTURE_MOVES = 0;
    GXCacheCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    TexturesInitTexObj(TEXTURES, &IMAGE, TEXTURE->idx);
    GXLoadTexObj(&IMAGE, GX_TEXMAP0);
    GXCacheNumTexGens(1);
    GXCacheNumTevStages(1);
    GXCacheTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXCacheTevOp(GX_TEVSTAGE0, GX_MODULATE);
    if (!has_texture_motion(ANIMATION) && (TEXTURE->flags & 1)) {
      GXCacheTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    } else {
      TEXTURE_MOVES = 1;
      GXCacheTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0);
    }
    PARTICLE = PARTICLES;
    LOADED = 0;
    SLOT = 0;
    pose_matrix(NODE, NODE->TRS.T, ACTOR);
    // turned back by the camera, and by the actor's own turn
    PSMTXTranspose(*CameraGetView(), TO_CAMERA);
    MatrixTakeTurnOut(ACTOR, UNTURNED);
    PSMTXConcat(TO_CAMERA, UNTURNED, TO_CAMERA);
    switch (SYSTEM->flags & PARTICLE_FACING) {
    case PARTICLE_SHEET_FACES:
      PSMTXTrans(MOVE, ACTOR[0][3], ACTOR[1][3], ACTOR[2][3]);
      PSMTXConcat(MOVE, TO_CAMERA, MATRIX);
      PSMTXConcat(*CameraGetView(), MATRIX, MATRIX);
      GXLoadPosMtxImm(MATRIX, GX_PNMTX0);
      {
      s32 i;
      for (i = 0; i < SYSTEM->COUNT; i++, PARTICLE++) {
        if (PARTICLE->a && 0.0f != PARTICLE->AGE) {
          if (TEXTURE_MOVES) {
            CURVES = PORT_PTR(Hdr_80061930, ANIMATION->MATERIALS);
            load_texture_matrix_at(ANIMATION, TEXTURE, SYSTEM, PARTICLE, CURVES, KEPT);
#ifdef __MWERKS__
            asm { fmr KEPT, KEPT }
#endif
          }
          PORT_INTERP_MEMBER(i, PARTICLE->AGE);
          draw_quad_at(PARTICLE, PARTICLE->POSITION.x, PARTICLE->POSITION.y, PARTICLE->POSITION.z, PARTICLE->WIDTH / 2.0f, PARTICLE->HEIGHT / 2.0f);
        }
      }
      }
      break;
    case PARTICLE_PLACES_FACE: {
      s32 i;
      Cam80375590 *CAMERA = CameraGet();
      f32 ANGLE;
      // where the camera looks, as the actor sees it, and from that the turn around the y axis
      PSVECSubtract(&CAMERA->at, &CAMERA->pos, &LOOK);
      PSMTXTranspose(ACTOR, MATRIX);
      PSMTXMultVec(MATRIX, &LOOK, &LOOK);
      ANGLE = 0.0f;
      if (ANGLE != LOOK.x) {
        ANGLE = atan(LOOK.z / LOOK.x);
        if (LOOK.x < 0.0f) {
          ANGLE = QUARTER_TURN - ANGLE;
        } else {
          ANGLE = -ANGLE - QUARTER_TURN;
        }
      }
      PSMTXRotRad(PLACES_TURN, 'Y', ANGLE);
      for (i = 0; i < SYSTEM->COUNT; i++, PARTICLE++) {
        if (PARTICLE->a && 0.0f != PARTICLE->AGE) {
          if (LOADED == 0) {
            LOADED = load_turned_quad_matrices(SYSTEM, PARTICLE, i, ACTOR, TO_CAMERA, PLACES_TURN);
            SLOT = 0;
          }
          if (TEXTURE_MOVES) {
            load_texture_matrix(ANIMATION, TEXTURE, SYSTEM, PARTICLE, KEPT);
          }
          GXCacheCurrentMtx(lbl_8029DB10[SLOT]);
          PORT_INTERP_MEMBER(i, PARTICLE->AGE);
          draw_quad(PARTICLE, PARTICLE->WIDTH / 2.0f, PARTICLE->HEIGHT / 2.0f);
          LOADED--;
          SLOT++;
        }
      }
      break;
    }
    default: {
      s32 i;
      for (i = 0; i < SYSTEM->COUNT; i++, PARTICLE++) {
        if (PARTICLE->a && 0.0f != PARTICLE->AGE) {
          if (LOADED == 0) {
            LOADED = load_quad_matrices(SYSTEM, PARTICLE, i, ACTOR, TO_CAMERA);
            SLOT = 0;
          }
          GXCacheCurrentMtx(lbl_8029DB10[SLOT]);
          if (TEXTURE_MOVES) {
            load_texture_matrix(ANIMATION, TEXTURE, SYSTEM, PARTICLE, KEPT);
          }
          PORT_INTERP_MEMBER(i, PARTICLE->AGE);
          draw_quad(PARTICLE, PARTICLE->WIDTH / 2.0f, PARTICLE->HEIGHT / 2.0f);
          LOADED--;
          SLOT++;
        }
      }
      break;
    }
    }
  }
}

// draws the points of a system, with the texture of the material when it has one
PORT_C_ENTRY void ParticlesDrawPoints(ParticleSystem *SYSTEM, Particle *PARTICLES, Mat80068CB4 *MATERIAL, void *TEXTURES) {
  GXTexObj IMAGE;

  GXCacheCullMode(GX_CULL_NONE);
  GXClearVtxDesc();
  GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
  GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
  GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
  GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
#ifdef __MWERKS__
  if (MATERIAL->LAYERS) {
#else
  if (MATERIAL->LAYERS && PORT_PTR(TexInfo_80068804, MATERIAL->TEXTURES) != NULL) {
#endif
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    TexturesInitTexObj(TEXTURES, &IMAGE, PORT_PTR(TexInfo_80068804, MATERIAL->TEXTURES)->idx);
    GXLoadTexObj(&IMAGE, GX_TEXMAP0);
    GXCacheNumTexGens(1);
    GXCacheNumTevStages(1);
    GXCacheTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    GXCacheTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXCacheTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXEnableTexOffsets(GX_TEXCOORD0, 0, 1);
    {
    s32 i;
    Particle *PARTICLE;
    for (i = 0; i < SYSTEM->COUNT; i++) {
      PARTICLE = PARTICLES++;
      if (PARTICLE->a) {
        // in sixths of a pixel
        GXSetPointSize(6.0f * PARTICLE->WIDTH, GX_TO_ONE);
        PORT_INTERP_MEMBER(i, PARTICLE->AGE);
        GXBegin(GX_POINTS, GX_VTXFMT0, 1);
        GXPosition3f32(PARTICLE->POSITION.x, PARTICLE->POSITION.y, PARTICLE->POSITION.z);
        GXColor4u8(PARTICLE->r, PARTICLE->g, PARTICLE->b, PARTICLE->a);
        GXTexCoord2f32(K_0, K_0);
        GX_BATCH_END();
      }
    }
    }
  } else {
    GXCacheNumTexGens(0);
    GXCacheNumTevStages(1);
    GXCacheTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXCacheTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    {
    s32 i;
    Particle *PARTICLE;
    for (i = 0; i < SYSTEM->COUNT; i++) {
      PARTICLE = PARTICLES++;
      if (PARTICLE->a) {
        GXSetPointSize(6.0f * PARTICLE->WIDTH, GX_TO_ONE);
        PORT_INTERP_MEMBER(i, PARTICLE->AGE);
        GXBegin(GX_POINTS, GX_VTXFMT0, 1);
        GXPosition3f32(PARTICLE->POSITION.x, PARTICLE->POSITION.y, PARTICLE->POSITION.z);
        GXColor4u8(PARTICLE->r, PARTICLE->g, PARTICLE->b, PARTICLE->a);
        GX_BATCH_END();
      }
    }
    }
  }
}
#pragma pop

/* tu file ParticlesCopy */
#pragma push
static inline void copy_particle(Particle *TO, const Particle *FROM) {
      TO->POSITION = FROM->POSITION;
      *(Vec *)TO->VELOCITY = *(const Vec *)FROM->VELOCITY;
      TO->AGE = FROM->AGE;
      TO->WIDTH = FROM->WIDTH;
      TO->HEIGHT = FROM->HEIGHT;
      TO->ROTATION = FROM->ROTATION;
      TO->a = FROM->a;
      TO->r = FROM->r;
      TO->g = FROM->g;
      TO->b = FROM->b;
}
#pragma force_active on
// gives an actor the particles of another one as they are
void ParticlesCopy(GNode *SOURCE, GNode *DESTINATION) {
  Particles *FROM = (Particles *)SOURCE->PARTICLES;
  Particles *TO = (Particles *)DESTINATION->PARTICLES;
  ParticleFile *FILE_DATA;
  ParticleSystem *SYSTEM;
  s32 i;
  s32 j;

  if (FROM == NULL || TO == NULL) {
    return;
  }
  FILE_DATA = FROM->FILE;
  SYSTEM = FILE_DATA->SYSTEMS;
  for (i = 0; i < FILE_DATA->COUNT; i++, SYSTEM++) {
    for (j = 0; j < SYSTEM->COUNT; j++) {
      copy_particle(&TO->ROWS[i][j], &FROM->ROWS[i][j]);
    }
  }
}
#pragma pop

/* tu file ParticlesUpdate */
#pragma push
PORT_C_BEGIN
f32 ActorGetFrame(void *ACTOR);
PORT_C_END
extern void *jumptable_8029DB6C[11];
#ifdef __MWERKS__
// the literals above by their native names, for the assembly
extern const f32 lbl_80378BB4;
extern const f64 lbl_80378BC0;
extern const f64 lbl_80378BC8;
#endif

#pragma force_active on
// moves the particles on to the frame the actor is at. a particle that lives gets the values its tracks have at that frame and
// goes on by its velocity, one that doesn't stands at its start. when the time goes back, all start over. halfwords become
// floats with the scale in a graphics register (gqr5), which is why the original is assembly
#ifdef __MWERKS__
asm void ParticlesUpdate(register void *ACTOR) {
  nofralloc
  stwu r1, -0xf0(r1)
  mflr r0
  stw r0, 0xf4(r1)
  stfd f31, 0xe0(r1)
  psq_st f31, 0xe8(r1), 0, 0
  stfd f30, 0xd0(r1)
  psq_st f30, 0xd8(r1), 0, 0
  stfd f29, 0xc0(r1)
  psq_st f29, 0xc8(r1), 0, 0
  stfd f28, 0xb0(r1)
  psq_st f28, 0xb8(r1), 0, 0
  stfd f27, 0xa0(r1)
  psq_st f27, 0xa8(r1), 0, 0
  stfd f26, 0x90(r1)
  psq_st f26, 0x98(r1), 0, 0
  stfd f25, 0x80(r1)
  psq_st f25, 0x88(r1), 0, 0
  stmw r15, 0x3c(r1)
  mr r20, r3
  li r3, 0x4
  oris r3, r3, 0x4
  mtspr 914, r3
  li r3, 0x5
  oris r3, r3, 0x5
  mtspr 915, r3
  li r3, 0x6
  oris r3, r3, 0x6
  mtspr 916, r3
  li r3, 0x7
  oris r3, r3, 0x7
  mtspr 917, r3
  lwz r30, 0x54(r20)
  mr r3, r20
  bl ActorGetModel
  stw r3, 0x2c(r1)
  mr r3, r20
  bl ActorGetAnimation
  cmplwi r30, 0x0
  mr r15, r3
  beq L_8015223C
  mr r3, r20
  bl ActorGetFrame
  fmr f27, f1
  psq_st f27, 0x8(r1), 1, 5
  lfs f1, 0x30(r30)
  lfs f0, lbl_80378BD0
  fsubs f26, f27, f1
  stfs f27, 0x30(r30)
  lha r16, 0x8(r1)
  fcmpo cr0, f26, f0
  bge L_80151C04
  mr r3, r20
  bl ActorGetAnimation
  cmplwi r3, 0x0
  beq L_8015223C
  lwz r11, 0x54(r20)
  cmplwi r11, 0x0
  beq L_8015223C
  lwz r0, 0x14(r3)
  lis r6, 0x4330
  li r8, 0x0
  stw r6, 0x10(r1)
  xoris r0, r0, 0x8000
  lfd f5, lbl_80378BC0
  stw r0, 0x14(r1)
  mr r17, r8
  lfs f4, lbl_80378BB4
  lfd f0, 0x10(r1)
  lfs f2, lbl_80378BD0
  fsubs f3, f0, f5
  lfs f1, lbl_80378BE0
  lfs f0, lbl_80378BDC
  stfs f3, 0x30(r11)
  lwz r10, 0x34(r11)
  addi r9, r10, 0x8
  b L_80151BF4
L_80151B2C:
  li r7, 0x0
  mr r15, r7
  mr r16, r7
  b L_80151BDC
L_80151B3C:
  lwz r4, 0x20(r9)
  li r0, 0x0
  lwz r5, 0x38(r11)
  addi r7, r7, 0x1
  add r12, r4, r16
  stw r6, 0x10(r1)
  lha r4, 0x6(r12)
  addi r16, r16, 0xc
  lwzx r5, r17, r5
  xoris r4, r4, 0x8000
  stw r6, 0x18(r1)
  add r5, r5, r15
  addi r15, r15, 0x2c
  stw r4, 0x14(r1)
  lfd f3, 0x10(r1)
  stw r6, 0x20(r1)
  fsubs f3, f3, f5
  fmuls f3, f4, f3
  stfs f3, 0x0(r5)
  lha r4, 0x8(r12)
  xoris r4, r4, 0x8000
  stw r4, 0x1c(r1)
  lfd f3, 0x18(r1)
  fsubs f3, f3, f5
  fmuls f3, f4, f3
  stfs f3, 0x4(r5)
  lha r4, 0xa(r12)
  xoris r4, r4, 0x8000
  stw r4, 0x24(r1)
  lfd f3, 0x20(r1)
  fsubs f3, f3, f5
  fmuls f3, f4, f3
  stfs f3, 0x8(r5)
  stfs f2, 0xc(r5)
  stfs f2, 0x10(r5)
  stfs f2, 0x14(r5)
  stfs f1, 0x18(r5)
  stfs f0, 0x1c(r5)
  stfs f0, 0x20(r5)
  stb r0, 0x28(r5)
L_80151BDC:
  lhz r0, 0x1e(r9)
  cmpw r7, r0
  blt L_80151B3C
  addi r17, r17, 0x4
  addi r8, r8, 0x1
  addi r9, r9, 0x34
L_80151BF4:
  lhz r0, 0x6(r10)
  cmpw r8, r0
  blt L_80151B2C
  b L_8015223C
L_80151C04:
  lwz r0, 0x34(r30)
  lis r5, 0x7
  lis r6, 0x8081
  lfs f30, lbl_80378BB4
  mr r4, r0
  stw r0, 0x28(r1)
  subi r0, r6, 0x7f7f
  lfd f31, lbl_80378BC0
  stw r0, 0x30(r1)
  addi r29, r4, 0x8
  addi r19, r5, 0x7
  li r28, 0x0
  li r27, 0x0
  li r31, 0x0
  b L_8015222C
L_80151C40:
  lwz r5, 0x2c(r1)
  fmr f1, f27
  lha r4, 0xa(r29)
  mr r3, r15
  lwz r5, 0x34(r5)
  slwi r0, r4, 5
  lwz r25, 0x24(r29)
  add r6, r5, r0
  addi r5, r1, 0xc
  lbz r0, 0x8(r6)
  stb r0, 0xc(r1)
  lbz r0, 0x9(r6)
  stb r0, 0xd(r1)
  lbz r0, 0xa(r6)
  stb r0, 0xe(r1)
  lbz r0, 0xb(r6)
  stb r0, 0xf(r1)
  bl AnimGetMaterialAlpha
  fmr f1, f27
  lha r4, 0xa(r29)
  mr r3, r15
  addi r5, r1, 0xc
  bl AnimGetMaterialColor
  lbz r4, 0x8(r20)
  cmplwi r4, 0x80
  bge L_80151CB8
  lbz r0, 0xc(r1)
  mullw r0, r4, r0
  srawi r0, r0, 7
  stb r0, 0xc(r1)
L_80151CB8:
  lbz r4, 0x9(r20)
  cmplwi r4, 0x80
  bge L_80151CD4
  lbz r0, 0xd(r1)
  mullw r0, r4, r0
  srawi r0, r0, 7
  stb r0, 0xd(r1)
L_80151CD4:
  lbz r4, 0xa(r20)
  cmplwi r4, 0x80
  bge L_80151CF0
  lbz r0, 0xe(r1)
  mullw r0, r4, r0
  srawi r0, r0, 7
  stb r0, 0xe(r1)
L_80151CF0:
  lbz r4, 0xf(r1)
  lbz r0, 0xb(r20)
  mullw r4, r4, r0
  lwz r0, 0x30(r1)
  mulhw r0, r0, r4
  add r0, r0, r4
  srawi r0, r0, 7
  srwi r4, r0, 31
  add r0, r0, r4
  stb r0, 0xf(r1)
  lhz r0, 0x6(r29)
  clrlwi r5, r0, 29
  cmpwi r5, 0x3
  beq L_80151DCC
  bge L_80151D3C
  cmpwi r5, 0x1
  beq L_80151D48
  bge L_80151D74
  b L_80151DCC
L_80151D3C:
  cmpwi r5, 0x5
  bge L_80151DCC
  b L_80151DA0
L_80151D48:
  lha r4, 0xe(r29)
  lis r0, 0x4330
  stw r0, 0x20(r1)
  xoris r0, r4, 0x8000
  lfd f1, lbl_80378BC0
  stw r0, 0x24(r1)
  lfs f2, lbl_80378BB4
  lfd f0, 0x20(r1)
  fsubs f0, f0, f1
  fmuls f29, f2, f0
  b L_80151DD0
L_80151D74:
  lha r4, 0x12(r29)
  lis r0, 0x4330
  stw r0, 0x20(r1)
  xoris r0, r4, 0x8000
  lfd f1, lbl_80378BC0
  stw r0, 0x24(r1)
  lfs f2, lbl_80378BB4
  lfd f0, 0x20(r1)
  fsubs f0, f0, f1
  fmuls f29, f2, f0
  b L_80151DD0
L_80151DA0:
  lha r4, 0x16(r29)
  lis r0, 0x4330
  stw r0, 0x20(r1)
  xoris r0, r4, 0x8000
  lfd f1, lbl_80378BC0
  stw r0, 0x24(r1)
  lfs f2, lbl_80378BB4
  lfd f0, 0x20(r1)
  fsubs f0, f0, f1
  fmuls f29, f2, f0
  b L_80151DD0
L_80151DCC:
  lfs f29, lbl_80378BDC
L_80151DD0:
  cmpwi r5, 0x3
  beq L_80151E7C
  bge L_80151DEC
  cmpwi r5, 0x1
  beq L_80151DF8
  bge L_80151E24
  b L_80151E7C
L_80151DEC:
  cmpwi r5, 0x5
  bge L_80151E7C
  b L_80151E50
L_80151DF8:
  lha r4, 0xe(r29)
  lis r0, 0x4330
  stw r0, 0x20(r1)
  xoris r0, r4, 0x8000
  lfd f1, lbl_80378BC0
  stw r0, 0x24(r1)
  lfs f2, lbl_80378BB4
  lfd f0, 0x20(r1)
  fsubs f0, f0, f1
  fmuls f28, f2, f0
  b L_80151E80
L_80151E24:
  lha r4, 0x12(r29)
  lis r0, 0x4330
  stw r0, 0x20(r1)
  xoris r0, r4, 0x8000
  lfd f1, lbl_80378BC0
  stw r0, 0x24(r1)
  lfs f2, lbl_80378BB4
  lfd f0, 0x20(r1)
  fsubs f0, f0, f1
  fmuls f28, f2, f0
  b L_80151E80
L_80151E50:
  lha r4, 0x18(r29)
  lis r0, 0x4330
  stw r0, 0x20(r1)
  xoris r0, r4, 0x8000
  lfd f1, lbl_80378BC0
  stw r0, 0x24(r1)
  lfs f2, lbl_80378BB4
  lfd f0, 0x20(r1)
  fsubs f0, f0, f1
  fmuls f28, f2, f0
  b L_80151E80
L_80151E7C:
  lfs f28, lbl_80378BDC
L_80151E80:
  lha r4, 0x1a(r29)
  lis r0, 0x4330
  stw r0, 0x20(r1)
  li r18, 0x0
  xoris r0, r4, 0x8000
  li r26, 0x0
  stw r0, 0x24(r1)
  mr r17, r18
  lfd f0, 0x20(r1)
  fsubs f0, f0, f31
  fmuls f25, f30, f0
  b L_80152214
L_80151EB0:
  lhz r0, 0x0(r25)
  cmpw r0, r28
  addi r28, r28, 0x1
  beq L_80151ED8
  lis r5, lbl_80280B90@ha
  li r4, 0x145
  addi r5, r5, lbl_80280B90@l
  addi r3, r5, 0x27
  addi r5, r5, 0x35
  bl DebugStop
L_80151ED8:
  mtspr 917, r19
  lwz r4, 0x38(r30)
  lwz r0, 0x20(r29)
  lwzx r4, r31, r4
  add r5, r0, r17
  add r24, r4, r18
  psq_l f0, 0x2(r5), 1, 5
  psq_l f2, 0x4(r5), 1, 5
  fcmpo cr0, f27, f0
  blt L_80151F08
  fcmpo cr0, f27, f2
  ble L_80151F40
L_80151F08:
  lfs f0, lbl_80378BD0
  lis r4, 0x607
  li r0, 0x0
  stfs f0, 0x18(r24)
  addi r4, r4, 0x607
  stb r0, 0x28(r24)
  mtspr 917, r4
  psq_l f0, 0x6(r5), 1, 5
  stfs f0, 0x0(r24)
  psq_l f0, 0x8(r5), 1, 5
  stfs f0, 0x4(r24)
  psq_l f0, 0xa(r5), 1, 5
  stfs f0, 0x8(r24)
  b L_80152204
L_80151F40:
  fsubs f1, f27, f0
  stfs f29, 0x1c(r24)
  fsubs f0, f2, f0
  lis r0, 0x4330
  stfs f28, 0x20(r24)
  li r22, 0x0
  fdivs f1, f1, f0
  stw r0, 0x20(r1)
  lfs f3, lbl_80378BDC
  lfd f2, lbl_80378BC8
  lfs f0, lbl_80378BD0
  stfs f1, 0x18(r24)
  lbz r0, 0xf(r1)
  lfs f1, 0x18(r24)
  stw r0, 0x24(r1)
  fsubs f3, f3, f1
  lfd f1, 0x20(r1)
  fsubs f1, f1, f2
  fmuls f1, f3, f1
  fctiwz f1, f1
  stfd f1, 0x18(r1)
  lwz r0, 0x1c(r1)
  stb r0, 0x28(r24)
  lbz r0, 0xc(r1)
  stb r0, 0x29(r24)
  lbz r0, 0xd(r1)
  stb r0, 0x2a(r24)
  lbz r0, 0xe(r1)
  stb r0, 0x2b(r24)
  stfs f0, 0xc(r24)
  stfs f0, 0x10(r24)
  stfs f0, 0x14(r24)
  stfs f25, 0x24(r24)
  lhz r0, 0x4(r25)
  lwz r4, 0x28(r29)
  mulli r0, r0, 0xc
  add r23, r4, r0
  b L_801521C8
L_80151FD8:
  lbz r0, 0x2(r23)
  lwz r4, 0x8(r23)
  slwi r0, r0, 8
  lwz r5, 0x2c(r29)
  ori r6, r0, 0x7
  slwi r0, r4, 2
  rlwimi r6, r6, 16, 0, 15
  add r21, r5, r0
  mtspr 917, r6
  lhz r5, 0x6(r23)
  clrlslwi r0, r5, 16, 2
  add r4, r21, r0
  lha r0, -0x4(r4)
  cmpw r16, r0
  blt L_8015201C
  psq_l f2, -0x2(r4), 1, 5
  b L_80152094
L_8015201C:
  lha r0, 0x0(r21)
  cmpw r16, r0
  bge L_80152030
  psq_l f2, 0x2(r21), 1, 5
  b L_80152094
L_80152030:
  mr r3, r21
  mr r4, r16
  bl AnimFindKey
  slwi r0, r3, 2
  add r5, r21, r0
  psq_l f4, 0x2(r5), 1, 5
  psq_l f0, 0x6(r5), 1, 5
  lis r4, 0x7
  addi r0, r4, 0x7
  mtspr 917, r0
  psq_l f5, 0x0(r5), 1, 5
  psq_l f1, 0x4(r5), 1, 5
  xoris r4, r16, 0x8000
  lis r0, 0x4330
  stw r4, 0x24(r1)
  lfd f2, lbl_80378BC0
  fsubs f3, f0, f4
  stw r0, 0x20(r1)
  fsubs f0, f1, f5
  lfd f1, 0x20(r1)
  fsubs f1, f1, f2
  fsubs f1, f1, f5
  fmuls f1, f3, f1
  fdivs f0, f1, f0
  fadds f2, f4, f0
L_80152094:
  lhz r0, 0x0(r23)
  cmplwi r0, 0xa
  bgt L_801521C0
  lis r4, jumptable_8029DB6C@ha
  slwi r0, r0, 2
  addi r4, r4, jumptable_8029DB6C@l
  lwzx r0, r4, r0
  mtctr r0
  bctr
  stfs f2, 0xc(r24)
  b L_801521C0
  stfs f2, 0x10(r24)
  b L_801521C0
  stfs f2, 0x14(r24)
  b L_801521C0
  stfs f2, 0x1c(r24)
  stfs f2, 0x20(r24)
  b L_801521C0
  stfs f2, 0x1c(r24)
  b L_801521C0
  stfs f2, 0x20(r24)
  b L_801521C0
  lbz r4, 0xf(r1)
  lis r0, 0x4330
  stw r0, 0x20(r1)
  lfd f1, lbl_80378BC8
  stw r4, 0x24(r1)
  lfd f0, 0x20(r1)
  fsubs f0, f0, f1
  fmuls f0, f2, f0
  fctiwz f0, f0
  stfd f0, 0x18(r1)
  lwz r0, 0x1c(r1)
  stb r0, 0x28(r24)
  b L_801521C0
  lbz r4, 0xc(r1)
  lis r0, 0x4330
  stw r0, 0x20(r1)
  lfd f1, lbl_80378BC8
  stw r4, 0x24(r1)
  lfd f0, 0x20(r1)
  fsubs f0, f0, f1
  fmuls f0, f2, f0
  fctiwz f0, f0
  stfd f0, 0x18(r1)
  lwz r0, 0x1c(r1)
  stb r0, 0x29(r24)
  b L_801521C0
  lbz r4, 0xd(r1)
  lis r0, 0x4330
  stw r0, 0x20(r1)
  lfd f1, lbl_80378BC8
  stw r4, 0x24(r1)
  lfd f0, 0x20(r1)
  fsubs f0, f0, f1
  fmuls f0, f2, f0
  fctiwz f0, f0
  stfd f0, 0x18(r1)
  lwz r0, 0x1c(r1)
  stb r0, 0x2a(r24)
  b L_801521C0
  lbz r4, 0xe(r1)
  lis r0, 0x4330
  stw r0, 0x20(r1)
  lfd f1, lbl_80378BC8
  stw r4, 0x24(r1)
  lfd f0, 0x20(r1)
  fsubs f0, f0, f1
  fmuls f0, f2, f0
  fctiwz f0, f0
  stfd f0, 0x18(r1)
  lwz r0, 0x1c(r1)
  stb r0, 0x2b(r24)
  b L_801521C0
  stfs f2, 0x24(r24)
L_801521C0:
  addi r22, r22, 0x1
  addi r23, r23, 0xc
L_801521C8:
  lhz r0, 0x6(r25)
  cmpw r22, r0
  blt L_80151FD8
  lfs f1, 0xc(r24)
  lfs f0, 0x0(r24)
  fmadds f0, f1, f26, f0
  stfs f0, 0x0(r24)
  lfs f1, 0x10(r24)
  lfs f0, 0x4(r24)
  fmadds f0, f1, f26, f0
  stfs f0, 0x4(r24)
  lfs f1, 0x14(r24)
  lfs f0, 0x8(r24)
  fmadds f0, f1, f26, f0
  stfs f0, 0x8(r24)
L_80152204:
  addi r18, r18, 0x2c
  addi r17, r17, 0xc
  addi r26, r26, 0x1
  addi r25, r25, 0x8
L_80152214:
  lhz r0, 0x1e(r29)
  cmpw r26, r0
  blt L_80151EB0
  addi r31, r31, 0x4
  addi r27, r27, 0x1
  addi r29, r29, 0x34
L_8015222C:
  lwz r4, 0x28(r1)
  lhz r0, 0x6(r4)
  cmpw r27, r0
  blt L_80151C40
L_8015223C:
  psq_l f31, 0xe8(r1), 0, 0
  lfd f31, 0xe0(r1)
  psq_l f30, 0xd8(r1), 0, 0
  lfd f30, 0xd0(r1)
  psq_l f29, 0xc8(r1), 0, 0
  lfd f29, 0xc0(r1)
  psq_l f28, 0xb8(r1), 0, 0
  lfd f28, 0xb0(r1)
  psq_l f27, 0xa8(r1), 0, 0
  lfd f27, 0xa0(r1)
  psq_l f26, 0x98(r1), 0, 0
  lfd f26, 0x90(r1)
  psq_l f25, 0x88(r1), 0, 0
  lfd f25, 0x80(r1)
  lmw r15, 0x3c(r1)
  lwz r0, 0xf4(r1)
  mtlr r0
  addi r1, r1, 0xf0
  blr
}
#else
PORT_C_BEGIN
s32 DebugStop(void *FILE_NAME, void *LINE, void *MESSAGE);
PORT_C_END

// the scales as gqr5 takes them, for loads and stores alike: divided by 128, and by 64
#define SCALE_128 0x00070007
#define SCALE_64 0x06070607

static f32 fixed16(s16 VALUE) {
  return FROM_FILE * (f32)VALUE;
}

// the value of a track at a frame, on a line between two keys
static f32 sample16(ParticleKey *KEYS, s32 COUNT, s32 FRAME) {
  f32 RESULT;

  if (FRAME >= KEYS[COUNT - 1].KEY) {
    RESULT = port_psq_l1(&KEYS[COUNT - 1].VAL, 5);
  } else if (FRAME < KEYS[0].KEY) {
    RESULT = port_psq_l1(&KEYS[0].VAL, 5);
  } else {
    ParticleKey *KEY = &KEYS[AnimFindKey(KEYS, FRAME, COUNT)];
    f32 VALUE_0 = port_psq_l1(&KEY[0].VAL, 5);
    f32 VALUE_1 = port_psq_l1(&KEY[1].VAL, 5);
    f32 TIME_0;
    f32 TIME_1;

    port_gqr[5] = SCALE_128;
    TIME_0 = port_psq_l1(&KEY[0].KEY, 5);
    TIME_1 = port_psq_l1(&KEY[1].KEY, 5);
    RESULT = VALUE_0 + ((VALUE_1 - VALUE_0) * ((f32)FRAME - TIME_0)) / (TIME_1 - TIME_0);
  }
  return RESULT;
}

void ParticlesUpdate(GNode *ACTOR) {
  const Rgba8 *TINT = &ACTOR->col;
  Particles *PARTICLES = (Particles *)ACTOR->PARTICLES;
  Model8006CFD0 *MODEL = (Model8006CFD0 *)ActorGetModel(ACTOR);
  Anim8006387C *ANIMATION = (Anim8006387C *)ActorGetAnimation(ACTOR);
  u8 COLOR[4];
  f32 TIME;
  f32 PASSED;
  s32 FRAME;
  s32 i;
  s32 j;

  port_gqr[2] = 0x00040004;
  port_gqr[3] = 0x00050005;
  port_gqr[4] = 0x00060006;
  port_gqr[5] = SCALE_128;
  if (PARTICLES == NULL) {
    return;
  }
  TIME = ActorGetFrame(ACTOR);
  FRAME = (s16)port_psq_st1(TIME, 5);
  PASSED = TIME - PARTICLES->TIME;
  PARTICLES->TIME = TIME;
  if (PASSED >= 0.0f) {
    ParticleFile *FILE_DATA = PARTICLES->FILE;
    ParticleSystem *SYSTEM = FILE_DATA->SYSTEMS;
    s32 NEXT_INDEX = 0;

    for (i = 0; i < FILE_DATA->COUNT; i++, SYSTEM++) {
      s32 MATERIAL = SYSTEM->MATERIAL;
      const MatColor8006CFD0 *USUAL = &PORT_PTR(Mat80068CB4, MODEL->mats)[MATERIAL].COLOR;
      const ParticleTracks *OWN = PORT_PTR(ParticleTracks, SYSTEM->PARTICLE_TRACKS);
      u32 KIND;
      f32 WIDTH;
      f32 HEIGHT;
      f32 ROTATION;

      // the colour of the material at this frame, darkened by that of the actor
      COLOR[0] = USUAL->r;
      COLOR[1] = USUAL->g;
      COLOR[2] = USUAL->b;
      COLOR[3] = USUAL->a;
      AnimGetMaterialAlpha(ANIMATION, MATERIAL, TIME, COLOR);
      AnimGetMaterialColor(ANIMATION, MATERIAL, COLOR, TIME);
      if (TINT->r < 0x80) {
        COLOR[0] = (TINT->r * COLOR[0]) >> 7;
      }
      if (TINT->g < 0x80) {
        COLOR[1] = (TINT->g * COLOR[1]) >> 7;
      }
      if (TINT->b < 0x80) {
        COLOR[2] = (TINT->b * COLOR[2]) >> 7;
      }
      COLOR[3] = (COLOR[3] * TINT->a) / 255;
      KIND = SYSTEM->flags & PARTICLE_KIND;
      WIDTH = 1.0f;
      HEIGHT = 1.0f;
      if (KIND == PARTICLE_POINTS) {
        WIDTH = fixed16(SYSTEM->POINT_SIZE);
        HEIGHT = fixed16(SYSTEM->POINT_SIZE);
      } else if (KIND == PARTICLE_LINES) {
        WIDTH = fixed16(SYSTEM->LINE_LENGTH);
        HEIGHT = fixed16(SYSTEM->LINE_LENGTH);
      } else if (KIND == PARTICLE_QUADS) {
        WIDTH = fixed16(SYSTEM->WIDTH);
        HEIGHT = fixed16(SYSTEM->HEIGHT);
      }
      ROTATION = fixed16(SYSTEM->ROTATION);
      for (j = 0; j < SYSTEM->COUNT; j++, OWN++) {
        Particle *PARTICLE = &PARTICLES->ROWS[i][j];
        const ParticleStart *START = &PORT_PTR(ParticleStart, SYSTEM->STARTS)[j];
        f32 BORN;
        f32 DIES;

        if (OWN->INDEX != NEXT_INDEX++) {
          DebugStop("GParticle.cpp", (void *)0x145, "\203p\201[\203e\203B\203N\203\213\203A\203j\203\201\203C\203\223\203f\203b\203N\203X\202\252\210\331\217\355\202\305\202\267");
        }
        port_gqr[5] = SCALE_128;
        BORN = port_psq_l1(&START->BORN, 5);
        DIES = port_psq_l1(&START->DIES, 5);
        if (TIME >= BORN && TIME <= DIES) {
          const Rec8006393C *TRACK;
          s32 k;
          f32 AGE = (TIME - BORN) / (DIES - BORN);

          // without a track it fades away over its life
          PARTICLE->WIDTH = WIDTH;
          PARTICLE->HEIGHT = HEIGHT;
          PARTICLE->AGE = AGE;
          PARTICLE->a = (u8)(s32)((1.0f - AGE) * (f32)COLOR[3]);
          PARTICLE->r = COLOR[0];
          PARTICLE->g = COLOR[1];
          PARTICLE->b = COLOR[2];
          PARTICLE->VELOCITY[0] = 0.0f;
          PARTICLE->VELOCITY[1] = 0.0f;
          PARTICLE->VELOCITY[2] = 0.0f;
          PARTICLE->ROTATION = ROTATION;
          TRACK = &PORT_PTR(Rec8006393C, SYSTEM->TRACKS)[OWN->FIRST];
          for (k = 0; k < OWN->COUNT; k++, TRACK++) {
            u32 SCALE = ((u32)TRACK->shift << 8) | 7;
            ParticleKey *KEYS = &PORT_PTR(ParticleKey, SYSTEM->KEYS)[TRACK->key];
            f32 VALUE;

            port_gqr[5] = (SCALE << 16) | SCALE;
            VALUE = sample16(KEYS, TRACK->count, FRAME);
            switch (TRACK->ch) {
            case PARTICLE_VELOCITY_X: PARTICLE->VELOCITY[0] = VALUE; break;
            case PARTICLE_VELOCITY_Y: PARTICLE->VELOCITY[1] = VALUE; break;
            case PARTICLE_VELOCITY_Z: PARTICLE->VELOCITY[2] = VALUE; break;
            case PARTICLE_SIZE:
              PARTICLE->WIDTH = VALUE;
              PARTICLE->HEIGHT = VALUE;
              break;
            case PARTICLE_ALPHA: PARTICLE->a = (u8)(s32)(VALUE * (f32)COLOR[3]); break;
            case PARTICLE_RED: PARTICLE->r = (u8)(s32)(VALUE * (f32)COLOR[0]); break;
            case PARTICLE_GREEN: PARTICLE->g = (u8)(s32)(VALUE * (f32)COLOR[1]); break;
            case PARTICLE_BLUE: PARTICLE->b = (u8)(s32)(VALUE * (f32)COLOR[2]); break;
            case PARTICLE_WIDTH: PARTICLE->WIDTH = VALUE; break;
            case PARTICLE_HEIGHT: PARTICLE->HEIGHT = VALUE; break;
            case PARTICLE_ROTATION: PARTICLE->ROTATION = VALUE; break;
            default: break;
            }
          }
          PARTICLE->POSITION.x = port_fmaf(PARTICLE->VELOCITY[0], PASSED, PARTICLE->POSITION.x);
          PARTICLE->POSITION.y = port_fmaf(PARTICLE->VELOCITY[1], PASSED, PARTICLE->POSITION.y);
          PARTICLE->POSITION.z = port_fmaf(PARTICLE->VELOCITY[2], PASSED, PARTICLE->POSITION.z);
        } else {
          PARTICLE->AGE = 0.0f;
          PARTICLE->a = 0;
          port_gqr[5] = SCALE_64;
          PARTICLE->POSITION.x = port_psq_l1(&START->x, 5);
          PARTICLE->POSITION.y = port_psq_l1(&START->y, 5);
          PARTICLE->POSITION.z = port_psq_l1(&START->z, 5);
        }
      }
    }
  } else {
    Anim8006387C *AGAIN = (Anim8006387C *)ActorGetAnimation(ACTOR);
    Particles *RESET;
    ParticleFile *FILE_DATA;
    ParticleSystem *SYSTEM;

    if (AGAIN == NULL) {
      return;
    }
    RESET = (Particles *)ACTOR->PARTICLES;
    if (RESET == NULL) {
      return;
    }
    RESET->TIME = (f32)AGAIN->FIRST_FRAME;
    FILE_DATA = RESET->FILE;
    SYSTEM = FILE_DATA->SYSTEMS;
    for (i = 0; i < FILE_DATA->COUNT; i++, SYSTEM++) {
      for (j = 0; j < SYSTEM->COUNT; j++) {
        Particle *PARTICLE = &RESET->ROWS[i][j];
        ParticleStart *START = PORT_PTR(ParticleStart, SYSTEM->STARTS) + j;

        PARTICLE->POSITION.x = fixed16(START->x);
        PARTICLE->POSITION.y = fixed16(START->y);
        PARTICLE->POSITION.z = fixed16(START->z);
        PARTICLE->VELOCITY[0] = 0.0f;
        PARTICLE->VELOCITY[1] = 0.0f;
        PARTICLE->VELOCITY[2] = 0.0f;
        PARTICLE->AGE = -1.0f;
        PARTICLE->WIDTH = 1.0f;
        PARTICLE->HEIGHT = 1.0f;
        PARTICLE->a = 0;
      }
    }
  }
}
#endif
#pragma pop

/* tu file ParticlesFree */
#pragma push
#pragma use_lmw_stmw on

#pragma force_active on
// frees the particles of an actor
#ifdef __MWERKS__
void ParticlesFree(GNode *NODE) {
  Particles *PARTICLES = (Particles *)NODE->PARTICLES;
  if (PARTICLES != NULL) {
    ParticleFile *FILE_DATA = PARTICLES->FILE;
    if (PARTICLES->ROWS != NULL) {
      s32 i;
      for (i = 0; i < FILE_DATA->COUNT; i++) {
        ArenaFree((u8 *)PARTICLES->ROWS[i]);
        PARTICLES->ROWS[i] = NULL;
        PARTICLES->ROWS[i] = NULL;
      }
      ArenaFree((u8 *)PARTICLES->ROWS);
      PARTICLES->ROWS = NULL;
      PARTICLES->ROWS = NULL;
    }
    ArenaFree((u8 *)NODE->PARTICLES);
    NODE->PARTICLES = NULL;
    NODE->PARTICLES = NULL;
    NODE->PARTICLES = NULL;
  }
}
#else
void ParticlesFree(GNode *NODE) {
  Particles *PARTICLES = (Particles *)NODE->PARTICLES;
  if (PARTICLES != NULL) {
    if (PARTICLES->ROWS != NULL) {
      for (s32 i = 0; i < PARTICLES->FILE->COUNT; i++) {
        ArenaFree((u8 *)PARTICLES->ROWS[i]);
      }
      ArenaFree((u8 *)PARTICLES->ROWS);
    }
    ArenaFree((u8 *)PARTICLES);
    NODE->PARTICLES = NULL;
  }
}
#endif
#pragma pop

/* tu file ParticlesCreate */
#pragma push
#pragma use_lmw_stmw on
#pragma opt_loop_invariants off

// turns the offsets of the file into addresses, once
#ifdef __MWERKS__
static inline void fix_pointers(ParticleFile *FILE_DATA, u8 *BASE) {
    ParticleSystem *SYSTEM;
    s32 i;
    if (!(FILE_DATA->flags & PARTICLE_FILE_FIXED)) {
        SYSTEM = FILE_DATA->SYSTEMS;
        for (i = 0; i < FILE_DATA->COUNT; i++, SYSTEM++) {
            if (SYSTEM->NAME != NULL) SYSTEM->NAME += (u32)BASE;
            if (SYSTEM->STARTS != NULL) SYSTEM->STARTS = (ParticleStart *)((u8 *)SYSTEM->STARTS + (u32)BASE);
            if (SYSTEM->PARTICLE_TRACKS != NULL) SYSTEM->PARTICLE_TRACKS = (ParticleTracks *)((u8 *)SYSTEM->PARTICLE_TRACKS + (u32)BASE);
            if (SYSTEM->TRACKS != NULL) SYSTEM->TRACKS = (Rec8006393C *)((u8 *)SYSTEM->TRACKS + (u32)BASE);
            if (SYSTEM->KEYS != NULL) SYSTEM->KEYS = (ParticleKey *)((u8 *)SYSTEM->KEYS + (u32)BASE);
        }
        FILE_DATA->flags |= PARTICLE_FILE_FIXED;
    }
}
#else
// AnimFixPointers already swapped the records to host order, this adds the file's game address to the offsets
static inline void fix_pointers(ParticleFile *FILE_DATA, u8 *BASE) {
    ParticleSystem *SYSTEM;
    s32 i;
    u32 ADDRESS = port_addr32(BASE);
    if (!(FILE_DATA->flags & PARTICLE_FILE_FIXED)) {
        SYSTEM = FILE_DATA->SYSTEMS;
        for (i = 0; i < FILE_DATA->COUNT; i++, SYSTEM++) {
            if (PORT_P32_WORD(SYSTEM->NAME) != 0) PORT_P32_WORD(SYSTEM->NAME) += ADDRESS;
            if (PORT_P32_WORD(SYSTEM->STARTS) != 0) PORT_P32_WORD(SYSTEM->STARTS) += ADDRESS;
            if (PORT_P32_WORD(SYSTEM->PARTICLE_TRACKS) != 0) PORT_P32_WORD(SYSTEM->PARTICLE_TRACKS) += ADDRESS;
            if (PORT_P32_WORD(SYSTEM->TRACKS) != 0) PORT_P32_WORD(SYSTEM->TRACKS) += ADDRESS;
            if (PORT_P32_WORD(SYSTEM->KEYS) != 0) PORT_P32_WORD(SYSTEM->KEYS) += ADDRESS;
        }
        FILE_DATA->flags |= PARTICLE_FILE_FIXED;
    }
}
#endif

// all particles at their starts, none of them alive
static inline void reset_particles(GNode *NODE) {
    u8 *ANIMATION;
    u32 ROW_OFFSET;
    u32 START_OFFSET;
    u32 PARTICLE_OFFSET;
    ParticleStart *START;
    Particle *PARTICLE;
    Particles *PARTICLES;
    ParticleFile *FILE_DATA;
    ParticleSystem *SYSTEM;
    s32 i;
    s32 j;
    ANIMATION = (u8 *)ActorGetAnimation(NODE);
    if (ANIMATION != NULL) {
        PARTICLES = (Particles *)NODE->PARTICLES;
        if (PARTICLES != NULL) {
            PARTICLES->TIME = ((const Anim8006387C *)ANIMATION)->FIRST_FRAME;
            FILE_DATA = PARTICLES->FILE;
            SYSTEM = FILE_DATA->SYSTEMS;
            for (i = 0, ROW_OFFSET = 0; i < FILE_DATA->COUNT; ROW_OFFSET += sizeof(Particle *), i++, SYSTEM++) {
                for (j = 0, PARTICLE_OFFSET = 0, START_OFFSET = 0; j < SYSTEM->COUNT; j++, START_OFFSET += sizeof(ParticleStart), PARTICLE_OFFSET += sizeof(Particle)) {
                    START = (ParticleStart *)((u8 *)PORT_PTR(ParticleStart, SYSTEM->STARTS) + START_OFFSET);
                    PARTICLE = (Particle *)((u8 *)*(Particle **)(ROW_OFFSET + (uptr)PARTICLES->ROWS) + PARTICLE_OFFSET);
                    PARTICLE->POSITION.x = FROM_FILE * START->x;
                    PARTICLE->POSITION.y = FROM_FILE * START->y;
                    PARTICLE->POSITION.z = FROM_FILE * START->z;
                    PARTICLE->VELOCITY[0] = 0.0f;
                    PARTICLE->VELOCITY[1] = 0.0f;
                    PARTICLE->VELOCITY[2] = 0.0f;
                    PARTICLE->AGE = -1.0f;
                    PARTICLE->WIDTH = 1.0f;
                    PARTICLE->HEIGHT = 1.0f;
                    PARTICLE->a = 0;
                }
            }
        }
    }
}

// the allocation file name, the empty string at the end of the unit's pool
#ifdef __MWERKS__
#define ALLOC_FILE ((char *)&lbl_80280B90[0x5E])
#else
#define ALLOC_FILE ""
#endif

// the locals of the caller are pointers here, the original's registers come from that
static inline void make_particles(GNode *NODE, ParticleFile *FILE_DATA, s32 *INDEX, Particles **PARTICLES, ParticleSystem **SYSTEM) {
    u32 ROW_OFFSET;
    NODE->PARTICLES = ArenaAlloc(sizeof(Particles), ALLOC_FILE, 0);
    (*SYSTEM) = FILE_DATA->SYSTEMS;
    (*PARTICLES) = (Particles *)NODE->PARTICLES;
    (*PARTICLES)->ROWS = (Particle **)ArenaAlloc(FILE_DATA->COUNT * sizeof(Particle *), ALLOC_FILE, 0);
    for (ROW_OFFSET = 0, (*INDEX) = 0; (*INDEX) < FILE_DATA->COUNT; ROW_OFFSET += sizeof(Particle *), (*INDEX)++, (*SYSTEM)++) {
        if ((*SYSTEM)->COUNT == 0) {
            *(Particle **)((u8 *)(*PARTICLES)->ROWS + ROW_OFFSET) = NULL;
        } else {
            *(Particle **)((u8 *)(*PARTICLES)->ROWS + ROW_OFFSET) = (Particle *)ArenaAlloc((*SYSTEM)->COUNT * sizeof(Particle), ALLOC_FILE, 0);
        }
    }
    (*PARTICLES)->FILE = FILE_DATA;
    PSMTXIdentity((*PARTICLES)->mtx);
    reset_particles(NODE);
}

#pragma force_active on
// gives an actor its particles, when its animation has some
void ParticlesCreate(GNode *NODE) {
    Particles *PARTICLES;
    ParticleSystem *SYSTEM;
    s32 INDEX;
    u8 *ANIMATION;
    ParticleFile *FILE_DATA;

    ANIMATION = (u8 *)ActorGetAnimation(NODE);
    if (ANIMATION != NULL && PORT_PTR(Hdr_80061930, ((Anim8006387C *)ANIMATION)->MATERIALS) != NULL) {
        FILE_DATA = PORT_PTR(ParticleFile, PORT_PTR(Hdr_80061930, ((Anim8006387C *)ANIMATION)->MATERIALS)->part);
        if (FILE_DATA != NULL && FILE_DATA->magic == PARTICLE_MAGIC) {
            fix_pointers(FILE_DATA, ANIMATION);
            if (FILE_DATA->COUNT != 0) {
                make_particles(NODE, FILE_DATA, &INDEX, &PARTICLES, &SYSTEM);
            }
        }
    }
}
#pragma pop

#pragma push
#pragma force_active on
// where ParticlesUpdate goes for each ParticleChannel
// rule: bytes begin the jump table holds code addresses inside ParticlesUpdate
PORT_SECTION(".data") void *jumptable_8029DB6C[11] = {
  (void *)((char *)&ParticlesUpdate + 0x6BC),
  (void *)((char *)&ParticlesUpdate + 0x6C4),
  (void *)((char *)&ParticlesUpdate + 0x6CC),
  (void *)((char *)&ParticlesUpdate + 0x6D4),
  (void *)((char *)&ParticlesUpdate + 0x6F0),
  (void *)((char *)&ParticlesUpdate + 0x724),
  (void *)((char *)&ParticlesUpdate + 0x758),
  (void *)((char *)&ParticlesUpdate + 0x78C),
  (void *)((char *)&ParticlesUpdate + 0x6E0),
  (void *)((char *)&ParticlesUpdate + 0x6E8),
  (void *)((char *)&ParticlesUpdate + 0x7C0)
};
// rule: bytes end
#pragma pop
