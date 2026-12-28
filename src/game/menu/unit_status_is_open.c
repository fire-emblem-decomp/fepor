#include "m2c/m2c_prelude.h"
#include "game/menu/unit_status_script.h"
#include "game/system/proc_record.h"
#include "game/proto/proc.h"
#include "game/proto/menu_functions.h"

// whether the window about a unit is open
s32 UnitStatusIsOpen(void) {
  return ProcFind(lbl_802938E4) != 0;
}
