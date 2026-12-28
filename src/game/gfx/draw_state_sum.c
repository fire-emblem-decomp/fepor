#include "m2c/m2c_prelude.h"
#include "game/proto/gfx_functions.h"

// adds up the 28 words of a set of drawing states, a quick way to see that two differ
#ifdef __MWERKS__
asm u32 DrawStateSum(register void *STATES) {
  nofralloc
  subi r3, r3, 4
  li r4, 0x1c
  li r11, 0
  mtctr r4
loop:
  lwzu r12, 4(r3)
  add r11, r11, r12
  bdnz loop
  addi r3, r11, 0
  blr
}
#else
u32 DrawStateSum(void *STATES) {
  u32 *WORDS = (u32 *)STATES;
  u32 SUM = 0;
  u32 i;
  for (i = 0; i < 0x1c; i++) {
    SUM += WORDS[i];
  }
  return SUM;
}
#endif
