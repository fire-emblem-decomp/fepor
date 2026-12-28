#include "m2c/m2c_prelude.h"
#include "game/map/phase_banner_script.h"
#include "game/proto/map_functions.h"
#include "game/proto/proc.h"
#include "game/map/game_state.h"
#include "game/unit/unit_lists.h"
#include "game/unit/unit_record.h"

// shows the banner of a phase. an army without a unit on the map has none
void PhaseBannerOpen(void *PARENT) {
  Unit802BB9C4 *UNIT = (Unit802BB9C4 *)lbl_802D4744[lbl_8033A708.PHASE].first;
  while (UNIT != NULL) {
    u32 FLAGS = UNIT->FLAGS;
    UNIT = UNIT->NEXT;
    if (!(FLAGS & UNIT_CARRIED)) {
      goto found;
    }
  }
  return;
found:
  ProcStartBlocking(PHASE_BANNER_SCRIPT, PARENT);
}
