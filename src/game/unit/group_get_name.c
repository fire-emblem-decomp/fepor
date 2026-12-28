#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/system/database_tables.h"

// the name of a band or army (GroupData), by the affiliation of a unit
u8 *GroupGetName(u8 AFFILIATION) {
  // a count stands in front of the names
  return PORT_BPTR(u8, (lbl_803754B0 + AFFILIATION)[1]);
}
