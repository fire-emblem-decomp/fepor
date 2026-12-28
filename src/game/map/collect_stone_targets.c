#include "m2c/m2c_prelude.h"
#include "game/visitor_and_preview_vtbl.h"
#include "game/proto/map_functions_apart.h"
#include "game/proto/kouho_selector.h"
#include "game/map/map_grids.h"
#include "game/map/target_list.h"
#pragma cplusplus on
#include "game/map/visitor.h"

typedef struct VisitorState {
  void *vt;
} VisitorState;

extern "C" {

extern void *lbl_8028ED30[];
}

static inline u32 is_set(u32 VALUE) {
  return (-VALUE | VALUE) >> 31;
}
#pragma use_lmw_stmw on
// lists the units a stone hits: the one on its tile with a 1, those next to it with a 2
extern "C" void CollectStoneTargets(s8 X, s8 Y) {
  VisitorState COLLECTOR;
  u8 ID;
  COLLECTOR.vt = VTABLE_ADDRESS_8028EBE0(__vt__9V8028ED40);
  COLLECTOR.vt = VISITOR_TABLE(lbl_8028ED30);
  KouhoListClear(&lbl_802F99C0);
  ID = lbl_802D49F8.units[Y * 64 + X];
  if (is_set(ID)) (*(void (*)(void *, s8, s8, u8, s32))&KouhoListAdd)(&lbl_802F99C0, X, Y, ID, 1);
  if (Y - 1 >= 0) ((Visitor *)&COLLECTOR)->v1(X, Y - 1);
  if (X + 1 < lbl_802D49F8.W) ((Visitor *)&COLLECTOR)->v1(X + 1, Y);
  if (Y + 1 < lbl_802D49F8.H) ((Visitor *)&COLLECTOR)->v1(X, Y + 1);
  if (X - 1 >= 0) ((Visitor *)&COLLECTOR)->v1(X - 1, Y);
}
