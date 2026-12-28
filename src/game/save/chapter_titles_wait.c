#include "m2c/m2c_prelude.h"
#include "game/proto/save_functions.h"
#include "game/proto/proc.h"
#include "game/proto/file_cache.h"
#include "game/system/proc_record.h"

// waits until the pictures of the chapters have been read ahead
void ChapterTitlesWait(Proc802B0BB8 *PROC) {
  if ((u8)vm__pldone() != 0) {
    ProcWake(PROC);
  }
}
