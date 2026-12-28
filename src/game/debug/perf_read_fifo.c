#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"
#include "game/proto/gfx_functions.h"

#ifdef PORT_GAME_SDK
void GXGetFifoPtrs(void *, void **, void **);
#endif

// the end of a frame reads where the fifo stands, and nothing looks at it
void PerfReadFifo(void) {
  void *WRITE;
  void *READ;

  GXGetFifoPtrs(DemoGetFifo(), &READ, &WRITE);
}
