// hands the light, the mist and the weather of a map to the drawing code. after a change of any of them, and after a load
#ifndef GAME_MAP_LIGHT_H
#define GAME_MAP_LIGHT_H

#include "game/map/map_record.h"
#include "game/gfx/light_fog.h"
#include "game/map/map_look.h"
#include "game/map/map_light_colors.h"
#include "game/map/map_literals.h"
#include "game/map/map_look_literals.h"
#include "game/gxcolor.h"
#include "game/proto/GCamera.h"
#include "game/proto/map_sight.h"
#include "game/proto/sound_manager.h"
#include "game/proto/map_functions.h"

static inline void set_map_colour(Rgba8 *COLOUR, GXColor VALUE) {
  COLOUR->r = VALUE.r;
  COLOUR->g = VALUE.g;
  COLOUR->b = VALUE.b;
  COLOUR->a = VALUE.a;
}

// what a map has that says nothing about its look. the three colours are white
static inline void reset_map_look(void) {
  GXColor DIFFUSE = lbl_803771E0;
  GXColor AMBIENT = lbl_803771E4;
  GXColor MIST = lbl_803771E8;

  lbl_80375528 = 1;
  MAP_WEATHER = 0;
  lbl_80375529 = SIGHT_3;
  lbl_8037552C = 0;
  lbl_8037552D = 0;
  lbl_8037552E = 0;
  lbl_80375534 = 0;
  lbl_80375535 = 0;
  set_map_colour(&lbl_80375538, DIFFUSE);
  set_map_colour(&lbl_8037553C, AMBIENT);
  set_map_colour(&lbl_80375530, MIST);
  lbl_8037552B = 0;
}

static inline u8 has_fog_of_war(void) {
  return lbl_80375529 == SIGHT_FOG || lbl_80375529 == SIGHT_DARK_FOG;
}

static inline void set_map_light(Obj8037554C *MAP) {
  Light80067370 *LIGHT;

  LightsSet(NULL);
  LightsClear();
  LIGHT = LightGet(0);
  LIGHT->ANGLE_Y = lbl_80375534;
  LIGHT->ANGLE_Z = lbl_80375535;
  LIGHT->AMBIENT.r = lbl_8037553C.r;
  LIGHT->AMBIENT.g = lbl_8037553C.g;
  LIGHT->AMBIENT.b = lbl_8037553C.b;
  LIGHT->DIFFUSE.r = lbl_80375538.r;
  LIGHT->DIFFUSE.g = lbl_80375538.g;
  LIGHT->DIFFUSE.b = lbl_80375538.b;
  LightCopy(LightGet(0), LightGet(2));
  LightsUpdateDirections(MAP->MTX);
}

// a tile is 5 units long
static inline void set_map_mist(Obj8037554C *MAP) {
  Fog80067510 *FOG;

  FogSet(NULL);
  FOG = FogGet();
  FogClear();
  FOG->KIND = lbl_8037552C;
  FOG->START = lbl_80377204 * (lbl_8037552D * MAP->SCALE);
  FOG->END = lbl_80377204 * (lbl_8037552E * MAP->SCALE);
  FOG->COLOUR.r = lbl_80375530.r;
  FOG->COLOUR.g = lbl_80375530.g;
  FOG->COLOUR.b = lbl_80375530.b;
}

static inline void set_map_look(Obj8037554C *MAP) {
  MapWeatherRefresh(MAP->WEATHER);
  switch (MAP->MODE) {
  case MAP_FIELD:
    MapSightUpdate();
    MapSightApply();
    if (has_fog_of_war()) {
      SoundSetFog(1);
    } else {
      SoundSetFog(0);
    }
    break;
  }
  set_map_light(MAP);
  set_map_mist(MAP);
}

#endif
