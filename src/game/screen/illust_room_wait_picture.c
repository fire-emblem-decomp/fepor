#include "m2c/m2c_prelude.h"
#include "game/system/cache_flags.h"
#include "game/screen/illust_room_work.h"
#include "game/system/proc_record.h"
#include "game/proto/proc.h"
#include "game/proto/file_cache.h"

// waits for the illustration
void IllustRoomWaitPicture(void *PROC) {
  if (CacheGetFlags(((IllustRoomProc *)PROC)->W.GRID->PREVIEW_PATH) & CACHE_READY) {
    ProcWake(PROC);
  }
}
