#include "m2c/m2c_prelude.h"
#include "game/proto/army.h"
#include "game/proto/face.h"
#include "game/proto/unit_stats.h"
#include "game/unit/unit_lookup.h"
#include "game/system/cache_flags.h"

// asks for the large portraits of the player's units
void UnitsRequestLargeFaces(void) {
  u8 WANTED[8];
  s32 ID;
  Unit802BB9C4 *UNIT;

  FactionMaskForQuery(FACTIONS_PLAYER_ARMY, WANTED);
  for (ID = 1; ID <= UNIT_IDS; ID++) {
    UNIT = unit_by_id(ID);
    if (UNIT->PERSON != NULL && WANTED[UNIT->GROUP->FACTION] != 0) {
      FaceRequest(FaceGetData(UnitGetLargePortrait(UNIT)), CACHE_LOW_PRIORITY);
    }
  }
}
