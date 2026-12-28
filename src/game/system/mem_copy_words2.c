#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"

// the same, two words at a time
#ifdef __MWERKS__
asm void MemCopyWords2(register void *TO, register void *FROM, register u32 BYTES) {
  nofralloc
  subi TO, TO, 0x4
  srwi BYTES, BYTES, 3
  subi FROM, FROM, 0x4
  mtctr BYTES
loop:
  lwzu r11, 0x4(FROM)
  stwu r11, 0x4(TO)
  lwzu r12, 0x4(FROM)
  stwu r12, 0x4(TO)
  bdnz loop
  blr
}
#else
void MemCopyWords2(void *TO, void *FROM, u32 BYTES) {
  u32 *OUT = (u32 *)TO;
  u32 *IN = (u32 *)FROM;
  u32 i;
  for (i = 0; i < (BYTES >> 3) * 2; i++) {
    OUT[i] = IN[i];
  }
}
#endif
