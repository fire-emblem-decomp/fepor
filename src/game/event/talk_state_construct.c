#include "m2c/m2c_prelude.h"
#include "game/event/talk_state.h"

#ifndef __MWERKS__
u16 TALK_STATE[2];
#endif

// the constructor of the state of a talk
void TalkStateConstruct(void) {
  TALK_STATE[0] = 0;
}

// its .ctors entry belongs to this unit
PORT_CTOR_ENTRY static void *const TalkStateConstruct__ctor = (void *)TalkStateConstruct;
