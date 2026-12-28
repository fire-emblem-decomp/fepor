#include "m2c/m2c_prelude.h"
#include "game/proto/sound_functions.h"
#ifdef FEPOR_RUNTIME
#include "game/port_runtime.h"
#endif

// closes a file, in the thread of the queue
void DiscFileClose(void *FILE) {
  ((File *)FILE)->FLAGS |= FILE_CLOSING;
#ifdef FEPOR_RUNTIME
  fepor_poll_kick();
#endif
}
