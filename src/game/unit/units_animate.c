#include "m2c/m2c_prelude.h"
#include "game/proto/army.h"
#include "game/proto/gfx_tools.h"
#include "game/proto/unit_map_model.h"
#include "game/gfx/display_flags.h"
#include "game/unit/unit_lookup.h"

// moves the animations of all units on the map on. their bones are only worked out for a picture that is drawn
void UnitsAnimate(void) {
  u8 WANTED_DROPPED[0x10];
  u8 WANTED[8];
  s32 DROPPED_ID;
  s32 ID;
  Unit802BB9C4 *UNIT;

  if (DebugFlagIsSet(0x200) == NULL) {
    if (lbl_80376554 & DISPLAY_DROP_NOW) {
      FactionMaskForQuery(FACTIONS_ON_MAP, WANTED_DROPPED);
      for (DROPPED_ID = 1; DROPPED_ID <= UNIT_IDS; DROPPED_ID++) {
        UNIT = unit_by_id(DROPPED_ID);
        if (UNIT->PERSON != NULL && WANTED_DROPPED[UNIT->GROUP->FACTION] != 0) {
          UnitAnimate(UNIT);
        }
      }
    } else {
      FactionMaskForQuery(FACTIONS_ON_MAP, WANTED);
      for (ID = 1; ID <= UNIT_IDS; ID++) {
        UNIT = unit_by_id(ID);
        if (UNIT->PERSON != NULL && WANTED[UNIT->GROUP->FACTION] != 0) {
          UnitAnimate(UNIT);
          UnitUpdateBones(UNIT);
        }
      }
    }
  }
}
