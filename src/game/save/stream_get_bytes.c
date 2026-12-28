#include "m2c/m2c_prelude.h"
#include "game/proto/save_functions.h"

#ifdef __MWERKS__
void *memcpy(void *DESTINATION, const void *SOURCE, u32 SIZE);
#elif defined(PORT_GAME_SDK)
void *memcpy(void *DESTINATION, const void *SOURCE, PORT_SIZE_T SIZE);
#endif

void StreamGetBytes(void *STREAM, s32 COUNT, void *DESTINATION) {
  Stream8028E1BC *IN = (Stream8028E1BC *)STREAM;
#ifndef __MWERKS__
  if (COUNT <= 0) return;
#endif
  memcpy(DESTINATION, IN->CUR, COUNT);
  IN->CUR = (u8 *)IN->CUR + COUNT;
}
