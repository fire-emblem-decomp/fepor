#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/proto/unit_functions.h"

#ifdef PORT_GAME_SDK
void *memset(void *D, s32 C, u32 N);
#endif

// the constructor of a person
void *PersonInit(void *PERSON) {
  memset(PERSON, 0, sizeof(Unit802BB9C4Person));
  return PERSON;
}
