#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
void UnitSetPosition(Unit802BB9C4 *, u8, u8);
// the first unit picks the second one up
void UnitPairup(Unit802BB9C4 *CARRIER, Unit802BB9C4 *PASSENGER) {
  UnitSetPosition(PASSENGER, CARRIER->UX, (u8)CARRIER->Y);
  CARRIER->FLAGS |= UNIT_CARRIES;
  PASSENGER->FLAGS |= UNIT_CARRIED;
  CARRIER->LINK = PASSENGER;
  PASSENGER->LINK = CARRIER;
}
