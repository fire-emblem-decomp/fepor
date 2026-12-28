#include "m2c/m2c_prelude.h"
#include "game/proto/battle_functions.h"
#include "game/map/mu_effect_work.h"
#ifndef __MWERKS__
#pragma cplusplus on
#endif

#include "game/battle/battle_effect_record.h"

// the files of the effect are there and it begins
PORT_C_ENTRY s32 BattleEffectStarted(void *EFFECT) {
  MuEffectData *DATA = ((MuEffectProc *)EFFECT)->W.DATA;
  EffectUnit8015295C *UNIT = (EffectUnit8015295C *)DATA->ARGS[0].POINTER;
  UNIT->STARTED = 1;
  return 0;
}
