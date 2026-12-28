#include "m2c/m2c_prelude.h"
#include "game/map/map_roof_scripts.h"
#include "game/system/proc_record.h"
#include "game/proto/proc.h"
#include "game/proto/map_functions.h"

// opens every roof for the heights of the map while the process E_MapRoofProc runs
void MapRoofOpen(u8 DOORS_TOO, uptr PARENT) {
  if (PARENT == 0) {
    PARENT = 3;
  }
  MapRoofSetOpenHeights(ProcStart(lbl_8028F6C0, (void *)PARENT), DOORS_TOO);
}
