#include "m2c/m2c_prelude.h"
#include "game/map/visitor_obj.h"
#include "game/visitor_and_preview_vtbl.h"
#include "game/proto/map_functions.h"
#include "game/proto/kouho_selector.h"
#include "game/unit/unit_record.h"
#include "game/map/map_grids.h"
#include "game/map/target_list.h"
#pragma use_lmw_stmw on
#pragma cplusplus on
#include "game/map/visitor.h"
#include "game/item/item_record.h"
#ifndef __MWERKS__
#include "game/proto/item_functions.h"
#endif
extern "C" {

#ifdef __MWERKS__
void MapUseOwnGrid(void *arg0, s32 arg1);
#else
PORT_C_ENTRY void MapUseOwnGrid(struct Map802D49F8 *MAP, s32 GRID);
#endif
void MapMarkWeaponRange(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
#ifdef __MWERKS__
s32 ItemGetMaxRangeFor(void *arg0, void *arg1);
#endif
extern void *lbl_8028ECB0[];

static inline void *unit_by_id(u8 ID) {
  if (ID) return &lbl_802BB9C4[ID - 1];
  return NULL;
}

static inline void visit_marked(VisitorObj *COLLECTOR, u8 MIN_STEPS) {
  Map802D49F8 *MAP = &lbl_802D49F8;
  s8 Y;
  s8 X;
  for (Y = 0; Y < MAP->H; Y++) {
    for (X = 0; X < MAP->W; X++) {
      if (lbl_802D49F8.TAIL.DIST[Y * 64 + X] >= (s8)MIN_STEPS) {
        u8 ID = MAP->units[Y * 64 + X];
        if (ID) {
          void *TARGET = unit_by_id(ID);
          ((Visitor *)COLLECTOR)->visit(TARGET);
        }
      }
    }
  }
}

// lists the units that are no enemies in range of a staff, each with the hit rate a status staff would have
void CollectRescueStaffTargets(void *UNIT, void *STAFF) {
  VisitorObj COLLECTOR;
  const ItemRec *ITEM = (const ItemRec *)STAFF;

  COLLECTOR.vt = VTABLE_ADDRESS_8028EBE0(__vt__9V8028ED40);
  COLLECTOR.vt = VISITOR_TABLE(lbl_8028ECC0);
  COLLECTOR.unit = UNIT;
  COLLECTOR.vt = VISITOR_TABLE(lbl_8028ECB0);
  KouhoListClear(&lbl_802F99C0);
  MapUseOwnGrid(&lbl_802D49F8, MAP_GRID_COST);
  {
    u32 MIN_RANGE = ITEM->COMBAT[ITEM_MIN_RANGE];
    u8 AT_Y = (((Unit802BB9C4 *)(COLLECTOR.unit))->UY);
    u8 AT_X = (((Unit802BB9C4 *)(COLLECTOR.unit))->UX);
    MapMarkWeaponRange(&lbl_802D49F8, AT_X, AT_Y, MIN_RANGE, ItemGetMaxRangeFor(STAFF, (Unit802BB9C4 *)COLLECTOR.unit));
  }
  visit_marked(&COLLECTOR, ITEM->COMBAT[ITEM_MIN_RANGE]);
}
}
