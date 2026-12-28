#include "m2c/m2c_prelude.h"
#include "game/proto/model_functions.h"

// moves positions with their normals, twelve bytes for the two, by the matrix that SkinBlendMatrices has left in the registers f0 to f7
#ifdef __MWERKS__
asm void SkinMoveVertices(register void *UNUSED, register void *FROM, register void *TO, u16 COUNT) {
  nofralloc
  stwu r1, -0x40(r1)
  stfd f14, 0x8(r1)
  and. r6, r6, r6
  stfd f15, 0x10(r1)
  beq L_8006D7FC
  subi r4, r4, 0x4
  stfd f16, 0x18(r1)
  subi r7, r6, 0x1
  psq_lu f12, 0x4(r4), 0, 6
  subi r5, r5, 0x2
  stfd f17, 0x20(r1)
  mtctr r7
  stfd f18, 0x28(r1)
  psq_lu f13, 0x4(r4), 0, 6
  ps_madds0 f15, f0, f12, f6
  ps_madds0 f16, f1, f12, f7
  ps_muls1 f17, f0, f13
  psq_lu f14, 0x4(r4), 0, 6
  ps_muls1 f18, f1, f13
  and. r7, r7, r7
  beq L_8006D804
  ps_madds1 f15, f2, f12, f15
  ps_madds1 f16, f3, f12, f16
  ps_madds0 f17, f2, f14, f17
  psq_lu f12, 0x4(r4), 0, 6
  ps_madds0 f18, f3, f14, f18
  ps_madds0 f8, f4, f13, f15
  ps_madds0 f9, f5, f13, f16
  psq_lu f13, 0x4(r4), 0, 6
  ps_madds1 f10, f4, f14, f17
  ps_madds1 f11, f5, f14, f18
  psq_lu f14, 0x4(r4), 0, 6
L_8006D788:
  ps_madds0 f15, f0, f12, f6
  psq_stu f8, 0x2(r5), 0, 6
  ps_madds0 f16, f1, f12, f7
  psq_stu f9, 0x4(r5), 1, 6
  ps_muls1 f17, f0, f13
  psq_stu f10, 0x2(r5), 0, 6
  ps_muls1 f18, f1, f13
  psq_stu f11, 0x4(r5), 1, 6
  ps_madds1 f15, f2, f12, f15
  ps_madds1 f16, f3, f12, f16
  psq_lu f12, 0x4(r4), 0, 6
  ps_madds0 f17, f2, f14, f17
  ps_madds0 f18, f3, f14, f18
  ps_madds0 f8, f4, f13, f15
  ps_madds0 f9, f5, f13, f16
  psq_lu f13, 0x4(r4), 0, 6
  ps_madds1 f10, f4, f14, f17
  ps_madds1 f11, f5, f14, f18
  psq_lu f14, 0x4(r4), 0, 6
  bdnz L_8006D788
L_8006D7D8:
  lfd f14, 0x8(r1)
  psq_stu f8, 0x2(r5), 0, 6
  lfd f15, 0x10(r1)
  psq_stu f9, 0x4(r5), 1, 6
  lfd f16, 0x18(r1)
  psq_stu f10, 0x2(r5), 0, 6
  lfd f17, 0x20(r1)
  psq_stu f11, 0x4(r5), 1, 6
  lfd f18, 0x28(r1)
L_8006D7FC:
  addi r1, r1, 0x40
  blr
L_8006D804:
  ps_madds1 f15, f2, f12, f15
  ps_madds1 f16, f3, f12, f16
  ps_madds0 f17, f2, f14, f17
  ps_madds0 f18, f3, f14, f18
  ps_madds0 f8, f4, f13, f15
  ps_madds0 f9, f5, f13, f16
  ps_madds1 f10, f4, f14, f17
  ps_madds1 f11, f5, f14, f18
  b L_8006D7D8
}
#else
// FROM and TO may be the same
void SkinMoveVertices(void *UNUSED, void *FROM, void *TO, u16 COUNT, const Xform8006D9E4 *MATRIX) {
  u32 i;

  const u8 (*SOURCE)[12] = (const u8 (*)[12])FROM;
  u8 (*DESTINATION)[12] = (u8 (*)[12])TO;
  for (i = 0; i < COUNT; i++) {
    xform_rec(MATRIX, SOURCE[i], DESTINATION[i], 1);
  }
}
#endif
