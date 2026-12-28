#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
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

// draws the whole map with its grid into the picture of the preview (View80375548)
void MapPictureDraw(Obj8037554C *MAP) {
  s32 i;
  Ent8037554C *BUILDING;

  CameraAddDrawAt((0), (s32)(1), MapPictureSetCamera, (sptr)MAP);
  if (MAP->MAP_FILE != 0) {
    BUILDING = MAP->BUILDINGS;
    for (i = 0; i < MAP->COUNT; i++, BUILDING++) {
      BUILDING->FLAGS &= (u8)~BUILDING_IS_CULLED;
    }
  }
  draw_first_buildings(MAP);
  if (MAP->MAP_FILE != 0 && !(MAP->FLAGS & MAP_HIDDEN)) {
    CameraAddDraw(2, MapGridDraw, MAP);
  }
  draw_last_buildings(MAP);
  CameraAddDrawAt((2), (s32)(3), MapPictureCopyFrame, (sptr)MAP);
}
