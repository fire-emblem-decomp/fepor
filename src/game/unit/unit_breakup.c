#include "m2c/m2c_prelude.h"
#include "game/proto/unit_breakup.h"

PORT_LAYOUT(CarryUnitLayout, sizeof(Unit802BB9C4) == 0x280 &&
  PORT_OFFSET(Unit802BB9C4, GROUP) == 0x190 && PORT_OFFSET(Unit802BB9C4, LINK) == 0x194 &&
  PORT_OFFSET(Unit802BB9C4, FLAGS) == 0x1A0)

#ifdef __MWERKS__
void UnitSetPosition(Unit802BB9C4 *, u8, u8);
#else
#include "game/proto/unit_stats.h"
#endif

// puts a carried unit down on a tile, it can't act any more this turn
void UnitBreakup(Unit802BB9C4 *CARRIER, u8 X, u8 Y) {
  Unit802BB9C4 *PASSENGER = CARRIER->LINK;
  CARRIER->FLAGS &= ~UNIT_CARRIES;
  PASSENGER->FLAGS &= ~UNIT_CARRIED;
  CARRIER->LINK = NULL;
  PASSENGER->LINK = NULL;
  UnitSetPosition(PASSENGER, X, Y);
  PASSENGER->FLAGS |= UNIT_ACTED;
}
