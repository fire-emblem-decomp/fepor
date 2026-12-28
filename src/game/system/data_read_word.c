#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"

// a word, 0 when there is no data
u32 DataReadWord(u8 **DATA) {
  u8 *WORD = *DATA;
  u32 VALUE;
  if (WORD == NULL) {
    return 0;
  }
  VALUE = ((u32)*WORD << 24) + (*(WORD + 1) << 16) + (*(WORD + 2) << 8) + *(WORD + 3);
  // rule: bytes advance past the big-endian stream word
  *DATA = WORD + sizeof(VALUE);
  return VALUE;
}
