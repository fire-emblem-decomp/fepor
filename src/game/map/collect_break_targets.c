#include "m2c/m2c_prelude.h"
#include "game/visitor_and_preview_vtbl.h"
#include "game/map/visitor_obj.h"
#include "game/proto/map_functions.h"
#include "game/proto/item_functions.h"
#include "game/proto/kouho_selector.h"
#include "game/map/map_grids.h"
#include "game/unit/unit_record.h"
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
typedef VisitorRange8028EC00 RangeVisitor;
void MapUseOwnGrid(void *arg0, s32 arg1);
void MapMarkWeaponRange(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern u8 lbl_8028EBE0[];
#else
typedef Visitor8028EBE0 RangeVisitor;
#endif

static inline void visit_marked(Map802D49F8 *MAP, Visitor *COLLECTOR, s32 MIN_STEPS) {
  s8 Y;
  s8 X;
  for (Y = 0; Y < MAP->H; Y++) {
    for (X = 0; X < MAP->W; X++) {
      if (MAP->TAIL.DIST[Y * 64 + X] >= (s8)MIN_STEPS) {
        COLLECTOR->v1(X, Y);
      }
    }
  }
}

static inline void mark_range(Map802D49F8 *MAP, void *UNIT, void *WEAPON) {
  u8 AT_X;
  u8 AT_Y;
  u8 MIN_RANGE;
  MIN_RANGE = ((ItemRec *)WEAPON)->COMBAT[ITEM_MIN_RANGE];
  AT_Y = ((Unit802BB9C4 *)UNIT)->UY;
  AT_X = ((Unit802BB9C4 *)UNIT)->UX;
  MapMarkWeaponRange(MAP, AT_X, AT_Y, MIN_RANGE, ItemGetMaxRange(WEAPON));
}

static inline s32 prepare(RangeVisitor *COLLECTOR, void *WEAPON) {
  s32 MIN_RANGE;
  mark_range(&lbl_802D49F8, COLLECTOR->STATE.unit, WEAPON);
  MIN_RANGE = ((ItemRec *)WEAPON)->COMBAT[ITEM_MIN_RANGE];
  COLLECTOR->THRESHOLD = MIN_RANGE;
  return MIN_RANGE;
}

// lists the breakable objects in range of a weapon
void CollectBreakTargets(Unit802BB9C4 *UNIT, void *WEAPON) {
#ifdef __MWERKS__
  RangeVisitor COLLECTOR;

  COLLECTOR.STATE.vt = VTABLE_ADDRESS_8028EBE0(__vt__9V8028ED40);
  COLLECTOR.STATE.vt = VISITOR_TABLE(lbl_8028EC00);
  COLLECTOR.STATE.unit = UNIT;
  COLLECTOR.STATE.vt = VTABLE_ADDRESS_8028EBE0(lbl_8028EBE0);
#else
  RangeVisitor COLLECTOR(UNIT);
#endif
  KouhoListClear(&lbl_802F99C0);
  MapUseOwnGrid(&lbl_802D49F8, MAP_GRID_COST);
  visit_marked(&lbl_802D49F8, MAP_VISITOR(&COLLECTOR), prepare(&COLLECTOR, WEAPON));
}
}
