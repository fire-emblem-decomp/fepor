#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"

// the same, two words at a time
#ifdef __MWERKS__
asm void MemFillWords2(register void *MEMORY, register s32 VALUE, register u32 BYTES) {
  nofralloc
  srwi BYTES, BYTES, 3
  subi MEMORY, MEMORY, 0x4
  mtctr BYTES
loop:
  stwu VALUE, 0x4(MEMORY)
  stwu VALUE, 0x4(MEMORY)
  bdnz loop
  blr
}
#else
void MemFillWords2(void *MEMORY, s32 VALUE, u32 BYTES) {
  u32 *WORDS = (u32 *)MEMORY;
  u32 i;
  for (i = 0; i < (BYTES >> 3) * 2; i++) {
    WORDS[i] = VALUE;
  }
}
#endif
