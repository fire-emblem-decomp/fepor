#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"

// how large a compressed file gets, 0 for data that isn't compressed. the header is 0x10 and three bytes of size
s32 DecodedSize(u8 *PACKED) {
  s32 SIZE;
  // rule: bytes begin read the lz10 tag and little-endian size
  if (PACKED[0] != 0x10) {
    return 0;
  }
  SIZE = 0;
  SIZE += PACKED[1];
  SIZE += (PACKED[2] << 8) & 0xff00;
  SIZE += (PACKED[3] << 16) & 0xff0000;
  // rule: bytes end
  return SIZE;
}
