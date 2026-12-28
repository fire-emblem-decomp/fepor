#include "m2c/m2c_prelude.h"
#include "game/debug/bases_debug_script.h"
#include "game/bases/bases_work.h"
#include "game/proto/debug_functions.h"
#include "game/proto/proc.h"
#include "game/proto/bases_main.h"

// opens a screen of the base from the debug menu, 0 the outfit screen and 1 the text input
void *BasesDebugOpen(sptr PARENT, s32 SCREEN) {
  void *PROCESS = ProcStartBlocking(lbl_8027F938, (void *)PARENT);
  if (PROCESS != NULL) {
    BasesRectInit(PROCESS);
  }
  ((BasesDebugProc *)PROCESS)->W.ARGUMENT = SCREEN;
  return PROCESS;
}
