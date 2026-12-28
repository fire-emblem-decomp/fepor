#include "m2c/m2c_prelude.h"
#include "game/visitor_and_preview_vtbl.h"
#include "game/proto/map_functions.h"
#include "game/proto/kouho_selector.h"
#include "game/unit/unit_record.h"
#include "game/map/map_grids.h"
#include "game/map/target_list.h"
#pragma cplusplus on
#include "game/map/visitor.h"
extern "C" {

extern void *lbl_8028EC20[];

static inline Unit802BB9C4 *unit_by_id(u8 ID) {
  if (ID) return &lbl_802BB9C4[ID - 1];
  return 0;
}

static inline u8 unit_at(s8 X, s8 Y) {
  return lbl_802D49F8.units[X + Y * 64];
}

static inline void visit_unit(Visitor *COLLECTOR, u8 ID) {
  void *TARGET = unit_by_id(ID);
  if (TARGET) COLLECTOR->visit(TARGET);
}

// lists the neighbours the unit can pick up, unless it is in a pit
void CollectRescueTargets(void *UNIT) {
  Unit802BB9C4 *OWNER;
  s32 Y;
  s32 X;
  u16 *HERE;
  u16 *SIDES;
  s32 ROW_OFFSET;

#ifdef __MWERKS__
  VisitorObj COLLECTOR;
  COLLECTOR.vt = VTABLE_ADDRESS_8028EBE0(__vt__9V8028ED40);
  COLLECTOR.vt = VISITOR_TABLE(lbl_8028EC20);
  COLLECTOR.unit = UNIT;
#else
  Visitor8028EC20 COLLECTOR(static_cast<Unit802BB9C4 *>(UNIT));
#endif
  KouhoListClear(&lbl_802F99C0);
  if (lbl_802D49F8.terrain[((Unit802BB9C4 *)UNIT)->X + (s8)((Unit802BB9C4 *)UNIT)->UY * 64] != TERRAIN_PIT) {
    OWNER = (Unit802BB9C4 *)VISITOR_STATE(COLLECTOR).unit;
    Y = (s8)OWNER->UY;
    X = OWNER->X;
    ROW_OFFSET = Y * 64;
    SIDES = lbl_802D49F8.SIDES;
    HERE = SIDES + (X + ROW_OFFSET);
    if (*HERE & STEP_UP) visit_unit(MAP_VISITOR(&COLLECTOR), unit_at(X, Y - 1));
    if (*HERE & STEP_RIGHT) visit_unit(MAP_VISITOR(&COLLECTOR), lbl_802D49F8.units[(s8)(X + 1) + ROW_OFFSET]);
    if (*HERE & STEP_DOWN) visit_unit(MAP_VISITOR(&COLLECTOR), unit_at(X, Y + 1));
    if (*HERE & STEP_LEFT) visit_unit(MAP_VISITOR(&COLLECTOR), lbl_802D49F8.units[(s8)(X - 1) + ROW_OFFSET]);
  }
}
}
