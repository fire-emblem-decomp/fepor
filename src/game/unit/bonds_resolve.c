#include "m2c/m2c_prelude.h"
#include "game/system/database_tables.h"
#include "game/proto/system_functions.h"
#include "game/proto/unit_functions.h"

// puts the records of the persons in place of their ids, once the tables are loaded
void BondsResolve(void) {
  Ent803754B4 *BOND;

  for (BOND = lbl_803754B4; PORT_BPTR(void, BOND->id) != 0; BOND++) {
    PORT_BSET(void, BOND->id, PersonGetByPID(PORT_BPTR(void, BOND->id)));
    PORT_BSET(void, BOND->p, PersonGetByPID(PORT_BPTR(void, BOND->p)));
  }
}
