#include "m2c/m2c_prelude.h"
#include "game/gfx/camera_record.h"
#include "game/model/node.h"
#include "game/model/shape_current.h"
#include "game/gfx/fog_and_lights.h"
#include "game/gx_ids.h"
#include "game/mtx.h"
#include "game/vec3.h"

#include "game/proto/GActor.h"
#include "game/proto/GShape.h"
#include "game/proto/GMaterial.h"
#include "game/proto/gx_cache.h"
#include "game/proto/GCamera.h"
#include "game/proto/debug_functions.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/model_functions.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off

#pragma push
#pragma force_active on
// the matrices of the graphics chip that a mesh can use, by their addresses there
#define SHAPE_MATRICES 10
PORT_SECTION(".data") s16 lbl_8028FE60[SHAPE_MATRICES] = {0, 3, 6, 9, 12, 15, 18, 21, 24, 27};
#pragma pop

#ifdef PORT_GAME_SDK
typedef struct {
  s32 attr;
  s32 type;
} GXVtxDescList;
typedef struct {
  s32 attr;
  s32 cnt;
  s32 type;
  u8 frac;
} GXVtxAttrFmtList;

void C_QUATMtx(void *q, Mtx m);
void GXCallDisplayList(void *dl, u32 size);
void GXClearVtxDesc(void);
void GXLoadNrmMtxImm(Mtx m, u32 id);
void GXLoadPosMtxImm(Mtx m, u32 id);
void GXSetArray(s32 attr, void *base, u8 stride);
void GXSetVtxAttrFmtv(s32 vtxfmt, const GXVtxAttrFmtList *list);
void GXSetVtxDescv(const GXVtxDescList *list);
void PSMTXConcat(Mtx a, Mtx b, Mtx ab);
void PSMTXCopy(const void *src, Mtx dst);
void PSMTXIdentity(Mtx m);
void PSMTXInvXpose(const Mtx src, Mtx inv);
void PSMTXMultVec(const Mtx m, const Vec *src, Vec *dst);
void PSMTXRotAxisRad(Mtx m, Vec *axis, f32 rad);
void PSMTXRotRad(Mtx m, s8 axis, f32 rad);
void PSMTXScale(Mtx m, f32 x, f32 y, f32 z);
void PSMTXTrans(Mtx m, f32 x, f32 y, f32 z);
void PSMTXTranspose(const Mtx src, Mtx xpose);
void PSVECCrossProduct(const Vec *a, const Vec *b, Vec *axb);
f32 PSVECDotProduct(const Vec *a, const Vec *b);
void PSVECNormalize(const Vec *src, Vec *unit);
void PSVECSubtract(const Vec *a, const Vec *b, Vec *a_b);
double acos(double);
double atan(double);
#endif

typedef struct Axes { Vec AXIS[3]; } Axes;
// the axes z, x and y
const Axes lbl_80274648 = {{{0.0f, 0.0f, 1.0f}, {1.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}}};

// the numbers of this file, each named by its value
extern const f32 lbl_803775A8;
extern const f32 lbl_803775AC;
extern const f32 lbl_803775B0;
extern const f32 lbl_803775B4;
extern const f32 lbl_803775B8;
extern const f32 lbl_803775BC;
#define K_DEGREE lbl_803775A8
#define K_0 lbl_803775AC
#define K_0_99 lbl_803775B0
#define K_MINUS_0_99 lbl_803775B4
#define K_PI lbl_803775B8
#define K_PI_2 lbl_803775BC

// the functions stand in the order of the original source, the compiler puts them out backwards
// tu reverse
// tu pragma defer_codegen on
#pragma defer_codegen on

void ShapeSetVertexFormat(u32 FORMAT, u8 POSITION_BITS, u8 NORMAL_BITS, u8 TEXTURE_BITS, u8 IS_SKINNED);
void ShapeLoadMatrices(Mesh803755A4 *MESH, GNode *NODE, Mtx *MATRICES);
void ShapeLoadStitching(Mesh803755A4 *MESH, GNode *NODE, Mtx *MATRICES);

/* tu file ShapeListDraw */
#pragma push
#pragma use_lmw_stmw on

#ifdef PORT_GAME_SDK
static inline void OSInitFastCast(void) {
#ifdef __MWERKS__
  asm {
    li r3, 4
    oris r3, r3, 4
    mtspr GQR2, r3
    li r3, 5
    oris r3, r3, 5
    mtspr GQR3, r3
    li r3, 6
    oris r3, r3, 6
    mtspr GQR4, r3
    li r3, 7
    oris r3, r3, 7
    mtspr GQR5, r3
  }
#else
  port_gqr[2] = 0x00040004;
  port_gqr[3] = 0x00050005;
  port_gqr[4] = 0x00060006;
  port_gqr[5] = 0x00070007;
#endif
}
#else
#include "game/port_fastcast.h"
#endif

#pragma force_active on
// draws the meshes of an actor that belong to a pass
void ShapeListDraw(Obj803755A0 *NODE, s32 PASS) {
  void *SHAPE;
  Model8006CFD0 *MODEL;
  void *ANIMATION;
  void *MATRICES;
  Mesh803755A4 *MESH;
  u32 LAST_FORMAT;
  u8 SHOWS;
  u32 FORMAT;
  Mesh803755A4 *OTHER;
  u8 HAS_CHANGED;

  MODEL = ActorGetModel(NODE);
  ANIMATION = ActorGetAnimation(NODE);
  SHAPE = ActorGetShape(NODE);
  MATRICES = ActorGetMatrices(NODE);
  LAST_FORMAT = -1;
#ifdef PORT_AURORA
  GXSETARRAY(GX_VA_CLR0, PORT_PTR(u8, MODEL->clr), MODEL->nclr * 4, 4, false);
  GXSETARRAY(GX_VA_CLR1, PORT_PTR(u8, MODEL->clr), MODEL->nclr * 4, 4, false);
  GXSETARRAY(GX_VA_TEX0, PORT_PTR(u8, MODEL->uv), MODEL->nuv * 4, 4, false);
  GXSETARRAY(GX_VA_TEX1, PORT_PTR(u8, MODEL->uv), MODEL->nuv * 4, 4, false);
#else
  GXSetArray(GX_VA_CLR0, PORT_PTR(u8, MODEL->clr), 4);
  GXSetArray(GX_VA_CLR1, PORT_PTR(u8, MODEL->clr), 4);
  GXSetArray(GX_VA_TEX0, PORT_PTR(u8, MODEL->uv), 4);
  GXSetArray(GX_VA_TEX1, PORT_PTR(u8, MODEL->uv), 4);
#endif
  OSInitFastCast();
  switch (PASS) {
  case PASS_OPAQUE:
    MESH = PORT_PTR(Mesh803755A4, MODEL->lists[PASS_OPAQUE]);
    break;
  case PASS_CUTOUT:
    MESH = PORT_PTR(Mesh803755A4, MODEL->lists[PASS_CUTOUT]);
    break;
  case PASS_TRANSLUCENT:
    MESH = PORT_PTR(Mesh803755A4, MODEL->lists[PASS_TRANSLUCENT]);
    break;
  default:
    DebugStop("GShape.c", (void *)0x162, "GShapeListDraw():\203\214\203\223\203_\203\212\203\223\203O\202\314\203O\203\213\201[\203v\216w\222\350\202\252\210\331\217\355\202\305\202\267");
    break;
  }
  SHOWS = 1;
  ActorBeginPass(NODE, PASS);
  // no mesh has its matrix in the graphics chip yet
  for (OTHER = MESH; OTHER != NULL; OTHER = PORT_PTR(Mesh803755A4, OTHER->next)) {
    OTHER->MATRIX = -1;
  }
  for (; MESH != NULL; MESH = PORT_PTR(Mesh803755A4, MESH->next)) {
    if (MESH->flags & MESH_HIDDEN) {
      continue;
    }
    if ((NODE->flags & NODE_MARKED_MESHES_ONLY) && !(MESH->flags & MESH_MARKED)) {
      continue;
    }
    if (MESH->flags & MESH_STITCHED) {
      ShapeLoadStitching(MESH, NODE, MATRICES);
      GXCacheForgetMatrix();
    } else {
      if (MESH->MATRIX < 0) {
        ShapeLoadMatrices(MESH, NODE, MATRICES);
      }
      GXCacheCurrentMtx(MESH->MATRIX);
    }
    if (MESH->flags & MESH_CHANGES_CHIP) {
      if (MESH->flags & MESH_ADDS_LIGHT) {
        GXCacheBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_CLEAR);
      }
      if (MESH->flags & MESH_DARKENS) {
        GXCacheBlendMode(GX_BM_SUBTRACT, GX_BL_ZERO, GX_BL_ZERO, GX_LO_CLEAR);
      }
      if (MESH->flags & MESH_IN_FRONT) {
        GXCacheZMode(0, GX_LEQUAL, 0);
      }
      if (MESH->flags & MESH_NO_FOG) {
        FogApply(FOG_NONE);
      }
    }
    lbl_803755A0 = NODE;
    lbl_803755A4 = MESH;
    FORMAT = MESH->FORMAT & 0x0FFFFFFF;
    if (LAST_FORMAT != FORMAT) {
      LAST_FORMAT = FORMAT;
      if (MESH->flags & MESH_SKINNED) {
        ShapeSetVertexFormat(FORMAT, PORT_PTR(SkinHdr8006D534, MODEL->skin)->frac, 0, MODEL->uvFrac, 1);
#ifdef PORT_AURORA
        const SkinVertex8006D534 *VERTICES = (const SkinVertex8006D534 *)ActorGetSkinVertices(NODE);
        const s16 COUNT = PORT_PTR(SkinHdr8006D534, MODEL->skin)->nverts;
        if (VERTICES != NULL && COUNT > 0) {
          GXSETARRAY(GX_VA_POS, VERTICES, COUNT * 12, 12, false);
          GXSETARRAY((FORMAT & VERTEX_NORMAL_MAP) ? GX_VA_NBT : GX_VA_NRM, VERTICES->NRM, COUNT * 12 - 6, 12, false);
        }
#else
        GXSetArray(GX_VA_POS, ActorGetSkinVertices(NODE), sizeof(SkinVertex8006D534));
        if (FORMAT & VERTEX_NORMAL_MAP) {
          GXSetArray(GX_VA_NBT, ((SkinVertex8006D534 *)ActorGetSkinVertices(NODE))->NRM, sizeof(SkinVertex8006D534));
        } else {
          GXSetArray(GX_VA_NRM, ((SkinVertex8006D534 *)ActorGetSkinVertices(NODE))->NRM, sizeof(SkinVertex8006D534));
        }
#endif
      } else {
        ShapeSetVertexFormat(FORMAT, MODEL->posFrac, MODEL->nrmFrac, MODEL->uvFrac, 0);
#ifdef PORT_AURORA
        const void *POSITIONS = SHAPE ? ActorGetShapePositions(NODE) : PORT_PTR(u8, MODEL->pos);
        const void *NORMALS = SHAPE ? ActorGetShapeNormals(NODE) : PORT_PTR(u8, MODEL->nrm);
        GXSETARRAY(GX_VA_POS, POSITIONS, MODEL->npos * 6, 6, false);
        GXSETARRAY((FORMAT & VERTEX_NORMAL_MAP) ? GX_VA_NBT : GX_VA_NRM, NORMALS, MODEL->nnrm * 3, 3, false);
#else
        if (SHAPE == NULL) {
          GXSetArray(GX_VA_POS, PORT_PTR(u8, MODEL->pos), 6);
          if (FORMAT & VERTEX_NORMAL_MAP) {
            GXSetArray(GX_VA_NBT, PORT_PTR(u8, MODEL->nrm), 3);
          } else {
            GXSetArray(GX_VA_NRM, PORT_PTR(u8, MODEL->nrm), 3);
          }
        } else {
          void *POSITIONS = ActorGetShapePositions(NODE);
          void *NORMALS = ActorGetShapeNormals(NODE);
          GXSetArray(GX_VA_POS, POSITIONS, 6);
          if (FORMAT & VERTEX_NORMAL_MAP) {
            GXSetArray(GX_VA_NBT, NORMALS, 3);
          } else {
            GXSetArray(GX_VA_NRM, NORMALS, 3);
          }
        }
#endif
      }
    }
    if ((NODE->flags & NODE_SETS_EVERY_MATERIAL) || !(MESH->flags & MESH_SAME_MATERIAL)) {
      SHOWS = MaterialApply((u32 *)NODE, ANIMATION, MESH, &PORT_PTR(Mat80068CB4, MODEL->mats)[MESH->MATERIAL]);
    }
    if (SHOWS) {
      GXCallDisplayList(PORT_PTR(void, MESH->dl), MESH->dlSize);
    }
    if (!(MESH->flags & MESH_CHANGES_CHIP)) {
      HAS_CHANGED = 0;
    } else {
      CameraSetPass(PASS_CURRENT);
      HAS_CHANGED = 1;
    }
    if (HAS_CHANGED) {
      ActorBeginPass(NODE, PASS);
    }
    ChipEndIndirect();
  }
  if (NODE->flags & NODE_CHANGES_CHIP) {
    if (NODE->flags & NODE_HAS_CALLBACK) {
      NODE->RENDER_CALLBACK(NODE, 1);
    }
    CameraSetPass(PASS_CURRENT);
  }
}
#pragma pop

/* tu file MatrixTakeTurnOut */
#pragma push
static inline void stay_in_place(Mtx MATRIX) {
  f32 ZERO = K_0;
  MATRIX[0][3] = ZERO;
  MATRIX[1][3] = ZERO;
  MATRIX[2][3] = ZERO;
}

// the turn that brings each axis back to where it points without a turn
static inline void turn_back(Mtx MATRIX, Mtx RESULT) {
  Mtx LEFT;
  Mtx TURN;
  Axes AXES;
  Vec *AXIS;
  s32 i;

  PSMTXCopy(MATRIX, LEFT);
  stay_in_place(LEFT);
  PSMTXIdentity(RESULT);
  AXES = lbl_80274648;
  for (i = 0; i < 3; i++) {
    Vec POINTS;
    AXIS = &AXES.AXIS[i];
    PSMTXMultVec(LEFT, AXIS, &POINTS);
    if (K_0 != POINTS.z * POINTS.z + (POINTS.x * POINTS.x + POINTS.y * POINTS.y)) {
      f32 COSINE;
      PSVECNormalize(&POINTS, &POINTS);
      COSINE = PSVECDotProduct(AXIS, &POINTS);
      if (!(COSINE >= K_0_99)) {
        if (COSINE <= K_MINUS_0_99) {
          PSMTXRotRad(TURN, i + 'x', K_PI);
        } else {
          Vec ACROSS;
          PSVECCrossProduct(AXIS, &POINTS, &ACROSS);
          if (K_0 == ACROSS.z * ACROSS.z + (ACROSS.x * ACROSS.x + ACROSS.y * ACROSS.y)) {
            PSMTXIdentity(TURN);
          } else {
            PSVECNormalize(&ACROSS, &ACROSS);
            PSMTXRotAxisRad(TURN, &ACROSS, -(f32)acos(COSINE));
          }
        }
        PSMTXConcat(TURN, RESULT, RESULT);
        PSMTXConcat(TURN, LEFT, LEFT);
      }
    }
  }
}

// takes the turn out of a matrix and leaves its size
static inline void take_turn_out(const Mtx FROM, Mtx TO) {
  Mtx MATRIX;
  Mtx TURN;

  PSMTXCopy(FROM, MATRIX);
  stay_in_place(MATRIX);
  turn_back(MATRIX, TURN);
  PSMTXConcat(TURN, MATRIX, TO);
}

#pragma force_active on
void MatrixTakeTurnOut(const Mtx FROM, Mtx TO) {
  take_turn_out(FROM, TO);
}
#pragma pop

/* tu file ShapeLoadStitching */
#pragma push
#pragma use_lmw_stmw on

// GPoseGetMtx() of GUtil.h: the matrix of where an actor stands, from its position, angles and size or from what else its pose is
// with mwcc the caller works out where its pose begins, once for all of its meshes
#ifdef __MWERKS__
static inline void pose_matrix(const GNode *NODE, const f32 *POSE, Mtx MATRIX) {
#else
PORT_C_ENTRY void port_gnode_pose_matrix(const GNode *NODE, Mtx MATRIX) {
#endif
  Mtx SIZE;
  Mtx MOVE;
  Mtx FIRST;
  Mtx SECOND;
  Mtx THIRD;

  switch (NODE->ORDER) {
  case POSE_XYZ:
    PSMTXRotRad(FIRST, 'X', K_DEGREE * NODE->TRS.R[0]);
    PSMTXRotRad(SECOND, 'Y', K_DEGREE * NODE->TRS.R[1]);
    PSMTXRotRad(THIRD, 'Z', K_DEGREE * NODE->TRS.R[2]);
    break;
  case POSE_YZX:
    PSMTXRotRad(FIRST, 'Y', K_DEGREE * NODE->TRS.R[1]);
    PSMTXRotRad(SECOND, 'Z', K_DEGREE * NODE->TRS.R[2]);
    PSMTXRotRad(THIRD, 'X', K_DEGREE * NODE->TRS.R[0]);
    break;
  case POSE_ZXY:
    PSMTXRotRad(FIRST, 'Z', K_DEGREE * NODE->TRS.R[2]);
    PSMTXRotRad(SECOND, 'X', K_DEGREE * NODE->TRS.R[0]);
    PSMTXRotRad(THIRD, 'Y', K_DEGREE * NODE->TRS.R[1]);
    break;
  case POSE_XZY:
    PSMTXRotRad(FIRST, 'X', K_DEGREE * NODE->TRS.R[0]);
    PSMTXRotRad(SECOND, 'Z', K_DEGREE * NODE->TRS.R[2]);
    PSMTXRotRad(THIRD, 'Y', K_DEGREE * NODE->TRS.R[1]);
    break;
  case POSE_YXZ:
    PSMTXRotRad(FIRST, 'Y', K_DEGREE * NODE->TRS.R[1]);
    PSMTXRotRad(SECOND, 'X', K_DEGREE * NODE->TRS.R[0]);
    PSMTXRotRad(THIRD, 'Z', K_DEGREE * NODE->TRS.R[2]);
    break;
  case POSE_ZYX:
    PSMTXRotRad(FIRST, 'Z', K_DEGREE * NODE->TRS.R[2]);
    PSMTXRotRad(SECOND, 'Y', K_DEGREE * NODE->TRS.R[1]);
    PSMTXRotRad(THIRD, 'X', K_DEGREE * NODE->TRS.R[0]);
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
#elif defined(__MWERKS__)
    C_QUATMtx((void *)POSE, FIRST);
#else
    C_QUATMtx((void *)NODE->TRS.T, FIRST);
#endif
    PSMTXConcat(FIRST, SIZE, MATRIX);
    PSMTXConcat(FIRST, MATRIX, MATRIX);
    PSMTXConcat(MOVE, MATRIX, MATRIX);
    return;
  case POSE_MATRIX:
#ifdef __MWERKS__
    PSMTXCopy(POSE, MATRIX);
#else
    PSMTXCopy(NODE->m10, MATRIX);
#endif
    return;
  default:
    DebugStop("GUtil.h", (void *)0xB8, "GPoseGetMtx():\210\331\217\355\202\310\203^\203C\203v\202\305\202\267");
    break;
  }
  PSMTXScale(SIZE, NODE->TRS.S[0], NODE->TRS.S[1], NODE->TRS.S[2]);
  PSMTXTrans(MOVE, NODE->TRS.T[0], NODE->TRS.T[1], NODE->TRS.T[2]);
  PSMTXConcat(FIRST, SIZE, MATRIX);
  PSMTXConcat(SECOND, MATRIX, MATRIX);
  PSMTXConcat(THIRD, MATRIX, MATRIX);
  PSMTXConcat(MOVE, MATRIX, MATRIX);
}

#ifndef __MWERKS__
#define pose_matrix(NODE, POSE, MATRIX) port_gnode_pose_matrix(NODE, MATRIX)
#endif

// the four ways a mesh turns to the camera. the first two keep the turn of its joint, the other two turn it first. ACTOR and
// JOINT are the matrices of the two, RESULT may be ACTOR
static inline void turn_freely(Mtx ACTOR, Mtx JOINT, Mtx RESULT) {
  Mtx TO_CAMERA;
  Mtx UNTURNED;
  Mtx MOVE;
  Mtx JOINT_TURN;
  take_turn_out(ACTOR, UNTURNED);
  PSMTXConcat(ACTOR, JOINT, RESULT);
  PSMTXTrans(MOVE, RESULT[0][3], RESULT[1][3], RESULT[2][3]);
  PSMTXCopy(JOINT, JOINT_TURN);
  stay_in_place(JOINT_TURN);
  PSMTXTranspose(*CameraGetView(), TO_CAMERA);
  PSMTXConcat(UNTURNED, JOINT_TURN, RESULT);
  PSMTXConcat(TO_CAMERA, RESULT, RESULT);
  PSMTXConcat(MOVE, RESULT, RESULT);
}

static inline void turn_upright(Mtx ACTOR, Mtx JOINT, Mtx RESULT) {
  Mtx MATRIX;
  Mtx MOVE;
  Mtx TURN;
  Mtx JOINT_TURN;
  Mtx ACTOR_TURN;
  Vec AWAY;
  Cam80375590 *CAMERA;
  PSMTXConcat(ACTOR, JOINT, MATRIX);
  PSMTXTrans(MOVE, MATRIX[0][3], MATRIX[1][3], MATRIX[2][3]);
  PSMTXCopy(JOINT, JOINT_TURN);
  PSMTXCopy(ACTOR, ACTOR_TURN);
  stay_in_place(JOINT_TURN);
  stay_in_place(ACTOR_TURN);
  CAMERA = CameraGet();
  PSVECSubtract(&CAMERA->at, &CAMERA->pos, &AWAY);
  PSMTXTranspose(ACTOR, MATRIX);
  PSMTXMultVec(MATRIX, &AWAY, &AWAY);
  if (K_0 == AWAY.x) {
    PSMTXIdentity(TURN);
  } else {
    f32 ANGLE = atan(AWAY.z / AWAY.x);
    if (AWAY.x < K_0) {
      ANGLE = K_PI_2 - ANGLE;
    } else {
      ANGLE = -ANGLE - K_PI_2;
    }
    PSMTXRotRad(TURN, 'Y', ANGLE);
  }
  PSMTXConcat(TURN, JOINT_TURN, MATRIX);
  PSMTXConcat(ACTOR_TURN, MATRIX, MATRIX);
  PSMTXConcat(MOVE, MATRIX, RESULT);
}

static inline void turn_freely_first(Mtx ACTOR, Mtx JOINT, Mtx RESULT) {
  Mtx TO_CAMERA;
  Mtx UNTURNED;
  Mtx MOVE;
  take_turn_out(ACTOR, UNTURNED);
  PSMTXTrans(MOVE, ACTOR[0][3], ACTOR[1][3], ACTOR[2][3]);
  PSMTXTranspose(*CameraGetView(), TO_CAMERA);
  PSMTXConcat(UNTURNED, JOINT, RESULT);
  PSMTXConcat(TO_CAMERA, RESULT, RESULT);
  PSMTXConcat(MOVE, RESULT, RESULT);
}

static inline void turn_upright_first(Mtx ACTOR, Mtx JOINT, Mtx RESULT) {
  Mtx MATRIX;
  Mtx MOVE;
  Mtx TURN;
  Mtx ACTOR_TURN;
  Vec AWAY;
  Cam80375590 *CAMERA;
  f32 ANGLE;
  PSMTXTrans(MOVE, ACTOR[0][3], ACTOR[1][3], ACTOR[2][3]);
  PSMTXCopy(ACTOR, ACTOR_TURN);
  stay_in_place(ACTOR_TURN);
  CAMERA = CameraGet();
  PSVECSubtract(&CAMERA->at, &CAMERA->pos, &AWAY);
  PSMTXTranspose(ACTOR, MATRIX);
  PSMTXMultVec(MATRIX, &AWAY, &AWAY);
  ANGLE = K_0;
  if (ANGLE != AWAY.x) {
    ANGLE = atan(AWAY.z / AWAY.x);
    if (AWAY.x < K_0) {
      ANGLE = K_PI_2 - ANGLE;
    } else {
      ANGLE = -ANGLE - K_PI_2;
    }
  }
  PSMTXRotRad(TURN, 'Y', ANGLE);
  PSMTXConcat(TURN, JOINT, RESULT);
  PSMTXConcat(ACTOR_TURN, RESULT, RESULT);
  PSMTXConcat(MOVE, RESULT, RESULT);
}

// for the camera that is on, into a place of the graphics chip
static inline void load_matrix(Mtx MATRIX, s32 PLACE) {
  PSMTXConcat(*CameraGetView(), MATRIX, MATRIX);
  GXLoadPosMtxImm(MATRIX, lbl_8028FE60[PLACE]);
  PSMTXInvXpose(MATRIX, MATRIX);
  GXLoadNrmMtxImm(MATRIX, lbl_8028FE60[PLACE]);
}

#pragma opt_loop_invariants off
#pragma force_active on
// loads the matrices of a mesh whose vertices belong to several joints, one for each of its joints. the bytes in its bones are
// 0x10, how many and their numbers
void ShapeLoadStitching(Mesh803755A4 *MESH, GNode *NODE, Mtx *MATRICES) {
  Mtx MATRIX;
  Mtx ACTOR;
  s32 COUNT;
  GInfo *SKELETON;
#ifdef __MWERKS__
  const f32 *POSE;
#endif
  s32 i;
  u8 *BYTE;
  Mtx JOINT_MATRIX;
  s32 INDEX;
  SkeletonJoint *JOINT;

  SKELETON = ActorGetSkeleton(NODE);
  if (PORT_PTR(u8, MESH->bones) == NULL) {
#ifdef __MWERKS__
    POSE = NODE->TRS.T;
#endif
    for (i = 0; i < SHAPE_MATRICES; i++) {
      pose_matrix(NODE, POSE, MATRIX);
      load_matrix(MATRIX, i);
    }
  } else {
    BYTE = PORT_PTR(u8, MESH->bones);
    {
      s32 KIND = *BYTE++;
      COUNT = *BYTE++;
      if (KIND != 0x10) {
        DebugStop("GShape.c", (void *)0x2FF, "Stitching\203t\203H\201[\203}\203b\203g\202\252\225s\220\263\202\305\202\267");
      }
    }
    if (COUNT > SHAPE_MATRICES) {
      DebugStop("GShape.c", (void *)0x300, "Stitching\216g\227p\203{\201[\203\223\220\224\202\25210\202\360\222\264\202\246\202\334\202\265\202\275");
    }
    if (SKELETON->COUNT >= 0x100) {
      DebugStop("GShape.c", (void *)0x301, "Stitching\221\316\211\236\203{\201[\203\223\220\224\202\252256\202\360\222\264\202\246\202\334\202\265\202\275");
    }
#ifdef __MWERKS__
    POSE = NODE->TRS.T;
#endif
    for (i = 0; i < COUNT; i++) {
      INDEX = *BYTE++;
      JOINT = &PORT_PTR(SkeletonJoint, SKELETON->JOINTS)[INDEX];
      pose_matrix(NODE, POSE, ACTOR);
      if (JOINT->FLAGS & 2) {
        PSMTXConcat(MATRICES[INDEX], JOINT->INVERSE_BIND, JOINT_MATRIX);
      } else {
        PSMTXCopy(MATRICES[INDEX], JOINT_MATRIX);
      }
      switch ((s32)(MESH->FORMAT & MESH_TURNS)) {
      case MESH_TURNS_FREELY:
        turn_freely(ACTOR, JOINT_MATRIX, MATRIX);
        break;
      case MESH_TURNS_UPRIGHT:
        turn_upright(ACTOR, JOINT_MATRIX, MATRIX);
        break;
      case MESH_TURNS_FREELY_FIRST:
        turn_freely_first(ACTOR, JOINT_MATRIX, MATRIX);
        break;
      case (s32)MESH_TURNS_UPRIGHT_FIRST:
        turn_upright_first(ACTOR, JOINT_MATRIX, MATRIX);
        break;
      default:
        PSMTXConcat(ACTOR, JOINT_MATRIX, MATRIX);
        break;
      }
      load_matrix(MATRIX, i);
    }
  }
}
#pragma pop

/* tu file ShapeLoadMatrices */
#pragma push
#pragma use_lmw_stmw on
#pragma opt_loop_invariants off
#pragma force_active on
// loads the matrices of the next ten joints that this mesh and the ones behind it belong to. each mesh gets the place of its
// matrix in idx
void ShapeLoadMatrices(Mesh803755A4 *MESH, GNode *NODE, Mtx *MATRICES) {
  Mtx MATRIX;
  s16 LOADED[SHAPE_MATRICES];
  s32 i;
  s16 *NEXT;
#ifdef __MWERKS__
  const f32 *POSE;
#endif
  s16 *JOINTS;
  s16 JOINT;
  s32 COUNT;

  ActorGetSkeleton(NODE);
  JOINTS = LOADED;
#ifdef __MWERKS__
  POSE = NODE->TRS.T;
#endif
  NEXT = JOINTS;
  COUNT = 0;
  LOADED[0] = -1;
  LOADED[1] = -1;
  LOADED[2] = -1;
  LOADED[3] = -1;
  LOADED[4] = -1;
  LOADED[5] = -1;
  LOADED[6] = -1;
  LOADED[7] = -1;
  LOADED[8] = -1;
  LOADED[9] = -1;
  for (; MESH != NULL && COUNT < SHAPE_MATRICES; MESH = PORT_PTR(Mesh803755A4, MESH->next)) {
    if (MESH->FORMAT & VERTEX_MATRIX) {
      continue;
    }
    {
      JOINT = MESH->JOINT_INDEX;
      for (i = 0; i < COUNT; i++) {
        if (JOINT == JOINTS[i]) {
          MESH->MATRIX = lbl_8028FE60[i];
          goto next;
        }
      }
    }
    pose_matrix(NODE, POSE, MATRIX);
    if (!(MESH->flags & MESH_SKINNED)) {
      switch ((s32)(MESH->FORMAT & MESH_TURNS)) {
      case MESH_TURNS_FREELY:
        turn_freely(MATRIX, MATRICES[MESH->JOINT_INDEX], MATRIX);
        break;
      case MESH_TURNS_UPRIGHT:
        turn_upright(MATRIX, MATRICES[MESH->JOINT_INDEX], MATRIX);
        break;
      case MESH_TURNS_FREELY_FIRST:
        turn_freely_first(MATRIX, MATRICES[MESH->JOINT_INDEX], MATRIX);
        break;
      case (s32)MESH_TURNS_UPRIGHT_FIRST:
        turn_upright_first(MATRIX, MATRICES[MESH->JOINT_INDEX], MATRIX);
        break;
      default:
        PSMTXConcat(MATRIX, MATRICES[MESH->JOINT_INDEX], MATRIX);
        break;
      }
    }
    load_matrix(MATRIX, COUNT);
    {
      s16 PLACE = lbl_8028FE60[COUNT];
      *NEXT++ = JOINT;
      COUNT++;
      MESH->MATRIX = PLACE;
    }
  next:;
  }
}
#pragma pop

/* tu file ShapeSetVertexFormat */
#pragma push
#pragma force_active on
// tells the graphics chip what each vertex of a mesh has. the numbers are fractions with so many bits behind the point, and all
// of them are 16 bits wide but the normals of a mesh without a skin
void ShapeSetVertexFormat(u32 FORMAT, u8 POSITION_BITS, u8 NORMAL_BITS, u8 TEXTURE_BITS, u8 IS_SKINNED) {
  GXVtxDescList DESCRIPTIONS[27];
  GXVtxAttrFmtList LAYOUTS[27];
  GXVtxDescList *DESCRIPTION = DESCRIPTIONS;
  GXVtxAttrFmtList *LAYOUT = LAYOUTS;

  if (FORMAT & VERTEX_MATRIX) {
    DESCRIPTION->attr = GX_VA_PNMTXIDX;
    DESCRIPTION->type = GX_DIRECT;
    DESCRIPTION++;
  }
  if (FORMAT & VERTEX_POSITION) {
    DESCRIPTION->attr = GX_VA_POS;
    DESCRIPTION->type = GX_INDEX16;
    DESCRIPTION++;
    LAYOUT->attr = GX_VA_POS;
    LAYOUT->cnt = GX_POS_XYZ;
    LAYOUT->type = GX_S16;
    LAYOUT->frac = POSITION_BITS;
    LAYOUT++;
  }
  if (FORMAT & VERTEX_NORMAL) {
    DESCRIPTION->attr = GX_VA_NRM;
    LAYOUT->attr = GX_VA_NRM;
    DESCRIPTION->type = GX_INDEX16;
    LAYOUT->cnt = GX_NRM_XYZ;
    if (IS_SKINNED) {
      LAYOUT->type = GX_S16;
      LAYOUT->frac = POSITION_BITS;
    } else {
      LAYOUT->type = GX_S8;
      LAYOUT->frac = NORMAL_BITS;
    }
    LAYOUT++;
    DESCRIPTION++;
  }
  if (FORMAT & VERTEX_NORMAL_MAP) {
    DESCRIPTION->attr = GX_VA_NBT;
    LAYOUT->attr = GX_VA_NBT;
    DESCRIPTION->type = GX_INDEX16;
    LAYOUT->cnt = GX_NRM_NBT;
    if (IS_SKINNED) {
      LAYOUT->type = GX_S16;
      LAYOUT->frac = POSITION_BITS;
    } else {
      LAYOUT->type = GX_S8;
      LAYOUT->frac = NORMAL_BITS;
    }
    LAYOUT++;
    DESCRIPTION++;
  }
  if (FORMAT & VERTEX_COLOR) {
    DESCRIPTION->attr = GX_VA_CLR0;
    DESCRIPTION->type = GX_INDEX16;
    DESCRIPTION++;
    LAYOUT->attr = GX_VA_CLR0;
    LAYOUT->cnt = GX_CLR_RGBA;
    LAYOUT->type = GX_RGBA8;
    LAYOUT->frac = 0;
    LAYOUT++;
    GXCacheNumChans(1);
  }
  if (FORMAT & VERTEX_TEXTURE_0) {
    DESCRIPTION->attr = GX_VA_TEX0;
    DESCRIPTION->type = GX_INDEX16;
    DESCRIPTION++;
    LAYOUT->attr = GX_VA_TEX0;
    LAYOUT->cnt = GX_TEX_ST;
    LAYOUT->type = GX_S16;
    LAYOUT->frac = TEXTURE_BITS;
    LAYOUT++;
  }
  if (FORMAT & VERTEX_TEXTURE_1) {
    DESCRIPTION->attr = GX_VA_TEX1;
    DESCRIPTION->type = GX_INDEX16;
    DESCRIPTION++;
    LAYOUT->attr = GX_VA_TEX1;
    LAYOUT->cnt = GX_TEX_ST;
    LAYOUT->type = GX_S16;
    LAYOUT->frac = TEXTURE_BITS;
    LAYOUT++;
  }
  if (FORMAT & VERTEX_TEXTURE_2) {
    DESCRIPTION->attr = GX_VA_TEX2;
    DESCRIPTION->type = GX_INDEX16;
    DESCRIPTION++;
    LAYOUT->attr = GX_VA_TEX2;
    LAYOUT->cnt = GX_TEX_ST;
    LAYOUT->type = GX_S16;
    LAYOUT->frac = TEXTURE_BITS;
    LAYOUT++;
  }
  if (FORMAT & VERTEX_TEXTURE_3) {
    DESCRIPTION->attr = GX_VA_TEX3;
    DESCRIPTION->type = GX_INDEX16;
    DESCRIPTION++;
    LAYOUT->attr = GX_VA_TEX3;
    LAYOUT->cnt = GX_TEX_ST;
    LAYOUT->type = GX_S16;
    LAYOUT->frac = TEXTURE_BITS;
    LAYOUT++;
  }
  DESCRIPTION->attr = GX_VA_NULL;
  LAYOUT->attr = GX_VA_NULL;
  GXClearVtxDesc();
  GXSetVtxDescv(DESCRIPTIONS);
  GXSetVtxAttrFmtv(GX_VTXFMT0, LAYOUTS);
}
#pragma pop

/* tu file ShapeGetMatrix */
#pragma push
#pragma force_active on
// the matrix of the mesh that is being drawn, from its place on the map, for the functions on a material
void ShapeGetMatrix(Mtx MATRIX) {
  const GNode *NODE = lbl_803755A0;

  pose_matrix(NODE, NODE->TRS.T, MATRIX);
  if (!(lbl_803755A4->flags & (MESH_SKINNED | MESH_STITCHED))) {
    PSMTXConcat(MATRIX, lbl_803755A0->MATRICES[lbl_803755A4->JOINT_INDEX], MATRIX);
  }
}
#pragma pop

// the functions are put out in front of the next declaration, with the settings of this place
#pragma force_active on
#pragma defer_codegen off
struct GNode;
#pragma force_active off
