#include "m2c/m2c_prelude.h"
#include "game/battle/battle_record.h"
#include "game/proto/battle_functions.h"

void UnitCopy(Unit802BB9C4 *, Unit802BB9C4 *);

// puts a working copy of a unit into a side
void BattleSideSetUnit(void *SIDE_DATA, void *UNIT_DATA) {
    UnitCopy((Unit802BB9C4 *)SIDE_DATA, (Unit802BB9C4 *)UNIT_DATA);
    ((Battle8033AEACSide *)SIDE_DATA)->original = UNIT_DATA;
}
