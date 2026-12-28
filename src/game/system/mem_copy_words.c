#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"

// copies memory word by word. the size is in bytes
#ifdef __MWERKS__
asm void MemCopyWords(register u32 *TO, register u32 *FROM, register u32 BYTES) {
  nofralloc
  subi TO, TO, 0x4
  srwi BYTES, BYTES, 2
  subi FROM, FROM, 0x4
  mtctr BYTES
loop:
  lwzu r11, 0x4(FROM)
  stwu r11, 0x4(TO)
  bdnz loop
  blr
}
#else
void MemCopyWords(u32 *TO, u32 *FROM, u32 BYTES) {
  u32 i;
  for (i = 0; i < (BYTES >> 2); i++) {
    TO[i] = FROM[i];
  }
}
#endif
