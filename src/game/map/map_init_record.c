#include "m2c/m2c_prelude.h"
#include "game/map/map_look.h"
#include "game/proto/map_functions.h"
#include "game/map/map_record.h"
#pragma use_lmw_stmw on
#include "game/gxcolor.h"

#include "game/map/map_light.h"
#include "game/sound/script_volumes.h"

static inline void clear_map(Obj8037554C *MAP) {
  MAP->GRID = 0;
  MAP->FLAGS = 0;
  MAP->ARCHIVE = NULL;
  MAP->MAP_FILE = NULL;
  MAP->KINDS = NULL;
  MAP->BUILDINGS = NULL;
  MAP->DISPOS_ARCHIVE = NULL;
  MAP->DISPOS_COMMON = NULL;
  MAP->DISPOS_NORMAL = NULL;
  MAP->DISPOS_HARD = NULL;
  MAP->DISPOS_MANIAC = NULL;
  MAP->SHADER = NULL;
  MAP->WEATHER = NULL;
  MAP->GRID = 0;
  MAP->BACKGROUND = NULL;
  reset_map_look();
  MapPlaySounds(MAP, NULL);
}

// an empty map for a MapMode. there is one record for each
Obj8037554C *MapInitRecord(s32 MODE) {
  switch (MODE) {
  case MAP_FIELD:
    clear_map(&lbl_802FA340);
    MAP_REVERB = 0;
    lbl_802FA340.MODE = MAP_FIELD;
    return &lbl_802FA340;
  case MAP_BATTLE:
    clear_map(&lbl_802FA3F4);
    MAP_REVERB = 0;
    lbl_802FA3F4.MODE = MAP_BATTLE;
    return &lbl_802FA3F4;
  }
  return NULL;
}
