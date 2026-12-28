#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"

u16 DataReadHalfword(u8 **DATA) {
  u8 *HALFWORD = *DATA;
  // rule: bytes the stream stores the high byte first
  u16 VALUE = (*HALFWORD << 8) + *(HALFWORD + 1);
  *DATA = HALFWORD + 2;
  return VALUE;
}
