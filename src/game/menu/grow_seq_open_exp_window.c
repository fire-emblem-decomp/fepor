#include "m2c/m2c_prelude.h"
#include "game/menu/exp_window_script.h"
#include "game/proto/proc.h"
#include "game/battle/battle_record.h"

// the same as ExpWindowOpen, called by the process E_GrowSeq
s32 GrowSeqOpenExpWindow(void *PARENT) {
  if (!(lbl_8033AEAC.flags & BATTLE_EXP_GAINED)) {
    return 0;
  }
  if (PARENT == 0) {
    ProcStart(lbl_802A1BF0, (void *)3);
  } else {
    ProcStartBlocking(lbl_802A1BF0, PARENT);
  }
  return 1;
}
