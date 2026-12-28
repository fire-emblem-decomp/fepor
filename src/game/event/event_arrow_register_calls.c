#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions_apart.h"
#include "game/proto/event_functions.h"
#include "game/proto/script_functions.h"
#include "game/proto/vm_event_arrow.h"

#ifdef __MWERKS__
extern char lbl_80284824[];
#define STRING(OFFSET) (lbl_80284824 + (OFFSET))
#else
PORT_C_BEGIN
extern char lbl_802848F2[];
PORT_C_END
#define STRING(OFFSET) (lbl_802848F2 + ((OFFSET) - 0xCE))
#endif
#define STR_APPEND STRING(0xDF) // "EventArrowAppend" and so on
#define STR_START STRING(0xF0)
#define STR_FOCUS STRING(0x100)
#define STR_COLOR STRING(0x110)
#define STR_FADE_OUT STRING(0x120)
#define STR_WAIT STRING(0x132)
#define STR_DELETE STRING(0x141)

// makes the script calls for the arrows of events known (event_arrows.c)
void EventArrowRegisterCalls(void) {
  VmAddBuiltin(STR_APPEND, (sptr)vm_EventArrowAppend, 5);
  VmAddBuiltin(STR_START, (sptr)vm_EventArrowStart, 2);
  VmAddBuiltin(STR_FOCUS, (sptr)vm_EventArrowFocus, 2);
  VmAddBuiltin(STR_COLOR, (sptr)vm_EventArrowColor, 5);
  VmAddBuiltin(STR_FADE_OUT, (sptr)vm_EventArrowFadeOut, 1);
  VmAddBuiltin(STR_WAIT, (sptr)vm_EventArrowWait, 0);
  VmAddBuiltin(STR_DELETE, (sptr)vm_EventArrowDelete, 0);
}
