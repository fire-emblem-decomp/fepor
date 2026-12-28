#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/script/vm_record.h"

// makes another thread the main thread, returns the one before
sptr VmSetMainThread(void *THREAD) {
  sptr BEFORE = (sptr)lbl_80375444;
  lbl_80375444 = (VmThread *)THREAD;
  return BEFORE;
}
