#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"

// compares memory word by word, 0 when it is the same
#ifdef __MWERKS__
asm s32 MemCompareWords(register void *FIRST, register void *SECOND, register u32 BYTES) {
  nofralloc
  subi r3, r3, 0x4
  srwi r5, r5, 2
  subi r4, r4, 0x4
  mtctr r5
loop:
  lwzu r11, 0x4(r3)
  lwzu r12, 0x4(r4)
  cmplw r11, r12
  bne diff
  bdnz loop
  li r3, 0x0
  blr
diff:
  li r3, 0x1
  blr
}
#else
s32 MemCompareWords(void *FIRST, void *SECOND, u32 BYTES) {
  const u32 *A = (const u32 *)FIRST;
  const u32 *B = (const u32 *)SECOND;
  u32 i;
  for (i = 0; i < (BYTES >> 2); i++) {
    if (A[i] != B[i]) {
      return 1;
    }
  }
  return 0;
}
#endif
