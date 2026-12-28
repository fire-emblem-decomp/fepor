#include "m2c/m2c_prelude.h"
#include "game/unit/affinity_strings.h"
#include "game/unit/unit_ids.h"
#include "game/proto/unit_functions.h"
#ifdef PORT_GAME_SDK
int strcmp(const char *, const char *);
#endif

// the row of an affinity name in DivineData, 0 for none
s32 AffinityParse(char *NAME) {
  if (NAME == NULL) return AFFINITY_NONE;
  if (strcmp(NAME, STR_FIRE) == 0) return AFFINITY_FIRE;
  if (strcmp(NAME, STR_THUNDER) == 0) return AFFINITY_THUNDER;
  if (strcmp(NAME, STR_WIND) == 0) return AFFINITY_WIND;
  if (strcmp(NAME, STR_WATER) == 0) return AFFINITY_WATER;
  if (strcmp(NAME, STR_DARK) == 0) return AFFINITY_DARK;
  if (strcmp(NAME, STR_LIGHT) == 0) return AFFINITY_LIGHT;
  if (strcmp(NAME, STR_HEAVEN) == 0) return AFFINITY_HEAVEN;
  return strcmp(NAME, STR_TELIUS) ? 0 : AFFINITY_EARTH;
}
