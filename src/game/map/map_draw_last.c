#include "m2c/m2c_prelude.h"
#include "game/map/map_literals.h"
#include "game/proto/model_functions.h"
#include "game/proto/map_buildings.h"
#include "game/proto/GCamera.h"
#include "game/map/current_map.h"
#include "game/map/map_weather_work.h"
#include "game/proto/GActor.h"
#pragma force_active off
#pragma use_lmw_stmw on
#include "game/map/map_look.h"
#include "game/gfx/display_flags.h"
#include "game/map/map_buildings_draw.h"

static inline void draw_buildings(Obj8037554C *MAP) {
  void *NODE;
  s32 i;
  Ent8037554C *BUILDING;
  u32 KIND;
  u8 STATE;

  BUILDING = MAP->BUILDINGS;
  for (i = 0; i < MAP->COUNT; i++, BUILDING++) {
    NODE = &BUILDING->MODEL;
    STATE = BUILDING->FLAGS;
    KIND = BUILDING->INFO->FLAGS;
    if ((KIND & BUILDING_DRAWN_LAST) != BUILDING_DRAWN_LAST) continue;
    if (STATE & BUILDING_IS_HIDDEN) continue;
    if (KIND & BUILDING_LOOPS) ActorAdvance(NODE);
    if (STATE & BUILDING_IS_CULLED) continue;
    if (KIND & BUILDING_FLOATS) set_building_matrix(MAP, BUILDING, MAP_WAVE_HEIGHT, 0.0f);
    if (KIND & BUILDING_ROCK) CameraAddDraw(2, MapDrawRockShadow, BUILDING);
    ActorUpdate(NODE);
    ActorAddDraw(NODE);
  }
}

// draws the buildings that come last
void MapDrawLast(void) {
  Obj8037554C *MAP;

  MAP = (Obj8037554C *)lbl_8037554C;
  if (MAP != NULL && !(lbl_80376554 & 2) && !(MAP->FLAGS & MAP_HIDDEN) && (MAP->FLAGS & MAP_LOADED)) {
    draw_buildings(MAP);
  }
}
