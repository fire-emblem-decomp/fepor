#include "m2c/m2c_prelude.h"
#include "game/proto/army.h"
#include "game/proto/unit_map_model.h"
#include "game/proto/gfx_tools.h"
#include "game/gfx/display_flags.h"
#include "game/unit/unit_lookup.h"

// draws the units: the rings under them, the signs of their states, the models and the traces behind those that walk. a step of
// E_BMapVisualize between the ground and what covers the units
void UnitsDraw(void) {
  u8 WANTED[8];
  s32 ID;
  Unit802BB9C4 *UNIT;

  if (DebugFlagIsSet(0x200)) return;
  if (lbl_80376554 & DISPLAY_DROP_NOW) return;
  UnitDrawShadowsLater();
  UnitDrawRingsLater();
  UnitDrawStates();
  FactionMaskForQuery(FACTIONS_ON_MAP, WANTED);
  for (ID = 1; ID <= UNIT_IDS; ID++) {
    UNIT = unit_by_id(ID);
    if (UNIT->PERSON != NULL && WANTED[UNIT->GROUP->FACTION] != 0) {
      UnitDraw(UNIT);
    }
  }
  UnitTraceUpdate();
  UnitOutlinesDrawLater((void *)(1));
}
