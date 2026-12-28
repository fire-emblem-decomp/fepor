#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/ident_base.h"
#include "game/unit/unit_lookup.h"

// the unit of the person with an id such as PID_IKE
Unit802BB9C4 *UnitGetByPID(const char *PID) {
  s32 i;
  uptr PERSON = (sptr)IdentFind(PID);
  if (PERSON == 0) return NULL;
  for (i = 0; i < UNIT_IDS; i++) {
    uptr OTHER = lbl_802BB9C4[i].KEY;
    if (OTHER != 0 && OTHER == PERSON) return &lbl_802BB9C4[i];
  }
  return NULL;
}
