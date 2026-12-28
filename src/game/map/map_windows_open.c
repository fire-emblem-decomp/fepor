#include "m2c/m2c_prelude.h"
#include "game/system/proc_record.h"
#include "game/proto/map_functions.h"
#include "game/proto/terrain_info.h"
#include "game/proto/unit_info.h"

void MapWindowsOpen(Proc802B0BB8 *PROC) {
    TerrainInfoOpen((sptr)PROC);
    UnitInfoOpen((sptr)PROC);
    CtrlInfoOpen((sptr)PROC);
}
