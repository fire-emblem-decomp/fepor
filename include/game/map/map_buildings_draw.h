// drawing the buildings of a map in two goes: most of them first, then those that can be seen through (BUILDING_DRAWN_LAST)
#ifndef GAME_MAP_BUILDINGS_DRAW_H
#define GAME_MAP_BUILDINGS_DRAW_H

#include "game/map/building_helpers.h"
#include "game/map/map_look.h"
#include "game/map/map_weather_work.h"
#include "game/proto/model_functions.h"
#include "game/proto/map_buildings.h"
#include "game/proto/GActor.h"
#include "game/proto/GCamera.h"

// how high the waves are now
#define MAP_WAVE_HEIGHT (PROC_VIEW_OF(MapWeatherProc, ((Obj8037554C *)lbl_8037554C)->WEATHER)->W.WAVE_HEIGHT)

static inline void draw_first_buildings(Obj8037554C *MAP) {
  void *NODE;
  s32 i;
  Ent8037554C *BUILDING;
  u32 KIND;
  u8 STATE;

  if (!(MAP->FLAGS & MAP_HIDDEN) && (MAP->FLAGS & MAP_LOADED)) {
    BUILDING = MAP->BUILDINGS;
    for (i = 0; i < MAP->COUNT; i++, BUILDING++) {
      NODE = &BUILDING->MODEL;
      STATE = BUILDING->FLAGS;
      KIND = BUILDING->INFO->FLAGS;
      if (KIND & BUILDING_DRAWN_LAST) continue;
      if (STATE & BUILDING_IS_HIDDEN) continue;
      if (KIND & BUILDING_LOOPS) ActorAdvance(NODE);
      if (STATE & BUILDING_IS_CULLED) continue;
      if (KIND & BUILDING_FLOATS) set_building_matrix(MAP, BUILDING, MAP_WAVE_HEIGHT, 0.0f);
      if (KIND & BUILDING_ROCK) CameraAddDraw(2, MapDrawRockShadow, BUILDING);
      ActorUpdate(NODE);
      ActorAddDraw(NODE);
    }
  }
}

static inline void draw_last_buildings(Obj8037554C *MAP) {
  s32 i;
  Ent8037554C *BUILDING;
  u32 KIND;
  void *NODE;
  u8 STATE;

  if (!(MAP->FLAGS & MAP_HIDDEN) && (MAP->FLAGS & MAP_LOADED)) {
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
}

#endif
