#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/map/map_grids.h"
#include "game/map/target_list.h"
#include "game/proto/kouho_selector.h"
#pragma use_lmw_stmw on
#include "game/unit/unit_record.h"
#include "game/map/shove_visitor.h"

#ifdef __MWERKS__
void MapSetClassCosts(Map802D49F8 *map, Unit802BB9C4Class *unit);
s16 MapGetStepCost(void *arg0, s8 arg1, s8 arg2);
u8 MapCanStepTo(void *arg0, s32 arg1, s32 arg2, s8 arg3, s8 arg4);
#else
#include "game/proto/map_route.h"
#endif

// lists a neighbour the unit can shove as far as it wants to: it is light enough and not in a pit, and the tile behind it
// is free, nothing hides there and it can stand on it. for two tiles the same goes for the next one
void ShoveVisitUnit(Shove8028EC10 *COLLECTOR, Unit802BB9C4 *TARGET) {
  s32 X;
  s32 FAR_X;
  s32 Y;
  s32 TO_Y;
  s32 NEXT_X;
  s32 TO_X;
  s32 FAR_Y;
  u8 *UNITS;
  u8 *HIDDEN;
  s8 DX;
  s8 DY;
  s32 TILE_X;
  s32 TILE_Y;

  if ((u8)UnitCanShove(COLLECTOR->UNIT, TARGET)) {
    Y = TARGET->UY;
    X = TARGET->UX;
    TILE_Y = (s8)Y;
    TILE_X = (s8)X;
    if (lbl_802D49F8.terrain[TILE_X + TILE_Y * 64] != TERRAIN_PIT) {
      DX = X - COLLECTOR->UNIT->UX;
      DY = Y - COLLECTOR->UNIT->UY;
      MapSetClassCosts(&lbl_802D49F8, TARGET->CLASS);
      UNITS = lbl_802D49F8.units;
      TO_X = (s8)X + DX;
      TO_Y = (s8)Y + DY;
#ifndef __MWERKS__
      if (!MapCanStepTo(&lbl_802D49F8, X, Y, TO_X, TO_Y)) goto done;
#endif
      if (UNITS[(s8)TO_X + (s8)TO_Y * 64] == 0 && (HIDDEN = lbl_802D49F8.HIDDEN)[(s8)TO_X + (s8)TO_Y * 64] == 0 &&
          MapGetStepCost(&lbl_802D49F8, TO_X, TO_Y) <= 30000
#ifdef __MWERKS__
          && MapCanStepTo(&lbl_802D49F8, X, Y, TO_X, TO_Y)
#endif
      ) {
        if (COLLECTOR->DISTANCE == 2) {
          Y += DY;
          NEXT_X = X + DX;
          FAR_X = (s8)NEXT_X + DX;
          FAR_Y = (s8)Y + DY;
#ifndef __MWERKS__
          if (!MapCanStepTo(&lbl_802D49F8, NEXT_X, Y, FAR_X, FAR_Y)) goto done;
#endif
          if (UNITS[(s8)FAR_X + (s8)FAR_Y * 64] != 0) goto done;
          if (HIDDEN[(s8)FAR_X + (s8)FAR_Y * 64] != 0) goto done;
          if (MapGetStepCost(&lbl_802D49F8, FAR_X, FAR_Y) > 30000) goto done;
#ifdef __MWERKS__
          if (!MapCanStepTo(&lbl_802D49F8, NEXT_X, Y, FAR_X, FAR_Y)) goto done;
#endif
        }
        KouhoListAdd(&lbl_802F99C0, TARGET->UX, TARGET->UY, TARGET->ID, 0);
        done:;
      }
    }
  }
}
