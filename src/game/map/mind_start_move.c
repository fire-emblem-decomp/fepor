#include "m2c/m2c_prelude.h"
#include "game/proto/text_functions.h"
#include "game/proto/map_functions.h"
#include "game/proto/move_limit_view.h"
#include "game/proto/popup.h"
#include "game/map/map_grids.h"
#include "game/map/mind_record.h"
#include "game/proto/unit_action.h"
#include "game/unit/unit_record.h"
#ifdef __MWERKS__
void MapUseOwnGrid(void *MAP, s32 GRID);
#else
PORT_C_ENTRY void MapUseOwnGrid(struct Map802D49F8 *MAP, s32 GRID);
#endif
void MapSetClassCosts(Map802D49F8 *MAP, Unit802BB9C4Class *JOB);
void MapSetBlockingArmies(Map802D49F8 *MAP, Unit802BB9C4Group *ARMY);
void MapMeasureSteps(void *MAP, s32 START_X, s32 START_Y, s32 LIMIT, s32 FLIES_THROUGH, s32 WALKS_THROUGH);

PORT_C_ENTRY void MapFillGrid(struct Map802D49F8 *MAP, u32 GRID, u16 VALUE);
extern char lbl_80277920[];
#define STR_MMM_REMOVE (lbl_80277920 + 0xCE)
#define STR_MMM_MOVE (lbl_80277920 + 0xD9)

// the player picks where a unit goes: its reach shows, and a plate with "move". in the second move after an action it is what is left of
// the first
void MindStartMove(void *PICKED) {
  u8 MOVE_LEFT;
  Unit802BB9C4 *UNIT = (Unit802BB9C4 *)PICKED;

  if (lbl_802F99A8.GOES_ON != 0) {
    MindStartSecondMove(&lbl_802F99A8);
    MOVE_LEFT = lbl_802F99A8.MOVE_LEFT;
    MapFillGrid(&lbl_802D49F8, MAP_GRID_REACH, 0);
    MapUseOwnGrid(&lbl_802D49F8, MAP_GRID_MOVE);
    MapSetClassCosts(&lbl_802D49F8, UNIT->CLASS);
    MapSetBlockingArmies(&lbl_802D49F8, UNIT->GROUP);
    MapMeasureSteps(&lbl_802D49F8, UNIT->UX, UNIT->UY, MOVE_LEFT, 0, 0);
    CommandPlateOpen(MessageGet(STR_MMM_REMOVE));
  } else {
    MindPickUnit(&lbl_802F99A8, PICKED);
    UnitMarkReach(PICKED);
    CommandPlateOpen(MessageGet(STR_MMM_MOVE));
  }
  MoveLimitViewOpen();
}
