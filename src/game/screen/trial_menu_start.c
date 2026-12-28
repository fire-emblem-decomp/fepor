#include "m2c/m2c_prelude.h"
#include "game/screen/trial_strings.h"
#include "game/screen/trial_menu_script.h"
#include "game/screen/trial_menu_work.h"
#include "game/proto/proc.h"
#include "game/proto/arena.h"

// the list of the trial maps, PARENT waits for its end
void TrialMenuStart(void *PARENT) {
  TrialMenuProc *PROC = PROC_VIEW_OF(TrialMenuProc, ProcStartBlocking(TRIAL_MENU_SCRIPT, PARENT));

  PROC->W.DATA = (TrialMenuData *)ArenaAlloc(sizeof(TrialMenuData), TRIAL_TEXT(0x3B, ""), 0);
}
