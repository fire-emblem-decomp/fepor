#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/unit_functions_apart.h"
#include "game/map/map_grids.h"
#include "game/unit/unit_record.h"
#include "game/proto/map_route.h"
#pragma use_lmw_stmw on

// the steps from any place, as the unit would go. enemies block the way
void AiMeasureFrom(s32 X, s32 Y, Unit802BB9C4 *UNIT, s32 GRID, s32 LIMIT) {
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
    MapMeasureSteps(MAP, X, Y, MOVE, FLIES_THROUGH, WALKS_THROUGH);
}
