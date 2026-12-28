#include "m2c/m2c_prelude.h"
#include "game/proto/gfx_functions.h"
#include "game/gfx/default_fifo.h"

// the queue of commands for the graphics chip
void *DemoGetFifo(void) {
  return lbl_803755E8;
}
