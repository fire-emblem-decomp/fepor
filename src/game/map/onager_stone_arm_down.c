#include "m2c/m2c_prelude.h"
#include "game/map/map_record_names.h"
#include "game/map/map_record.h"
#include "game/map/onager_stone_work.h"
#include "game/proto/map_buildings.h"

// the onager goes on with its animation
void OnagerStoneArmDown(void *PROC) {
  BuildAnimOpen(((BuildStoneProc *)PROC)->W.ENTRY, 0, BUILDING_PLAY_ON);
}
