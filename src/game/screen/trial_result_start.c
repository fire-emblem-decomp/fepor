#include "m2c/m2c_prelude.h"
#include "game/screen/trial_strings.h"
#include "game/screen/trial_result_script.h"
#include "game/screen/trial_result_work.h"
#include "game/proto/proc.h"
#include "game/proto/arena.h"

// the page with the ranks of a trial map, PARENT waits for its end
void TrialResultStart(void *PARENT) {
  TrialResultProc *PROC = PROC_VIEW_OF(TrialResultProc, ProcStartBlocking(TRIAL_RESULT_SCRIPT, PARENT));

  PROC->W.DATA = (TrialResultData *)ArenaAlloc(sizeof(TrialResultData), TRIAL_TEXT(0x3B, ""), 0);
}
