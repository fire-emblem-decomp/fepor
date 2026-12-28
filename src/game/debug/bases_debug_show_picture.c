#include "m2c/m2c_prelude.h"
#include "game/system/database_tables.h"
#include "game/proto/bm_state.h"
#include "game/proto/bases_draw.h"
#include "game/proto/bases_main.h"

#include "game/map/game_state.h"
extern const f32 lbl_80378938;

// puts up the pictures and the rect layer the chapter names
void BasesDebugShowPicture(void *PROCESS) {
  const Tbl803754A4 *CHAPTER;

  BasesPicturesLoad();
  CHAPTER = (const Tbl803754A4 *)BMGetChapterData(&lbl_8033A708);
  // the caller is a bases rect process
  BasesSetPicture((BasesRectProc *)PROCESS, (char *)PORT_BPTR(void, CHAPTER->BASE_PICTURE), lbl_80378938);
}
