#include "m2c/m2c_prelude.h"
#include "game/proto/army.h"
#include "game/proto/gfx_tools.h"
#include "game/unit/unit_lookup.h"

void UnitUpdateMatrix(Unit802BB9C4 *);

// works out where the models of all units on the map stand and which way they look
void UnitsUpdateMatrices(void) {
  u8 WANTED[8];
  s32 ID;
  Unit802BB9C4 *UNIT;

  if (DebugFlagIsSet(0x200) == 0) {
    FactionMaskForQuery(FACTIONS_ON_MAP, WANTED);
    for (ID = 1; ID <= UNIT_IDS; ID++) {
      UNIT = unit_by_id(ID);
      if (UNIT->PERSON != NULL && WANTED[UNIT->GROUP->FACTION] != 0) {
        UnitUpdateMatrix(UNIT);
      }
    }
  }
}
