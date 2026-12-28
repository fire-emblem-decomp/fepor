#include "m2c/m2c_prelude.h"
#include "game/proto/save_functions.h"

// the table of Crc32, the crc32 of the save blocks
void Crc32Table(u32 *TABLE) {
  u32 i;
  u32 CRC;
  s32 BIT;

  for (i = 0; i < 256; i++) {
    CRC = i;
    for (BIT = 0; BIT < 8; BIT++) {
      if (CRC & 1) {
        CRC = (CRC >> 1) ^ 0xEDB88320;
      } else {
        CRC >>= 1;
      }
    }
    TABLE[i] = CRC;
  }
}
