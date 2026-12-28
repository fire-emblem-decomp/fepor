#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/proto/map_functions.h"
#include "game/proto/unit_tst_skill.h"
#include "game/map/map_grids.h"

#ifdef __MWERKS__
void MapFillGrid(void *MAP, s32 GRID, s32 VALUE);
void MapUseOwnGrid(void *MAP, s32 GRID);
void MapMarkWeaponRange(void *MAP, s32 X, s32 Y, s32 MIN_RANGE, s32 MAX_RANGE);
#else
#include "game/proto/map_route.h"
#endif

// marks the tiles that vortex hits from where the unit stands, 1 and 2 away
void UnitMarkVortexReach(Unit802BB9C4 *UNIT) {
  if (UnitTstSkill(UNIT->SKILLS, SID_FLUTTER)) {
    MapFillGrid(&lbl_802D49F8, MAP_GRID_MOVE, -1);
    MapFillGrid(&lbl_802D49F8, MAP_GRID_REACH, 0);
    MapUseOwnGrid(&lbl_802D49F8, MAP_GRID_COST);
    MapMarkWeaponRange(&lbl_802D49F8, UNIT->UX, UNIT->UY, 1, 2);
  }
}
