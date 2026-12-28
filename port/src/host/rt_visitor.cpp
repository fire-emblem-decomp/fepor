// the map visitors of the game that are objects with a virtual method
#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/proto/trade_visit_unit.h"
#include "game/proto/kouho_selector.h"
#include "game/ai/ai_event_probe.h"

extern "C" void AiEventVisitTile(Msg801035D4 *, s32, s32);

void Visitor8028EBD0::visit(void *TARGET) {
  TradeVisitUnit(UNIT, static_cast<Unit802BB9C4 *>(TARGET));
}

namespace {
class Visitor80298A38 : public Visitor {
public:
  explicit Visitor80298A38(s32 VALUE) : STATE() {
    STATE.MIND = VALUE;
  }
  void v1(s8 X, s8 Y) override { AiEventVisitTile(&STATE, X, Y); }

private:
  Msg801035D4 STATE;
};
}

extern "C" void port_probe_80298A38(s8 X, s8 Y, s32 VALUE) {
  Visitor80298A38 PROBE(VALUE);
  KouhoListClear(&lbl_802F99C0);
  MapVisitTilesAround(&PROBE, X, Y);
}

// see include/game/map/visitor_obj.h
// a native vtable starts with two header words and its slots follow. the host class call reads slot 0 where the pointer
// points, so a hand built visitor object points at the first slot
extern "C" void *port_visitor_table(void *const *TABLE) {
  return const_cast<void **>(TABLE + 2);
}
