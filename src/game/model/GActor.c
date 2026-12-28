#include "m2c/m2c_prelude.h"
#include "game/proto/model_file.h"
#include "game/gfx/camera_record.h"
#include "game/proto/skeleton.h"
#include "game/proto/arena.h"
#include "game/proto/GActor.h"
#include "game/model/node.h"
#include "game/model/node_names.h"
#include "game/model/anim_file.h"
#include "game/model/model_record.h"
#include "game/model/motion_keys.h"
#include "game/mtx.h"
#include "game/vec3.h"
#include "game/proto/GParticle.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
static void tu_pool_lbl_80274350(const char **P) {
  P[0] = "GUtil.h";
  P[1] = "GPoseGetMtx():\210\331\217\355\202\310\203^\203C\203v\202\305\202\267";
  P[2] = "";
  P[3] = "GActor.c";
  P[4] = "GActorCreate():\203\201\203\202\203\212\202\252\212m\225\333\202\305\202\253\202\334\202\271\202\361\202\305\202\265\202\275";
  P[5] = "GActorBlendDelete():NULL\202\360\223n\202\263\202\352\202\334\202\265\202\275";
  P[6] = "GActorBlendCreate():NULL\202\360\223n\202\263\202\352\202\334\202\265\202\275";
  P[7] = "\210\370\220\224\202\311NULL\202\360\216\363\202\257\216\346\202\350\202\334\202\265\202\275";
}
#pragma defer_codegen on

#include "game/gxcolor.h"
// the colour of a new actor
PORT_SECTION(".sdata2") GXColor lbl_803774D0 = {128,128,128,128};
// degrees to radians
PORT_SECTION(".sdata2") static const union { u32 BITS; f32 VALUE; } ROTATION_SCALE = {0x3C8EFA35};
PORT_SECTION(".sdata2") static const f32 FRAME_ZERO = 0.0f;

#ifdef PORT_GAME_SDK
void PSMTXCopy(const Mtx, Mtx);
void PSMTXIdentity(Mtx m);
void PSMTXRotRad(Mtx m, s32 axis, f32 rad);
void C_QUATMtx(void *q, Mtx m);
void PSMTXConcat(Mtx a, Mtx b, Mtx ab);
void PSMTXMultVec(Mtx m, Vec *src, Vec *dst);
void PSMTXScale(Mtx m, f32 x, f32 y, f32 z);
void PSMTXTrans(Mtx m, f32 x, f32 y, f32 z);
f32 PSVECMag(Vec *v);
void DCFlushRange(void *, u32);
#endif
Anim8006387C *AnimLoadWithFlags(sptr PATH, s32 FLAGS);
AnimMarks *AnimMarksAt(Anim8006387C *ANIMATION, s32 FRAME);
void AnimRelease(void *ANIMATION);
s32 AnimListMarks(Anim8006387C *ANIMATION, u16 *OUT);
s32 AnimFindMarkAfter(void *ANIMATION, s32 AFTER, u16 MARK);
s32 GAnimSetFlags(u16 *FIRST, u16 *SECOND, u16 *OUT);
s32 AnimMarksBetween(Anim8006387C *ANIMATION, u16 *OUT, f32 AFTER, f32 UNTIL);
s32 AnimFindMarkBefore(Anim8006387C *ANIMATION, s32 BEFORE, u16 MARK);
void ActorPose(GNode *NODE);
void SkeletonToModelSpace(GNode *NODE, SkeletonJoint *JOINT, Mtx *MATRICES, Mtx *SKIN);
void ShapeMorph(void *NODE);
void SkinUpdate(GNode *NODE);
void ActorAddDraw(GNode *NODE);
u8 JointNameHasWord(char *NAME, char *TAG);
void ModelRelease(void *MODEL);
struct ResFixHdr;
void TexturesRelease(struct ResFixHdr *RESOURCE);
void PoseSetType(s32 *VALUE, s32 NEW_VALUE);
s32 DebugStop(void *FILE, void *LINE, void *TEXT);
GNode *ActorClear(GNode *NODE);

#define NO_MARK 0xFFFF
#define MARKS_AT_ONCE 4
#define BLENDS_AT_MOST 4

// the game's own check with its line in GActor.c: "got NULL as an argument"
#define CHECK_NOT_NULL(NODE, LINE) \
  if ((NODE) == NULL) { \
    DebugStop("GActor.c", (void *)LINE, "\210\370\220\224\202\311NULL\202\360\216\363\202\257\216\346\202\350\202\334\202\265\202\275"); \
  }

// what an actor doesn't have itself is its parent's
static inline GInfo *search_skeleton(GNode *NODE) {
  while (NODE != NULL) {
    if (NODE->SKELETON != NULL) return NODE->SKELETON;
    NODE = NODE->parent;
  }
  return NULL;
}
static inline Anim8006387C *search_animation(GNode *NODE) {
  while (NODE != NULL) {
    if (NODE->ANIMATION != NULL) return (Anim8006387C *)NODE->ANIMATION;
    NODE = NODE->parent;
  }
  return NULL;
}
static inline Model8006CFD0 *search_model(GNode *NODE) {
  while (NODE != NULL) {
    if (NODE->MODEL != NULL) return (Model8006CFD0 *)NODE->MODEL;
    NODE = NODE->parent;
  }
  return NULL;
}
static inline const u32 *search_shape(GNode *NODE) {
  while (NODE != NULL) {
    if (NODE->SHAPE != NULL) return (const u32 *)NODE->SHAPE;
    NODE = NODE->parent;
  }
  return NULL;
}
static inline Mtx *search_matrices(GNode *NODE) {
  while (NODE != NULL) {
    if (NODE->MATRICES != NULL) return NODE->MATRICES;
    NODE = NODE->parent;
  }
  return NULL;
}
static inline Mtx *search_skin_matrices(GNode *NODE) {
  while (NODE != NULL) {
    if (NODE->SKIN_MATRICES != NULL) return NODE->SKIN_MATRICES;
    NODE = NODE->parent;
  }
  return NULL;
}
static inline GInfo *skeleton_of(GNode *NODE) { return search_skeleton(NODE); }
static inline Anim8006387C *animation_of(GNode *NODE) { return search_animation(NODE); }
static inline Model8006CFD0 *model_of(GNode *NODE) { return search_model(NODE); }
static inline const u32 *shape_of(GNode *NODE) { return search_shape(NODE); }
static inline Mtx *matrices_of(GNode *NODE) { return search_matrices(NODE); }
static inline Mtx *skin_matrices_of(GNode *NODE) { return search_skin_matrices(NODE); }

#ifndef __MWERKS__
static GNode *init_node(GNode *NODE);
#endif
static inline void swap_floats(f32 *A, f32 *B) { f32 HELD = *A; *A = *B; *B = HELD; }
// whether the animation starts over, by the actor's own setting or else by the file's
static inline u8 loops(GNode *NODE, Anim8006387C *ANIMATION) {
  u8 LOOPS = 0;
  switch (NODE->flags & (NODE_LOOPS | NODE_PLAYS_ONCE)) {
  case NODE_PLAYS_ONCE:
    break;
  case NODE_LOOPS:
    LOOPS = 1;
    break;
  default:
    if (ANIMATION->LOOPS != 0) {
      LOOPS = 1;
    }
    break;
  }
  return LOOPS;
}

// every joint starts from the pose the skeleton was made in
static inline void copy_rest_pose(Mtx *MATRICES, GInfo *SKELETON, s32 *i, SkeletonJoint **JOINT) {
  for (*i = 0; *i < SKELETON->COUNT; MATRICES++, (*i)++, (*JOINT)++) PSMTXCopy((*JOINT)->TRANSFORM.MATRIX, *MATRICES);
}

#ifdef __MWERKS__
// GPoseGetMtx() of GUtil.h: the matrix of where an actor stands, from its position, angles and size or from what else its pose is
static inline void pose_matrix(GNode *NODE, Mtx OUT) {
  Mtx SCALED;
  Mtx MOVED;
  Mtx FIRST;
  Mtx SECOND;
  Mtx THIRD;
  switch (NODE->ORDER) {
  case POSE_XYZ:
    PSMTXRotRad(FIRST, 'X', ROTATION_SCALE.VALUE * NODE->TRS.R[0]);
    PSMTXRotRad(SECOND, 'Y', ROTATION_SCALE.VALUE * NODE->TRS.R[1]);
    PSMTXRotRad(THIRD, 'Z', ROTATION_SCALE.VALUE * NODE->TRS.R[2]);
    break;
  case POSE_YZX:
    PSMTXRotRad(FIRST, 'Y', ROTATION_SCALE.VALUE * NODE->TRS.R[1]);
    PSMTXRotRad(SECOND, 'Z', ROTATION_SCALE.VALUE * NODE->TRS.R[2]);
    PSMTXRotRad(THIRD, 'X', ROTATION_SCALE.VALUE * NODE->TRS.R[0]);
    break;
  case POSE_ZXY:
    PSMTXRotRad(FIRST, 'Z', ROTATION_SCALE.VALUE * NODE->TRS.R[2]);
    PSMTXRotRad(SECOND, 'X', ROTATION_SCALE.VALUE * NODE->TRS.R[0]);
    PSMTXRotRad(THIRD, 'Y', ROTATION_SCALE.VALUE * NODE->TRS.R[1]);
    break;
  case POSE_XZY:
    PSMTXRotRad(FIRST, 'X', ROTATION_SCALE.VALUE * NODE->TRS.R[0]);
    PSMTXRotRad(SECOND, 'Z', ROTATION_SCALE.VALUE * NODE->TRS.R[2]);
    PSMTXRotRad(THIRD, 'Y', ROTATION_SCALE.VALUE * NODE->TRS.R[1]);
    break;
  case POSE_YXZ:
    PSMTXRotRad(FIRST, 'Y', ROTATION_SCALE.VALUE * NODE->TRS.R[1]);
    PSMTXRotRad(SECOND, 'X', ROTATION_SCALE.VALUE * NODE->TRS.R[0]);
    PSMTXRotRad(THIRD, 'Z', ROTATION_SCALE.VALUE * NODE->TRS.R[2]);
    break;
  case POSE_ZYX:
    PSMTXRotRad(FIRST, 'Z', ROTATION_SCALE.VALUE * NODE->TRS.R[2]);
    PSMTXRotRad(SECOND, 'Y', ROTATION_SCALE.VALUE * NODE->TRS.R[1]);
    PSMTXRotRad(THIRD, 'X', ROTATION_SCALE.VALUE * NODE->TRS.R[0]);
    break;
  case POSE_QUATERNION:
    // no file uses it: the numbers of the position are taken for the quaternion, too
    PSMTXScale(SCALED, NODE->TRS.S[0], NODE->TRS.S[1], NODE->TRS.S[2]);
    PSMTXTrans(MOVED, NODE->TRS.T[0], NODE->TRS.T[1], NODE->TRS.T[2]);
    C_QUATMtx(NODE->TRS.T, FIRST);
    PSMTXConcat(FIRST, SCALED, OUT);
    PSMTXConcat(FIRST, OUT, OUT);
    PSMTXConcat(MOVED, OUT, OUT);
    return;
  case POSE_MATRIX:
    PSMTXCopy(NODE->m10, OUT);
    return;
  default:
    // "strange type"
    DebugStop("GUtil.h", (void *)0xB8, "GPoseGetMtx():\210\331\217\355\202\310\203^\203C\203v\202\305\202\267");
    break;
  }
  PSMTXScale(SCALED, NODE->TRS.S[0], NODE->TRS.S[1], NODE->TRS.S[2]);
  PSMTXTrans(MOVED, NODE->TRS.T[0], NODE->TRS.T[1], NODE->TRS.T[2]);
  PSMTXConcat(FIRST, SCALED, OUT);
  PSMTXConcat(SECOND, OUT, OUT);
  PSMTXConcat(THIRD, OUT, OUT);
  PSMTXConcat(MOVED, OUT, OUT);
}
#endif

/* tu file ActorClear */
#pragma push
#pragma force_active on
// the state of a new actor
GNode *ActorClear(GNode *NODE) {
  CHECK_NOT_NULL(NODE, 0x11)
  NODE->flags = 0;
  NODE->parent = NULL;
  NODE->SKELETON = NULL;
  NODE->ANIMATION = NULL;
  NODE->MODEL = NULL;
  NODE->TEXTURES = NULL;
  NODE->SHAPE = NULL;
  NODE->MATRICES = NULL;
  NODE->SKIN_MATRICES = NULL;
  NODE->SKIN_VERTICES = NULL;
  NODE->SHAPE_POSITIONS = NULL;
  NODE->PARTICLES = NULL;
  NODE->FRAME = FRAME_ZERO;
  NODE->SPEED = (1.0f);
  NODE->CHILD = NULL;
  NODE->WEIGHT = (1.0f);
  NODE->col.r = 0x80;
  NODE->col.g = 0x80;
  NODE->col.b = 0x80;
  NODE->col.a = 0xFF;
  NODE->MARKS[0] = NO_MARK;
  NODE->MARKS[1] = NO_MARK;
  NODE->MARKS[2] = NO_MARK;
  NODE->MARKS[3] = NO_MARK;
  NODE->OPAQUE_ALPHA = 0xFF;
  NODE->LIGHT_MASK = 1;
  NODE->LIGHT = 0;
  NODE->LAYER = 2;
  {
    GXColor COLOR = lbl_803774D0;
    NODE->base.r = COLOR.r;
    NODE->base.g = COLOR.g;
    NODE->base.b = COLOR.b;
    NODE->base.a = COLOR.a;
  }
  NODE->next = NULL;
  NODE->f90 = 0;
  NODE->RENDER_CALLBACK = NULL;
  PoseSetType((s32 *)&NODE->ORDER, POSE_MATRIX);
  PSMTXIdentity(NODE->m10);
  return NODE;
}
#pragma pop

#ifndef __MWERKS__
static GNode *init_node(GNode *NODE) {
  *NODE = (GNode){0};
  return ActorClear(NODE);
}
#endif

/* tu file GActorCreate */
#pragma push
#pragma force_active on
// GActorCreate() of GActor.c
GNode *GActorCreate(void) {
  GNode *NODE = ArenaAlloc(sizeof(GNode), "", 0);

  if (NODE == NULL) {
    DebugStop(("GActor.c"), (void *)(0x46), "GActorCreate():\203\201\203\202\203\212\202\252\212m\225\333\202\305\202\253\202\334\202\271\202\361\202\305\202\265\202\275");
  }
#ifdef __MWERKS__
  ActorClear(NODE);
#else
  if (NODE == NULL) return NULL;
  init_node(NODE);
#endif
  NODE->flags |= NODE_ALLOCATED;
  return NODE;
}
#pragma pop

/* tu file ActorInit */
#pragma push
#pragma force_active on
// the same for one that is part of another record
void ActorInit(void *NODE) {
  CHECK_NOT_NULL(NODE, 0x50)
#ifdef __MWERKS__
  ActorClear(NODE);
#else
  if (NODE != NULL) init_node((GNode *)NODE);
#endif
}
#pragma pop

/* tu file ActorDelete */
#pragma push
#define FREE(MEMORY) do { ArenaFree((u8 *)(MEMORY)); (MEMORY) = NULL; (MEMORY) = NULL; } while (0)

#pragma force_active on
// gives up an actor with everything below it, its files and its memory
void ActorDelete(GNode *NODE) {
  CHECK_NOT_NULL(NODE, 0x56)
  // its parent forgets it
  if (NODE->parent) {
    GNode *PARENT = NODE->parent;
    if (PARENT->CHILD == NODE) PARENT->CHILD = NULL;
    if (PARENT->next == NODE) PARENT->next = NULL;
  }
  if (NODE->CHILD) { ActorDelete(NODE->CHILD); NODE->CHILD = NULL; }
  if (NODE->next) { ActorDelete(NODE->next); NODE->next = NULL; }
  FREE(NODE->SKIN_MATRICES);
  FREE(NODE->MATRICES);
  FREE(NODE->SKIN_VERTICES);
  FREE(NODE->SHAPE_POSITIONS);
  if (NODE->SKELETON) SkeletonRelease(NODE->SKELETON);
  if (NODE->MODEL) ModelRelease(NODE->MODEL);
  if (NODE->TEXTURES) TexturesRelease(NODE->TEXTURES);
  if (NODE->ANIMATION) AnimRelease(NODE->ANIMATION);
  ParticlesFree(NODE);
  NODE->CHILD = NULL;
  NODE->next = NULL;
  NODE->SKIN_MATRICES = NULL;
  NODE->MATRICES = NULL;
  NODE->SKIN_VERTICES = NULL;
  NODE->SHAPE_POSITIONS = NULL;
  NODE->SKELETON = NULL;
  NODE->MODEL = NULL;
  NODE->TEXTURES = NULL;
  NODE->ANIMATION = NULL;
  NODE->PARTICLES = 0;
  if (NODE->flags & NODE_ALLOCATED) ArenaFree((u8 *)NODE);
}
#pragma pop

/* tu file ActorPrepare */
#pragma push
#pragma use_lmw_stmw on
#pragma opt_common_subs off
#pragma opt_propagation off

#pragma force_active on
#ifndef __MWERKS__
// memory for the matrices of an actor and for the vertices that its skin and its shape move, once it has its files
void ActorPrepare(GNode *NODE) {
  port_gnode_prepare(NODE);
}
#else
void ActorPrepare(GNode *NODE) {
  GInfo *SKELETON;
  Model8006CFD0 *MODEL;
  const u32 *SHAPE;
  Anim8006387C *ANIMATION;
  s32 BYTES;
  s32 i;
  SkeletonJoint *JOINT;

  CHECK_NOT_NULL(NODE, 0x93)
  FREE(NODE->MATRICES);
  FREE(NODE->SKIN_MATRICES);
  FREE(NODE->SKIN_VERTICES);
  FREE(NODE->SHAPE_POSITIONS);
  SKELETON = skeleton_of(NODE);
  MODEL = model_of(NODE);
  SHAPE = shape_of(NODE);
  ANIMATION = animation_of(NODE);
  if (SKELETON != NULL) {
    NODE->MATRICES = ArenaAlloc(SKELETON->COUNT * sizeof(Mtx), "", 0);
    i = 0;
    BYTES = 0;
    JOINT = PORT_PTR(SkeletonJoint, SKELETON->JOINTS);
    for (; i < SKELETON->COUNT; BYTES += sizeof(Mtx), i++, JOINT++) {
      PSMTXCopy(JOINT->TRANSFORM.MATRIX, *(Mtx *)((u8 *)NODE->MATRICES + BYTES));
    }
  }
  if (MODEL != NULL) {
    SkinHdr8006D534 *SKIN = PORT_PTR(SkinHdr8006D534, MODEL->skin);
    if (SKIN != NULL) {
      // two sets of vertices, one is drawn while the other is worked out
      BYTES = (SKIN->nverts * sizeof(SkinVertex8006D534) + 0x1F) & ~0x1F;
      NODE->SKIN_MATRICES = ArenaAlloc(SKELETON->COUNT * sizeof(Mtx), "", 0);
      BYTES *= 2;
      NODE->SKIN_VERTICES = ArenaAlloc(BYTES, "", 0);
      DCFlushRange(NODE->SKIN_MATRICES, SKELETON->COUNT * sizeof(Mtx));
      DCFlushRange(NODE->SKIN_VERTICES, BYTES);
    }
  }
  if (SHAPE != NULL && (SHAPE[3] & 1)) {
    s32 POSITIONS = MODEL->npos * 6;
    NODE->SHAPE_POSITIONS = ArenaAlloc(POSITIONS + MODEL->nnrm * 3, "", 0);
    NODE->SHAPE_NORMALS = (u8 *)NODE->SHAPE_POSITIONS + POSITIONS;
  }
  if (ANIMATION != NULL) {
    NODE->FRAME = ANIMATION->FIRST_FRAME;
  }
  ParticlesCreate(NODE);
}
#endif
#pragma pop

#ifndef __MWERKS__
PORT_C_ENTRY void port_gnode_prepare(GNode *NODE) {
  FREE(NODE->MATRICES);
  FREE(NODE->SKIN_MATRICES);
  FREE(NODE->SKIN_VERTICES);
  FREE(NODE->SHAPE_POSITIONS);
  NODE->SHAPE_NORMALS = NULL;

  GInfo *SKELETON = NULL;
  Model8006CFD0 *MODEL = NULL;
  const u32 *SHAPE = NULL;
  const Anim8006387C *ANIMATION = NULL;
  for (GNode *PARENT = NODE; PARENT != NULL; PARENT = PARENT->parent) {
    if (SKELETON == NULL) SKELETON = PARENT->SKELETON;
    if (MODEL == NULL) MODEL = PARENT->MODEL;
    if (SHAPE == NULL) SHAPE = PARENT->SHAPE;
    if (ANIMATION == NULL) ANIMATION = PARENT->ANIMATION;
  }
  if (SKELETON != NULL) {
    const u32 SIZE = SKELETON->COUNT * sizeof(Mtx);
    NODE->MATRICES = ArenaAlloc(SIZE, "", 0);
    SkeletonJoint *JOINTS = PORT_PTR(SkeletonJoint, SKELETON->JOINTS);
    for (s32 i = 0; i < SKELETON->COUNT; i++) {
      PSMTXCopy(JOINTS[i].TRANSFORM.MATRIX, NODE->MATRICES[i]);
    }
    if (MODEL != NULL) {
      const SkinHdr8006D534 *SKIN = PORT_PTR(SkinHdr8006D534, MODEL->skin);
      if (SKIN != NULL) {
        const u32 VERTEX_BYTES = ((SKIN->nverts * 0xC + 0x1F) & ~0x1F) * 2;
        NODE->SKIN_MATRICES = ArenaAlloc(SIZE, "", 0);
        NODE->SKIN_VERTICES = ArenaAlloc(VERTEX_BYTES, "", 0);
        DCFlushRange(NODE->SKIN_MATRICES, SIZE);
        DCFlushRange(NODE->SKIN_VERTICES, VERTEX_BYTES);
      }
    }
  }
  if (MODEL != NULL && SHAPE != NULL && (SHAPE[3] & 1)) {
    const u32 NORMAL_BYTES = MODEL->npos * 6;
    NODE->SHAPE_POSITIONS = ArenaAlloc(NORMAL_BYTES + MODEL->nnrm * 3, "", 0);
    if (NODE->SHAPE_POSITIONS != NULL) NODE->SHAPE_NORMALS = (u8 *)NODE->SHAPE_POSITIONS + NORMAL_BYTES;
  }
  if (ANIMATION != NULL) NODE->FRAME = ANIMATION->FIRST_FRAME;
  ParticlesCreate(NODE);
}
#endif

/* tu file ActorFindJoint */
#pragma push
#pragma force_active on
// the number of the joint that carries a tag in its name, -1 for none
s32 ActorFindJoint(u8 *NODE, sptr TAG) {
#ifdef __MWERKS__
  GInfo *SKELETON = skeleton_of((GNode *)NODE);
  SkeletonJoint *JOINT = PORT_PTR(SkeletonJoint, SKELETON->JOINTS);
  s32 i;
  for (i = 0; i < SKELETON->COUNT; i++, JOINT++) {
    if ((JOINT->FLAGS & JOINT_TAGGED) && JointNameHasWord(PORT_PTR(char, JOINT->NAME), (char *)TAG)) return i;
  }
  return -1;
#else
  return port_gnode_find_joint((const GNode *)NODE, (const char *)TAG);
#endif
}
#pragma pop

/* tu file ActorGetJointPosition */
#pragma push
#pragma use_lmw_stmw on

#pragma force_active on
// where a joint is in the world
void ActorGetJointPosition(GNode *NODE, s32 INDEX, Vec *POSITION) {
#ifdef __MWERKS__
  Mtx MATRIX;
  Mtx *MATRICES;
  SkeletonJoint *JOINT;

  CHECK_NOT_NULL(NODE, 0xE3)
  if (INDEX < 0) {
    return;
  }
  MATRICES = matrices_of(NODE);
  JOINT = &PORT_PTR(SkeletonJoint, skeleton_of(NODE)->JOINTS)[INDEX];
  pose_matrix(NODE, MATRIX);
  PSMTXConcat(MATRIX, MATRICES[INDEX], MATRIX);
  if (JOINT->FLAGS & JOINT_HAS_ROTATE_PIVOT) {
    POSITION->x = JOINT->TRANSFORM.ROTATE_PIVOT[0];
    POSITION->y = JOINT->TRANSFORM.ROTATE_PIVOT[1];
    POSITION->z = JOINT->TRANSFORM.ROTATE_PIVOT[2];
  } else {
    POSITION->x = FRAME_ZERO;
    POSITION->y = FRAME_ZERO;
    POSITION->z = FRAME_ZERO;
  }
  PSMTXMultVec(MATRIX, POSITION, POSITION);
#else
  CHECK_NOT_NULL(NODE, 0xE3)
  port_gnode_joint_position(NODE, INDEX, POSITION);
#endif
}

#ifndef __MWERKS__
static const GInfo *joint_skeleton(const GNode *NODE) {
  while (NODE != NULL && NODE->SKELETON == NULL) NODE = NODE->parent;
  return NODE != NULL ? NODE->SKELETON : NULL;
}

s32 port_gnode_find_joint(const GNode *NODE, const char *NAME) {
  const GInfo *SKELETON = joint_skeleton(NODE);
  if (SKELETON == NULL) return -1;
  const SkeletonJoint *JOINTS = PORT_PTR(SkeletonJoint, SKELETON->JOINTS);
  for (s32 i = 0; i < SKELETON->COUNT; ++i) {
    if ((JOINTS[i].FLAGS & JOINT_TAGGED) && JointNameHasWord(PORT_PTR(char, JOINTS[i].NAME), (char *)NAME)) {
      return i;
    }
  }
  return -1;
}

// the node's own matrix concatenated with the skeleton's joint matrix, as ActorGetJointPosition and ActorGetJointScale build it
static u8 joint_matrix(const GNode *NODE, s32 INDEX, Mtx ROOT) {
  const GInfo *SKELETON = joint_skeleton(NODE);
  if (SKELETON == NULL || INDEX < 0 || INDEX >= SKELETON->COUNT) return 0;
  const GNode *MATRIX_OWNER = NODE;
  while (MATRIX_OWNER != NULL && MATRIX_OWNER->MATRICES == NULL) MATRIX_OWNER = MATRIX_OWNER->parent;
  if (MATRIX_OWNER == NULL) return 0;

  if (NODE->ORDER == POSE_MATRIX) {
    PSMTXCopy((f32 (*)[4])NODE->m10, ROOT);
  } else if (NODE->ORDER >= POSE_XYZ && NODE->ORDER <= POSE_QUATERNION) {
    Mtx AXIS;
    PSMTXScale(ROOT, NODE->TRS.S[0], NODE->TRS.S[1], NODE->TRS.S[2]);
    if (NODE->ORDER == POSE_QUATERNION) {
#ifdef PORT_AURORA
      Quaternion Q = {NODE->TRS.T[0], NODE->TRS.T[1], NODE->TRS.T[2], NODE->TRS.R[0]};
      C_MTXQuat(AXIS, &Q);
#else
      f32 Q[] = {NODE->TRS.T[0], NODE->TRS.T[1], NODE->TRS.T[2], NODE->TRS.R[0]};
      C_QUATMtx(Q, AXIS);
#endif
      PSMTXConcat(AXIS, ROOT, ROOT);
      PSMTXConcat(AXIS, ROOT, ROOT);
    } else {
      static const u8 AXES[6][3] = {{0, 1, 2}, {1, 2, 0}, {2, 0, 1}, {0, 2, 1}, {1, 0, 2}, {2, 1, 0}};
      const u8 *ORDER = AXES[NODE->ORDER - POSE_XYZ];
      for (s32 i = 0; i < 3; ++i) {
        const u8 INDEX_AXIS = ORDER[i];
        PSMTXRotRad(AXIS, 'X' + INDEX_AXIS, ROTATION_SCALE.VALUE * NODE->TRS.R[INDEX_AXIS]);
        PSMTXConcat(AXIS, ROOT, ROOT);
      }
    }
    PSMTXTrans(AXIS, NODE->TRS.T[0], NODE->TRS.T[1], NODE->TRS.T[2]);
    PSMTXConcat(AXIS, ROOT, ROOT);
  } else {
    return 0;
  }
  PSMTXConcat(ROOT, MATRIX_OWNER->MATRICES[INDEX], ROOT);
  return 1;
}

u8 port_gnode_joint_position(const GNode *NODE, s32 INDEX, Vec *POSITION) {
  Mtx ROOT;
  if (!joint_matrix(NODE, INDEX, ROOT)) return 0;
  const GInfo *SKELETON = joint_skeleton(NODE);
  const SkeletonJoint *JOINTS = PORT_PTR(SkeletonJoint, SKELETON->JOINTS);
  const SkeletonJoint *JOINT = &JOINTS[INDEX];
  Vec LOCAL = {0.0f, 0.0f, 0.0f};
  if (JOINT->FLAGS & JOINT_HAS_ROTATE_PIVOT) {
    LOCAL.x = JOINT->TRANSFORM.ROTATE_PIVOT[0];
    LOCAL.y = JOINT->TRANSFORM.ROTATE_PIVOT[1];
    LOCAL.z = JOINT->TRANSFORM.ROTATE_PIVOT[2];
  }
  PSMTXMultVec(ROOT, &LOCAL, POSITION);
  return 1;
}
#endif
#pragma pop

/* tu file ActorGetJointScale */
#pragma push
#pragma force_active on
// how large a joint is in the world, measured along its x axis
f32 ActorGetJointScale(GNode *NODE, s32 INDEX) {
#ifndef __MWERKS__
  Mtx MATRIX;
  Vec AXIS;

  CHECK_NOT_NULL(NODE, 0x102)
  if (NODE->ORDER < POSE_XYZ || NODE->ORDER > POSE_QUATERNION) {
    DebugStop("GUtil.h", (void *)0xB8, "GPoseGetMtx():\210\331\217\355\202\310\203^\203C\203v\202\305\202\267");
  }
  if (!joint_matrix(NODE, INDEX, MATRIX)) return 0.0f;
#else
  Mtx MATRIX;
  Vec AXIS;
  Mtx *MATRICES;

  CHECK_NOT_NULL(NODE, 0x102)
  MATRICES = matrices_of(NODE);
  skeleton_of(NODE);
  pose_matrix(NODE, MATRIX);
  PSMTXConcat(MATRIX, MATRICES[INDEX], MATRIX);
#endif
  MATRIX[0][3] = FRAME_ZERO;
  MATRIX[1][3] = FRAME_ZERO;
  MATRIX[2][3] = FRAME_ZERO;
  AXIS.x = (1.0f);
  AXIS.y = FRAME_ZERO;
  AXIS.z = FRAME_ZERO;
  PSMTXMultVec(MATRIX, &AXIS, &AXIS);
  return PSVECMag(&AXIS);
}
#pragma pop

/* tu file ActorUpdate */
#pragma push
#pragma use_lmw_stmw on

#pragma force_active on
// works out an actor's matrices, skin, shape and particles for the frame it is at
void ActorUpdate(GNode *NODE) {
  GInfo *SKELETON;
  Model8006CFD0 *MODEL;
  const u32 *SHAPE;
  Mtx *MATRICES;
  Mtx *SKIN;
  s32 i;
  SkeletonJoint *JOINT;
  CHECK_NOT_NULL(NODE, 0x120)
  if (NODE->MATRICES != NULL) {
    SKELETON = skeleton_of(NODE);
    animation_of(NODE);
    MODEL = model_of(NODE);
    SHAPE = shape_of(NODE);
    MATRICES = matrices_of(NODE);
    SKIN = skin_matrices_of(NODE);
    JOINT = PORT_PTR(SkeletonJoint, SKELETON->JOINTS);
    copy_rest_pose(MATRICES, SKELETON, &i, &JOINT);
    ActorPose(NODE);
    SkeletonToModelSpace(NODE, PORT_PTR(SkeletonJoint, SKELETON->JOINTS), MATRICES, SKIN);
    if (SHAPE != NULL) {
      ShapeMorph(NODE);
    }
    if (MODEL != NULL && PORT_PTR(SkinHdr8006D534, MODEL->skin) != NULL) {
      SkinUpdate(NODE);
    }
    if (NODE->PARTICLES != NULL) {
      ParticlesUpdate(NODE);
    }
  }
}
#pragma pop

/* tu file ActorUpdateMatrices */
#pragma push
#pragma use_lmw_stmw on

#pragma force_active on
// only the matrices
void ActorUpdateMatrices(GNode *NODE) {
  GInfo *SKELETON;
  Mtx *MATRICES;
  s32 i;
  SkeletonJoint *JOINT;

  CHECK_NOT_NULL(NODE, 0x150)
  if (NODE->MATRICES != NULL) {
    SKELETON = skeleton_of(NODE);
    animation_of(NODE);
    model_of(NODE);
    MATRICES = matrices_of(NODE);
    JOINT = PORT_PTR(SkeletonJoint, SKELETON->JOINTS);
    copy_rest_pose(MATRICES, SKELETON, &i, &JOINT);
    ActorPose(NODE);
    SkeletonToModelSpace(NODE, PORT_PTR(SkeletonJoint, SKELETON->JOINTS), MATRICES, NULL);
  }
}
#pragma pop

/* tu file ActorUpdateAndDraw */
#pragma push
#pragma use_lmw_stmw on

#pragma force_active on
// works out an actor and draws it
void ActorUpdateAndDraw(GNode *NODE) {
  CHECK_NOT_NULL(NODE, 0x16C)
  ActorUpdate(NODE);
  ActorAddDraw(NODE);
}
#pragma pop

/* tu file ActorGetSkeleton */
#pragma push
#pragma force_active on
// the skeleton an actor uses, its own or the one of a parent. the next ones are the same for its other files and buffers
GInfo *ActorGetSkeleton(GNode *NODE) {
  while (NODE != NULL) {
    if (NODE->SKELETON != NULL) {
      return NODE->SKELETON;
    }
    NODE = NODE->parent;
  }
  return NULL;
}
#pragma pop

/* tu file ActorGetAnimation */
#pragma push
#pragma force_active on
void *ActorGetAnimation(void *ACTOR) {
  GNode *NODE = ACTOR;
  while (NODE != NULL) {
    if (NODE->ANIMATION != NULL) {
      return NODE->ANIMATION;
    }
    NODE = NODE->parent;
  }
  return NULL;
}
#pragma pop

/* tu file ActorGetModel */
#pragma push
#pragma force_active on
void *ActorGetModel(void *ACTOR) {
  GNode *NODE = ACTOR;
  while (NODE != NULL) {
    if (NODE->MODEL != NULL) {
      return NODE->MODEL;
    }
    NODE = NODE->parent;
  }
  return NULL;
}
#pragma pop

/* tu file ActorGetTextures */
#pragma push
#pragma force_active on
// the textures
void *ActorGetTextures(GNode *NODE) {
  while (NODE != NULL) {
    void *RESOURCE = NODE->TEXTURES;
    if (RESOURCE != NULL) {
      return RESOURCE;
    }
    NODE = NODE->parent;
  }
  return NULL;
}
#pragma pop

/* tu file ActorGetShape */
#pragma push
#pragma force_active on
// the shape
void *ActorGetShape(void *ACTOR) {
  GNode *NODE = ACTOR;
  while (NODE != NULL) {
    if (NODE->SHAPE != NULL) {
      return NODE->SHAPE;
    }
    NODE = NODE->parent;
  }
  return NULL;
}
#pragma pop

/* tu file ActorGetSkinVertices */
#pragma push
#pragma force_active on
PORT_C_BEGIN
struct Cam80375590 *CameraGet(void);
PORT_C_END

// the vertices the skin moved. there are two sets, the one of this picture is taken
u16 *ActorGetSkinVertices(GNode *ACTOR) {
  u16 *VERTICES;
  GNode *NODE;

  for (NODE = ACTOR; NODE != NULL; NODE = NODE->parent) {
    if (NODE->SKIN_VERTICES != NULL) {
      VERTICES = NODE->SKIN_VERTICES;
      goto found;
    }
  }
  return NULL;
found:
  if (CameraGet()->x3 & 1) {
    VERTICES += ((PORT_PTR(SkinHdr8006D534, search_model(NODE)->skin)->nverts * 12 + 0x1f) & ~0x1f) / 2;
  }
  return VERTICES;
}
#pragma pop

/* tu file ActorGetShapePositions */
#pragma push
#pragma force_active on
// the positions and the normals of the shape
void *ActorGetShapePositions(void *ACTOR) {
  GNode *NODE = ACTOR;
  while (NODE != NULL) {
    void *BUFFER = NODE->SHAPE_POSITIONS;
    if (BUFFER != NULL) {
      return BUFFER;
    }
    NODE = NODE->parent;
  }
  return NULL;
}
#pragma pop

/* tu file ActorGetShapeNormals */
#pragma push
#pragma force_active on
void *ActorGetShapeNormals(void *ACTOR) {
  GNode *NODE = ACTOR;
  while (NODE != NULL) {
    void *BUFFER = NODE->SHAPE_NORMALS;
    if (BUFFER != NULL) {
      return BUFFER;
    }
    NODE = NODE->parent;
  }
  return NULL;
}
#pragma pop

/* tu file ActorGetMatrices */
#pragma push
#pragma force_active on
// the matrices of the joints, and those the skin is moved by
void *ActorGetMatrices(void *ACTOR) {
  GNode *NODE = ACTOR;
  while (NODE != NULL) {
    void *BUFFER = NODE->MATRICES;
    if (BUFFER != NULL) {
      return BUFFER;
    }
    NODE = NODE->parent;
  }
  return NULL;
}
#pragma pop

/* tu file ActorGetSkinMatrices */
#pragma push
#pragma force_active on
void *ActorGetSkinMatrices(void *ACTOR) {
  GNode *NODE = ACTOR;
  while (NODE != NULL) {
    void *BUFFER = NODE->SKIN_MATRICES;
    if (BUFFER != NULL) {
      return BUFFER;
    }
    NODE = NODE->parent;
  }
  return NULL;
}
#pragma pop

/* tu file ActorGetFrame */
#pragma push
#pragma force_active on
// the frame an actor is at
f32 ActorGetFrame(void *NODE) {
  return ((const GNode *)NODE)->FRAME;
}
#pragma pop

/* tu file ActorGetWeight */
#pragma push
#pragma force_active on
// how much an animation counts in a blend, from 0 to 1
f32 ActorGetWeight(void *NODE) {
  return ((const GNode *)NODE)->WEIGHT;
}
#pragma pop

/* tu file ActorCountAnimations */
#pragma push
#pragma force_active on
// how many animations an actor blends
s32 ActorCountAnimations(u8 *ACTOR) {
  GNode *NODE = (GNode *)ACTOR;
  s32 COUNT = 1;
  while ((NODE = NODE->CHILD) != NULL) {
    COUNT++;
  }
  return COUNT;
}
#pragma pop

/* tu file ActorAdvance */
#pragma push
#pragma force_active on
// moves the animation on by one tick, with the ones it is blended with. the marks it passes stay in MARKS until the next tick
void ActorAdvance(GNode *NODE) {
  f32 BEFORE;
  f32 NOW = NODE->SPEED;
  Anim8006387C *ANIMATION = animation_of(NODE);

  if (ANIMATION != NULL) {
    NODE->flags &= ~NODE_ENDED;
    if (NODE->flags & NODE_PAUSED) {
      return;
    }
    if (NODE->CHILD != NULL) {
      ActorAdvance(NODE->CHILD);
    }
    BEFORE = NODE->FRAME;
    NOW = BEFORE + NOW;
    NODE->FRAME = NOW;
    if (NODE->flags & NODE_REPEATS_PART) {
      if (ActorHasMark(NODE, MOTION_KEY_HOLD_END)) {
        NODE->FRAME = AnimFindMarkBefore(animation_of(NODE), NOW, MOTION_KEY_HOLD);
      }
    }
    // it may run backwards
    if (BEFORE > NOW) {
      swap_floats(&BEFORE, &NOW);
    }
    AnimMarksBetween(ANIMATION, NODE->MARKS, BEFORE, NOW);
    if (NODE->FRAME >= ANIMATION->LAST_FRAME || NODE->FRAME <= ANIMATION->FIRST_FRAME) {
      if (loops(NODE, ANIMATION)) {
        // starts over, and the marks between the start and the new frame count as well
        u16 MORE[MARKS_AT_ONCE];
        if (NODE->FRAME >= ANIMATION->LAST_FRAME) {
          NODE->FRAME -= ANIMATION->LAST_FRAME - ANIMATION->FIRST_FRAME;
          NOW = NODE->FRAME;
          BEFORE = ANIMATION->FIRST_FRAME - 1;
        } else if (NODE->FRAME <= ANIMATION->FIRST_FRAME) {
          NODE->FRAME += ANIMATION->LAST_FRAME - ANIMATION->FIRST_FRAME;
          BEFORE = NODE->FRAME - (1.0f);
          NOW = ANIMATION->LAST_FRAME;
        }
        if (BEFORE > NOW) {
          swap_floats(&BEFORE, &NOW);
        }
        if (AnimMarksBetween(ANIMATION, MORE, BEFORE, NOW) > 0) {
          GAnimSetFlags(NODE->MARKS, MORE, NODE->MARKS);
        }
      } else {
        if (NODE->FRAME >= ANIMATION->LAST_FRAME) {
          NODE->FRAME = ANIMATION->LAST_FRAME;
        } else if (NODE->FRAME <= ANIMATION->FIRST_FRAME) {
          NODE->FRAME = ANIMATION->FIRST_FRAME;
        }
      }
      NODE->flags |= NODE_ENDED;
    }
  }
}
#pragma pop

/* tu file ActorSetFrame */
#pragma push
#pragma force_active on
// puts an actor at a frame of its animation, at the last one for a frame outside of it, with the marks of that frame
void ActorSetFrame(GNode *NODE, f32 FRAME) {
  Anim8006387C *ANIMATION = animation_of(NODE);
  if (ANIMATION != NULL) {
    AnimMarks *ENTRY;
    NODE->flags &= ~NODE_ENDED;
    if (FRAME < FRAME_ZERO || FRAME > ANIMATION->LAST_FRAME) {
      FRAME = ANIMATION->LAST_FRAME;
      NODE->flags |= NODE_ENDED;
    }
    if (FRAME <= ANIMATION->FIRST_FRAME) {
      FRAME = ANIMATION->FIRST_FRAME;
    }
    NODE->MARKS[0] = NO_MARK;
    NODE->MARKS[1] = NO_MARK;
    NODE->MARKS[2] = NO_MARK;
    NODE->MARKS[3] = NO_MARK;
    ENTRY = AnimMarksAt(ANIMATION, FRAME);
    if (ENTRY != NULL) {
      s32 i;
      for (i = 0; i < ENTRY->COUNT; i++) {
        NODE->MARKS[i] = ENTRY->MARKS[i];
      }
    }
    NODE->FRAME = FRAME;
  }
}
#ifndef __MWERKS__
PORT_C_ENTRY void port_gnode_set_frame(GNode *NODE, f32 FRAME) {
  ActorSetFrame(NODE, FRAME);
}
#endif
#pragma pop

/* tu file GActorBlendCreate */
#pragma push
#pragma force_active on
// GActorBlendCreate() of GActor.c: starts another animation. the old one goes on in a new actor below this one, and at first
// it alone counts. with BLENDS_AT_MOST animations the older ones go
void GActorBlendCreate(GNode *NODE, Anim8006387C *ANIMATION, sptr RELEASE) {
  extern s32 GActorBlendDelete(void *ACTOR, void *RELEASE);
  GNode *OLD;

  if (NODE == NULL) {
    // "was handed NULL"
    DebugStop("GActor.c", (void *)0x2B2, "GActorBlendCreate():NULL\202\360\223n\202\263\202\352\202\334\202\265\202\275");
  }
  if (ActorCountAnimations((u8 *)NODE) == BLENDS_AT_MOST) {
    GActorBlendDelete(NODE, (void *)RELEASE);
  }
  OLD = GActorCreate();
  {
    GNode *OLDER = NODE->CHILD;
    NODE->CHILD = OLD;
    OLD->CHILD = OLDER;
  }
  OLD->FRAME = NODE->FRAME;
  OLD->SPEED = NODE->SPEED;
  OLD->WEIGHT = NODE->WEIGHT;
  OLD->flags |= NODE->flags & (NODE_LOOPS | NODE_PLAYS_ONCE | NODE_PAUSED);
  OLD->flags &= ~NODE_ENDED;
  OLD->parent = NODE;
  OLD->ANIMATION = NODE->ANIMATION;
  PSMTXCopy(NODE->m10, OLD->m10);
  NODE->WEIGHT = FRAME_ZERO;
  NODE->ANIMATION = ANIMATION;
  ActorSetFrame(NODE, FRAME_ZERO);
}
#pragma pop

/* tu file ActorDeleteBlended */
#pragma push
#pragma use_lmw_stmw on
#pragma force_active on
// gives up the older animations of a blend. without RELEASE their files stay with whoever loaded them
void ActorDeleteBlended(GNode *NODE, uptr RELEASE) {
  if (NODE != NULL) {
    if (NODE->CHILD != NULL) {
      ActorDeleteBlended(NODE->CHILD, RELEASE);
      NODE->CHILD = NULL;
    }
    if ((u8)RELEASE == 0) {
      NODE->ANIMATION = NULL;
    }
    ActorDelete(NODE);
  }
}
#pragma pop

/* tu file GActorBlendDelete */
#pragma push
#pragma force_active on
// GActorBlendDelete() of GActor.c: only the newest animation is left
s32 GActorBlendDelete(void *ACTOR, void *RELEASE) {
  GNode *NODE = ACTOR;
  GNode *OLD;
  if (ACTOR == NULL) {
    // "was handed NULL"
    DebugStop(("GActor.c"), (void *)(0x2D8), "GActorBlendDelete():NULL\202\360\223n\202\263\202\352\202\334\202\265\202\275");
  }
  OLD = NODE->CHILD;
  if (OLD == NULL) {
    return 0;
  }
  ActorDeleteBlended(OLD, (uptr)RELEASE);
  NODE->CHILD = NULL;
  NODE->WEIGHT = 1.0f;
  return 1;
}
#pragma pop

/* tu file ActorHasMark */
#pragma push
#pragma force_active on
// whether the animation has passed a mark in this tick
u8 ActorHasMark(GNode *NODE, u16 MARK) {
  s32 i;
  for (i = 0; i < MARKS_AT_ONCE; i++) {
    if (NODE->MARKS[i] == MARK) {
      return 1;
    }
  }
  return 0;
}
#pragma pop

/* tu file ActorMatchMark */
#pragma push
#pragma force_active on
// the first of the marks in a list that the animation has passed in this tick, NO_MARK for none. the list ends in NO_MARK
u16 ActorMatchMark(GNode *NODE, u16 *LIST) {
  int i;
  u16 MARK;
  u16 *WANTED;
  for (i = 0; i < MARKS_AT_ONCE; i++) {
    MARK = NODE->MARKS[i];
    if (MARK != NO_MARK) {
      for (WANTED = LIST; *WANTED != NO_MARK; WANTED++) {
        if (*WANTED == MARK) return MARK;
      }
    }
  }
  return NO_MARK;
}
#pragma pop

/* tu file ActorListMarks */
#pragma push
#pragma force_active on
// every mark of the animation, and how many
s32 ActorListMarks(GNode *NODE, u16 *OUT) {
  return AnimListMarks(animation_of(NODE), OUT);
}
#pragma pop

/* tu file ActorFindMark */
#pragma push
#pragma force_active on
// the first frame with a mark, or the next one after a frame
s32 ActorFindMark(GNode *NODE, s32 MARK) {
#ifdef __MWERKS__
  return (*(s32 (*)(void *, s32, s32))&AnimFindMarkAfter)(animation_of(NODE), -1, MARK);
#else
  return AnimFindMarkAfter(animation_of(NODE), -1, (u16)MARK);
#endif
}
#pragma pop

/* tu file ActorFindMarkAfter */
#pragma push
#pragma force_active on
s32 ActorFindMarkAfter(u8 *NODE, s32 AFTER, u16 MARK) {
  return AnimFindMarkAfter(animation_of((GNode *)NODE), AFTER, MARK);
}
#pragma pop

/* tu file ActorHasAnyMark */
#pragma push
#pragma force_active on
// whether there was any mark
u8 ActorHasAnyMark(GNode *NODE) {
  int i;
  for (i = 0; i < MARKS_AT_ONCE; i++) {
    if (NODE->MARKS[i] != NO_MARK) return 1;
  }
  return 0;
}
#pragma pop

/* tu file ActorSetColor */
#pragma push
#pragma force_active on
void ActorSetColor(GNode *NODE, s32 RED, s32 GREEN, s32 BLUE) {
  NODE->col.r = RED;
  NODE->col.g = GREEN;
  NODE->col.b = BLUE;
}
#pragma pop

/* tu file ActorSetAlpha */
#pragma push
#pragma force_active on
void ActorSetAlpha(GNode *NODE, u8 ALPHA) {
  NODE->col.a = ALPHA;
  if (ALPHA != 0xFF) {
    NODE->flags |= NODE_TRANSLUCENT;
    return;
  }
  NODE->flags &= ~NODE_TRANSLUCENT;
}
#pragma pop

/* tu file ActorSetLight */
#pragma push
#pragma force_active on
// which of the lights falls on an actor, and whether the point lights do
void ActorSetLight(GNode *NODE, s32 LIGHT, u8 POINT_LIGHTS) {
  NODE->LIGHT = LIGHT;
  NODE->LIGHT_MASK = 1 << LIGHT;
  if (POINT_LIGHTS) {
    NODE->LIGHT_MASK |= 0xf0;
  }
}
#pragma pop

/* tu file ActorSetOpaqueAlpha */
#pragma push
#pragma force_active on
void ActorSetOpaqueAlpha(void *NODE, u8 ALPHA) {
  ((GNode *)NODE)->OPAQUE_ALPHA = ALPHA;
}
#pragma pop

/* tu file ActorSetAnimation */
#pragma push
#pragma force_active on
// gives an actor another animation from a file, at its first frame, and lets the old one go. the ones below do the same with
// its model, its skeleton and its textures
void ActorSetAnimation(GNode *NODE, void *PATH) {
  Anim8006387C *OLD = (Anim8006387C *)NODE->ANIMATION;
  Anim8006387C *LOADED = AnimLoadWithFlags((sptr)PATH, 0);
  if (LOADED != NODE->ANIMATION) {
    NODE->ANIMATION = LOADED;
    ActorSetFrame(NODE, LOADED->FIRST_FRAME);
  }
  if (OLD != NULL) {
    AnimRelease(OLD);
  }
}
#pragma pop

/* tu file ActorSetModel */
#pragma push
#pragma force_active on
void ActorSetModel(void *ACTOR, void *PATH) {
  GNode *NODE = (GNode *)ACTOR;
  void *OLD;
  void *LOADED;

  OLD = NODE->MODEL;
  LOADED = ModelLoadWithFlags((sptr)PATH, 0);
  if (LOADED != NODE->MODEL) {
    NODE->MODEL = LOADED;
  }
  if (OLD != NULL) {
    ModelRelease(OLD);
  }
}
#pragma pop

/* tu file ActorSetSkeleton */
#pragma push
#pragma force_active on
void ActorSetSkeleton(void *ACTOR, void *PATH) {
  GNode *NODE = ACTOR;
  GInfo *OLD = NODE->SKELETON;
  GInfo *LOADED = (GInfo *)SkeletonLoadWithFlags((sptr)PATH, 0);
  if (LOADED != NODE->SKELETON) {
    NODE->SKELETON = LOADED;
  }
  if (OLD != NULL) {
    SkeletonRelease(OLD);
  }
}
#pragma pop

/* tu file ActorSetTextures */
#pragma push
struct ResFixHdr *TexturesLoadWithFlags(char *PATH, u16 FLAGS);

#pragma force_active on
void ActorSetTextures(void *ACTOR, char *PATH) {
  GNode *NODE = ACTOR;
  struct ResFixHdr *OLD = NODE->TEXTURES;
  struct ResFixHdr *LOADED = TexturesLoadWithFlags(PATH, 0);
  if (LOADED != NODE->TEXTURES) {
    NODE->TEXTURES = LOADED;
  }
  if (OLD != NULL) {
    TexturesRelease(OLD);
  }
}
#pragma pop

/* tu file ActorSetTexturesWithFlags */
#pragma push
#pragma force_active on
void ActorSetTexturesWithFlags(void *ACTOR, char *PATH, u16 FLAGS) {
  GNode *NODE = ACTOR;
  struct ResFixHdr *OLD = NODE->TEXTURES;
  struct ResFixHdr *LOADED = TexturesLoadWithFlags(PATH, FLAGS);
  if (LOADED != NODE->TEXTURES) {
    NODE->TEXTURES = LOADED;
  }
  if (OLD != NULL) {
    TexturesRelease(OLD);
  }
}
#pragma pop

/* tu file ActorAfterimageHead */
#pragma push
#pragma force_active on
// the actor at the head of a row of afterimages. each one hangs below the one before it
GNode *ActorAfterimageHead(GNode *NODE) {
  for (;;) {
    GNode *PARENT = NODE->parent;
    if (PARENT == NULL || PARENT->next == NULL) {
      break;
    }
    NODE = PARENT;
  }
  return NODE;
}
#pragma pop

/* tu file ActorAfterimageIndex */
#pragma push
#pragma force_active on
// how many come before an afterimage in its row
s32 ActorAfterimageIndex(GNode *NODE) {
  GNode *AT;
  GNode *PARENT;
  s32 COUNT;

  AT = NODE;
  for (;;) {
    PARENT = AT->parent;
    if (PARENT == NULL || PARENT->next == NULL) {
      break;
    }
    AT = PARENT;
  }
  COUNT = 0;
  for (;;) {
    if (AT == NODE) {
      return COUNT;
    }
    if (AT->next == NULL) {
      break;
    }
    AT = AT->next;
    COUNT++;
  }
  return 0;
}
#pragma pop

/* tu file ActorCountAfterimages */
#pragma push
#pragma force_active on
// how many afterimages the row has
s32 ActorCountAfterimages(GNode *NODE) {
  GNode *AT = ActorAfterimageHead(NODE);
  s32 COUNT = 0;
  for (;;) {
    AT = AT->next;
    if (AT == NULL) {
      break;
    }
    COUNT++;
  }
  return COUNT;
}
#pragma pop

/* tu file ActorFadeAfterimage */
#pragma push
#pragma force_active on
// an afterimage has the base colour of the actor and fades towards the end of the row
void ActorFadeAfterimage(GNode *NODE) {
  GNode *HEAD = ActorAfterimageHead(NODE);
  if (HEAD != NULL) {
    s32 COUNT = ActorCountAfterimages(NODE);
    s32 INDEX = ActorAfterimageIndex(NODE);
    u8 ALPHA = HEAD->col.a;
    Rgba8 COLOR = HEAD->base;
    s32 LEFT = ALPHA - ALPHA * INDEX / (COUNT + 1);
    COLOR.a = LEFT * COLOR.a / 255;
    ActorSetAlpha(NODE, COLOR.a);
    ActorSetColor(NODE, COLOR.r, COLOR.g, COLOR.b);
  }
}
#pragma pop

/* tu file ActorCopyPose */
#pragma push
#pragma use_lmw_stmw on

#pragma force_active on
// gives an afterimage the pose of the one before it
void ActorCopyPose(GNode *FROM, GNode *TO) {
  GInfo *SKELETON;
  s32 i;
  if (FROM != NULL && TO != NULL) {
    SKELETON = ActorGetSkeleton(FROM);
    for (i = 0; i < SKELETON->COUNT; i++) {
      PSMTXCopy(FROM->MATRICES[i], TO->MATRICES[i]);
    }
    if (FROM->SKIN_MATRICES != NULL) {
      for (i = 0; i < SKELETON->COUNT; i++) {
        PSMTXCopy(FROM->SKIN_MATRICES[i], TO->SKIN_MATRICES[i]);
      }
      SkinUpdate(TO);
    }
    PSMTXCopy(FROM->m10, TO->m10);
    if (FROM->PARTICLES != NULL) {
      ParticlesCopy(FROM, TO);
    }
    TO->FRAME = FROM->FRAME;
  }
}
#pragma pop

/* tu file ActorAddAfterimages */
#pragma push
// tu reverse
// tu pragma defer_codegen on
#pragma use_lmw_stmw on

#pragma force_active on
// makes a row of COUNT afterimages behind an actor. FLAGS go to each of them
void ActorAddAfterimages(GNode *NODE, s32 COUNT, M2C_UNK FLAGS) {
  GNode *IMAGE;
  if (COUNT - 1 < 0) return;
  IMAGE = GActorCreate();
  IMAGE->flags |= NODE->flags | FLAGS;
  IMAGE->parent = NODE;
  IMAGE->f90 = NODE->f90;
  NODE->next = IMAGE;
  ActorPrepare(IMAGE);
  IMAGE->LAYER = NODE->LAYER;
  ActorCopyPose(NODE, IMAGE);
  ActorAddAfterimages(IMAGE, COUNT - 1, FLAGS);
  ActorFadeAfterimage(IMAGE);
  (void)&COUNT;
}
#pragma pop
