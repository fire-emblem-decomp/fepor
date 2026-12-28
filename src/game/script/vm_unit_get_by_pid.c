#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/proto/unit_functions_apart.h"
#include "game/unit/unit_record.h"

// script call UnitGetByPID
u8 vm_UnitGetByPID(const char *PID) {
  Unit802BB9C4 *UNIT = UnitGetByPID(PID);
  if (UNIT == NULL) {
    return 0U;
  }
  return UNIT->ID;
}
