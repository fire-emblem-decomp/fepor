#include "m2c/m2c_prelude.h"
#include "game/debug/bases_test_script.h"
#include "game/proto/debug_functions.h"
#include "game/proto/proc.h"
#include "game/proto/bases_main.h"

// starts the test of the roster ("BasesTestProc")
void *BasesTestOpen(void *PARENT) {
  void *PROC = ProcStartBlocking(lbl_80281408, PARENT);
  if (PROC != NULL) {
    BasesRectInit(PROC);
  }
  return PROC;
}
