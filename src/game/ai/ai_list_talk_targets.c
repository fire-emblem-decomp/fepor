#include "m2c/m2c_prelude.h"
#include "game/visitor_and_preview_vtbl.h"
#include "game/proto/ai_functions.h"
#include "game/proto/kouho_selector.h"
#include "game/map/target_list.h"
#include "game/unit/unit_record.h"
#ifdef __MWERKS__
extern u8 lbl_80298A68[];

typedef struct Visitor Visitor;
void MapVisitUnitsAround(Visitor *, s32, s32);

static inline void **init(void **P) {
  *P = VTABLE_ADDRESS_8028EBE0(__vt__9V8028ED40);
  *P = VTABLE_ADDRESS_8028EBE0(lbl_80298A68);
  return P;
}
#else
#pragma cplusplus on
#include "game/proto/map_functions.h"

namespace {
class AdjacentTargetVisitor : public Visitor {
public:
  void visit(void *TARGET) override {
    AiTalkVisitUnit(this, static_cast<Unit802BB9C4 *>(TARGET));
  }
};
}
#endif

// lists the units next to a tile that an event has a talk for. below 0 the unit's own place counts
PORT_C_ENTRY void AiListTalkTargets(const Unit802BB9C4 *UNIT, s16 TILE_X, s16 TILE_Y) {
#ifdef __MWERKS__
  void *OBJ[1];
  Visitor *VISITOR = (Visitor *)init(OBJ);
#else
  AdjacentTargetVisitor TARGETS;
  Visitor *VISITOR = &TARGETS;
#endif
  s32 Y;
  s32 X;

  KouhoListClear(&lbl_802F99C0);
  Y = TILE_Y < 0 ? UNIT->Y : TILE_Y;
  X = TILE_X < 0 ? UNIT->X : TILE_X;
  MapVisitUnitsAround(VISITOR, (s8)X, (s8)Y);
}
