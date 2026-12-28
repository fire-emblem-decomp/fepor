#include "m2c/m2c_prelude.h"
#include "game/map/mind_record.h"

// nothing done and nothing used yet when the game starts
void BMActionInit(void) {
  lbl_802F99A8.OPENS = 0;
  lbl_802F99A8.USED = 0;
}

// its .ctors entry belongs to this unit
PORT_CTOR_ENTRY static void *const BMActionInit__ctor = (void *)BMActionInit;
