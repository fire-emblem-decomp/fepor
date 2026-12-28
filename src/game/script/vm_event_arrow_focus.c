#include "m2c/m2c_prelude.h"
#include "game/event/event_arrows_work.h"
#include "game/proto/script_functions.h"
EventArrow *EventArrowGet(sptr INDEX);
#ifdef __MWERKS__
void EventArrowSetFocus(EventArrow *ARROW, s32 MOVES_CURSOR);
#else
PORT_C_BEGIN
void EventArrowSetFocus(EventArrow *ARROW, s8 MOVES_CURSOR);
PORT_C_END
#endif

// script call EventArrowFocus. the cursor goes with the tip of the arrow or not
s32 vm_EventArrowFocus(void *ARROW, s32 FOLLOWED) {
  EventArrowSetFocus(EventArrowGet((sptr)ARROW), FOLLOWED != 0);
  return 1;
}
