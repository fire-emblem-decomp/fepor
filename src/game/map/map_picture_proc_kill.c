#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/map/map_picture_work.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/arena.h"

#include "game/gfx/display_flags.h"

// the camera that was there before comes back
void MapPictureProcKill(void *PROC) {
    Cam80375590 *CAMERA;

    CameraSet((sptr)((ProcessCameraProc *)PROC)->W.PREVIOUS);
    CAMERA = ((ProcessCameraProc *)PROC)->W.CAMERA;
    ArenaFree((u8 *)CAMERA->pool);
    CAMERA->pool = NULL;
    ArenaFree((u8 *)CAMERA);
    lbl_80376554 &= ~8u;
}
