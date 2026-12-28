#include "m2c/m2c_prelude.h"
#include "game/proto/skeleton.h"
#include "game/proto/debug_functions.h"
#include "game/proto/model_functions.h"
#include "game/model/model_record_names.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
static void tu_pool_lbl_802744A8(const char **P) {
  P[0] = "GUtil.h";
  P[1] = "MTXRotDegOrder():\210\331\217\355\202\310\203^\203C\203v\202\305\202\267";
  P[2] = "bl";
  P[3] = "by";
  P[4] = "persp";
}

/* tu file JointUndoOrientation */
#pragma push
#include "game/mtx.h"

#ifdef PORT_GAME_SDK
void PSMTXRotRad(Mtx m, char axis, f32 rad);

void PSMTXConcat(Mtx a, Mtx b, Mtx ab);
void PSMTXIdentity(Mtx m);
u32 PSMTXInverse(Mtx src, Mtx inv);
#endif
extern const f32 lbl_80377528;
extern const f32 lbl_8037752C;
#define K_0 lbl_80377528
// what turns degrees into radians
#define K_DEGREE lbl_8037752C

#pragma opt_loop_invariants off
// the turn that undoes the orientation of a joint and of all joints above it. a weapon in a hand gets it
f32 (*JointUndoOrientation(SkeletonJoint *JOINT, Mtx OUT))[4] {
  Mtx TURN;
  Mtx AXIS;
  f32 X;
  f32 Y;
  f32 Z;
  u16 ORDER;

  PSMTXIdentity(OUT);
  for (; JOINT != NULL; JOINT = PORT_PTR(SkeletonJoint, JOINT->PARENT)) {
    if (!(JOINT->FLAGS & JOINT_ORIENTED)) {
      continue;
    }
    X = JOINT->TRANSFORM.ORIENTATION[0];
    Y = JOINT->TRANSFORM.ORIENTATION[1];
    Z = JOINT->TRANSFORM.ORIENTATION[2];
    ORDER = JOINT->ORDER;
    PSMTXIdentity(TURN);
    switch (ORDER) {
    case 1:
      if (K_0 != X) {
        PSMTXRotRad(TURN, 'X', K_DEGREE * X);
      }
      if (K_0 != Y) {
        PSMTXRotRad(AXIS, 'Y', K_DEGREE * Y);
        PSMTXConcat(AXIS, TURN, TURN);
      }
      if (K_0 != Z) {
        PSMTXRotRad(AXIS, 'Z', K_DEGREE * Z);
        PSMTXConcat(AXIS, TURN, TURN);
      }
      break;
    case 2:
      if (K_0 != Y) {
        PSMTXRotRad(TURN, 'Y', K_DEGREE * Y);
      }
      if (K_0 != Z) {
        PSMTXRotRad(AXIS, 'Z', K_DEGREE * Z);
        PSMTXConcat(AXIS, TURN, TURN);
      }
      if (K_0 != X) {
        PSMTXRotRad(AXIS, 'X', K_DEGREE * X);
        PSMTXConcat(AXIS, TURN, TURN);
      }
      break;
    case 3:
      if (K_0 != Z) {
        PSMTXRotRad(TURN, 'Z', K_DEGREE * Z);
      }
      if (K_0 != X) {
        PSMTXRotRad(AXIS, 'X', K_DEGREE * X);
        PSMTXConcat(AXIS, TURN, TURN);
      }
      if (K_0 != Y) {
        PSMTXRotRad(AXIS, 'Y', K_DEGREE * Y);
        PSMTXConcat(AXIS, TURN, TURN);
      }
      break;
    case 4:
      if (K_0 != X) {
        PSMTXRotRad(TURN, 'X', K_DEGREE * X);
      }
      if (K_0 != Z) {
        PSMTXRotRad(AXIS, 'Z', K_DEGREE * Z);
        PSMTXConcat(AXIS, TURN, TURN);
      }
      if (K_0 != Y) {
        PSMTXRotRad(AXIS, 'Y', K_DEGREE * Y);
        PSMTXConcat(AXIS, TURN, TURN);
      }
      break;
    case 5:
      if (K_0 != Y) {
        PSMTXRotRad(TURN, 'Y', K_DEGREE * Y);
      }
      if (K_0 != X) {
        PSMTXRotRad(AXIS, 'X', K_DEGREE * X);
        PSMTXConcat(AXIS, TURN, TURN);
      }
      if (K_0 != Z) {
        PSMTXRotRad(AXIS, 'Z', K_DEGREE * Z);
        PSMTXConcat(AXIS, TURN, TURN);
      }
      break;
    case 6:
      if (K_0 != Z) {
        PSMTXRotRad(TURN, 'Z', K_DEGREE * Z);
      }
      if (K_0 != Y) {
        PSMTXRotRad(AXIS, 'Y', K_DEGREE * Y);
        PSMTXConcat(AXIS, TURN, TURN);
      }
      if (K_0 != X) {
        PSMTXRotRad(AXIS, 'X', K_DEGREE * X);
        PSMTXConcat(AXIS, TURN, TURN);
      }
      break;
    default:
      // "strange type"
      DebugStop("GUtil.h", (void *)0xED, "MTXRotDegOrder():\210\331\217\355\202\310\203^\203C\203v\202\305\202\267");
      break;
    }
    if (PSMTXInverse(TURN, TURN)) {
      PSMTXConcat(TURN, OUT, OUT);
    }
  }
  return OUT;
}
#pragma pop

/* tu file SkeletonToModelSpace */
#pragma push
#include "game/mtx.h"

#pragma use_lmw_stmw on
#pragma force_active on
// takes the matrices of a joint and all below it from their parent's space to the model's, and with SKIN gives what the skin is
// moved by, from where the joint stands in the model as it was made
void SkeletonToModelSpace(void *NODE, SkeletonJoint *JOINT, Mtx *MATRICES, Mtx *SKIN) {
#ifndef __MWERKS__
  // an empty skeleton has no matrix to update
  if (JOINT == NULL) return;
#endif
  if (PORT_PTR(SkeletonJoint, JOINT->PARENT)) {
    PSMTXConcat(MATRICES[PORT_PTR(SkeletonJoint, JOINT->PARENT)->INDEX], MATRICES[JOINT->INDEX], MATRICES[JOINT->INDEX]);
  }
  if (SKIN) {
    PSMTXConcat(MATRICES[JOINT->INDEX], JOINT->INVERSE_BIND, SKIN[JOINT->INDEX]);
  }
  if (PORT_PTR(SkeletonJoint, JOINT->CHILD)) {
    SkeletonToModelSpace(NODE, PORT_PTR(SkeletonJoint, JOINT->CHILD), MATRICES, SKIN);
  }
  if (PORT_PTR(SkeletonJoint, JOINT->NEXT)) {
    SkeletonToModelSpace(NODE, PORT_PTR(SkeletonJoint, JOINT->NEXT), MATRICES, SKIN);
  }
}
#pragma pop

/* tu file SkeletonRelease */
#pragma push
void CacheRelease(void *DATA);

#pragma force_active on
void SkeletonRelease(void *SKELETON) {
  CacheRelease(SKELETON);
}
#pragma pop

/* tu file SkeletonLoadWithFlags */
#pragma push
#include "game/system/cache_flags.h"
void CacheMarkUnpacked(char *PATH);
u32 CacheGetFlags(char *PATH);
#ifdef __MWERKS__
void *CacheLoadWithFlags(char *PATH, s32 FLAGS);
#else
void *CacheLoadWithFlags(char *PATH, u16 FLAGS);
#endif

void SkeletonFixPointers(Hdr_800655F0 *SKELETON);

#pragma force_active on
// loads a skeleton with cache flags of the caller
sptr SkeletonLoadWithFlags(sptr PATH, s32 FLAGS) {
  sptr SKELETON;

  SKELETON = (sptr)CacheLoadWithFlags((char *)PATH, FLAGS);
  if (!(CacheGetFlags((char *)PATH) & CACHE_UNPACKED)) {
    SkeletonFixPointers((Hdr_800655F0 *)SKELETON);
    CacheMarkUnpacked((char *)PATH);
  }
  return SKELETON;
}
#pragma pop

/* tu file SkeletonLoad */
#pragma push
static inline void *unpacked(void *PATH, void *SKELETON) {
  if (!(CacheGetFlags(PATH) & CACHE_UNPACKED)) {
    SkeletonFixPointers(SKELETON);
    CacheMarkUnpacked(PATH);
  }
  return SKELETON;
}

#pragma force_active on
void *SkeletonLoad(void *PATH) {
  return unpacked(PATH, (*(void *(*)(void *, s32))&CacheLoadWithFlags)(PATH, 0));
}
#pragma pop

/* tu file SkeletonFixPointers */
#pragma push
#ifdef PORT_GAME_SDK
s32 strcmp(const char *, const char *);
#endif

#pragma opt_loop_invariants off
#pragma force_active on
// turns the offsets and numbers of a file into pointers and reads what the joints are called
void SkeletonFixPointers(Hdr_800655F0 *SKELETON) {
#ifdef __MWERKS__
  s32 i;
  SkeletonJoint *JOINT;

  if (SKELETON->JOINTS != NULL) {
    SKELETON->JOINTS = (SkeletonJoint *)((u32)SKELETON->JOINTS + (u32)SKELETON);
  }
  if (SKELETON->STRINGS != NULL) {
    SKELETON->STRINGS = (char *)((u32)SKELETON->STRINGS + (u32)SKELETON);
  }
  for (i = 0; i < SKELETON->COUNT; i++) {
    JOINT = &SKELETON->JOINTS[i];
    if ((s32)JOINT->PARENT == -1) {
      JOINT->PARENT = NULL;
    } else {
      JOINT->PARENT = &SKELETON->JOINTS[(s32)JOINT->PARENT];
    }
    if ((s32)JOINT->NEXT == -1) {
      JOINT->NEXT = NULL;
    } else {
      JOINT->NEXT = &SKELETON->JOINTS[(s32)JOINT->NEXT];
    }
    if ((s32)JOINT->CHILD == -1) {
      JOINT->CHILD = NULL;
    } else {
      JOINT->CHILD = &SKELETON->JOINTS[(s32)JOINT->CHILD];
    }
    if (JOINT->NAME != NULL) {
      JOINT->NAME = JOINT->NAME + (u32)SKELETON->STRINGS;
    }
    JOINT->INDEX = i;
    if (JOINT->NAME != NULL && JointNameHasWord(JOINT->NAME, NULL)) {
      JOINT->FLAGS |= JOINT_TAGGED;
      if (JointNameHasWord(JOINT->NAME, "bl")) {
        JOINT->FLAGS |= JOINT_BL;
      }
      if (JointNameHasWord(JOINT->NAME, "by")) {
        JOINT->FLAGS |= JOINT_BY;
      }
    }
    if (JOINT->NAME != NULL && strcmp(JOINT->NAME, "persp") == 0) {
      JOINT->FLAGS |= JOINT_PERSP;
    }
    if (JOINT->FLAGS & JOINT_ORIENTED) {
      JOINT->FLAGS |= JOINT_ROTATES;
    }
  }
#else
  // the block is big-endian until this first call swaps the header and each node once. the links hold node indices
  s32 i;
  s32 LINK;
  SkeletonJoint *JOINTS;
  SkeletonJoint *JOINT;
  char *NAME;

  port_swap_Hdr_800655F0(SKELETON);
  if (PORT_P32_WORD(SKELETON->JOINTS) != 0) {
    PORT_P32_WORD(SKELETON->JOINTS) += port_addr32(SKELETON);
  }
  if (PORT_P32_WORD(SKELETON->STRINGS) != 0) {
    PORT_P32_WORD(SKELETON->STRINGS) += port_addr32(SKELETON);
  }
  JOINTS = PORT_PTR(SkeletonJoint, SKELETON->JOINTS);
  for (i = 0; i < SKELETON->COUNT; i++) {
    JOINT = &JOINTS[i];
    port_swap_SkeletonJoint(JOINT);
    LINK = (s32)PORT_P32_WORD(JOINT->PARENT);
    PORT_SET(SkeletonJoint, JOINT->PARENT, LINK == -1 ? NULL : &JOINTS[LINK]);
    LINK = (s32)PORT_P32_WORD(JOINT->NEXT);
    PORT_SET(SkeletonJoint, JOINT->NEXT, LINK == -1 ? NULL : &JOINTS[LINK]);
    LINK = (s32)PORT_P32_WORD(JOINT->CHILD);
    PORT_SET(SkeletonJoint, JOINT->CHILD, LINK == -1 ? NULL : &JOINTS[LINK]);
    if (PORT_P32_WORD(JOINT->NAME) != 0) {
      PORT_P32_WORD(JOINT->NAME) += PORT_P32_WORD(SKELETON->STRINGS);
    }
    JOINT->INDEX = i;
    NAME = PORT_PTR(char, JOINT->NAME);
    if (NAME != NULL && JointNameHasWord(NAME, NULL)) {
      JOINT->FLAGS |= JOINT_TAGGED;
      if (JointNameHasWord(NAME, "bl")) {
        JOINT->FLAGS |= JOINT_BL;
      }
      if (JointNameHasWord(NAME, "by")) {
        JOINT->FLAGS |= JOINT_BY;
      }
    }
    if (NAME != NULL && strcmp(NAME, "persp") == 0) {
      JOINT->FLAGS |= JOINT_PERSP;
    }
    if (JOINT->FLAGS & JOINT_ORIENTED) {
      JOINT->FLAGS |= JOINT_ROTATES;
    }
  }
#endif
}
#pragma pop
