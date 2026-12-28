#include "m2c/m2c_prelude.h"
#include "game/visitor_and_preview_vtbl.h"
#include "game/proto/map_functions.h"
#include "game/proto/item_functions.h"
#include "game/proto/kouho_selector.h"
#include "game/unit/unit_record.h"
#include "game/map/map_grids.h"
#ifndef __MWERKS__
#include "game/map/target_list.h"
#include "game/proto/map_route.h"
#endif
#pragma use_lmw_stmw on
#pragma cplusplus on
#include "game/map/visitor.h"
extern "C" {
#include "game/map/visitor_range_vtbl.h"
#include "game/map/target_list.h"
#ifdef __MWERKS__
void MapUseOwnGrid(void *arg0, s32 arg1);
void MapMarkWeaponRange(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
#endif

static inline void *unit_by_id(u8 ID) {
  if (ID) return &lbl_802BB9C4[ID - 1];
  return NULL;
}

static inline void visit_marked(Visitor *COLLECTOR, u8 MIN_STEPS) {
  Map802D49F8 *MAP = &lbl_802D49F8;
  s8 Y;
  s8 X;
  for (Y = 0; Y < MAP->H; Y++) {
    for (X = 0; X < MAP->W; X++) {
      if (lbl_802D49F8.TAIL.DIST[Y * 64 + X] >= (s8)MIN_STEPS) {
        u8 ID = MAP->units[Y * 64 + X];
        if (ID) {
          void *TARGET = unit_by_id(ID);
          COLLECTOR->visit(TARGET);
        }
      }
    }
  }
}

// lists the enemies in range of a weapon
void CollectAttackTargets(Unit802BB9C4 *UNIT, void *WEAPON) {
#ifdef __MWERKS__
  VisitorRange8028EC00 COLLECTOR;

  COLLECTOR.STATE.vt = VTABLE_ADDRESS_8028EBE0(__vt__9V8028ED40);
  COLLECTOR.STATE.unit = UNIT;
  COLLECTOR.STATE.vt = VISITOR_TABLE(lbl_8028EC00);
#else
  Visitor8028EC00 COLLECTOR(UNIT);
#endif
  KouhoListClear(&lbl_802F99C0);
  MapUseOwnGrid(&lbl_802D49F8, MAP_GRID_COST);
  {
    u8 MIN_RANGE = ((ItemRec *)WEAPON)->COMBAT[ITEM_MIN_RANGE];
    u8 AT_Y = ((Unit802BB9C4 *)COLLECTOR.STATE.unit)->UY;
    u8 AT_X = ((Unit802BB9C4 *)COLLECTOR.STATE.unit)->UX;
    MapMarkWeaponRange(&lbl_802D49F8, AT_X, AT_Y, MIN_RANGE, ItemGetMaxRange(WEAPON));
  }
  COLLECTOR.THRESHOLD = ((ItemRec *)WEAPON)->COMBAT[ITEM_MIN_RANGE];
  visit_marked(MAP_VISITOR(&COLLECTOR), COLLECTOR.THRESHOLD);
}
}
