#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/unit_functions_apart.h"
#include "game/map/map_grids.h"
#include "game/unit/unit_record.h"
#pragma use_lmw_stmw on

#ifdef __MWERKS__
void MapUseOwnGrid(void *arg0, s32 arg1);
#else
PORT_C_ENTRY void MapUseOwnGrid(struct Map802D49F8 *MAP, s32 GRID);
#endif
void MapSetClassCosts(Map802D49F8 *map, Unit802BB9C4Class *unit);
void MapSetBlockingArmies(Map802D49F8 *arg0, Unit802BB9C4Group *arg1);
void MapSetTerrainCost(Map802D49F8 *p, s32 i, s8 v);

void MapMeasureSteps(void *arg0, s32 arg1, s32 arg2, u16 arg3, s32 arg4, s32 arg5);

// the tiles a unit can move to, enemies block the way. a LIMIT of -1 is its own movement
void AiMeasureMoves(Unit802BB9C4 *UNIT, s32 GRID, s32 LIMIT) {
    void *MAP = &lbl_802D49F8;
    s32 FLIES_THROUGH;
    s32 WALKS_THROUGH;
    s32 MOVE;

    FLIES_THROUGH = UnitTstSkill(UNIT->SKILLS, SID_FLYTHRU) != 0;
    WALKS_THROUGH = UnitTstSkill(UNIT->SKILLS, SID_WALKTHRU) != 0;
    MapUseOwnGrid(&lbl_802D49F8, GRID);
    MapSetClassCosts(&lbl_802D49F8, UNIT->CLASS);
    MapSetBlockingArmies(&lbl_802D49F8, UNIT->GROUP);
    if (UNIT->FLAGS2 & UNIT_AI_KNOWS_HOLES) {
        MapSetTerrainCost(MAP, TERRAIN_BRIDGE_COVER, 48);
    }
    if (LIMIT != -1) {
        MOVE = LIMIT;
    } else {
        MOVE = UnitGetMove(UNIT);
    }
    MapMeasureSteps(MAP, UNIT->UX, UNIT->UY, MOVE, FLIES_THROUGH, WALKS_THROUGH);
}
