#include "m2c/m2c_prelude.h"
#include "game/visitor_and_preview_vtbl.h"
#include "game/proto/map_functions.h"
#include "game/proto/kouho_selector.h"
#include "game/unit/unit_record.h"
#include "game/map/map_grids.h"
#include "game/map/target_list.h"
#pragma cplusplus on
#include "game/map/visitor.h"

#ifdef __MWERKS__
typedef struct VisitorState {
  void *vt;
  void *unit;
  u8 mode;
} VisitorState;

PORT_LAYOUT(Visitor8002C334Layout, PORT_OFFSET(VisitorState, unit) == 4 && PORT_OFFSET(VisitorState, mode) == 8)

extern "C" void *lbl_8028EBD0[];
#endif

static inline Unit802BB9C4 *unit_by_id(u8 ID) {
  if (ID) {
    return &lbl_802BB9C4[ID - 1];
  }
  return 0;
}

#pragma use_lmw_stmw on
// lists the neighbours the unit can trade with and the one it carries
extern "C" void CollectTradeTargets(Unit802BB9C4 *UNIT, s32 MODE) {
#ifdef __MWERKS__
  VisitorState COLLECTOR;
  COLLECTOR.vt = VTABLE_ADDRESS_8028EBE0(__vt__9V8028ED40);
  COLLECTOR.vt = lbl_8028EBD0;
  COLLECTOR.unit = UNIT;
  COLLECTOR.mode = MODE;
#else
  Visitor8028EBD0 COLLECTOR(UNIT, (u8)MODE);
#endif
  Unit802BB9C4 *TARGET;
  s8 Y;
  s8 X;

  KouhoListClear(&lbl_802F99C0);
  Y = UNIT->Y;
  X = UNIT->X;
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
  if (UNIT->FLAGS & UNIT_CARRIES) {
    MAP_VISITOR(&COLLECTOR)->visit(UNIT->LINK);
  }
}
