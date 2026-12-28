#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/proto/unit_functions.h"

#ifdef PORT_GAME_SDK
void *memset(void *, s32, u32);
#endif

// the constructor of a class
void *ClassInit(u8 *CLASS) {
  ((Unit802BB9C4Class *)CLASS)->KINDS = 0;
  memset(CLASS, 0, sizeof(Unit802BB9C4Class));
  return CLASS;
}
