#include "m2c/m2c_prelude.h"
#include "game/proto/army.h"
#include "game/proto/unit_motion.h"
#include "game/unit/unit_lookup.h"
#include "game/unit/unit_animation_ids.h"

// lets every unit on the map that does something else go back to waiting, within eight ticks
void UnitsBackToWaiting(void) {
  u8 WANTED[8];
  s32 ID;
  Unit802BB9C4 *UNIT;

  FactionMaskForQuery(FACTIONS_ON_MAP, WANTED);
  for (ID = 1; ID <= UNIT_IDS; ID++) {
    UNIT = unit_by_id(ID);
    if (UNIT->PERSON != NULL && WANTED[UNIT->GROUP->FACTION] != 0 && UNIT->B02 != UNIT_ANIM_WAIT) {
      MuBlendOpen(UNIT, UNIT_ANIM_WAIT, 8, 0);
    }
  }
}
