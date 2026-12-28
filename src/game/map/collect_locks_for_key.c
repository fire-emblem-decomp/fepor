// the flag byte is a one byte struct passed by value
#include "m2c/m2c_prelude.h"
#include "game/map/visitor_obj.h"
#include "game/visitor_and_preview_vtbl.h"
#include "game/proto/item_functions.h"
#include "game/proto/kouho_selector.h"
#include "game/unit/unit_record.h"
#include "game/map/map_grids.h"
#include "game/map/mind_ids.h"
#include "game/map/target_list.h"
#pragma cplusplus on
#include "game/map/visitor.h"

static inline void visit_neighbours(Visitor *VISITOR, s8 Y, s8 X) {
  s32 NEXT;
  NEXT = Y - 1;
  if (NEXT >= 0) VISITOR->v1(X, NEXT);
  NEXT = X + 1;
  if (NEXT < lbl_802D49F8.W) VISITOR->v1(NEXT, Y);
  NEXT = Y + 1;
  if (NEXT < lbl_802D49F8.H) VISITOR->v1(X, NEXT);
  NEXT = X - 1;
  if (NEXT >= 0) VISITOR->v1(NEXT, Y);
}
#pragma use_lmw_stmw on
// lists what a key opens among the tiles next to a unit
#ifdef __MWERKS__
extern "C" void CollectLocksForKey(Unit802BB9C4 *UNIT, VisitorFlagsValue8028ECD0 OPENS) {
#else
extern "C" void CollectLocksForKey(Unit802BB9C4 *UNIT, u8 OPENS) {
#endif
#ifdef __MWERKS__
  VisitorFlags8028ECD0 COLLECTOR;
  COLLECTOR.VT = VTABLE_ADDRESS_8028EBE0(__vt__9V8028ED40);
  COLLECTOR.VT = VISITOR_TABLE(lbl_8028ECD0);
  COLLECTOR.FLAGS = 0;
  COLLECTOR.FLAGS_VALUE = OPENS;
#else
  Visitor8028ECD0 COLLECTOR(OPENS);
#endif
  KeyOpensAll(&VISITOR_STATE(COLLECTOR).FLAGS);
  KouhoListClear(&lbl_802F99C0);
  if (VISITOR_STATE(COLLECTOR).FLAGS & (OPENS_CHESTS | OPENS_DOORS)) visit_neighbours(MAP_VISITOR(&COLLECTOR), UNIT->Y, UNIT->X);
}
