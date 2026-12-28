#include "m2c/m2c_prelude.h"
#include "game/script/vm_record.h"
#include "game/proto/event_functions.h"

// a text of the script an event is in
char *EventGetText(const void *EVENT, u16 OFFSET) {
  return PORT_GADDR(char *, PORT_PTR(VmMod, ((const VmFunc *)EVENT)->mod)->STRINGS + OFFSET);
}
