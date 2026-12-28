#include "m2c/m2c_prelude.h"
#include "game/map/map_draw_counter.h"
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

// draws the buildings that come first, and the grid. each frame also looks through one half of the list for buildings that
// are outside the picture
void MapDrawFirst(void) {
  Obj8037554C *MAP;
  s32 FIRST;
  s32 END;

  MAP = (Obj8037554C *)lbl_8037554C;
  if (MAP != NULL && !(lbl_80376554 & 2)) {
    if (MAP->MAP_FILE != 0) {
      if (lbl_80375544 == 0) {
        lbl_80375540 = 0;
        lbl_80375544 = 1;
      }
      if (lbl_80375540 & 1) {
        FIRST = 0;
        END = MAP->COUNT / 2;
      } else {
        END = MAP->COUNT;
        FIRST = END / 2;
      }
      lbl_80375540++;
      MapCullBuildings(MAP, FIRST, END);
    }
    draw_first_buildings((Obj8037554C *)lbl_8037554C);
    if (((Obj8037554C *)lbl_8037554C)->MAP_FILE != 0 && !(((Obj8037554C *)lbl_8037554C)->FLAGS & MAP_HIDDEN)) {
      CameraAddDraw(2, MapGridDraw, lbl_8037554C);
    }
  }
}
