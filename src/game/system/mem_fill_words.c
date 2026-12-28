#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"

// fills memory with a word. the size is in bytes
#ifdef __MWERKS__
asm void MemFillWords(register void *MEMORY, s32 VALUE, register u32 BYTES) {
  nofralloc
  srwi r5, r5, 2
  subi r3, r3, 4
  mtctr r5
loop:
  stwu r4, 4(r3)
  bdnz loop
  blr
}
#else
void MemFillWords(void *MEMORY, s32 VALUE, u32 BYTES) {
  u32 *WORDS = (u32 *)MEMORY;
  u32 i;
  for (i = 0; i < (BYTES >> 2); i++) {
    WORDS[i] = VALUE;
  }
}
#endif
