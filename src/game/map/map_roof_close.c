#include "m2c/m2c_prelude.h"
#include "game/map/map_roof_scripts.h"
#include "game/system/proc_record.h"
#include "game/proto/map_functions.h"
#include "game/proto/proc.h"

// ends the process E_MapRoofProc, which closes the roofs again
void MapRoofClose(void) {
  ProcEndScript(lbl_8028F6C0);
}
