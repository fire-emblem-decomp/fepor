#include "m2c/m2c_prelude.h"
#include "game/unit/affinity_strings.h"
#include "game/unit/unit_ids.h"
#include "game/proto/affinity.h"
#include "game/proto/text_functions.h"
#pragma force_active off

/* tu file AffinityGetIcon */
#pragma push
#pragma force_active on
// the icon of an affinity in the sheet lbl_802FA7E8
u8 AffinityGetIcon(u8 AFFINITY) {
  switch (AFFINITY) {
  case AFFINITY_NONE:
    return 0;
  case AFFINITY_FIRE:
    return 7;
  case AFFINITY_THUNDER:
    return 9;
  case AFFINITY_WIND:
    return 8;
  case AFFINITY_WATER:
    return 4;
  case AFFINITY_DARK:
    return 6;
  case AFFINITY_LIGHT:
    return 5;
  case AFFINITY_HEAVEN:
    return 2;
  case AFFINITY_EARTH:
    return 3;
  }
  return 0;
}
#pragma pop

/* tu file AffinityGetName */
#pragma push
#pragma force_active on
// the name of an affinity in the language of the game
char *AffinityGetName(u8 AFFINITY) {
  char *KEY;
  switch (AFFINITY) {
  case AFFINITY_FIRE: KEY = STR_MDV_FI; break;
  case AFFINITY_THUNDER: KEY = STR_MDV_TH; break;
  case AFFINITY_WIND: KEY = STR_MDV_WD; break;
  case AFFINITY_WATER: KEY = STR_MDV_WAT; break;
  case AFFINITY_DARK: KEY = STR_MDV_D; break;
  case AFFINITY_LIGHT: KEY = STR_MDV_LIT; break;
  case AFFINITY_HEAVEN: KEY = STR_MDV_HV; break;
  case AFFINITY_EARTH: KEY = STR_MDV_TELI; break;
  default: return STR_NO_AFFINITY;
  }
  return MessageGet(KEY);
}
#pragma pop
