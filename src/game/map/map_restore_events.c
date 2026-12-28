#include "m2c/m2c_prelude.h"
#include "game/map/map_look_literals.h"
#include "game/proto/map_functions.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/map_route.h"
#include "game/proto/GCamera.h"
#include "game/proto/map_sight.h"
#include "game/proto/sound_manager.h"
#include "game/mtx.h"
#include "game/map/map_record_names.h"
#include "game/map/map_grids.h"
#include "game/gfx/light_fog.h"
#include "game/map/map_objects_list.h"
#include "game/map/current_map.h"
#pragma force_active off
#pragma use_lmw_stmw on

s32 MapListRoof(Obj8037554C *, Ent8037554C *, Ent8037554C **);
void BuildDoorOpen(Ent8037554C *, u8);
void BuildRoofOpen(Ent8037554C *, u8);
void ActorSetFrame(void *, f32);
void MapUpdateHeights(Obj8037554C *HDR, u8 ARG1);

#include "game/map/map_look.h"
#include "game/map/building_helpers.h"
#include "game/map/map_light.h"

#include "game/map/map_literals.h"

// the roof over a tile or over one beside it
static inline Ent8037554C *roof_near(Obj8037554C *MAP, s32 X, s32 Y) {
  Ent8037554C *ROOF = building_at(MAP, X, Y, BUILDING_ROOF, 0);
  s32 SIDE;
  if (ROOF != NULL) {
    return ROOF;
  }
  for (SIDE = 0; SIDE < 4; SIDE++) {
    s32 STEP = step_of_side(SIDE);
    ROOF = building_at(MAP, X + step_x(STEP), Y + step_y(STEP), BUILDING_ROOF, 0);
    if (ROOF != NULL) {
      return ROOF;
    }
  }
  return NULL;
}

// brings a map that was loaded again up to date: what the events on it say about its doors, roofs, chests, villages and the
// rest. then its look and heights
void MapRestoreEvents(Obj8037554C *MAP) {
  Ent8037554C *ROOFS[8];
  s32 i;

  for (i = 0; i < MapObjectsCount(&MAP_OBJECTS); i++) {
    s32 X = MAP_OBJECTS.entries[i].x;
    s32 Y = MAP_OBJECTS.entries[i].y;
    Ent8037554C *BUILDING;
    switch (MAP_OBJECTS.entries[i].type) {
    case MAP_EVENT_VILLAGE_VISITED:
      BUILDING = building_at(MAP, X, Y, BUILDING_ANIMATED | BUILDING_ROOF, BUILDING_GROUND | BUILDING_LOOPS);
      if (BUILDING != NULL) {
        ActorSetFrame(&BUILDING->MODEL, lbl_8037723C);
      }
      break;
    case MAP_EVENT_DOOR_OPENED:
      BUILDING = building_at(MAP, X, Y, BUILDING_DOOR, 0);
      if (BUILDING != NULL) {
        BuildDoorOpen(BUILDING, 0);
        // the room behind the door
        BUILDING = roof_near(MAP, X, Y);
        if (BUILDING != NULL) {
          s32 COUNT = MapListRoof(MAP, BUILDING, ROOFS);
          s32 j;
          for (j = 0; j < COUNT; j++) {
            BuildRoofOpen(ROOFS[j], 0);
          }
        }
      }
      break;
    case MAP_EVENT_ROOF_OPENED:
      BUILDING = building_at(MAP, X, Y, BUILDING_ROOF, BUILDING_GROUND | BUILDING_LOOPS);
      if (BUILDING != NULL) {
        s32 COUNT = MapListRoof(MAP, BUILDING, ROOFS);
        s32 j;
        for (j = 0; j < COUNT; j++) {
          BuildRoofOpen(ROOFS[j], 0);
        }
      }
      break;
    case MAP_EVENT_TBOX_OPENED:
      BUILDING = building_at(MAP, X, Y, BUILDING_ANIMATED, BUILDING_GROUND | BUILDING_LOOPS);
      if (BUILDING != NULL) {
        ActorSetFrame(&BUILDING->MODEL, lbl_8037723C);
      }
      break;
    case MAP_EVENT_VILLAGE_DESTROYED:
      BUILDING = building_at(MAP, X, Y, BUILDING_ANIMATED | BUILDING_ROOF, BUILDING_GROUND | BUILDING_LOOPS);
      if (BUILDING != NULL) {
        BUILDING->FLAGS |= BUILDING_IS_HIDDEN;
        // the ruin takes its place
        BUILDING = building_at(MAP, X, Y, BUILDING_RUIN, 0);
        if (BUILDING != NULL) {
          ActorSetFrame(&BUILDING->MODEL, lbl_8037723C);
          BUILDING->FLAGS &= ~BUILDING_IS_HIDDEN;
        }
      }
      break;
    case MAP_EVENT_FALLED_PIT:
      BUILDING = building_at(MAP, X, Y, BUILDING_ROOF, BUILDING_GROUND | BUILDING_LOOPS);
      if (BUILDING != NULL) {
        BuildRoofOpen(BUILDING, 0);
      }
      break;
    case MAP_EVENT_FALLED_ROCK:
      BUILDING = building_at(MAP, X, Y, BUILDING_ROCK, 0);
      if (BUILDING != NULL) {
        BuildRoofOpen(BUILDING, 0);
      }
      break;
    case MAP_EVENT_ANIMATED:
      BUILDING = building_at(MAP, X, Y, BUILDING_ANIMATED, BUILDING_GROUND | BUILDING_LOOPS);
      if (BUILDING != NULL) {
        ActorSetFrame(&BUILDING->MODEL, lbl_8037723C);
      }
      break;
    case MAP_EVENT_HIDE:
      BUILDING = building_at(MAP, X, Y, BUILDING_SCRIPTED, BUILDING_GROUND);
      if (BUILDING != NULL) {
        BUILDING->FLAGS |= BUILDING_IS_HIDDEN;
      }
      break;
    }
  }
  MapUpdateHeights(MAP, 1);
  MapUpdateUnits(&lbl_802D49F8);
  set_map_look(MAP);
  UnitsUpdatePlaces();
}
