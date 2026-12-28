#include "m2c/m2c_prelude.h"
#include "game/proto/save_functions.h"

u8 StreamGetU8(void *STREAM) {
  Stream8028E1BC *IN = (Stream8028E1BC *)STREAM;
  u8 *CURSOR = (u8 *)IN->CUR;
  IN->CUR = CURSOR + 1;
  return *CURSOR;
}
