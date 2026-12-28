#include "m2c/m2c_prelude.h"
#include "game/proto/save_functions.h"

// the crc32 of a save block
u32 Crc32(u32 *TABLE, u8 *BYTES, s32 LENGTH) {
  u32 CRC = 0xFFFFFFFF;
  s32 i;

  for (i = 0; i < LENGTH; i++) {
    CRC = (CRC >> 8) ^ TABLE[(u8)(CRC ^ BYTES[i])];
  }
  return CRC ^ 0xFFFFFFFF;
}
