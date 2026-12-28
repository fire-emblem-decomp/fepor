#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/army.h"
#include "game/proto/face.h"
#include "game/proto/unit_stats.h"
#include "game/unit/unit_lookup.h"
#include "game/system/cache_flags.h"

// asks for the small portraits of all units on the map
void UnitsRequestSmallFaces(void) {
  u8 WANTED[0x10];
  s32 ID;
  Unit802BB9C4 *UNIT;

  FactionMaskForQuery(FACTIONS_ON_MAP, WANTED);
  for (ID = 1; ID <= UNIT_IDS; ID++) {
    UNIT = unit_by_id(ID);
    if (UNIT->PERSON != NULL && WANTED[UNIT->GROUP->FACTION] != 0) {
      FaceRequest(FaceGetData(UnitGetSmallPortrait(UNIT)), CACHE_KEEP_IN_ARAM | CACHE_LOW_PRIORITY);
    }
  }
}
