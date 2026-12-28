#include "m2c/m2c_prelude.h"
#include "game/proto/map_weather.h"
#include "game/map/map_cloud_work.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/map_functions.h"
#include "game/proto/map_functions_apart.h"

// the shadows of the clouds end
void MapCloudKill(WeatherTextureProc *PROC) {
  MapRemoveMaterialCallback(MapGetCurrent(), 0, (sptr)MapCloudMaterial);
  TexturesRelease(PROC->W.TEXTURE);
}
