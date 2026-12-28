#include "m2c/m2c_prelude.h"
#include "game/ai/steal_target_predicate.h"
#include "game/proto/unit_functions.h"
#include "game/map/map_grids.h"
#include "game/map/target_list.h"
#include "game/proto/kouho_selector.h"
#pragma use_lmw_stmw on
#include "game/unit/unit_record.h"
#include "game/proto/shove_tile_visitor.h"
#ifdef __MWERKS__
void MapSetClassCosts(Map802D49F8 *map, Unit802BB9C4Class *unit);
s16 MapGetStepCost(void *arg0, s8 arg1, s8 arg2);
u8 MapCanStepTo(void *arg0, u8 arg1, u8 arg2, s8 arg3, s8 arg4);
#else
#pragma cplusplus on
#include "game/proto/map_route.h"
#endif

// lists the tile the unit would stand on when it can shove the target from there: the tile behind the target is free and
// open to it
void AiShoveVisitUnit(Mover801039D8 *COLLECTOR, Unit802BB9C4 *TARGET) {
    u8 TARGET_X;
    u8 TARGET_Y;
    s8 DY;
    s8 DX;
    s32 TO_X;
    s32 TO_Y;

    if ((u8)COLLECTOR->CHECK(TARGET) && (u8)UnitCanShove(COLLECTOR->UNIT, TARGET)) {
        DX = (TARGET_X = TARGET->UX) - COLLECTOR->X;
        DY = (TARGET_Y = TARGET->UY) - COLLECTOR->Y;
        MapSetClassCosts(&lbl_802D49F8, TARGET->CLASS);
        TO_X = (s8)TARGET_X + DX;
        TO_Y = (s8)TARGET_Y + DY;
#ifdef __MWERKS__
        if (lbl_802D49F8.units[(s8)TO_X + (s8)TO_Y * 64] == 0 && MapGetStepCost(&lbl_802D49F8, TO_X, TO_Y) <= 30000 &&
            MapCanStepTo(&lbl_802D49F8, TARGET_X, TARGET_Y, TO_X, TO_Y)) {
#else
        if (MapCanStepTo(&lbl_802D49F8, TARGET_X, TARGET_Y, TO_X, TO_Y) && lbl_802D49F8.units[(s8)TO_X + (s8)TO_Y * 64] == 0 &&
            MapGetStepCost(&lbl_802D49F8, TO_X, TO_Y) <= 30000) {
#endif
            KouhoListAdd(&lbl_802F99C0, COLLECTOR->X, COLLECTOR->Y, TARGET->ID, 0);
        }
    }
}
