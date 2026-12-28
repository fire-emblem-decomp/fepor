// the compiler's own functions and constants that the game's code names
#include "m2c/m2c_prelude.h"

#include <float.h>
#include <math.h>
#include <string.h>

u32 port_gqr[8];

f32 __float_nan[] = {NAN};
f32 __float_epsilon[] = {FLT_EPSILON};

int __cntlzw(unsigned int WORD) {
  int COUNT = 32;
  while (WORD != 0) {
    WORD >>= 1;
    COUNT--;
  }
  return COUNT;
}

void *__memcpy(void *DEST, const void *SRC, u32 SIZE) {
  return memcpy(DEST, SRC, SIZE);
}

void *__copy(void *DEST, const void *SRC, u32 SIZE) {
  u8 *OUT = DEST;
  const u8 *IN = SRC;
  if (OUT != NULL) {
    for (u32 i = 0; i < SIZE; i++) {
      OUT[i] = IN[i];
    }
  }
  return DEST;
}
