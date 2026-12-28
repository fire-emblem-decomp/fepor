#include "m2c/m2c_prelude.h"
#include "game/visitor_and_preview_vtbl.h"
#include "game/proto/map_functions_apart.h"
#include "game/proto/kouho_selector.h"
#include "game/unit/unit_record.h"
#include "game/map/map_grids.h"
#include "game/map/target_list.h"
#pragma cplusplus on
#include "game/map/visitor.h"

extern "C" {
extern void *lbl_8028ECF0[];

}

static inline Unit802BB9C4 *unit_by_id(u8 ID) {
  if (ID) {
    return &lbl_802BB9C4[ID - 1];
  }
  return 0;
}

#pragma use_lmw_stmw on
// lists the neighbours with a weapon or a staff that a hammerne can repair
extern "C" void CollectHammerneTargets(void *UNIT) {
  Unit802BB9C4 *TARGET;
  s8 Y;
  s8 X;

#ifdef __MWERKS__
  VisitorObj COLLECTOR;
  COLLECTOR.vt = VTABLE_ADDRESS_8028EBE0(__vt__9V8028ED40);
  COLLECTOR.unit = UNIT;
  COLLECTOR.vt = VISITOR_TABLE(lbl_8028ECF0);
#else
  Visitor8028ECF0 COLLECTOR(static_cast<Unit802BB9C4 *>(UNIT));
#endif
  KouhoListClear(&lbl_802F99C0);
  Y = ((Unit802BB9C4 *)VISITOR_STATE(COLLECTOR).unit)->Y;
  X = ((Unit802BB9C4 *)VISITOR_STATE(COLLECTOR).unit)->X;
  if (lbl_802D49F8.SIDES[X + (Y << 6)] & STEP_UP) {
    TARGET = unit_by_id(lbl_802D49F8.units[(s8)(Y - 1) * 64 + X]);
    if (TARGET) {
      MAP_VISITOR(&COLLECTOR)->visit(TARGET);
    }
  }
  if (lbl_802D49F8.SIDES[X + (Y << 6)] & STEP_RIGHT) {
    TARGET = unit_by_id(lbl_802D49F8.units[(s8)(X + 1) + (Y << 6)]);
    if (TARGET) {
      MAP_VISITOR(&COLLECTOR)->visit(TARGET);
    }
  }
  if (lbl_802D49F8.SIDES[X + (Y << 6)] & STEP_DOWN) {
    TARGET = unit_by_id(lbl_802D49F8.units[X + ((s8)(Y + 1) << 6)]);
    if (TARGET) {
      MAP_VISITOR(&COLLECTOR)->visit(TARGET);
    }
  }
  if (lbl_802D49F8.SIDES[X + (Y << 6)] & STEP_LEFT) {
    TARGET = unit_by_id(lbl_802D49F8.units[(s8)(X - 1) + (Y << 6)]);
    if (TARGET) {
      MAP_VISITOR(&COLLECTOR)->visit(TARGET);
    }
  }
}
