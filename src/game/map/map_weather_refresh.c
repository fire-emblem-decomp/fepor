#include "m2c/m2c_prelude.h"
#include "game/map/map_weather_work.h"
#include "game/proto/proc.h"
#include "game/proto/map_functions.h"
#include "game/map/map_weather_script.h"
#include "game/proto/map_weather.h"
#include "game/map/map_look.h"

// starts the effects again when the weather of the map has changed
void MapWeatherRefresh(Proc802B0BB8 *PROCESS) {
  MapWeatherProc *RUNNING = PROC_VIEW_OF(MapWeatherProc, ProcFind(MAP_WEATHER_SCRIPT));
  if (RUNNING == NULL || RUNNING->W.KIND != MAP_WEATHER) {
    if (((MapWeatherProc *)PROCESS)->W.BRIDGE != NULL) {
      ProcEnd(((MapWeatherProc *)PROCESS)->W.BRIDGE);
    }
    ((MapWeatherProc *)PROCESS)->W.BRIDGE = NULL;
    MapWeatherSetEffect((MapWeatherProc *)PROCESS);
  }
}
