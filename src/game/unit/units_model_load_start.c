#include "m2c/m2c_prelude.h"
#include "game/unit/disp_load_whole_work.h"
#include "game/proto/army.h"
#include "game/proto/unit_map_model.h"
#include "game/unit/unit_lookup.h"
#include "game/system/cache_flags.h"

// asks for the files of the models of all units
void UnitsModelLoadStart(void *PROC) {
  u8 WANTED[8];
  u8 ON_MAP[8];
  s32 ID;
  Unit802BB9C4 *UNIT;

  ((DispLoadWholeProc *)PROC)->W.ELAPSED = 0;
  // whether those on the map are there already, which nothing uses
  FactionMaskForQuery(FACTIONS_ON_MAP, ON_MAP);
  for (ID = 1; ID <= UNIT_IDS; ID++) {
    UNIT = unit_by_id(ID);
    if (UNIT->PERSON != NULL && ON_MAP[UNIT->GROUP->FACTION] != 0) {
      if (!UnitModelIsReady(UNIT)) {
        break;
      }
    }
  }
  FactionMaskForQuery(FACTIONS_ALL, WANTED);
  for (ID = 1; ID <= UNIT_IDS; ID++) {
    UNIT = unit_by_id(ID);
    if (UNIT->PERSON != NULL && WANTED[UNIT->GROUP->FACTION] != 0) {
      UnitRequestModel(UNIT, CACHE_LOW_PRIORITY);
    }
  }
}
