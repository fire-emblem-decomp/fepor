#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"

// reads the words of FE8Data.bin and of the map files one after the other: a float, and further down a word, a count and
// smaller numbers
f32 DataReadFloat(u8 **DATA) {
  u8 *WORD = *DATA;
  union {
    u32 u;
    f32 f;
  } VALUE;

  VALUE.u = ((u32)*WORD << 24) + (*(WORD + 1) << 16) + (*(WORD + 2) << 8) + *(WORD + 3);
  // rule: bytes advance past the big-endian stream word
  *DATA = WORD + sizeof(VALUE.u);
  return VALUE.f;
}
