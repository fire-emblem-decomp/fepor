#include "m2c/m2c_prelude.h"
#include "game/proto/menu_functions_apart.h"
#include "game/proto/proc.h"
#include "game/system/pad_record.h"

static inline u32 released_buttons(void) {
  u32 BEFORE = PLAYER_PAD->prev;
  return BEFORE & (BEFORE ^ PLAYER_PAD->held);
}

// the input of the roster test, letting b go ends it
void BasesTestInput(void *PROC) {
  if (released_buttons() & PAD_KEY_B) ProcGoto(PROC, 1);
  WindowsInput(PROC);
}
