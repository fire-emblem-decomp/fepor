// the redundant (s8) casts in the terrain index fix the registers of x and y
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
  s32 distance;
} VisitorState;

extern "C" {
extern void *lbl_8028EC10[];

}

static inline Unit802BB9C4 *unit_by_id(u8 ID) {
  if (ID) {
    return &lbl_802BB9C4[ID - 1];
  }
  return 0;
}
#pragma use_lmw_stmw on
// lists the neighbours the unit can shove DISTANCE tiles away. nobody can be shoved out of a pit
extern "C" void CollectShoveTargets(Unit802BB9C4 *UNIT, s32 DISTANCE) {
  VisitorState COLLECTOR;
  Unit802BB9C4 *TARGET;
  s8 Y;
  s8 X;

  COLLECTOR.vt = VTABLE_ADDRESS_8028EBE0(__vt__9V8028ED40);
  COLLECTOR.vt = VISITOR_TABLE(lbl_8028EC10);
  COLLECTOR.unit = UNIT;
  COLLECTOR.distance = DISTANCE;
  KouhoListClear(&lbl_802F99C0);
  Y = UNIT->Y;
  X = UNIT->X;
  if (lbl_802D49F8.terrain[(s8)X + ((s8)Y << 6)] == TERRAIN_PIT) return;
  if (lbl_802D49F8.SIDES[X + (Y << 6)] & STEP_UP) {
    TARGET = unit_by_id(lbl_802D49F8.units[(s8)(Y - 1) * 64 + X]);
    if (TARGET) {
      ((Visitor *)&COLLECTOR)->visit(TARGET);
    }
  }
  if (lbl_802D49F8.SIDES[X + (Y << 6)] & STEP_RIGHT) {
    TARGET = unit_by_id(lbl_802D49F8.units[(s8)(X + 1) + (Y << 6)]);
    if (TARGET) {
      ((Visitor *)&COLLECTOR)->visit(TARGET);
    }
  }
  if (lbl_802D49F8.SIDES[X + (Y << 6)] & STEP_DOWN) {
    TARGET = unit_by_id(lbl_802D49F8.units[X + ((s8)(Y + 1) << 6)]);
    if (TARGET) {
      ((Visitor *)&COLLECTOR)->visit(TARGET);
    }
  }
  if (lbl_802D49F8.SIDES[X + (Y << 6)] & STEP_LEFT) {
    TARGET = unit_by_id(lbl_802D49F8.units[(s8)(X - 1) + (Y << 6)]);
    if (TARGET) {
      ((Visitor *)&COLLECTOR)->visit(TARGET);
    }
  }
}
#endif
#include "game/proto/map_functions.h"
#ifndef __MWERKS__
#include "game/map/shove_visitor.h"

class ShoveVisitor : public Visitor {
public:
  Shove8028EC10 SHOVE;
  void visit(void *TARGET) override {
    ShoveVisitUnit(&SHOVE, static_cast<Unit802BB9C4 *>(TARGET));
  }
};

extern "C" void CollectShoveTargets(Unit802BB9C4 *UNIT, s32 DISTANCE) {
  ShoveVisitor VISITOR;
  VISITOR.SHOVE.UNIT = UNIT;
  VISITOR.SHOVE.DISTANCE = DISTANCE;
  KouhoListClear(&lbl_802F99C0);
  if (lbl_802D49F8.terrain[UNIT->X + UNIT->Y * 64] != TERRAIN_PIT) {
    MapVisitUnitsAround(&VISITOR, UNIT->X, UNIT->Y);
  }
}
#endif
