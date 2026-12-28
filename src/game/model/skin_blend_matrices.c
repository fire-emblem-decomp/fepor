#include "m2c/m2c_prelude.h"
#include "game/proto/model_functions.h"

// the matrix of vertices that belong to several joints: the matrices of the joints added up, each times its weight. it stays in
// the registers f0 to f7, where SkinMoveVertices and SkinMoveNormals take it from
#ifdef __MWERKS__
asm void SkinBlendMatrices(register void *JOINTS, register u16 *JOINT, register u8 *WEIGHT, u8 COUNT) {
  nofralloc
  subi r6, r6, 0x1
  mtctr r6
  subi r4, r4, 0x2
  subi r5, r5, 0x1
  psq_lu f6, 0x1(r5), 1, 7
  lhzu r12, 0x2(r4)
  mulli r12, r12, 0x30
  add r12, r12, r3
  psq_l f8, 0x0(r12), 0, 0
  psq_lu f9, 0x8(r12), 0, 0
  psq_lu f10, 0x8(r12), 0, 0
  psq_lu f11, 0x8(r12), 0, 0
  psq_lu f12, 0x8(r12), 0, 0
  psq_lu f13, 0x8(r12), 0, 0
  and. r6, r6, r6
  beq L_8006DA80
  ps_muls0 f8, f8, f6
  ps_muls0 f9, f9, f6
  ps_muls0 f10, f10, f6
  ps_muls0 f11, f11, f6
  ps_muls0 f12, f12, f6
  ps_muls0 f13, f13, f6
L_8006DA3C:
  psq_lu f6, 0x1(r5), 1, 7
  lhzu r12, 0x2(r4)
  mulli r12, r12, 0x30
  add r12, r12, r3
  psq_l f0, 0x0(r12), 0, 0
  psq_lu f1, 0x8(r12), 0, 0
  psq_lu f2, 0x8(r12), 0, 0
  psq_lu f3, 0x8(r12), 0, 0
  psq_lu f4, 0x8(r12), 0, 0
  psq_lu f5, 0x8(r12), 0, 0
  ps_madds0 f8, f0, f6, f8
  ps_madds0 f9, f1, f6, f9
  ps_madds0 f10, f2, f6, f10
  ps_madds0 f11, f3, f6, f11
  ps_madds0 f12, f4, f6, f12
  ps_madds0 f13, f5, f6, f13
  bdnz L_8006DA3C
L_8006DA80:
  ps_merge00 f0, f8, f10
  ps_merge01 f1, f12, f7
  ps_merge11 f2, f8, f10
  ps_merge11 f3, f12, f7
  ps_merge00 f4, f9, f11
  ps_merge01 f5, f13, f7
  ps_merge11 f6, f9, f11
  ps_merge11 f7, f13, f7
  blr
}
#else
// the weight of a single matrix is not applied. the ps1 of f7 on the way in fills the unused lanes
void SkinBlendMatrices(void *JOINTS, u16 *JOINT, u8 *WEIGHT, u8 COUNT, Xform8006D9E4 *RESULT) {
  f32 SUM[6][2];
  const f32 (*MATRICES)[12] = (const f32 (*)[12])JOINTS;
  const f32 *MATRIX = MATRICES[JOINT[0]];
  f32 SHARE = port_psq_l1(WEIGHT, 7);
  f32 F7_LANE = RESULT->F[7][1];
  s32 i;
  s32 j;

  for (j = 0; j < 6; j++) {
    SUM[j][0] = MATRIX[j * 2];
    SUM[j][1] = MATRIX[j * 2 + 1];
  }
  if (COUNT - 1 != 0) {
    for (j = 0; j < 6; j++) {
      SUM[j][0] = SUM[j][0] * SHARE;
      SUM[j][1] = SUM[j][1] * SHARE;
    }
    for (i = 1; i < COUNT; i++) {
      SHARE = port_psq_l1(WEIGHT + i, 7);
      MATRIX = MATRICES[JOINT[i]];
      for (j = 0; j < 6; j++) {
        SUM[j][0] = port_fmaf(MATRIX[j * 2], SHARE, SUM[j][0]);
        SUM[j][1] = port_fmaf(MATRIX[j * 2 + 1], SHARE, SUM[j][1]);
      }
    }
  }
  RESULT->F[0][0] = SUM[0][0];
  RESULT->F[0][1] = SUM[2][0];
  RESULT->F[1][0] = SUM[4][0];
  RESULT->F[1][1] = F7_LANE;
  RESULT->F[2][0] = SUM[0][1];
  RESULT->F[2][1] = SUM[2][1];
  RESULT->F[3][0] = SUM[4][1];
  RESULT->F[3][1] = F7_LANE;
  RESULT->F[4][0] = SUM[1][0];
  RESULT->F[4][1] = SUM[3][0];
  RESULT->F[5][0] = SUM[5][0];
  RESULT->F[5][1] = F7_LANE;
  RESULT->F[6][0] = SUM[1][1];
  RESULT->F[6][1] = SUM[3][1];
  RESULT->F[7][0] = SUM[5][1];
  RESULT->F[7][1] = F7_LANE;
}
#endif
