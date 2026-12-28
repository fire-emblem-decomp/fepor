#include "m2c/m2c_prelude.h"
#include "game/map/map_roof_scripts.h"
#include "game/system/proc_record.h"
#include "game/game_new.h"
#include "game/proto/map_functions_apart.h"
#include "game/proto/proc.h"
#include "game/proto/arena.h"
#include "game/map/map_picture_view.h"

#ifdef __MWERKS__
void __dl__FPv(void *);
#endif

// the picture of the map is no longer needed
void MapPictureFree(void) {
  if (lbl_80375548 != NULL) {
    ProcEndScript(lbl_8028F698);
    ArenaFree(lbl_80375548->buf);
    lbl_80375548->buf = NULL;
    __dl__FPv(lbl_80375548);
    lbl_80375548 = NULL;
  }
}
