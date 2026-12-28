#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"
#include "game/proto/ident_base.h"

Unit802BB9C4Class *JobGetByJID(const char *JID) {
  return (Unit802BB9C4Class *)IdentFind(JID);
}
