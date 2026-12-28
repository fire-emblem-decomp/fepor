#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/proto/system_functions.h"
#include "game/proto/unit_functions.h"
#include "game/unit/unit_record.h"
// script call PIDisAlive: 1 for a person in the army who is not dead
s32 vm_PIDisAlive(const char *PID) {
  Unit802BB9C4 *UNIT = UnitGetByPerson(PersonGetByPID(PID));
  if (UNIT == NULL) {
    return 0;
  }
  return !(UNIT->FLAGS & 8);
}
