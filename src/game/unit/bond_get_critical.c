#include "m2c/m2c_prelude.h"
#include "game/system/database_tables.h"
#include "game/unit/unit_record.h"
#include "game/map/map_grids.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_stats.h"
#pragma use_lmw_stmw on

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

// what the bonds of a unit add to its critical
s8 BondGetCritical(Unit802BB9C4 *UNIT) {
  s32 SUM;
  Ent803754B4 *BOND;

  SUM = 0;
  for (BOND = lbl_803754B4; PORT_BPTR(void, BOND->id) != 0; BOND++) {
    if (BOND->type == BOND_CRITICAL &&
        (UNIT->KEY == (uptr)PORT_BPTR(void, BOND->id) || UNIT->KEY == (uptr)PORT_BPTR(void, BOND->p))) {
      if (stand_together(UnitGetByPerson(PORT_BPTR(void, BOND->id)), UnitGetByPerson(PORT_BPTR(void, BOND->p)))) {
        SUM += BOND->n;
      }
    }
  }
  return SUM;
}
