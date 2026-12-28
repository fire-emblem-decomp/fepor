#include "m2c/m2c_prelude.h"
#include "game/screen/trial_result_work.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/proc.h"
#include "game/proto/file_cache.h"
#include "game/proto/arena.h"
#include "game/proto/bases_draw.h"

// closes the page with the ranks
void TrialResultClose(TrialResultProc *PROC) {
  TrialResultData *DATA;

  DATA = PROC->W.DATA;
  BasesPicturesRelease();
  if (PROC->W.DRAW != NULL) {
    ProcEnd(PROC->W.DRAW);
  }
  if (DATA->TEXTURE != NULL) {
    TexturesReleaseSlot(&DATA->TEXTURE);
  }
  ArenaFree((u8 *)DATA);
}
