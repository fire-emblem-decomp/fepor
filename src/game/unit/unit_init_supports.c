#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"

#pragma opt_propagation off
// starts the supports of a new unit at 0 points. the second ten bytes hold 5 for each partner the person has
void UnitInitSupports(Unit802BB9C4 *UNIT) {
  s32 j = 0;
  UNIT->SUPPORT[0] = j;
  UNIT->SUPPORT[10] = j;
  UNIT->SUPPORT[1] = j;
  UNIT->SUPPORT[11] = j;
  UNIT->SUPPORT[2] = j;
  UNIT->SUPPORT[12] = j;
  UNIT->SUPPORT[3] = j;
  UNIT->SUPPORT[13] = j;
  UNIT->SUPPORT[4] = j;
  UNIT->SUPPORT[14] = j;
  UNIT->SUPPORT[5] = j;
  UNIT->SUPPORT[15] = j;
  UNIT->SUPPORT[6] = j;
  UNIT->SUPPORT[16] = j;
  UNIT->SUPPORT[7] = j;
  UNIT->SUPPORT[17] = j;
  UNIT->SUPPORT[8] = j;
  UNIT->SUPPORT[18] = j;
  UNIT->SUPPORT[9] = j;
  UNIT->SUPPORT[19] = j;
  if (PORT_PTR(Unit802BB9C4SupportTable, UNIT->PERSON->SUPPORTS) != NULL) {
    for (; j < (u8)PORT_RD32(u32, PORT_PTR(Unit802BB9C4SupportTable, UNIT->PERSON->SUPPORTS)->COUNT); j++) {
      UNIT->SUPPORT[10 + j] = 5;
    }
  }
}
