#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/proto/map_functions_apart.h"
#include "game/proto/dispos.h"
#include "game/proto/system_functions_apart.h"
#pragma use_lmw_stmw on

// the name of the units that come when the hero calls for reinforcements the WAVE time, a group of the map whose name has "_engn" and
// the number in it. NULL when the map has none
void *MapGetReinforcements(s32 WAVE) {
  void *MODULE;
  s32 COUNT;
  s32 i;
  void *GROUP;

  MODULE = MapGetDispos(MapGetCurrent());
  COUNT = ModuleCountSymbols(MODULE);
  for (i = 0; i < COUNT; i++) {
    GROUP = ModuleGetSymbolName(MODULE, i);
    if (GroupHasReinforcements(GROUP, WAVE)) {
      return GROUP;
    }
  }
  return NULL;
}
