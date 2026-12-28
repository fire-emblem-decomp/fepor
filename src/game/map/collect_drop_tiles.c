#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/visitor_and_preview_vtbl.h"
#include "game/proto/map_functions.h"
#include "game/proto/kouho_selector.h"
#include "game/map/map_grids.h"
#include "game/map/target_list.h"
#include "game/proto/map_route.h"
#pragma use_lmw_stmw on
#pragma cplusplus on
#include "game/map/visitor.h"
extern "C" {

extern void *lbl_8028EC30[];

// lists the neighbouring tiles the unit can set its passenger down on
void CollectDropTiles(Unit802BB9C4 *UNIT) {
  VisitorObj COLLECTOR;
  s8 Y;
  s8 X;
  s32 UNIT_X;
  s32 UNIT_Y;
  u16 *SIDES;
  u16 *HERE;

  COLLECTOR.vt = VTABLE_ADDRESS_8028EBE0(__vt__9V8028ED40);
  COLLECTOR.unit = UNIT;
  COLLECTOR.vt = VISITOR_TABLE(lbl_8028EC30);
  KouhoListClear(&lbl_802F99C0);
  MapSetClassCosts(&lbl_802D49F8, (((Unit802BB9C4 *)((((Unit802BB9C4 *)(COLLECTOR.unit))->LINK)))->CLASS));
  Y = (((Unit802BB9C4 *)(COLLECTOR.unit))->Y);
  X = (((Unit802BB9C4 *)(COLLECTOR.unit))->X);
  UNIT_X = X;
  UNIT_Y = Y;
  SIDES = lbl_802D49F8.SIDES;
  HERE = SIDES + (UNIT_X + (UNIT_Y << 6));
  if (*HERE & STEP_UP) {
    ((Visitor *)&COLLECTOR)->v1(X, UNIT_Y - 1);
  }
  if (*HERE & STEP_RIGHT) {
    ((Visitor *)&COLLECTOR)->v1(UNIT_X + 1, Y);
  }
  if (*HERE & STEP_DOWN) {
    ((Visitor *)&COLLECTOR)->v1(X, UNIT_Y + 1);
  }
  if (*HERE & STEP_LEFT) {
    ((Visitor *)&COLLECTOR)->v1(UNIT_X - 1, Y);
  }
}
}
