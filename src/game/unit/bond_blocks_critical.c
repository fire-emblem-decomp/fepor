#include "m2c/m2c_prelude.h"
#include "game/system/database_tables.h"
#include "game/unit/unit_record.h"
#include "game/map/map_grids.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_stats.h"

u8 MapCanStepTo(Map802D49F8 *MAP, s32 FROM_X, s32 FROM_Y, s32 TO_X, s32 TO_Y);

// next to each other with no wall between, and in the same army
static inline u8 stand_together(Unit802BB9C4 *UNIT, Unit802BB9C4 *PARTNER) {
  if (UNIT == NULL || PARTNER == NULL) {
    return 0;
  }
  if (UnitGetDistance(UNIT, PARTNER) != 1) {
    return 0;
  }
  lbl_802D49F8.TAIL.FLIES = 0;
  if (!MapCanStepTo(&lbl_802D49F8, UNIT->UX, UNIT->UY, PARTNER->UX, PARTNER->UY)) {
    return 0;
  }
  if (UNIT->GROUP != PARTNER->GROUP) {
    return 0;
  }
  return 1;
}

// whether a bond keeps critical hits off the unit
s32 BondBlocksCritical(Unit802BB9C4 *UNIT) {
  Ent803754B4 *BOND;

  for (BOND = lbl_803754B4; PORT_BPTR(void, BOND->id) != 0; BOND++) {
    if (BOND->type == BOND_NO_CRITICAL && UNIT->KEY == (uptr)PORT_BPTR(void, BOND->p)) {
      if (stand_together(UNIT, UnitGetByPerson(PORT_BPTR(void, BOND->id)))) {
        return 1;
      }
    }
  }
  return 0;
}
