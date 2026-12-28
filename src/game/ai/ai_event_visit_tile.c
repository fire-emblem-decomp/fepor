#include "m2c/m2c_prelude.h"
#include "game/map/target_list.h"
#include "game/ai/ai_event_probe.h"
#ifdef __MWERKS__
u8 EventHasPoke(u8, s32, s32);
#else
u8 EventHasPoke(u8, s8, s8);
#endif
void KouhoListAdd(void *, s32, s32, s32, u8);
// visitor of the tiles beside a place. lists one where an event waits for the action
void AiEventVisitTile(Msg801035D4 *PROBE, s32 X, s32 Y) {
  if (EventHasPoke(PROBE->MIND, X, Y)) {
    KouhoListAdd(&lbl_802F99C0, X, Y, 0, PROBE->MIND);
  }
}
