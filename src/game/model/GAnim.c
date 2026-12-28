#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"
#include "game/proto/system_functions.h"
#include "game/proto/GAnim.h"
#include "game/model/model_record_names.h"
#include "game/model/anim_marks.h"
#include "game/gxcolor.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
extern const f32 lbl_803774F4;
extern const f32 lbl_803774FC;
extern const f32 lbl_80377500;
extern const f32 lbl_80377504;
extern const f32 lbl_80377508;
extern const f64 lbl_80377510;
// they put the numbers of this file in the original order
static f32 SEED_F0(void) { return 1.0f; }
static f32 SEED_F4(void) { return 0.0f; }
static f32 SEED_F8(void) { return 0.01745329238474369f; }
static f32 SEED_FC(void) { return 300000.0f; }
static f32 SEED_500(void) { return -2.0f; }
static f32 SEED_504(void) { return 3.0f; }
static f32 SEED_508(void) { return 2.0f; }
static f32 SEED_SIGNED(s32 VALUE) { return (f32)VALUE; }
static f32 SEED_518(void) { return 0.001f; }
static f32 SEED_51C(void) { return 0.1f; }
static f32 SEED_UNSIGNED(u32 VALUE) { return (f32)VALUE; }
static void tu_pool_lbl_80274418(const char **P) {
  P[0] = "GAnim.c";
  P[1] = "\203u\203\214\203\223\203h\220\224\203I\201[\203o\201[";
  P[2] = "GUtil.h";
  P[3] = "MTXRotDegOrder():\210\331\217\355\202\310\203^\203C\203v\202\305\202\267";
  P[4] = "GANIM_FLAG_DIRECT\203A\203j\203\201\202\311\202\315\226\242\221\316\211\236";
  P[5] = "GAnimSetFlags():\223o\230^\203t\203\211\203O\202\252\203I\201[\203o\201[";
}

/* tu file ActorPose */
#pragma push
#pragma use_lmw_stmw on

#include "game/model/node.h"
#include "game/mtx.h"
#include "game/quat.h"

// an animation in a blend and how far its tracks are worked off
typedef struct Layer {
  GNode *NODE;
  Anim8006387C *ANIMATION;
  Track8006393C *TRACK;
  u8 DONE;
} Layer;
#define LAYERS_AT_MOST 4
// a transform as a row of numbers, and a joint with its transform like that
#define NUMBERS(TRANSFORM) ((f32 *)&(TRANSFORM))
typedef struct JointNumbers {
  u8 pad0[0x40];
  f32 TRANSFORM[JOINT_NUMBERS];
} JointNumbers;
PORT_LAYOUT(JointNumbersLayout, PORT_OFFSET(JointNumbers, TRANSFORM) == PORT_OFFSET(SkeletonJoint, TRANSFORM))

Anim8006387C *ActorGetAnimation(GNode *NODE);
GInfo *ActorGetSkeleton(GNode *NODE);
Mtx *ActorGetMatrices(GNode *NODE);
f32 ActorGetFrame(GNode *NODE);
f32 ActorGetWeight(GNode *NODE);
#ifdef PORT_GAME_SDK
void PSMTXRotRad(Mtx m, char axis, f32 rad);

void PSMTXConcat(Mtx a, Mtx b, Mtx ab);
void PSMTXIdentity(Mtx m);
void PSMTXQuat(Mtx m, Quaternion *q);
void C_QUATMtx(Quaternion *q, Mtx m);
void C_QUATSlerp(Quaternion *p, Quaternion *q, Quaternion *r, f32 t);
#endif

#define DEGREE (0.0174532924f)

// MTXRotDegOrder() of GUtil.h: turns by angles in degrees, around the axes in the order of the joint
static inline void turn(Mtx OUT, Mtx AXIS, u16 ORDER, f32 X, f32 Y, f32 Z) {
  PSMTXIdentity(OUT);
  switch (ORDER) {
  case 1:
    if (0.0f != X) {
      PSMTXRotRad(OUT, 'X', DEGREE * X);
    }
    if (0.0f != Y) {
      PSMTXRotRad(AXIS, 'Y', DEGREE * Y);
      PSMTXConcat(AXIS, OUT, OUT);
    }
    if (0.0f != Z) {
      PSMTXRotRad(AXIS, 'Z', DEGREE * Z);
      PSMTXConcat(AXIS, OUT, OUT);
    }
    break;
  case 2:
    if (0.0f != Y) {
      PSMTXRotRad(OUT, 'Y', DEGREE * Y);
    }
    if (0.0f != Z) {
      PSMTXRotRad(AXIS, 'Z', DEGREE * Z);
      PSMTXConcat(AXIS, OUT, OUT);
    }
    if (0.0f != X) {
      PSMTXRotRad(AXIS, 'X', DEGREE * X);
      PSMTXConcat(AXIS, OUT, OUT);
    }
    break;
  case 3:
    if (0.0f != Z) {
      PSMTXRotRad(OUT, 'Z', DEGREE * Z);
    }
    if (0.0f != X) {
      PSMTXRotRad(AXIS, 'X', DEGREE * X);
      PSMTXConcat(AXIS, OUT, OUT);
    }
    if (0.0f != Y) {
      PSMTXRotRad(AXIS, 'Y', DEGREE * Y);
      PSMTXConcat(AXIS, OUT, OUT);
    }
    break;
  case 4:
    if (0.0f != X) {
      PSMTXRotRad(OUT, 'X', DEGREE * X);
    }
    if (0.0f != Z) {
      PSMTXRotRad(AXIS, 'Z', DEGREE * Z);
      PSMTXConcat(AXIS, OUT, OUT);
    }
    if (0.0f != Y) {
      PSMTXRotRad(AXIS, 'Y', DEGREE * Y);
      PSMTXConcat(AXIS, OUT, OUT);
    }
    break;
  case 5:
    if (0.0f != Y) {
      PSMTXRotRad(OUT, 'Y', DEGREE * Y);
    }
    if (0.0f != X) {
      PSMTXRotRad(AXIS, 'X', DEGREE * X);
      PSMTXConcat(AXIS, OUT, OUT);
    }
    if (0.0f != Z) {
      PSMTXRotRad(AXIS, 'Z', DEGREE * Z);
      PSMTXConcat(AXIS, OUT, OUT);
    }
    break;
  case 6:
    if (0.0f != Z) {
      PSMTXRotRad(OUT, 'Z', DEGREE * Z);
    }
    if (0.0f != Y) {
      PSMTXRotRad(AXIS, 'Y', DEGREE * Y);
      PSMTXConcat(AXIS, OUT, OUT);
    }
    if (0.0f != X) {
      PSMTXRotRad(AXIS, 'X', DEGREE * X);
      PSMTXConcat(AXIS, OUT, OUT);
    }
    break;
  default:
    // "strange type"
    DebugStop("GUtil.h", (void *)0xED, "MTXRotDegOrder():\210\331\217\355\202\310\203^\203C\203v\202\305\202\267");
    break;
  }
}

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

// how the console turns its 16 bit numbers into floats
static inline void setGQR5(register u32 FORMAT) {
#ifdef __MWERKS__
  asm { mtspr GQR5, FORMAT }
#else
  port_gqr[5] = FORMAT;
#endif
}

#ifndef PORT_GAME_SDK
// the game scales through gqr5 (setGQR5), which aurora's __OSf32tos16 ignores
#define __OSf32tos16 port_f32tos16_gqr5
#endif
#ifdef __MWERKS__
inline s16 __OSf32tos16(register f32 inF) {
#else
static inline s16 __OSf32tos16(f32 inF) {
#endif
  register s16 out;
  u32 tmp;
  register u32 *tmpPtr = &tmp;
#ifdef __MWERKS__
  asm {
    psq_st inF, 0(tmpPtr), 0x1, 5
    lha out, 0(tmpPtr)
  }
#else
  out = (s16)port_psq_st1(inF, 5);
#endif
  return out;
}

// lists the animations of a blend, the newest first
static inline s32 list_layers(Layer *LAYERS, GNode *NODE) {
  s32 COUNT = 0;
  Layer *LAYER;
  GNode *AT;
  AT = NODE;
  LAYER = LAYERS;
  while (AT) {
    LAYER->NODE = AT;
    LAYER->ANIMATION = ActorGetAnimation(AT);
    COUNT++;
    AT = AT->CHILD;
    LAYER->TRACK = PORT_PTR(Track8006393C, LAYER->ANIMATION->TRACKS);
    LAYER->DONE = 0;
    LAYER++;
  }
  return COUNT;
}

// the lowest joint that any of the animations moves next
#define NO_JOINT 10000
static inline s32 next_joint(Layer *LAYERS, s32 COUNT) {
  s32 i;
  s32 LOWEST = NO_JOINT;
  for (i = 0; i < COUNT; i++) {
    if (LAYERS[i].TRACK && LAYERS[i].TRACK->JOINT < LOWEST) {
      LOWEST = LAYERS[i].TRACK->JOINT;
    }
  }
  return LOWEST;
}

#pragma force_active on
// poses every joint that the animation moves, at the frame the actor is at. in a blend the older animations are the ground
// and each newer one takes over by its weight, the rotations as quaternions
void ActorPose(GNode *NODE) {
  extern void JointBuildMatrix(SkeletonJoint *JOINT, u32 PARTS, JointTransform *POSE, Mtx *MATRICES, Mtx *ROTATION, Anim8006387C *ANIMATION);
#ifdef __MWERKS__
  extern asm void AnimSampleTrack(register void *ANIMATION, register void *TRACK, register s32 FRAME, register f32 *POSE, register f32 TIME);
#else
  extern void AnimSampleTrack(void *ANIMATION, void *TRACK, s32 FRAME, f32 *POSE, f32 TIME);
#endif
  JointTransform POSE;
  JointTransform LAYER_POSE;
  Layer LAYERS[LAYERS_AT_MOST];
  Mtx ROTATION;
  Mtx AXIS;
  Mtx LAYER_ROTATION;
  Mtx LAYER_AXIS;
  Track8006393C *TRACKS[LAYERS_AT_MOST];
  Quaternion QUATERNION;
  Quaternion LAYER_QUATERNION;
  int i;
  Anim8006387C *ANIMATION;
  GInfo *SKELETON;
  Mtx *MATRICES;
  SkeletonJoint *JOINT;
  u32 PARTS;
  Track8006393C *TRACK;
  s32 COUNT;
  s32 NEXT;
  s32 FRAME;
  f32 LAYER_TIME;
  f32 WEIGHT;
  f32 TIME;
  Layer *LAYER;
  u32 ROTATES;
  s32 j;
  SkeletonJoint *BLENDED;
  u32 BLENDED_PARTS;
  register Track8006393C *NONE;

  ANIMATION = ActorGetAnimation(NODE);
  SKELETON = ActorGetSkeleton(NODE);
  MATRICES = ActorGetMatrices(NODE);
  if (ANIMATION == NULL) {
    return;
  }
  OSInitFastCast();
  if (NODE->CHILD == NULL || (1.0f) == NODE->WEIGHT) {
    // one animation, only the parts it has are read
    TIME = ActorGetFrame(NODE);
    FRAME = __OSf32tos16(TIME);
    TRACK = PORT_PTR(Track8006393C, ANIMATION->TRACKS);
    for (i = 0; i < ANIMATION->count; i++, TRACK++) {
      JOINT = &PORT_PTR(SkeletonJoint, SKELETON->JOINTS)[TRACK->JOINT];
      PARTS = TRACK->FLAGS | JOINT->FLAGS;
      if (PARTS & JOINT_SCALES) {
        MemCopyWords((u32 *)POSE.SCALE, (u32 *)JOINT->TRANSFORM.SCALE, sizeof(POSE.SCALE));
        if (PARTS & JOINT_HAS_SCALE_PIVOT) {
          MemCopyWords((u32 *)POSE.SCALE_PIVOT, (u32 *)JOINT->TRANSFORM.SCALE_PIVOT, sizeof(POSE.SCALE_PIVOT));
          if (PARTS & JOINT_HAS_SCALE_PIVOT_SHIFT) {
            MemCopyWords((u32 *)POSE.SCALE_PIVOT_SHIFT, (u32 *)JOINT->TRANSFORM.SCALE_PIVOT_SHIFT, sizeof(POSE.SCALE_PIVOT_SHIFT));
          }
        }
      }
      if (PARTS & JOINT_MOVES) {
        MemCopyWords((u32 *)POSE.POSITION, (u32 *)JOINT->TRANSFORM.POSITION, sizeof(POSE.POSITION));
      }
      if (PARTS & JOINT_ROTATES) {
        MemCopyWords((u32 *)POSE.ROTATION, (u32 *)JOINT->TRANSFORM.ROTATION, sizeof(POSE.ROTATION));
        if (PARTS & JOINT_ORIENTED) {
          MemCopyWords((u32 *)POSE.ORIENTATION, (u32 *)JOINT->TRANSFORM.ORIENTATION, sizeof(POSE.ORIENTATION));
        }
        if (PARTS & JOINT_HAS_ROTATE_AXIS) {
          MemCopyWords((u32 *)POSE.ROTATE_AXIS, (u32 *)JOINT->TRANSFORM.ROTATE_AXIS, sizeof(POSE.ROTATE_AXIS));
        }
        if (PARTS & JOINT_HAS_ROTATE_PIVOT) {
          MemCopyWords((u32 *)POSE.ROTATE_PIVOT, (u32 *)JOINT->TRANSFORM.ROTATE_PIVOT, sizeof(POSE.ROTATE_PIVOT));
          if (PARTS & JOINT_HAS_ROTATE_PIVOT_SHIFT) {
            MemCopyWords((u32 *)POSE.ROTATE_PIVOT_SHIFT, (u32 *)JOINT->TRANSFORM.ROTATE_PIVOT_SHIFT, sizeof(POSE.ROTATE_PIVOT_SHIFT));
          }
        }
        if (ANIMATION->flags & ANIM_QUATERNIONS) {
          MemCopyWords2(POSE.QUATERNION, JOINT->TRANSFORM.QUATERNION, sizeof(POSE.QUATERNION));
        }
      }
      AnimSampleTrack(ANIMATION, TRACK, FRAME, (register f32 *)&POSE, TIME);
      JointBuildMatrix(JOINT, PARTS, &POSE, MATRICES, NULL, ANIMATION);
    }
    return;
  }
  LAYER = LAYERS;
  COUNT = list_layers(LAYER, NODE);
  if (COUNT > LAYERS_AT_MOST) {
    // "too many blends"
    DebugStop(("GAnim.c"), (void *)(0x524), "\203u\203\214\203\223\203h\220\224\203I\201[\203o\201[");
  }
  for (;;) {
    // takes the tracks of the next joint, from the animations that have one for it
    NEXT = next_joint(LAYER, COUNT);
    if (NEXT == NO_JOINT) {
      NEXT = -1;
    } else {
#ifdef __MWERKS__
      asm { li NONE, 0 }
#else
      NONE = 0;
#endif
      for (i = 0; i < COUNT; i++) {
        if (!LAYER[i].TRACK || NEXT != LAYER[i].TRACK->JOINT) {
          TRACKS[i] = NONE;
        } else {
          TRACKS[i] = LAYER[i].TRACK;
          LAYER[i].TRACK = LAYER[i].TRACK + 1;
          LAYER[i].DONE++;
          if (LAYER[i].DONE == LAYER[i].ANIMATION->count) {
            LAYER[i].TRACK = NONE;
          }
        }
      }
    }
    if (NEXT == -1) {
      return;
    }
    BLENDED = &PORT_PTR(SkeletonJoint, SKELETON->JOINTS)[NEXT];
    BLENDED_PARTS = 0;
    for (i = 0; i < COUNT; i++) {
      if (TRACKS[i]) {
        BLENDED_PARTS |= TRACKS[i]->FLAGS;
      }
    }
    BLENDED_PARTS |= BLENDED->FLAGS;
    for (i = 0; i < JOINT_NUMBERS; i++) {
      NUMBERS(POSE)[i] = ((JointNumbers *)BLENDED)->TRANSFORM[i];
    }
    ROTATES = BLENDED_PARTS & JOINT_ROTATES;
    if (ROTATES) {
      if (ANIMATION->flags & ANIM_ANGLES) {
        turn(ROTATION, AXIS, BLENDED->ORDER, BLENDED->TRANSFORM.ROTATION[0], BLENDED->TRANSFORM.ROTATION[1], BLENDED->TRANSFORM.ROTATION[2]);
        C_QUATMtx(&QUATERNION, ROTATION);
      } else if (ANIMATION->flags & ANIM_QUATERNIONS) {
        QUATERNION.x = BLENDED->TRANSFORM.QUATERNION[0];
        QUATERNION.y = BLENDED->TRANSFORM.QUATERNION[1];
        QUATERNION.z = BLENDED->TRANSFORM.QUATERNION[2];
        QUATERNION.w = BLENDED->TRANSFORM.QUATERNION[3];
      }
    }
    for (j = COUNT - 1; j >= 0; j--) {
      Anim8006387C *LAYER_ANIMATION;
      Track8006393C *LAYER_TRACK;
      setGQR5(0x70007);
      LAYER_ANIMATION = LAYERS[j].ANIMATION;
      LAYER_TRACK = TRACKS[j];
      LAYER_TIME = ActorGetFrame(LAYERS[j].NODE);
      WEIGHT = ActorGetWeight(LAYERS[j].NODE);
      FRAME = __OSf32tos16(LAYER_TIME);
      if ((0.0f) != WEIGHT) {
        f32 REST;
        if (BLENDED->FLAGS & JOINT_NOT_BLENDED) {
          WEIGHT = (1.0f);
        }
        for (i = 0; i < JOINT_NUMBERS; i++) {
          NUMBERS(LAYER_POSE)[i] = ((JointNumbers *)BLENDED)->TRANSFORM[i];
        }
        if (LAYER_TRACK) {
          AnimSampleTrack(LAYER_ANIMATION, LAYER_TRACK, FRAME, (register f32 *)&LAYER_POSE, LAYER_TIME);
        }
        REST = (1.0f) - WEIGHT;
        for (i = 0; i < JOINT_NUMBERS; i++) {
          switch (i) {
          // the rotation and the quaternion
          case 3:
          case 4:
          case 5:
          case 27:
          case 28:
          case 29:
          case 30:
            break;
          default:
            NUMBERS(POSE)[i] = REST * NUMBERS(POSE)[i] + WEIGHT * NUMBERS(LAYER_POSE)[i];
            break;
          }
        }
        if (ROTATES) {
          if (LAYER_ANIMATION->flags & ANIM_ANGLES) {
            turn(LAYER_ROTATION, LAYER_AXIS, BLENDED->ORDER, LAYER_POSE.ROTATION[0], LAYER_POSE.ROTATION[1], LAYER_POSE.ROTATION[2]);
            C_QUATMtx(&LAYER_QUATERNION, LAYER_ROTATION);
          } else if (LAYER_ANIMATION->flags & ANIM_QUATERNIONS) {
            LAYER_QUATERNION.x = LAYER_POSE.QUATERNION[0];
            LAYER_QUATERNION.y = LAYER_POSE.QUATERNION[1];
            LAYER_QUATERNION.z = LAYER_POSE.QUATERNION[2];
            LAYER_QUATERNION.w = LAYER_POSE.QUATERNION[3];
          }
          C_QUATSlerp(&QUATERNION, &LAYER_QUATERNION, &QUATERNION, WEIGHT);
        }
      }
    }
    if (ROTATES) {
      PSMTXQuat(ROTATION, &QUATERNION);
      JointBuildMatrix(BLENDED, BLENDED_PARTS, &POSE, MATRICES, &ROTATION, ANIMATION);
    } else {
      JointBuildMatrix(BLENDED, BLENDED_PARTS, &POSE, MATRICES, NULL, ANIMATION);
    }
  }
}
#pragma pop

/* tu file JointBuildMatrix */
#pragma push
#pragma use_lmw_stmw on

#ifdef PORT_GAME_SDK
void PSMTXCopy(Mtx src, Mtx dst);
void PSMTXTrans(Mtx m, f32 x, f32 y, f32 z);
void PSMTXScale(Mtx m, f32 x, f32 y, f32 z);
#endif

static inline void turn_by(Mtx OUT, u16 ORDER, f32 X, f32 Y, f32 Z) {
  Mtx AXIS;
  turn(OUT, AXIS, ORDER, X, Y, Z);
}

#pragma force_active on
// puts a joint's matrix together from its parts, still in the space of its parent. ROTATION stands for the angles of a blend
void JointBuildMatrix(SkeletonJoint *JOINT, u32 PARTS, JointTransform *POSE, Mtx *MATRICES, Mtx *ROTATION, Anim8006387C *ANIMATION) {
  Mtx SCALED;
  Mtx MATRIX;
  Mtx PART;
  Quaternion QUATERNION;

  if (PARTS & JOINT_ROTATES) {
    if (ROTATION) {
      PSMTXCopy(*ROTATION, MATRIX);
    } else if (ANIMATION->flags & ANIM_ANGLES) {
      turn_by(MATRIX, JOINT->ORDER, POSE->ROTATION[0], POSE->ROTATION[1], POSE->ROTATION[2]);
    } else if (ANIMATION->flags & ANIM_QUATERNIONS) {
      QUATERNION.x = POSE->QUATERNION[0];
      QUATERNION.y = POSE->QUATERNION[1];
      QUATERNION.z = POSE->QUATERNION[2];
      QUATERNION.w = POSE->QUATERNION[3];
      PSMTXQuat(MATRIX, &QUATERNION);
    }
    if (PARTS & JOINT_ORIENTED) {
      turn_by(PART, JOINT->ORDER, POSE->ORIENTATION[0], POSE->ORIENTATION[1], POSE->ORIENTATION[2]);
      PSMTXConcat(PART, MATRIX, MATRIX);
    }
    if (PARTS & JOINT_HAS_ROTATE_AXIS) {
      turn_by(PART, JOINT->ORDER, POSE->ROTATE_AXIS[0], POSE->ROTATE_AXIS[1], POSE->ROTATE_AXIS[2]);
      PSMTXConcat(MATRIX, PART, MATRIX);
    }
    if (PARTS & JOINT_HAS_ROTATE_PIVOT) {
      PSMTXTrans(PART, POSE->ROTATE_PIVOT[0], POSE->ROTATE_PIVOT[1], POSE->ROTATE_PIVOT[2]);
      PSMTXConcat(PART, MATRIX, MATRIX);
      PSMTXTrans(PART, -POSE->ROTATE_PIVOT[0], -POSE->ROTATE_PIVOT[1], -POSE->ROTATE_PIVOT[2]);
      PSMTXConcat(MATRIX, PART, MATRIX);
      if (PARTS & JOINT_HAS_ROTATE_PIVOT_SHIFT) {
        PSMTXTrans(PART, POSE->ROTATE_PIVOT_SHIFT[0], POSE->ROTATE_PIVOT_SHIFT[1], POSE->ROTATE_PIVOT_SHIFT[2]);
        PSMTXConcat(PART, MATRIX, MATRIX);
      }
    }
  } else {
    PSMTXIdentity(MATRIX);
  }
  if (PARTS & JOINT_SCALES) {
    PSMTXScale(SCALED, POSE->SCALE[0], POSE->SCALE[1], POSE->SCALE[2]);
    if (PARTS & JOINT_HAS_SCALE_PIVOT) {
      PSMTXTrans(PART, POSE->SCALE_PIVOT[0], POSE->SCALE_PIVOT[1], POSE->SCALE_PIVOT[2]);
      PSMTXConcat(PART, SCALED, SCALED);
      PSMTXTrans(PART, -POSE->SCALE_PIVOT[0], -POSE->SCALE_PIVOT[1], -POSE->SCALE_PIVOT[2]);
      PSMTXConcat(SCALED, PART, SCALED);
      if (PARTS & JOINT_HAS_SCALE_PIVOT_SHIFT) {
        PSMTXTrans(PART, POSE->SCALE_PIVOT_SHIFT[0], POSE->SCALE_PIVOT_SHIFT[1], POSE->SCALE_PIVOT_SHIFT[2]);
        PSMTXConcat(PART, SCALED, SCALED);
      }
    }
    PSMTXConcat(MATRIX, SCALED, MATRIX);
  }
  if (PARTS & JOINT_MOVES) {
    PSMTXTrans(PART, POSE->POSITION[0], POSE->POSITION[1], POSE->POSITION[2]);
    PSMTXConcat(PART, MATRIX, MATRIX);
  }
  PSMTXCopy(MATRIX, MATRICES[JOINT->INDEX]);
}
#pragma pop

/* tu file AnimSampleTrack */
#pragma push
// the numbers of one joint at a time, each worked out between the two keys around it. TIME is the exact frame, FRAME the
// whole one. the original is assembly
#pragma force_active on
#ifdef __MWERKS__
asm void AnimSampleTrack(register void *ANIMATION, register void *TRACK, register s32 FRAME, register f32 *POSE, register f32 TIME) {
  nofralloc
  stwu r1, -0x20(r1)
  stw r31, 0x1c(r1)
  lwz r0, 0xc(r3)
  rlwinm. r0, r0, 0, 27, 27
  beq L_800636C0
  lwz r8, 0x8(r4)
  extsh r0, r5
  lwz r9, 0x24(r3)
  li r7, 0x0
  mulli r5, r8, 0xc
  add r5, r9, r5
  b L_800636B0
L_8006356C:
  lbz r8, 0x2(r5)
  lwz r9, 0x8(r5)
  slwi r8, r8, 8
  lwz r10, 0x2c(r3)
  ori r11, r8, 0x7
  slwi r8, r9, 2
  rlwimi r11, r11, 16, 0, 15
  add r31, r10, r8
  mtspr 917, r11
  lhz r12, 0x6(r5)
  clrlslwi r9, r12, 16, 2
  subi r8, r9, 0x4
  lhax r8, r31, r8
  cmpw r0, r8
  blt L_800635B4
  subi r8, r9, 0x2
  psq_lx f0, r31, r8, 1, 5
  b L_8006369C
L_800635B4:
  lha r8, 0x0(r31)
  cmpw r0, r8
  bge L_800635C8
  psq_l f0, 0x2(r31), 1, 5
  b L_8006369C
L_800635C8:
  cmpwi r12, 0x0
  bne L_800635D8
  li r9, -0x1
  b L_80063660
L_800635D8:
  subi r10, r12, 0x1
  li r11, 0x0
  b L_8006361C
L_800635E4:
  subf r8, r11, r10
  srawi r8, r8, 1
  add r9, r11, r8
  slwi r8, r9, 2
  lhax r8, r31, r8
  clrlwi r8, r8, 16
  cmpw r8, r0
  bge L_8006360C
  addi r11, r9, 0x1
  b L_8006361C
L_8006360C:
  ble L_80063660
  subi r10, r9, 0x1
  b L_8006361C
  b L_80063660
L_8006361C:
  cmpw r11, r10
  ble L_800635E4
  cmpwi r10, 0x0
  bge L_80063634
  li r9, -0x1
  b L_80063660
L_80063634:
  subi r9, r12, 0x1
  cmpw r11, r9
  ble L_80063644
  b L_80063660
L_80063644:
  slwi r8, r11, 2
  lhax r8, r31, r8
  cmpw r8, r0
  bgt L_8006365C
  mr r9, r11
  b L_80063660
L_8006365C:
  subi r9, r11, 0x1
L_80063660:
  slwi r8, r9, 2
  add r9, r31, r8
  psq_l f4, 0x2(r9), 1, 5
  psq_l f0, 0x6(r9), 1, 5
  lis r8, 0x7
  addi r8, r8, 0x7
  mtspr 917, r8
  psq_l f5, 0x0(r9), 1, 5
  psq_l f6, 0x4(r9), 1, 5
  fsubs f3, f0, f4
  fsubs f2, f1, f5
  fsubs f0, f6, f5
  fmuls f2, f3, f2
  fdivs f0, f2, f0
  fadds f0, f4, f0
L_8006369C:
  lhz r8, 0x0(r5)
  addi r7, r7, 0x1
  addi r5, r5, 0xc
  slwi r8, r8, 2
  stfsx f0, r6, r8
L_800636B0:
  lwz r8, 0xc(r4)
  cmpw r7, r8
  blt L_8006356C
  b L_80063850
L_800636C0:
  fctiwz f0, f1
  lwz r0, 0x8(r4)
  lwz r8, 0x24(r3)
  li r7, 0x0
  mulli r5, r0, 0x14
  stfd f0, 0x8(r1)
  lwz r0, 0xc(r1)
  add r5, r8, r5
  slwi r12, r0, 1
  b L_80063844
L_800636E8:
  lwz r31, 0x4(r5)
  cmpwi r31, 0x0
  bne L_800636FC
  lfs f7, 0x10(r5)
  b L_80063830
L_800636FC:
  lwz r0, 0x8(r5)
  lwz r8, 0x28(r3)
  slwi r0, r0, 1
  lwz r9, 0xc(r5)
  add r0, r8, r0
  lwz r8, 0x2c(r3)
  lhax r10, r12, r0
  slwi r0, r9, 4
  add r11, r8, r0
  cmpwi r10, 0x0
  bge L_80063734
  lfs f5, lbl_803774F4
  lfs f7, 0x10(r5)
  b L_80063764
L_80063734:
  slwi r8, r10, 4
  lis r0, 0x4330
  add r11, r11, r8
  stw r0, 0x8(r1)
  lwz r0, 0x0(r11)
  lfs f7, 0x4(r11)
  addi r11, r11, 0x10
  xoris r0, r0, 0x8000
  lfd f2, lbl_80377510
  stw r0, 0xc(r1)
  lfd f0, 0x8(r1)
  fsubs f5, f0, f2
L_80063764:
  subi r0, r31, 0x1
  cmpw r10, r0
  bne L_80063774
  b L_80063830
L_80063774:
  lwz r9, 0x0(r11)
  lis r8, 0x4330
  lwz r0, 0x0(r5)
  xoris r9, r9, 0x8000
  stw r8, 0x8(r1)
  lfd f2, lbl_80377510
  cmpwi r0, 0x1f
  stw r9, 0xc(r1)
  lfs f3, 0x4(r11)
  lfd f0, 0x8(r1)
  fsubs f4, f0, f2
  bge L_8006381C
  cmpwi r0, 0x1b
  bge L_800637B0
  b L_8006381C
L_800637B0:
  lfs f8, 0xc(r11)
  lfs f0, lbl_803774FC
  fcmpo cr0, f8, f0
  bge L_80063830
  fsubs f6, f4, f5
  lfs f0, 0x8(r11)
  fsubs f5, f1, f5
  lfs f2, lbl_80377508
  lfs f4, lbl_80377504
  fsubs f3, f3, f7
  fdivs f10, f5, f6
  lfs f5, lbl_80377500
  fmuls f9, f10, f10
  fmuls f0, f6, f0
  fmuls f6, f6, f8
  fmuls f8, f10, f9
  fmuls f4, f4, f9
  fnmsubs f2, f2, f9, f8
  fmadds f4, f5, f8, f4
  fsubs f5, f8, f9
  fadds f2, f10, f2
  fmuls f0, f2, f0
  fmadds f0, f4, f3, f0
  fmadds f0, f5, f6, f0
  fadds f7, f7, f0
  b L_80063830
  b L_80063830
L_8006381C:
  fsubs f2, f1, f5
  fsubs f0, f4, f5
  fsubs f3, f3, f7
  fdivs f0, f2, f0
  fmadds f7, f3, f0, f7
L_80063830:
  lwz r0, 0x0(r5)
  addi r7, r7, 0x1
  addi r5, r5, 0x14
  slwi r0, r0, 2
  stfsx f7, r6, r0
L_80063844:
  lwz r0, 0xc(r4)
  cmpw r7, r0
  blt L_800636E8
L_80063850:
  lwz r31, 0x1c(r1)
  addi r1, r1, 0x20
  blr
}
#else
// with ANIM_COMPRESSED each channel holds s16 time and value pairs, and the scale of its values goes in gqr5. otherwise the keys
// are 16 byte records, and quaternions follow a curve between two of them
typedef struct AnimChannel8006353C {
  s32 CHANNEL;
  s32 COUNT;
  s32 FRAME_TABLE_INDEX;
  s32 FIRST_KEY;
  f32 DEFAULT_VALUE;
} AnimChannel8006353C;

typedef struct AnimKey8006353C {
  s32 FRAME;
  f32 VALUE;
  f32 OUT_TANGENT;
  f32 IN_TANGENT;
} AnimKey8006353C;

PORT_LAYOUT(AnimChannel8006353CLayout,
  sizeof(AnimChannel8006353C) == 0x14 &&
  PORT_OFFSET(AnimChannel8006353C, DEFAULT_VALUE) == 0x10)
PORT_LAYOUT(AnimKey8006353CLayout,
  sizeof(AnimKey8006353C) == 0x10 &&
  PORT_OFFSET(AnimKey8006353C, FRAME) == 0 &&
  PORT_OFFSET(AnimKey8006353C, IN_TANGENT) == 0xC)

void AnimSampleTrack(void *ANIMATION_, void *TRACK_, s32 WHOLE_FRAME, f32 *POSE, f32 TIME) {
  Anim8006387C *ANIMATION = (Anim8006387C *)ANIMATION_;
  Track8006393C *TRACK = (Track8006393C *)TRACK_;
  s32 n;

  if (ANIMATION->flags & ANIM_COMPRESSED) {
    s32 FRAME = (s16)WHOLE_FRAME;
    Rec8006393C *CHANNEL = PORT_PTR(Rec8006393C, ANIMATION->CHANNELS) + TRACK->FIRST_CHANNEL;

    for (n = 0; n < TRACK->CHANNEL_COUNT; n++, CHANNEL++) {
      u32 FORMAT = ((u32)CHANNEL->shift << 8) | 7;
      CurveKey *KEYS = (CurveKey *)PORT_PTR(s16, ANIMATION->KEYS) + CHANNEL->key;
      s32 COUNT = CHANNEL->count;
      f32 RESULT;

      port_gqr[5] = (FORMAT << 16) | FORMAT;
      if (FRAME >= (s16)KEYS[COUNT - 1].FRAME) {
        RESULT = port_psq_l1(&KEYS[COUNT - 1].VALUE, 5);
      } else if (FRAME < (s16)KEYS[0].FRAME) {
        RESULT = port_psq_l1(&KEYS[0].VALUE, 5);
      } else {
        // the last key that isn't after the frame
        s32 LOW = 0;
        s32 HIGH = COUNT - 1;
        s32 INDEX = -2;
        CurveKey *KEY;
        f32 V0;
        f32 V1;
        f32 T0;
        f32 T1;

        if (COUNT == 0) {
          INDEX = -1;
        }
        while (INDEX == -2 && LOW <= HIGH) {
          s32 MIDDLE = LOW + ((HIGH - LOW) >> 1);
          s32 AT = KEYS[MIDDLE].FRAME;

          if (AT < FRAME) {
            LOW = MIDDLE + 1;
          } else if (AT == FRAME) {
            INDEX = MIDDLE;
          } else {
            HIGH = MIDDLE - 1;
          }
        }
        if (INDEX == -2) {
          if (HIGH < 0) {
            INDEX = -1;
          } else if (LOW > COUNT - 1) {
            INDEX = COUNT - 1;
          } else if ((s16)KEYS[LOW].FRAME > FRAME) {
            INDEX = LOW - 1;
          } else {
            INDEX = LOW;
          }
        }
        KEY = KEYS + INDEX;
        V0 = port_psq_l1(&KEY->VALUE, 5);
        V1 = port_psq_l1(&KEY[1].VALUE, 5);
        port_gqr[5] = 0x00070007;
        T0 = port_psq_l1(&KEY->FRAME, 5);
        T1 = port_psq_l1(&KEY[1].FRAME, 5);
        RESULT = V0 + ((V1 - V0) * (TIME - T0)) / (T1 - T0);
      }
      POSE[CHANNEL->ch] = RESULT;
    }
  } else {
    s32 FRAME = (s32)TIME;
    const AnimChannel8006353C *CHANNEL = (const AnimChannel8006353C *)PORT_PTR(Rec8006393C, ANIMATION->CHANNELS) + TRACK->FIRST_CHANNEL;

    for (n = 0; n < TRACK->CHANNEL_COUNT; n++, CHANNEL++) {
      s32 NUMBER = CHANNEL->CHANNEL;
      s32 COUNT = CHANNEL->COUNT;
      f32 RESULT = CHANNEL->DEFAULT_VALUE;

      if (COUNT != 0) {
        s32 INDEX = PORT_PTR(s16, ANIMATION->FRAME_TABLE)[CHANNEL->FRAME_TABLE_INDEX + FRAME];
        const AnimKey8006353C *KEY = (const AnimKey8006353C *)PORT_PTR(s16, ANIMATION->KEYS) + CHANNEL->FIRST_KEY;
        f32 T0 = 0.0f;
        f32 T1;
        f32 V1;
        f32 LENGTH;

        if (INDEX >= 0) {
          KEY += INDEX;
          T0 = (f32)KEY->FRAME;
          RESULT = KEY->VALUE;
          KEY++;
        }
        if (INDEX != COUNT - 1) {
          T1 = (f32)KEY->FRAME;
          V1 = KEY->VALUE;
          LENGTH = T1 - T0;
          // the four numbers of the quaternion
          if (NUMBER >= 27 && NUMBER < 31) {
            f32 IN_TANGENT = KEY->IN_TANGENT;

            if (!(IN_TANGENT >= 300000.0f)) {
              f32 PART = (TIME - T0) / LENGTH;
              f32 PART2 = PART * PART;
              f32 PART3 = PART * PART2;
              f32 OUT_SLOPE = LENGTH * KEY->OUT_TANGENT;
              f32 IN_SLOPE = LENGTH * IN_TANGENT;
              f32 H01 = port_fmaf(-2.0f, PART3, 3.0f * PART2);
              f32 H10 = PART + port_fmaf(-2.0f, PART2, PART3);
              f32 CHANGE = H10 * OUT_SLOPE;

              CHANGE = port_fmaf(H01, V1 - RESULT, CHANGE);
              CHANGE = port_fmaf(PART3 - PART2, IN_SLOPE, CHANGE);
              RESULT = RESULT + CHANGE;
            }
          } else {
            RESULT = port_fmaf(V1 - RESULT, (TIME - T0) / LENGTH, RESULT);
          }
        }
      }
      POSE[NUMBER] = RESULT;
    }
  }
}
#endif
#pragma pop

/* tu file AnimRelease */
#pragma push
void CacheRelease(void *DATA);

#pragma force_active on
void AnimRelease(void *ANIMATION) {
  CacheRelease(ANIMATION);
}
#pragma pop

/* tu file AnimLoadWithFlags */
#pragma push
#include "game/system/cache_flags.h"
void CacheMarkUnpacked(char *PATH);
u32 CacheGetFlags(char *PATH);
#ifdef __MWERKS__
s32 CacheLoadWithFlags();
#else
void *CacheLoadWithFlags(char *PATH, u16 FLAGS);
#endif
void AnimFixPointers(Anim8006387C *ANIMATION);

#pragma force_active on
// loads an animation with cache flags of the caller
#ifdef __MWERKS__
void *AnimLoadWithFlags(sptr PATH, s32 FLAGS) {
  sptr ANIMATION;

  ANIMATION = CacheLoadWithFlags();
  if (!(CacheGetFlags((char *)PATH) & CACHE_UNPACKED)) {
    AnimFixPointers((Anim8006387C *)ANIMATION);
    CacheMarkUnpacked((char *)PATH);
  }
  return (void *)ANIMATION;
}
#else
// the original calls CacheLoadWithFlags with no arguments of its own, its two are still in r3 and r4, and keeps the
// pointer it returns in an int
void *AnimLoadWithFlags(sptr PATH, s32 FLAGS) {
  void *ANIMATION = CacheLoadWithFlags((char *)PATH, (u16)FLAGS);

  if (!(CacheGetFlags((char *)PATH) & CACHE_UNPACKED)) {
    AnimFixPointers((Anim8006387C *)ANIMATION);
    CacheMarkUnpacked((char *)PATH);
  }
  return ANIMATION;
}
#endif
#pragma pop

/* tu file AnimLoad */
#pragma push
static inline void *unpacked(void *PATH, void *ANIMATION) {
  if (!(CacheGetFlags(PATH) & CACHE_UNPACKED)) {
    AnimFixPointers(ANIMATION);
    CacheMarkUnpacked(PATH);
  }
  return ANIMATION;
}

#pragma force_active on
void *AnimLoad(void *PATH) {
  return unpacked(PATH, (*(void *(*)(void *, s32))&CacheLoadWithFlags)(PATH, 0));
}
#pragma pop

/* tu file AnimFixPointers */
#pragma push
#ifdef __MWERKS__
#define MAKE_POINTER(OFFSET) if (OFFSET) { OFFSET = (void *)((u32)(OFFSET) + (u32)(ANIMATION)); }
#define MAKE_TABLE(NAME) if (ANIMATION->MATERIALS->NAME) { ANIMATION->MATERIALS->NAME = (void *)((u32)ANIMATION->MATERIALS->NAME + (u32)(ANIMATION)); ANIMATION->MATERIALS->NAME->TABLE = ANIMATION->MATERIALS->NAME->OFFSETS; }

#pragma push
#pragma force_active on
// turns the offsets of a file into pointers
void AnimFixPointers(Anim8006387C *ANIMATION) {
  if (ANIMATION->flags & ANIM_DIRECT) {
    // "GANIM_FLAG_DIRECT animations are not supported yet"
    DebugStop((((u8 *)"GAnim.c")), (void *)(0x201), ((u8 *)"GANIM_FLAG_DIRECT\203A\203j\203\201\202\311\202\315\226\242\221\316\211\236"));
  }
  MAKE_POINTER(ANIMATION->f4);
  MAKE_POINTER(ANIMATION->TRACKS);
  MAKE_POINTER(ANIMATION->CHANNELS);
  MAKE_POINTER(ANIMATION->FRAME_TABLE);
  MAKE_POINTER(ANIMATION->KEYS);
  if (ANIMATION->MATERIALS) {
    ANIMATION->MATERIALS = (void *)((u32)ANIMATION->MATERIALS + (u32)ANIMATION);
    MAKE_TABLE(tx);
    MAKE_TABLE(ty);
    MAKE_TABLE(rot);
    MAKE_TABLE(sx);
    MAKE_TABLE(sy);
    MAKE_TABLE(alpha);
    MAKE_TABLE(color);
    MAKE_TABLE(evt);
    MAKE_POINTER(ANIMATION->MATERIALS->part);
  }
}
#pragma pop
#else
// a sub-table and its entries. two offsets can name one entry, which is swapped once
static void swapSub(Sub_80061930 *TABLE, int MARKS) {
  s32 i;
  s32 j;
  port_swap_Sub_80061930(TABLE);
  port_swapn(TABLE->OFFSETS, 2, TABLE->COUNT * 2u);
  for (i = 0; i < TABLE->COUNT; i++) {
    u16 OFFSET = TABLE->OFFSETS[i];
    if (OFFSET == CURVE_NONE) continue;
    for (j = 0; j < i && TABLE->OFFSETS[j] != OFFSET; j++) {}
    if (j < i) continue;
    if (MARKS) {
      AnimMarks *ENTRY = (AnimMarks *)((u8 *)TABLE + OFFSET);
      port_swap_AnimMarks(ENTRY);
      port_swapn(ENTRY->MARKS, 2, ENTRY->COUNT * 2u);
    } else {
      MaterialCurve *CURVE = (MaterialCurve *)((u8 *)TABLE + OFFSET);
      port_swap_MaterialCurve(CURVE);
      for (j = 0; j < CURVE->COUNT; j++) port_swap_CurveKey(&CURVE->KEYS[j]);
    }
  }
}

// the particle records: each system's starts, its lists of tracks, the tracks they name and their s16 keys. the slots of the
// system still hold file offsets here, fix_pointers() in ParticlesCreate rebases them
static void swapPart(u8 *FILE_BYTES, ParticleFile *PARTICLES) {
  s32 i;
  s32 j;
  port_swap_ParticleFile(PARTICLES);
  for (i = 0; i < PARTICLES->COUNT; i++) {
    ParticleSystem *SYSTEM = &PARTICLES->SYSTEMS[i];
    s32 CHANNELS = 0;
    s32 KEYS = 0;
    port_swap_ParticleSystem(SYSTEM);
    for (j = 0; j < SYSTEM->COUNT; j++) {
      ParticleTracks *LIST = (ParticleTracks *)(FILE_BYTES + PORT_P32_WORD(SYSTEM->PARTICLE_TRACKS)) + j;
      port_swap_ParticleStart((ParticleStart *)(FILE_BYTES + PORT_P32_WORD(SYSTEM->STARTS)) + j);
      port_swap_ParticleTracks(LIST);
      if (LIST->FIRST + LIST->COUNT > CHANNELS) CHANNELS = LIST->FIRST + LIST->COUNT;
    }
    for (j = 0; j < CHANNELS; j++) {
      Rec8006393C *CHANNEL = (Rec8006393C *)(FILE_BYTES + PORT_P32_WORD(SYSTEM->TRACKS)) + j;
      port_swap_Rec8006393C(CHANNEL);
      if (CHANNEL->key + CHANNEL->count > KEYS) KEYS = CHANNEL->key + CHANNEL->count;
    }
    port_swapn(FILE_BYTES + PORT_P32_WORD(SYSTEM->KEYS), 2, KEYS * 4u);
  }
}

// the host swaps the whole file to host order first (the cache flag guards the call, so once per load), then rebases
// the slots with the file's game address as above. the disc only has the compressed form, so anything else stops
void AnimFixPointers(Anim8006387C *ANIMATION) {
  u8 *FILE_BYTES = (u8 *)ANIMATION;
  u32 BASE = port_addr32(ANIMATION);
  s32 CHANNELS = 0;
  s32 KEYS = 0;
  s32 i;
  port_swap_Anim8006387C(ANIMATION);
  if (ANIMATION->flags & ANIM_DIRECT) {
    DebugStop("GAnim.c", (void *)0x201, "GANIM_FLAG_DIRECT\203A\203j\203\201\202\311\202\315\226\242\221\316\211\236");
  }
  // an empty file reads as all zeros, which natively fixes up nothing
  if (ANIMATION->count != 0 && (!(ANIMATION->flags & ANIM_COMPRESSED) || PORT_P32_WORD(ANIMATION->f4) != 0 || PORT_P32_WORD(ANIMATION->FRAME_TABLE) != 0)) {
    DebugStop("GAnim.c", (void *)0x201, "port: uncompressed .ga");
  }
  for (i = 0; i < ANIMATION->count; i++) {
    Track8006393C *TRACK = (Track8006393C *)(FILE_BYTES + PORT_P32_WORD(ANIMATION->TRACKS)) + i;
    port_swap_Track8006393C(TRACK);
    if (TRACK->FIRST_CHANNEL + TRACK->CHANNEL_COUNT > CHANNELS) CHANNELS = TRACK->FIRST_CHANNEL + TRACK->CHANNEL_COUNT;
  }
  for (i = 0; i < CHANNELS; i++) {
    Rec8006393C *CHANNEL = (Rec8006393C *)(FILE_BYTES + PORT_P32_WORD(ANIMATION->CHANNELS)) + i;
    port_swap_Rec8006393C(CHANNEL);
    if (CHANNEL->key + CHANNEL->count > KEYS) KEYS = CHANNEL->key + CHANNEL->count;
  }
  port_swapn(FILE_BYTES + PORT_P32_WORD(ANIMATION->KEYS), 2, KEYS * 4u);
  if (PORT_P32_WORD(ANIMATION->TRACKS)) PORT_P32_WORD(ANIMATION->TRACKS) += BASE;
  if (PORT_P32_WORD(ANIMATION->CHANNELS)) PORT_P32_WORD(ANIMATION->CHANNELS) += BASE;
  if (PORT_P32_WORD(ANIMATION->KEYS)) PORT_P32_WORD(ANIMATION->KEYS) += BASE;
  if (PORT_P32_WORD(ANIMATION->MATERIALS)) {
    Hdr_80061930 *HEADER = (Hdr_80061930 *)(FILE_BYTES + PORT_P32_WORD(ANIMATION->MATERIALS));
    PortP32_Sub_80061930 *TABLES[8];
    port_swap_Hdr_80061930(HEADER);
    PORT_P32_WORD(ANIMATION->MATERIALS) += BASE;
    TABLES[0] = &HEADER->tx;
    TABLES[1] = &HEADER->ty;
    TABLES[2] = &HEADER->rot;
    TABLES[3] = &HEADER->sx;
    TABLES[4] = &HEADER->sy;
    TABLES[5] = &HEADER->alpha;
    TABLES[6] = &HEADER->color;
    TABLES[7] = &HEADER->evt;
    for (i = 0; i < 8; i++) {
      if (PORT_P32_WORD(*TABLES[i])) {
        Sub_80061930 *TABLE = (Sub_80061930 *)(FILE_BYTES + PORT_P32_WORD(*TABLES[i]));
        swapSub(TABLE, i == 7);
        PORT_P32_WORD(*TABLES[i]) += BASE;
        PORT_SET(u16, TABLE->TABLE, TABLE->OFFSETS);
      }
    }
    if (PORT_P32_WORD(HEADER->part)) {
      swapPart(FILE_BYTES, (ParticleFile *)(FILE_BYTES + PORT_P32_WORD(HEADER->part)));
      PORT_P32_WORD(HEADER->part) += BASE;
    }
  }
}
#endif
#pragma pop

/* tu file AnimGetTextureScaleY */
// the tables of the material curves, one for each property
static inline Sub_80061930 *scale_y_table(Anim8006387C *ANIMATION) {
  if (ANIMATION == NULL) return NULL;
  if (PORT_PTR(Hdr_80061930, ANIMATION->MATERIALS)) return PORT_PTR(Sub_80061930, PORT_PTR(Hdr_80061930, ANIMATION->MATERIALS)->sy);
  return NULL;
}
static inline Sub_80061930 *scale_x_table(Anim8006387C *ANIMATION) {
  if (ANIMATION == NULL) return NULL;
  if (PORT_PTR(Hdr_80061930, ANIMATION->MATERIALS)) return PORT_PTR(Sub_80061930, PORT_PTR(Hdr_80061930, ANIMATION->MATERIALS)->sx);
  return NULL;
}
static inline Sub_80061930 *rotation_table(Anim8006387C *ANIMATION) {
  if (ANIMATION == NULL) return NULL;
  if (PORT_PTR(Hdr_80061930, ANIMATION->MATERIALS)) return PORT_PTR(Sub_80061930, PORT_PTR(Hdr_80061930, ANIMATION->MATERIALS)->rot);
  return NULL;
}
static inline Sub_80061930 *offset_y_table(Anim8006387C *ANIMATION) {
  if (ANIMATION == NULL) return NULL;
  if (PORT_PTR(Hdr_80061930, ANIMATION->MATERIALS)) return PORT_PTR(Sub_80061930, PORT_PTR(Hdr_80061930, ANIMATION->MATERIALS)->ty);
  return NULL;
}
static inline Sub_80061930 *offset_x_table(Anim8006387C *ANIMATION) {
  if (ANIMATION == NULL) return NULL;
  if (PORT_PTR(Hdr_80061930, ANIMATION->MATERIALS)) return PORT_PTR(Sub_80061930, PORT_PTR(Hdr_80061930, ANIMATION->MATERIALS)->tx);
  return NULL;
}
static inline Sub_80061930 *alpha_table(Anim8006387C *ANIMATION) {
  if (ANIMATION == NULL) return NULL;
  if (PORT_PTR(Hdr_80061930, ANIMATION->MATERIALS)) return PORT_PTR(Sub_80061930, PORT_PTR(Hdr_80061930, ANIMATION->MATERIALS)->alpha);
  return NULL;
}
static inline Sub_80061930 *color_table(Anim8006387C *ANIMATION) {
  if (ANIMATION == NULL) return NULL;
  if (PORT_PTR(Hdr_80061930, ANIMATION->MATERIALS)) return PORT_PTR(Sub_80061930, PORT_PTR(Hdr_80061930, ANIMATION->MATERIALS)->color);
  return NULL;
}

static inline void *curve_of(Sub_80061930 *TABLE, s32 MATERIAL) {
  u16 OFFSET = PORT_PTR(u16, TABLE->TABLE)[MATERIAL];
  if (OFFSET == CURVE_NONE) {
    return NULL;
  }
  return (u8 *)TABLE + OFFSET;
}

// the last key that is not after a time, -1 for none
static inline s32 find_key(CurveKey *KEYS, s32 COUNT, f32 TIME) {
  s32 FRAME;
  s32 LOW;
  s32 HIGH;
  s32 MIDDLE;

  if (COUNT == 0) {
    return -1;
  }
  LOW = 0;
  HIGH = COUNT - 1;
  FRAME = TIME;
  while (LOW <= HIGH) {
    MIDDLE = LOW + ((HIGH - LOW) >> 1);
    if (KEYS[MIDDLE].FRAME < FRAME) {
      LOW = MIDDLE + 1;
    } else if (KEYS[MIDDLE].FRAME > FRAME) {
      HIGH = MIDDLE - 1;
    } else {
      return MIDDLE;
    }
  }
  if (HIGH < 0) {
    return -1;
  }
  if (LOW > (COUNT - 1)) {
    return (COUNT - 1);
  }
  if (KEYS[LOW].FRAME <= FRAME) {
    return LOW;
  }
  return LOW - 1;
}

static inline u16 key_frame(CurveKey *KEYS, s32 INDEX) { return KEYS[INDEX].FRAME; }
static inline u16 key_value(CurveKey *KEYS, s32 INDEX) { return KEYS[INDEX].VALUE; }

// the key and the one after it. 0 when there is only one that counts, before the first and after the last
static inline u8 read_keys(CurveKey *KEYS, s32 COUNT, s32 INDEX, s16 *FRAME0, s16 *FRAME1, s16 *VALUE0, s16 *VALUE1) {
  if (INDEX < 0) {
    *VALUE0 = key_value(KEYS, 0);
    return 0;
  }
  if (INDEX < COUNT - 1) {
    register s32 NEXT = INDEX + 1;
#ifdef __MWERKS__
    // no code comes from it, it makes mwcc schedule this block again after it assigned the registers
    asm { mr r13, NEXT; mr NEXT, r13 }
#endif
    *FRAME0 = key_frame(KEYS, INDEX);
    *VALUE0 = key_value(KEYS, INDEX);
    *FRAME1 = key_frame(KEYS, NEXT);
    *VALUE1 = key_value(KEYS, NEXT);
  } else {
    *VALUE0 = key_value(KEYS, INDEX);
    return 0;
  }
  return 1;
}

static inline s16 curve_value(MaterialCurve *CURVE, f32 TIME) {
  CurveKey *KEYS = CURVE->KEYS;
  s16 FRAME0 = -1;
  s16 FRAME1 = -1;
  s16 VALUE0;
  s16 VALUE1 = 0;
  u16 COUNT = CURVE->COUNT;
  u16 TYPE = CURVE->TYPE;
  u8 BETWEEN;

  if (COUNT == 0) {
    return VALUE1;
  }
  BETWEEN = read_keys(KEYS, COUNT, find_key(KEYS, COUNT, TIME), &FRAME0, &FRAME1, &VALUE0, &VALUE1);
  if (!BETWEEN) {
    return VALUE0;
  }
  switch (TYPE) {
  case CURVE_LINEAR:
    return VALUE0 + (f32)(VALUE1 - VALUE0) * (TIME - FRAME0) / (f32)(FRAME1 - FRAME0);
  case CURVE_STEPS:
    return VALUE0;
  default:
    return 0;
  }
}

/* tu file AnimGetTextureScaleY */
#pragma push
#pragma opt_common_subs off
#pragma force_active on
// how a material's texture is stretched, turned and moved at a time. the files have thousandths, and tenths of a degree
f32 AnimGetTextureScaleY(AnimSet *ANIMATION, s32 MATERIAL, f32 TIME) {
  Sub_80061930 *TABLE;
  MaterialCurve *CURVE;

  TABLE = scale_y_table(ANIMATION);
  if (TABLE == NULL) {
    return (1.0f);
  }
  CURVE = curve_of(TABLE, MATERIAL);
  if (CURVE == NULL) {
    return (1.0f);
  }
  return (0.00100000005f) * curve_value(CURVE, TIME);
}
#pragma pop

/* tu file AnimGetTextureScaleX */
#pragma push
#pragma opt_common_subs off
#pragma force_active on
f32 AnimGetTextureScaleX(AnimSet *ANIMATION, s32 MATERIAL, f32 TIME) {
  Sub_80061930 *TABLE;
  MaterialCurve *CURVE;

  TABLE = scale_x_table(ANIMATION);
  if (TABLE == NULL) {
    return (1.0f);
  }
  CURVE = curve_of(TABLE, MATERIAL);
  if (CURVE == NULL) {
    return (1.0f);
  }
  return (0.00100000005f) * curve_value(CURVE, TIME);
}
#pragma pop

/* tu file AnimGetTextureRotation */
#pragma push
#pragma opt_common_subs off
#pragma force_active on
f32 AnimGetTextureRotation(AnimSet *ANIMATION, s32 MATERIAL, f32 TIME) {
  Sub_80061930 *TABLE;
  MaterialCurve *CURVE;

  TABLE = rotation_table(ANIMATION);
  if (TABLE == NULL) {
    return (0.0f);
  }
  CURVE = curve_of(TABLE, MATERIAL);
  if (CURVE == NULL) {
    return (0.0f);
  }
  return (0.100000001f) * curve_value(CURVE, TIME);
}
#pragma pop

/* tu file AnimGetTextureOffsetY */
#pragma push
#pragma opt_common_subs off
#pragma force_active on
f32 AnimGetTextureOffsetY(AnimSet *ANIMATION, s32 MATERIAL, f32 TIME) {
  Sub_80061930 *TABLE;
  MaterialCurve *CURVE;

  TABLE = offset_y_table(ANIMATION);
  if (TABLE == NULL) {
    return (0.0f);
  }
  CURVE = curve_of(TABLE, MATERIAL);
  if (CURVE == NULL) {
    return (0.0f);
  }
  return (0.00100000005f) * curve_value(CURVE, TIME);
}
#pragma pop

/* tu file AnimGetTextureOffsetX */
#pragma push
#pragma opt_common_subs off
#pragma force_active on
f32 AnimGetTextureOffsetX(AnimSet *ANIMATION, s32 MATERIAL, f32 TIME) {
  Sub_80061930 *TABLE;
  MaterialCurve *CURVE;

  TABLE = offset_x_table(ANIMATION);
  if (TABLE == NULL) {
    return (0.0f);
  }
  CURVE = curve_of(TABLE, MATERIAL);
  if (CURVE == NULL) {
    return (0.0f);
  }
  return (0.00100000005f) * curve_value(CURVE, TIME);
}
#pragma pop

/* tu file AnimGetMaterialAlpha */
#pragma push
#pragma opt_common_subs off
#pragma force_active on
// how opaque a material is. 0 when nothing changes it
u8 AnimGetMaterialAlpha(Anim8006387C *ANIMATION, s32 MATERIAL, f32 TIME, u8 *COLOR) {
  Sub_80061930 *TABLE;
  MaterialCurve *CURVE;

  TABLE = alpha_table(ANIMATION);
  if (TABLE == NULL) {
    return 0;
  }
  CURVE = curve_of(TABLE, MATERIAL);
  if (CURVE == NULL) {
    return 0;
  }
  ((GXColor *)COLOR)->a = curve_value(CURVE, TIME);
  return 1;
}
#pragma pop

/* tu file AnimGetMaterialColor */
#pragma push
void CurveGetColor(MaterialCurve *CURVE, u8 *COLOR, f32 TIME);

#pragma force_active on
// the colour of a material. 0 when nothing changes it
s32 AnimGetMaterialColor(Anim8006387C *ANIMATION, s32 MATERIAL, void *COLOR, f32 TIME) {
  Sub_80061930 *TABLE;
  void *CURVE;

  TABLE = color_table(ANIMATION);
  if (TABLE == NULL) {
    return 0;
  }
  CURVE = curve_of(TABLE, MATERIAL);
  if (CURVE == NULL) {
    return 0;
  }
  CurveGetColor((MaterialCurve *)CURVE, (u8 *)COLOR, TIME);
  return 1;
}
#pragma pop

/* tu file CurveGetColor */
#pragma push
// the dead compare makes mwcc schedule this block again after it assigned the registers, no code comes from it

static inline s32 find_color_key(CurveKey *KEYS, s32 COUNT, f32 TIME) {
  s32 FRAME;
  s32 LAST;
  s32 LOW;
  s32 HIGH;
  s32 MIDDLE;

  if (COUNT == 0) {
    return -1;
  }
  LOW = 0;
  LAST = COUNT - 1;
  HIGH = LAST;
  FRAME = TIME;
  while (LOW <= HIGH) {
    MIDDLE = LOW + ((HIGH - LOW) >> 1);
    if (KEYS[MIDDLE].FRAME < FRAME) {
      LOW = MIDDLE + 1;
    } else if (KEYS[MIDDLE].FRAME > FRAME) {
      HIGH = MIDDLE - 1;
    } else {
      return MIDDLE;
    }
  }
  if (HIGH < 0) {
    return -1;
  }
  if (LOW > LAST) {
    return LAST;
  }
  if (KEYS[LOW].FRAME <= FRAME) {
    return LOW;
  }
  return LOW - 1;
}

static inline u8 read_color_keys(CurveKey *KEYS, s32 COUNT, s32 INDEX, s16 *FRAME0, s16 *FRAME1, s16 *VALUE0, s16 *VALUE1) {
  if (INDEX < 0) {
    *VALUE0 = key_value(KEYS, 0);
    return 0;
  }
  if (INDEX < COUNT - 1) {
    s32 NEXT = INDEX + 1;
    *FRAME0 = KEYS[INDEX].FRAME;
    *VALUE0 = KEYS[INDEX].VALUE;
    *FRAME1 = KEYS[NEXT].FRAME;
    *VALUE1 = KEYS[NEXT].VALUE;
  } else {
    register s32 LAST = INDEX;
#ifdef __MWERKS__
    asm { cmpwi cr1, LAST, 0 }
#endif
    *VALUE0 = key_value(KEYS, LAST);
    return 0;
  }
  return 1;
}

#pragma force_active on
// a colour between two keys, kept as 5, 6 and 5 bits for red, green and blue
void CurveGetColor(MaterialCurve *CURVE, u8 *RESULT, f32 TIME) {
  GXColor *COLOR = (GXColor *)RESULT;
  s16 FRAME0 = -1;
  s16 VALUE1 = 0;
  s16 FRAME1 = -1;
  u16 COUNT = CURVE->COUNT;
  u16 TYPE = CURVE->TYPE;
  s16 VALUE0;
  u8 BETWEEN;
  f32 PART;
  u8 RED0, GREEN0, BLUE0, RED1, GREEN1, BLUE1;
  CurveKey *KEYS = CURVE->KEYS;

  if (COUNT == 0) {
    return;
  }
  BETWEEN = read_color_keys(KEYS, COUNT, find_color_key(KEYS, COUNT, TIME), &FRAME0, &FRAME1, &VALUE0, &VALUE1);
  if (!BETWEEN) {
    COLOR->r = (VALUE0 >> 8) & 0xF8;
    COLOR->g = (VALUE0 >> 3) & 0xFC;
    COLOR->b = (VALUE0 & 0x1F) << 3;
    return;
  }
  PART = (0.0f);
  if (FRAME1 != FRAME0) {
    PART = (TIME - FRAME0) / (f32)(FRAME1 - FRAME0);
  }
  RED0 = (VALUE0 >> 8) & 0xF8;
  GREEN0 = (VALUE0 >> 3) & 0xFC;
  BLUE0 = (VALUE0 & 0x1F) << 3;
  RED1 = (VALUE1 >> 8) & 0xF8;
  GREEN1 = (VALUE1 >> 3) & 0xFC;
  BLUE1 = (VALUE1 & 0x1F) << 3;
  switch (TYPE) {
  case CURVE_LINEAR:
    COLOR->r = RED0 + PART * (RED1 - RED0);
    COLOR->g = GREEN0 + PART * (GREEN1 - GREEN0);
    COLOR->b = BLUE0 + PART * (BLUE1 - BLUE0);
    break;
  case CURVE_STEPS:
    COLOR->r = RED0;
    COLOR->g = GREEN0;
    COLOR->b = BLUE0;
    break;
  }
}
#pragma pop

/* tu file AnimFindKey */
#pragma push
inline s32 find_int_key(ParticleKey *KEYS, s32 TIME, s32 COUNT) {
  s32 LOW;
  s32 HIGH;
  if (COUNT == 0) {
    return -1;
  }
  HIGH = COUNT - 1;
  LOW = 0;
  while (LOW <= HIGH) {
    s32 MIDDLE = LOW + ((HIGH - LOW) >> 1);
    if ((u16)KEYS[MIDDLE].KEY < TIME) {
      LOW = MIDDLE + 1;
    } else if ((u16)KEYS[MIDDLE].KEY > TIME) {
      HIGH = MIDDLE - 1;
    } else {
      return MIDDLE;
    }
  }
  if (HIGH < 0) {
    return -1;
  }
  if (LOW > COUNT - 1) {
    return COUNT - 1;
  }
  if (KEYS[LOW].KEY <= TIME) {
    return LOW;
  }
  return LOW - 1;
}

#pragma force_active on
// the last key that is not after a time, -1 for none
s32 AnimFindKey(ParticleKey *KEYS, s32 TIME, s32 COUNT) {
  return find_int_key(KEYS, TIME, COUNT);
}
#pragma pop

/* tu file GAnimSetFlags */
#pragma push
#pragma force_active on
// GAnimSetFlags() of GAnim.c: puts the marks of two stretches of an animation together
s32 GAnimSetFlags(u16 *FIRST, u16 *SECOND, u16 *OUT) {
  u16 FOUND[8];
  s32 COUNT = 0;
  s32 i;

  for (i = 0; i < 4; i++) {
    if (FIRST[i] != 0xFFFF) {
      FOUND[COUNT++] = FIRST[i];
    }
    if (SECOND[i] != 0xFFFF) {
      FOUND[COUNT++] = SECOND[i];
    }
  }
  if (COUNT > 4) {
    // "too many flags"
    DebugStop("GAnim.c", (void *)0xAD, "GAnimSetFlags():\223o\230^\203t\203\211\203O\202\252\203I\201[\203o\201[");
  }
  for (i = 0; i < COUNT; i++) {
    OUT[i] = FOUND[i];
  }
  for (i = COUNT; i < 4; i++) {
    OUT[i] = 0xFFFF;
  }
  return COUNT;
}
#pragma pop

/* tu file AnimMarksBetween */
#pragma push
#pragma use_lmw_stmw on
#pragma force_active on
// the marks after one frame up to another, four at most
s32 AnimMarksBetween(Anim8006387C *ANIMATION, u16 *OUT, f32 AFTER, f32 UNTIL) {
  Sub_80061930 *TABLE = marks_of(ANIMATION);
  s32 i;
  s32 COUNT = 0;
  s32 j;

  if (TABLE != NULL) {
    for (i = 0; i < TABLE->COUNT; i++) {
      AnimMarks *ENTRY = marks_entry(TABLE, i);
      if (AFTER < ENTRY->FRAME && ENTRY->FRAME <= UNTIL) {
        for (j = 0; j < ENTRY->COUNT; j++) {
          if (COUNT >= 4) {
            ConsoleSetHidden(0);
            break;
          }
          *OUT++ = ENTRY->MARKS[j];
          COUNT++;
        }
      }
    }
  }
  for (i = COUNT; i < 4; i++) {
    *OUT++ = 0xFFFF;
  }
  return COUNT;
}
#pragma pop
