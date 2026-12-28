#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"

u8 DataReadByte(u8 **DATA) {
  u8 *BYTE = *DATA;
  *DATA = BYTE + 1;
  return *BYTE;
}
