#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"
#include "game/proto/ident_base.h"

Unit802BB9C4Person *PersonGetByPID(const char *PID) {
  return (Unit802BB9C4Person *)IdentFind(PID);
}
