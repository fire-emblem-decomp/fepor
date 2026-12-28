#include "m2c/m2c_prelude.h"
#include "game/ai/ai_event_probe_vtbl.h"
#include "game/visitor_and_preview_vtbl.h"
#include "game/window_and_item_vtbl.h"
#include "game/proto/ai_functions.h"
#include "game/proto/kouho_selector.h"
#include "game/map/target_list.h"
#include "game/ai/ai_event_probe.h"

#include "game/map/visitor_obj.h"
#ifdef __MWERKS__
void MapVisitTilesAround(Msg801035D4 *m, s8 a, s8 b);

s32 EventHasPoke(u8 v, s8 a, s8 b);
#else
#include "game/proto/event_runner.h"
#endif

// 1 when an event of the chapter waits for this action on a tile, with BESIDE on one of the four around it
s32 AiTileHasEvent(s32 X, s32 Y, s32 MIND, u8 BESIDE) {
#ifdef __MWERKS__
  Msg801035D4 PROBE;
#endif

  if (BESIDE == 0) {
    return EventHasPoke(MIND, X, Y);
  }
#ifdef __MWERKS__
  PROBE.vt = VTABLE_ADDRESS_8028EBE0(__vt__9V8028ED40);
  PROBE.vt = VTABLE_ADDRESS_8028E1BC(lbl_80298A38);
  KouhoListClear(&lbl_802F99C0);
  PROBE.MIND = MIND;
  MapVisitTilesAround(&PROBE, X, Y);
#else
  port_probe_80298A38(X, Y, MIND);
#endif
  return lbl_802F99C0.count != 0;
}
