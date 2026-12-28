#include "m2c/m2c_prelude.h"
#include "game/screen/trial_result_work.h"
#include "game/system/pad_record.h"
#include "game/proto/proc.h"

extern s32 TRIAL_RESULT_TICKS;
extern s8 TRIAL_RESULT_TICKS_READY;

// a or b leaves the page with the ranks
void TrialResultInput(TrialResultProc *PROC) {
  s32 HELD;
  s32 TRIG;
  TrialResultData *DATA;

  HELD = PLAYER_PAD->held;
  DATA = PROC->W.DATA;
  TRIG = HELD & (PLAYER_PAD->prev ^ HELD);
  if (TRIAL_RESULT_TICKS_READY == 0) {
    TRIAL_RESULT_TICKS = 0;
    TRIAL_RESULT_TICKS_READY = 1;
  }
  switch (DATA->STATE) {
  case 0:
    DATA->STATE = 1;
    DATA->SELECTION = 0;
    TRIAL_RESULT_TICKS = 0;
    return;
  case 1:
    if ((TRIG & PAD_KEY_A) || (TRIG & PAD_KEY_B)) {
      ProcWake(PROC_OF(PROC));
    }
    return;
  }
}
