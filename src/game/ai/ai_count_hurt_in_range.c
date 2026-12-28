#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions.h"
#include "game/proto/unit_functions.h"
#include "game/unit/unit_record.h"
#include "game/map/map_grids.h"
#pragma use_lmw_stmw on

#ifdef __MWERKS__
void MapUseOwnGrid(Map802D49F8 *arg0, s32 arg1);
#else
PORT_C_ENTRY void MapUseOwnGrid(struct Map802D49F8 *MAP, s32 GRID);
#endif
void MapAddToDistancesAround(Map802D49F8 *arg0, s8 arg1, s8 arg2, s8 arg3, s16 arg4);
u8 AiMustKeepOffTile(s8 arg0, s8 arg1);

#ifdef __MWERKS__
void MapFillGrid(Map802D49F8 *arg0, s32 arg1, s32 arg2);
#else
PORT_C_ENTRY void MapFillGrid(struct Map802D49F8 *MAP, u32 GRID, u16 VALUE);
#endif

static inline Unit802BB9C4 *unit_by_id(u8 ID) {
    if (ID) {
        return &lbl_802BB9C4[ID - 1];
    }
    return NULL;
}

// how many hurt friends a staff reaches from a tile
s32 AiCountHurtInRange(Unit802BB9C4 *UNIT, s16 FROM_X, s16 FROM_Y, s16 MIN_RANGE, s16 MAX_RANGE) {
    s32 COUNT;
    s32 X0;
    s32 X1;
    Unit802BB9C4 *OTHER;
    s32 Y0;
    s32 Y1;
    s32 Y;
    s32 X;

    COUNT = 0;
    MapUseOwnGrid(&lbl_802D49F8, MAP_GRID_COST);
    MapFillGrid(&lbl_802D49F8, MAP_GRID_CURRENT, -1);
    // a ring of 0 between the two ranges, everything else stays below 0
    MapAddToDistancesAround(&lbl_802D49F8, FROM_X, FROM_Y, MAX_RANGE, 1);
    MapAddToDistancesAround(&lbl_802D49F8, FROM_X, FROM_Y, MIN_RANGE - 1, -1);
    MapUseOwnGrid(&lbl_802D49F8, MAP_GRID_MOVE);
    X0 = FROM_X - MAX_RANGE;
    if (X0 < lbl_802D49F8.MIN_X) {
        X0 = lbl_802D49F8.MIN_X;
    }
    Y0 = FROM_Y - MAX_RANGE;
    if (Y0 < lbl_802D49F8.MIN_Y) {
        Y0 = lbl_802D49F8.MIN_Y;
    }
    X1 = FROM_X + MAX_RANGE;
    if (X1 > lbl_802D49F8.MAX_X - 1) {
        X1 = lbl_802D49F8.MAX_X - 1;
    }
    Y1 = FROM_Y + MAX_RANGE;
    if (Y1 > lbl_802D49F8.MAX_Y - 1) {
        Y1 = lbl_802D49F8.MAX_Y - 1;
    }
    for (Y = Y0; Y <= Y1; Y++) {
        for (X = X0; X <= X1; X++) {
            if (lbl_802D49F8.PATH_STEPS[(s8)Y * 64 + (s8)X] >= 0 && lbl_802D49F8.NO_STOP[((s8)Y << 6) + (s8)X] == 0 &&
                !AiMustKeepOffTile(X, Y) && lbl_802D49F8.units[((s8)Y << 6) + (s8)X] != 0) {
                OTHER = unit_by_id(lbl_802D49F8.units[((s8)Y << 6) + (s8)X]);
                if (ForceGetRelation(UNIT->GROUP, OTHER->GROUP) != RELATION_HOSTILE && (OTHER->FLAGS2 & UNIT_AI_HURT)) {
                    COUNT++;
                }
            }
        }
    }
    return COUNT;
}
