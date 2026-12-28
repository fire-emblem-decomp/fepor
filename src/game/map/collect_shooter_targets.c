#include "m2c/m2c_prelude.h"
#include "game/visitor_and_preview_vtbl.h"
#include "game/proto/kouho_selector.h"
#include "game/unit/unit_record.h"
#include "game/map/map_grids.h"
#include "game/map/target_list.h"
#include "game/map/map_objects_list.h"
#pragma use_lmw_stmw on
#pragma cplusplus on
#include "game/map/visitor.h"
#include "game/item/item_record.h"
#ifndef __MWERKS__
#include "game/proto/item_functions.h"
#include "game/proto/map_cut_shooter_range.h"
#include "game/proto/system_functions.h"
#include "game/proto/map_object_find.h"
#include "game/proto/map_route.h"
#endif
extern "C" {
#ifdef __MWERKS__
EvEntry80335B58 *MapObjectFind(void *LIST, u8 X, u8 Y, s32 TYPE);
void MapUseOwnGrid(void *arg0, s32 arg1);
void *ItemGetByIndex(s32 ID);
void MapMarkWeaponRange(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
s32 ItemGetMaxRange(void *arg0);
void MapCutShooterRange(void *arg0, s32 arg1, s32 arg2, s32 arg3);
#endif
extern void *lbl_8028EBF0[];
#include "game/map/visitor_range_vtbl.h"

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

// lists the enemies in range of a shooter and on the side it faces. without SHOOTER it is the one on the unit's own tile
void CollectShooterTargets(void *UNIT, EvEntry80335B58 *SHOOTER) {
  ItemRec *ITEM;

  if (SHOOTER == NULL) {
    SHOOTER = MapObjectFind(&MAP_OBJECTS, (((Unit802BB9C4 *)(UNIT))->UX), (((Unit802BB9C4 *)(UNIT))->UY), MAP_EVENT_SHOOTER);
    if (SHOOTER == NULL) {
      KouhoListClear(&lbl_802F99C0);
      return;
    }
  }
#ifdef __MWERKS__
  VisitorObj COLLECTOR;
  COLLECTOR.unit = UNIT;
  COLLECTOR.vt = VTABLE_ADDRESS_8028EBE0(__vt__9V8028ED40);
  COLLECTOR.vt = VISITOR_TABLE(lbl_8028EC00);
  COLLECTOR.vt = lbl_8028EBF0;
#else
  Visitor8028EBF0 COLLECTOR(static_cast<Unit802BB9C4 *>(UNIT));
#endif
  KouhoListClear(&lbl_802F99C0);
  MapUseOwnGrid(&lbl_802D49F8, MAP_GRID_COST);
  ITEM = (ItemRec *)ItemGetByIndex(SHOOTER->ITEM);
  {
    u8 MIN_RANGE = ITEM->COMBAT[ITEM_MIN_RANGE];
    u8 AT_Y = SHOOTER->uy;
    u8 AT_X = SHOOTER->ux;
    MapMarkWeaponRange(&lbl_802D49F8, AT_X, AT_Y, MIN_RANGE, ItemGetMaxRange(ITEM));
  }
  MapCutShooterRange(&lbl_802D49F8, SHOOTER->ux, SHOOTER->uy, SHOOTER->arg);
  visit_marked(MAP_VISITOR(&COLLECTOR), ITEM->COMBAT[ITEM_MIN_RANGE]);
}
}
